#!/usr/bin/env python3
"""Test fluxbox's _NET_WM_STRUT_PARTIAL and _NET_WORKAREA on several heads.

Commands:

  test  [--fluxbox PATH] [--layout side|stacked] [--keep]
        Start Xephyr with two Xinerama heads of different sizes, run
        fluxbox in it (with a throw-away $HOME) and check the behavior.
        Exits 0 when all checks pass. --keep leaves Xephyr and the last
        fluxbox running afterwards.

  try   [--fluxbox PATH] [--layout side|stacked] [INIT-LINE...]
        Same setup without the checks, to poke at it by hand: prints
        DISPLAY, starts an xterm if there is one and waits for Ctrl-C.
        INIT-LINEs are added to fluxbox's init file, e.g.
        "session.screen0.toolbar.placement: LeftCenter"

The layouts ('.' is a dead area no head shows):

  side                            stacked
  +----------+--------+           +-------+....
  | 1        | 2      |           | 1     |....
  | 800x600  | 640x480|           |600x400|....
  |          +--------+           +-------+---+
  |          |.........           | 2         |
  +----------+.........           | 800x400   |
                                  +-----------+

Needs Xephyr and python3-xlib, as fullscreen_monitors.py, which has to be
in the same directory.
"""

import argparse
import os
import shutil
import subprocess
import sys
import time

from fullscreen_monitors import (Results, Sandbox, Wm, default_fluxbox,
                                 settle, wait_for)
from Xlib import Xatom
from Xlib import display as xdisplay
from Xlib.error import DisplayError, XError

# heads as (x, y, width, height), in root window coordinates
LAYOUTS = {
    "side": [(0, 0, 800, 600), (800, 0, 640, 480)],
    "stacked": [(0, 0, 600, 400), (0, 400, 800, 400)],
}

STATE_ADD = 1
SOURCE_APP = 1

TOOLBAR = ("session.screen0.toolbar.visible: true\n"
           "session.screen0.toolbar.autoHide: false\n"
           "session.screen0.toolbar.maxOver: false\n"
           "session.screen0.toolbar.widthPercent: 100\n"
           "session.screen0.toolbar.height: 30\n"
           "session.screen0.toolbar.placement: %s\n"
           "session.screen0.toolbar.onhead: %d\n")
NO_TOOLBAR = "session.screen0.toolbar.visible: false\n"
SLIT = (NO_TOOLBAR +
        "session.screen0.slit.autoHide: false\n"
        "session.screen0.slit.maxOver: false\n"
        "session.screen0.slit.placement: %s\n"
        "session.screen0.slit.onhead: %d\n")


class StrutSandbox(Sandbox):
    """Xephyr with one of the LAYOUTS; fluxbox can be started repeatedly"""

    def __init__(self, fluxbox, layout):
        Sandbox.__init__(self, fluxbox)
        self.layout = LAYOUTS[layout]
        self.wm = None
        self.runs = 0

    def start_server(self):
        cmd = ["Xephyr", self.display, "+xinerama", "-ac", "-br", "-noreset"]
        for x, y, w, h in self.layout:
            cmd += ["-origin", "%d,%d" % (x, y), "-screen", "%dx%d" % (w, h)]
        server = subprocess.Popen(cmd, stdout=subprocess.DEVNULL,
                                  stderr=subprocess.DEVNULL)
        self.procs.append(server)
        end = time.time() + 10
        while self.wm is None:
            try:
                self.wm = Wm(xdisplay.Display(self.display))
            except (DisplayError, ConnectionError, OSError):
                if time.time() > end or server.poll() is not None:
                    self.stop()
                    sys.exit("Xephyr did not come up on %s" % self.display)
                time.sleep(0.1)
        heads = self.wm.heads()
        if heads != self.layout:
            self.stop()
            sys.exit("unexpected Xinerama layout %s, want %s"
                     % (heads, self.layout))

    def start_fluxbox(self, init):
        """(re)start fluxbox with these lines in its init file"""
        wm = self.wm
        self.stop_fluxbox()
        # left over from the last run, they would look like a running fluxbox
        for name in ("_NET_SUPPORTING_WM_CHECK", "_NET_WORKAREA"):
            wm.root.delete_property(wm.atom(name))
        wm.d.sync()

        self.runs += 1
        self.log = os.path.join(self.home, "fluxbox-%d.log" % self.runs)
        rcdir = os.path.join(self.home, ".fluxbox")
        os.makedirs(rcdir, exist_ok=True)
        rc = os.path.join(rcdir, "init")
        with open(rc, "w") as f:
            f.write("session.screen0.allowRemoteActions: true\n" + init)
        env = dict(os.environ, HOME=self.home, DISPLAY=self.display)
        self.procs.append(subprocess.Popen(
            [self.fluxbox, "-display", self.display, "-rc", rc,
             "-log", self.log], env=env,
            stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL))
        if not wait_for(wm, lambda: workarea(wm) is not None and
                        wm.root_list("_NET_SUPPORTING_WM_CHECK"), timeout=10):
            print(self.tail_log())
            self.stop(keep_home=True)
            sys.exit("fluxbox did not start, see %s" % self.log)
        settle(wm, 0.5)

    def stop_fluxbox(self):
        for p in self.procs[1:]:
            if p.poll() is None:
                p.terminate()
                try:
                    p.wait(5)
                except subprocess.TimeoutExpired:
                    p.kill()
                    p.wait()
        del self.procs[1:]

    def fluxbox_alive(self):
        return self.procs[-1].poll() is None


# --------------------------------------------------------------------------
# what fluxbox tells and does

def workarea(wm):
    """_NET_WORKAREA (x, y, w, h); None if the workspaces don't agree"""
    v = wm.cardinals(wm.root, "_NET_WORKAREA")
    if not v or len(v) % 4:
        return None
    areas = {tuple(v[i:i + 4]) for i in range(0, len(v), 4)}
    return areas.pop() if len(areas) == 1 else None


def published(wm):
    """the _NET_WM_STRUT_PARTIAL of the toolbar and the slit. Those of
    clients are not found: their windows are inside of frames."""
    struts = []
    for win in wm.root.query_tree().children:
        try:
            v = wm.cardinals(win, "_NET_WM_STRUT_PARTIAL")
        except XError:      # gone in the meantime
            continue
        if v:
            struts.append(v)
    return struts


def bar_box(wm):
    """(x, y, w, h) of the toolbar or slit, including its border"""
    for win in wm.root.query_tree().children:
        try:
            if wm.cardinals(win, "_NET_WM_STRUT_PARTIAL"):
                g = win.get_geometry()
                return (g.x, g.y, g.width + 2 * g.border_width,
                        g.height + 2 * g.border_width)
        except XError:      # gone in the meantime
            continue
    return None


def frame_box(wm, win):
    """(x, y, w, h) of the frame including its border"""
    g = wm.frame_of(win).get_geometry()
    return (g.x, g.y, g.width + 2 * g.border_width,
            g.height + 2 * g.border_width)


def maximized_box(wm, head):
    """the area a window gets if it is maximized on that head"""
    x, y, w, h = head
    win = wm.make_window(x + w // 4, y + h // 4, w // 3, h // 3, "strut-probe")
    win.configure(x=x + w // 4, y=y + h // 4)
    settle(wm)
    before = frame_box(wm, win)
    wm.send(win, "_NET_WM_STATE",
            [STATE_ADD, wm.atom("_NET_WM_STATE_MAXIMIZED_VERT"),
             wm.atom("_NET_WM_STATE_MAXIMIZED_HORZ"), SOURCE_APP])
    wait_for(wm, lambda: frame_box(wm, win) != before)
    settle(wm)
    box = frame_box(wm, win)
    win.destroy()
    settle(wm, 0.1)
    return box


def maximize_one_way(wm, way, x, y, w=60, h=60):
    """a window at x, y, maximized 'VERT' or 'HORZ'"""
    win = wm.make_window(x, y, w, h, "strut-probe")
    win.configure(x=x, y=y)
    settle(wm)
    wm.send(win, "_NET_WM_STATE",
            [STATE_ADD, wm.atom("_NET_WM_STATE_MAXIMIZED_" + way), 0,
             SOURCE_APP])
    return win


def make_panel(wm, partial, old=None):
    props = [("_NET_WM_WINDOW_TYPE", Xatom.ATOM,
              [wm.atom("_NET_WM_WINDOW_TYPE_DOCK")]),
             ("_NET_WM_STRUT_PARTIAL", Xatom.CARDINAL, partial)]
    if old:
        props.append(("_NET_WM_STRUT", Xatom.CARDINAL, old))
    return wm.make_window(10, 10, 50, 20, "strut-panel", props=props)


def make_dockapp(wm):
    return wm.make_window(
        0, 0, 64, 64, "strut-dockapp",
        before_map=lambda w: w.set_wm_class("strut-dockapp", "DockApp"))


# --------------------------------------------------------------------------
# the checks

class Checks:
    def __init__(self, sandbox, results):
        self.sb = sandbox
        self.wm = sandbox.wm
        self.heads = sandbox.layout
        self.r = results

    def equal(self, ident, what, get, want):
        ok = wait_for(self.wm, lambda: get() == want)
        self.r.check(ident, what, ok, "got %s, want %s" % (get(), want))

    def workarea(self, ident, what, want):
        self.equal(ident, "_NET_WORKAREA: " + what,
                   lambda: workarea(self.wm), want)

    def maximized(self, ident, head, want):
        got = maximized_box(self.wm, self.heads[head - 1])
        self.r.check(ident, "maximized on head %d" % head, got == want,
                     "got %s, want %s" % (got, want))

    def one_way(self, ident, what, way, x, y, want, keep=False):
        """want: (y, height) for 'VERT', (x, width) for 'HORZ'"""
        win = maximize_one_way(self.wm, way, x, y)
        self.one_way_is(ident, what, way, win, want)
        if keep:
            return win
        win.destroy()
        settle(self.wm, 0.1)
        return None

    def one_way_is(self, ident, what, way, win, want):
        i = 1 if way == "VERT" else 0
        self.equal(ident, "maximized %s, %s" % (way, what),
                   lambda: frame_box(self.wm, win)[i::2], want)

    def alive(self, ident):
        self.r.check(ident, "fluxbox is still running",
                     self.sb.fluxbox_alive())

    def panel(self, ident, what, partial, area, max1=None, max2=None,
              old=None):
        """a client with a strut: the work area, and what is left for
        maximized windows; None: don't check"""
        print("%s: %s\n     %s" % (ident, what, partial))
        win = make_panel(self.wm, partial, old)
        self.workarea(ident, "with the strut", area)
        if max1:
            self.maximized(ident, 1, max1)
        if max2:
            self.maximized(ident, 2, max2)
        return win

    def drop(self, ident, win, area):
        win.destroy()
        self.workarea(ident, "restored after the panel is gone", area)

    def bar(self, ident, name, placement, head, inner, area, strut):
        """toolbar or slit on an edge of a head.

        inner: another head is behind that edge
        area:  t -> the expected work area; t is the thickness of the bar
        strut: t, b -> the expected _NET_WM_STRUT_PARTIAL; b is the box
               (x, y, w, h) of the bar"""
        print("%s: %s %s on head %d, %s" % (
            ident, name, placement, head,
            "towards the other head" if inner else "no head behind it"))
        dockapp = None
        if name == "slit":
            self.sb.start_fluxbox(SLIT % (placement, head))
            dockapp = make_dockapp(self.wm)
            settle(self.wm)
        else:
            self.sb.start_fluxbox(TOOLBAR % (placement, head))

        # inside of fluxbox there is always space reserved
        x, y, w, h = self.heads[head - 1]
        bx, by, bw, bh = maximized_box(self.wm, self.heads[head - 1])
        side = [s for s in ("Left", "Right", "Top", "Bottom")
                if placement.startswith(s)][0]
        t = {"Left": bx - x, "Right": x + w - (bx + bw),
             "Top": by - y, "Bottom": y + h - (by + bh)}[side]
        want = {"Left": (x + t, y, w - t, h), "Right": (x, y, w - t, h),
                "Top": (x, y + t, w, h - t), "Bottom": (x, y, w, h - t)}[side]
        self.r.check(ident, "maximized window leaves room for it (%d px)" % t,
                     10 <= t <= 150 and (bx, by, bw, bh) == want,
                     "head %s, window %s" % ((x, y, w, h), (bx, by, bw, bh)))

        self.equal(ident, "_NET_WM_STRUT_PARTIAL",
                   lambda: published(self.wm), [strut(t, bar_box(self.wm))])
        self.workarea(ident, "inner edge ignored" if inner else "without it",
                      area(t))
        self.alive(ident)
        if dockapp:     # or the next fluxbox shows it in its slit
            dockapp.destroy()
            settle(self.wm)


def check_side(c):
    # 1: 800x600+0+0, 2: 640x480+800+0, screen 1440x600
    free = (0, 0, 1440, 480)
    h1, h2 = c.heads

    c.sb.start_fluxbox(NO_TOOLBAR)
    print("SA0: nothing reserved")
    c.workarea("SA0", "without the dead area", free)
    c.maximized("SA0", 1, h1)
    c.maximized("SA0", 2, h2)

    p = c.panel("SA1", "50 px at the bottom of head 2, measured from the "
                "bottom of the screen;\n     its _NET_WM_STRUT is larger "
                "and is ignored",
                [0, 0, 0, 170, 0, 0, 0, 0, 0, 0, 800, 1439],
                (0, 0, 1440, 430), h1, (800, 0, 640, 430),
                old=[0, 0, 0, 300])
    # the panel changes its mind: 80 px
    p.change_property(c.wm.atom("_NET_WM_STRUT_PARTIAL"), Xatom.CARDINAL, 32,
                      [0, 0, 0, 200, 0, 0, 0, 0, 0, 0, 800, 1439])
    c.workarea("SA1", "after the strut changed", (0, 0, 1440, 400))
    c.drop("SA1", p, free)

    p = c.panel("SA2", "100 px at the bottom of head 1",
                [0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 799],
                free, (0, 0, 800, 500), h2)
    c.drop("SA2", p, free)

    p = c.panel("SA3", "a short strut (y 100-200) at the left edge",
                [40, 0, 0, 0, 100, 200, 0, 0, 0, 0, 0, 0],
                (40, 0, 1400, 480), (40, 0, 760, 600), h2)
    c.one_way("SA3", "right of the panel", "VERT", 100, 300, (0, 600))
    c.one_way("SA3", "in its columns: the longer part, below it",
              "VERT", 10, 300, (201, 399))
    c.one_way("SA3", "in its rows", "HORZ", 300, 120, (40, 760))
    w = c.one_way("SA3", "below the panel", "HORZ", 300, 300, (0, 800),
                  keep=True)
    # same free area, but now the panel is in the window's way
    p.change_property(c.wm.atom("_NET_WM_STRUT_PARTIAL"), Xatom.CARDINAL, 32,
                      [40, 0, 0, 0, 300, 400, 0, 0, 0, 0, 0, 0])
    c.one_way_is("SA3", "after the panel moved to its rows", "HORZ", w,
                 (40, 760))
    w.destroy()
    settle(c.wm, 0.1)
    c.drop("SA3", p, free)

    p = c.panel("SA4", "848 px from the left: all of head 1, 48 px of head 2",
                [848, 0, 0, 0, 0, 599, 0, 0, 0, 0, 0, 0],
                (848, 0, 592, 480), None, (848, 0, 592, 480))
    box = maximized_box(c.wm, h1)
    c.r.check("SA4", "maximizing on the full head 1 gives a sane size",
              0 < box[2] <= 800 and 0 < box[3] <= 600, box)
    c.r.check("SA4", "and not the whole head", box[2] < 800, box)
    c.alive("SA4")
    c.drop("SA4", p, free)

    p = c.panel("SA5", "a property of the wrong length is ignored",
                [40, 0, 0, 0, 0, 599, 0, 0, 0, 0, 0], free, h1, h2)
    c.drop("SA5", p, free)
    c.alive("SA5")

    p = c.panel("SA7", "26 px at the top of head 2, described from the right",
                [0, 640, 0, 0, 0, 0, 0, 25, 0, 0, 0, 0],
                (0, 26, 1440, 454), h1, (800, 26, 640, 454))
    c.drop("SA7", p, free)

    print("SA6: 8 bit values instead of 32 are ignored, for both properties")

    def set_8bit(win):
        for name, count in (("_NET_WM_STRUT_PARTIAL", 12),
                            ("_NET_WM_STRUT", 4)):
            win.change_property(c.wm.atom(name), Xatom.CARDINAL, 8,
                                bytes([40] * count))

    p = c.wm.make_window(10, 10, 50, 20, "strut-panel", before_map=set_8bit)
    c.workarea("SA6", "with the struts", free)
    c.maximized("SA6", 1, h1)
    c.drop("SA6", p, free)
    c.alive("SA6")

    c.bar("ST1", "toolbar", "BottomCenter", 2, False,
          lambda t: (0, 0, 1440, 480 - t),
          lambda t, b: [0, 0, 0, 120 + t, 0, 479, 0, 479, 800, 1439, 800, 1439])
    c.bar("ST2", "toolbar", "LeftCenter", 1, False,
          lambda t: (t, 0, 1440 - t, 480),
          lambda t, b: [t, 0, 0, 0, 0, 599, 0, 599, 0, 799, 0, 799])
    c.bar("ST3", "toolbar", "LeftCenter", 2, True, lambda t: free,
          # from the top, it reaches down to the bottom of head 2
          lambda t, b: [0, 0, 480, 0, 0, 479, 0, 479,
                        800, 800 + t - 1, 800, 1439])
    c.bar("ST4", "toolbar", "RightCenter", 1, True, lambda t: free,
          lambda t, b: [0, 0, 600, 0, 0, 599, 0, 599, 800 - t, 799, 0, 799])
    c.bar("ST5", "slit", "RightCenter", 2, False,
          lambda t: (0, 0, 1440 - t, 480),
          lambda t, b: [0, t, 0, 0, 0, 479, b[1], b[1] + b[3] - 1,
                        800, 1439, 800, 1439])
    c.bar("ST6", "slit", "LeftCenter", 2, True, lambda t: free,
          # from the top, it reaches down to the end of the slit
          lambda t, b: [0, 0, b[1] + b[3], 0, 0, 479, 0, 479,
                        800, 800 + t - 1, 800, 1439])

    print("ST10: toolbar BottomCenter on head 2, half as wide as the head")
    c.sb.start_fluxbox((TOOLBAR % ("BottomCenter", 2)).replace(
        "widthPercent: 100", "widthPercent: 50"))
    x, y, w, h = bar_box(c.wm) or (0, 0, 0, 0)
    c.r.check("ST10", "the toolbar is short", 300 <= w <= 340, w)
    c.equal("ST10", "_NET_WM_STRUT_PARTIAL", lambda: published(c.wm),
            [[0, 0, 0, 600 - y, 0, 479, 0, 479, 800, 1439, x, x + w - 1]])
    c.maximized("ST10", 2, (800, 0, 640, y))
    c.one_way("ST10", "beside the toolbar", "VERT", 810, 100, (0, 480))
    c.one_way("ST10", "above the toolbar", "VERT", 1100, 100, (0, y))
    c.alive("ST10")


def check_stacked(c):
    # 1: 600x400+0+0, 2: 800x400+0+400, screen 800x800
    free = (0, 0, 600, 800)
    h1, h2 = c.heads

    c.sb.start_fluxbox(NO_TOOLBAR)
    print("SB0: nothing reserved")
    c.workarea("SB0", "without the dead area", free)
    c.maximized("SB0", 1, h1)
    c.maximized("SB0", 2, h2)

    p = c.panel("SB1", "430 px from the top: all of head 1, 30 px of head 2",
                [0, 0, 430, 0, 0, 0, 0, 0, 0, 799, 0, 0],
                (0, 430, 800, 370), None, (0, 430, 800, 370))
    box = maximized_box(c.wm, h1)
    c.r.check("SB1", "a window maximized on the full head 1 doesn't get "
              "the whole head", 0 < box[3] < 400, box)
    c.alive("SB1")
    c.drop("SB1", p, free)

    c.bar("ST7", "toolbar", "BottomCenter", 1, True, lambda t: free,
          # from the left, the dead area makes it deeper from the right
          lambda t, b: [600, 0, 0, 0, 400 - t, 399, 0, 399, 0, 599, 0, 599])
    c.bar("ST8", "toolbar", "TopCenter", 2, True, lambda t: free,
          lambda t, b: [800, 0, 0, 0, 400, 400 + t - 1, 400, 799,
                        0, 799, 0, 799])
    c.bar("ST9", "toolbar", "RightCenter", 1, False,
          lambda t: (0, 0, 600 - t, 800),
          lambda t, b: [0, 200 + t, 0, 0, 0, 399, 0, 399, 0, 599, 0, 599])


CHECKS = {"side": check_side, "stacked": check_stacked}


# --------------------------------------------------------------------------
# commands

def wait_for_ctrl_c(sandbox):
    print("DISPLAY=%s (HOME=%s), Ctrl-C to stop"
          % (sandbox.display, sandbox.home))
    try:
        while all(p.poll() is None for p in sandbox.procs):
            time.sleep(1)
    except KeyboardInterrupt:
        pass


def cmd_test(args):
    results = Results()
    layouts = [args.layout] if args.layout else list(LAYOUTS)
    for layout in layouts:
        sb = StrutSandbox(args.fluxbox, layout)
        sb.start_server()
        print("\n== layout %s: fluxbox %s on %s (HOME=%s)"
              % (layout, sb.fluxbox, sb.display, sb.home))
        failed = results.failed
        done = False
        try:
            CHECKS[layout](Checks(sb, results))
            done = True
            if args.keep:
                wait_for_ctrl_c(sb)
        finally:
            keep_home = not done or results.failed > failed
            sb.stop(keep_home=keep_home)
            if keep_home:
                print("logs: %s" % os.path.join(sb.home, "fluxbox-*.log"))
    print("\n%d passed, %d failed" % (results.passed, results.failed))
    return 1 if results.failed else 0


def cmd_try(args):
    sb = StrutSandbox(args.fluxbox, args.layout or "side")
    sb.start_server()
    sb.start_fluxbox("".join(line + "\n" for line in args.init))
    xterm = None
    if shutil.which("xterm"):
        xterm = subprocess.Popen(["xterm"],
                                 env=dict(os.environ, DISPLAY=sb.display))
    wait_for_ctrl_c(sb)
    if xterm and xterm.poll() is None:
        xterm.terminate()
    sb.stop()
    return 0


def main():
    p = argparse.ArgumentParser(
        description=__doc__.split("\n")[0],
        epilog=__doc__.split("\n", 2)[2],
        formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = p.add_subparsers(dest="cmd", required=True)

    s = sub.add_parser("test", help="run the automated checks in Xephyr")
    s.add_argument("--fluxbox", default=default_fluxbox())
    s.add_argument("--layout", choices=sorted(LAYOUTS),
                   help="only this one (default: all)")
    s.add_argument("--keep", action="store_true",
                   help="keep Xephyr and fluxbox running after each layout")
    s.set_defaults(func=cmd_test)

    s = sub.add_parser("try", help="start the sandbox for manual testing")
    s.add_argument("--fluxbox", default=default_fluxbox())
    s.add_argument("--layout", choices=sorted(LAYOUTS))
    s.add_argument("init", nargs="*", metavar="INIT-LINE",
                   help="line for fluxbox's init file")
    s.set_defaults(func=cmd_try)

    args = p.parse_args()
    if args.fluxbox:
        args.fluxbox = os.path.abspath(args.fluxbox)
    sys.exit(args.func(args))


if __name__ == "__main__":
    main()

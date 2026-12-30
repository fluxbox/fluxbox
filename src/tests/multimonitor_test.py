#!/usr/bin/env python3
# /// script
# requires-python = ">=3.8"
# dependencies = ["python-xlib"]
# ///
"""Tests for fluxbox's multi-monitor support: in Xvfb, or on $DISPLAY.

check, serve and menu start their own Xvfb; show and fullscreen work on the
running X server named by $DISPLAY.

Commands:

  check    Start Xvfb, build monitor layouts with `xrandr --setmonitor` and
           check what fluxbox relies on in the X server: RandR 1.5
           monitor list, its order, the Xinerama answer built from it, the
           events sent for --setmonitor/--delmonitor, get_active, and several
           X screens. Exits 0 when all checks pass.
           --fluxbox PATH also runs that fluxbox in the example layout and
           checks _NET_WM_FULLSCREEN_MONITORS with a test window, and that
           the toolbar follows the primary monitor.

  serve    [--fluxbox PATH] [--two-screens]
           Start Xvfb with the example layout (laptop
           1920x1080 at 0,360 as primary, external 2560x1440 at 1920,0),
           optionally run fluxbox in it with a throw-away $HOME, print
           DISPLAY and wait for Ctrl-C. --two-screens starts two X screens
           (:N.0, :N.1) instead, without monitors defined.

  menu     --fluxbox PATH [--onhead VALUE] [--out DIR]
           Start that fluxbox in the example layout, open the toolbar menu
           with fake input, and save it and every submenu it opens as PNG
           files, e.g. to see the ticks of the "On Head..." menu.

  fullscreen TOP BOTTOM LEFT RIGHT
           On $DISPLAY: open a window, send _NET_WM_FULLSCREEN_MONITORS with
           these monitor indices and make it fullscreen. Prints where it went
           and the property; Enter prints again, e.g. after an xrandr change.
           In the window: Enter, Space or r reports, q, Escape or a click
           quits.

  show     Print the RandR monitors, the Xinerama screens and _NET_WORKAREA
           of $DISPLAY.

Xvfb has one output ("screen"); everything here builds monitors on top of it
with `xrandr --setmonitor`. Hotplug, mirroring and `--output ... --off` need
real hardware and are not covered.

Needs Xvfb, xrandr and python-xlib. With uv, python-xlib comes along
(`uv run multimonitor_test.py check`); on Fedora, for plain python3:
  dnf install xorg-x11-server-Xvfb xrandr python3-xlib
"""

import argparse
import os
import re
import select
import shutil
import struct
import subprocess
import sys
import tempfile
import time
import zlib

try:
    from Xlib import X, Xatom, XK
    from Xlib import display as xdisplay
    from Xlib.error import DisplayError
    from Xlib.ext import randr
    from Xlib.protocol import event as xevent
    try:
        from Xlib.ext import xtest
        dpy_has_xtest_module = True
    except ImportError:
        dpy_has_xtest_module = False
except ImportError:
    sys.exit("needs python-xlib: run with 'uv run', or install it "
             "(Fedora: dnf install python3-xlib)")

ROOT_W, ROOT_H = 4480, 1440

# the example layout: name, geometry
LEFT = ("left", (0, 360, 1920, 1080))
RIGHT = ("right", (1920, 0, 2560, 1440))


# --------------------------------------------------------------------------
# Xvfb

def free_display():
    for n in range(20, 100):
        if not os.path.exists("/tmp/.X11-unix/X%d" % n) and \
           not os.path.exists("/tmp/.X%d-lock" % n):
            return ":%d" % n
    sys.exit("no free display number")


def need(tool, package):
    if not shutil.which(tool):
        sys.exit("%s not found (Fedora: dnf install %s)" % (tool, package))


class Xvfb:
    def __init__(self, screens=((ROOT_W, ROOT_H),)):
        need("Xvfb", "xorg-x11-server-Xvfb")
        need("xrandr", "xrandr")
        self.display = free_display()
        self.screens = screens
        self.procs = []

    def start(self):
        cmd = ["Xvfb", self.display, "-nolisten", "tcp", "-noreset"]
        for i, (w, h) in enumerate(self.screens):
            cmd += ["-screen", str(i), "%dx%dx24" % (w, h)]
        self.procs.append(subprocess.Popen(
            cmd, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL))
        end = time.time() + 10
        while True:
            try:
                return xdisplay.Display(self.display)
            except (DisplayError, ConnectionError, OSError):
                if time.time() > end or self.procs[0].poll() is not None:
                    self.stop()
                    sys.exit("Xvfb did not come up on %s" % self.display)
                time.sleep(0.1)

    def start_fluxbox(self, fluxbox, dpy, rc_lines=()):
        self.home = tempfile.mkdtemp(prefix="fluxbox-multimonitor-test-")
        self.log = os.path.join(self.home, "fluxbox.log")
        rcdir = os.path.join(self.home, ".fluxbox")
        os.makedirs(rcdir)
        rc = os.path.join(rcdir, "init")
        with open(rc, "w") as f:
            f.write("session.screen0.toolbar.visible: true\n")
            for line in rc_lines:
                f.write(line + "\n")
        env = dict(os.environ, HOME=self.home, DISPLAY=self.display)
        self.procs.append(subprocess.Popen(
            [fluxbox, "-display", self.display, "-rc", rc, "-log", self.log],
            env=env, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL))
        check = dpy.intern_atom("_NET_SUPPORTING_WM_CHECK")
        end = time.time() + 10
        while dpy.screen().root.get_full_property(check, Xatom.WINDOW) is None:
            if time.time() > end or self.procs[-1].poll() is not None:
                return False
            time.sleep(0.1)
        return True

    def stop(self):
        for p in reversed(self.procs):
            if p.poll() is None:
                p.terminate()
                try:
                    p.wait(3)
                except subprocess.TimeoutExpired:
                    p.kill()
        self.procs = []


# --------------------------------------------------------------------------
# xrandr and Xlib helpers

def xrandr(display, *args, screen=None):
    cmd = ["xrandr", "-d", display]
    if screen is not None:
        cmd += ["--screen", str(screen)]
    res = subprocess.run(cmd + list(args), capture_output=True, text=True)
    return res.returncode, res.stdout + res.stderr


# " 0: +*left 1920/344x1080/194+0+360  screen"
MONITOR_RE = re.compile(
    r"^\s*(\d+): \+?(\*?)(\S+) (\d+)/\d+x(\d+)/\d+([+-]\d+)([+-]\d+)\s*(.*)$")


def monitors(display, active=True, screen=None):
    """[(name, primary, (x, y, w, h), [outputs])] in server order"""
    rc, out = xrandr(display,
                     "--listactivemonitors" if active else "--listmonitors",
                     screen=screen)
    result = []
    for line in out.splitlines():
        m = MONITOR_RE.match(line)
        if m:
            _, prim, name, w, h, x, y, outs = m.groups()
            result.append((name, prim == "*",
                           (int(x), int(y), int(w), int(h)), outs.split()))
    return result


def set_monitor(display, name, geom, output="none", primary=False):
    x, y, w, h = geom
    spec = "%d/%dx%d/%d+%d+%d" % (w, w * 254 // 960, h, h * 254 // 960, x, y)
    return xrandr(display, "--setmonitor", ("*" if primary else "") + name,
                  spec, output)


def del_monitor(display, name):
    return xrandr(display, "--delmonitor", name)


def xinerama(dpy):
    """[(x, y, w, h)] from XineramaQueryScreens, None without Xinerama"""
    if not dpy.has_extension("XINERAMA"):
        return None
    # python-xlib versions differ: some hand out the reply, some its field
    active = dpy.xinerama_is_active()
    if not getattr(active, "state", active):
        return []
    screens = dpy.xinerama_query_screens()
    return [(s.x, s.y, s.width, s.height)
            for s in getattr(screens, "screens", screens)]


def workarea(dpy):
    prop = dpy.screen().root.get_full_property(
        dpy.intern_atom("_NET_WORKAREA"), Xatom.CARDINAL)
    return list(prop.value) if prop else None


class EventWatch:
    """an own connection that watches the root for ConfigureNotify and RandR
    events, to see which events a change produces"""

    def __init__(self, display):
        self.d = xdisplay.Display(display)
        root = self.d.screen().root
        root.change_attributes(event_mask=X.StructureNotifyMask)
        root.xrandr_select_input(randr.RRScreenChangeNotifyMask |
                                 randr.RRCrtcChangeNotifyMask |
                                 randr.RROutputChangeNotifyMask)
        self.root = root.id
        self.d.sync()
        self.collect()

    def collect(self, wait=0.3):
        time.sleep(wait)
        self.d.sync()
        names = []
        while self.d.pending_events():
            e = self.d.next_event()
            if e.type == X.ConfigureNotify:
                if e.window.id == self.root:
                    names.append("ConfigureNotify(root)")
            else:
                names.append(type(e).__name__)
        return names


# --------------------------------------------------------------------------
# the checks

class Results:
    def __init__(self):
        self.failed = 0
        self.passed = 0

    def check(self, ident, what, ok, detail=""):
        if ok:
            self.passed += 1
            print("  ✓ %-5s %s" % (ident, what))
        else:
            self.failed += 1
            print("  ✗ %-5s %s%s" % (ident, what,
                                     ("  [%s]" % (detail,)) if detail else ""))
        return ok

    def note(self, ident, what):
        print("  ○ %-5s %s" % (ident, what))

    def ran(self, ident, what, result):
        """an xrandr call the checks after it rely on: silent if it
        worked, a failed check with xrandr's error if not"""
        rc, out = result
        if rc != 0:
            self.check(ident, what, False, "rc=%d: %s" % (rc, first_line(out)))
        return rc == 0


def first_line(out):
    lines = out.strip().splitlines()
    return lines[0] if lines else ""


def geoms(mons):
    return [g for (_, _, g, _) in mons]


def check_one_screen(r):
    xv = Xvfb()
    dpy = xv.start()
    disp = xv.display
    try:
        print("Xvfb %s, one X screen %dx%d" % (disp, ROOT_W, ROOT_H))

        # XV1: RandR with one output
        ver = dpy.xrandr_query_version()
        r.check("XV1", "RandR version >= 1.5 (%d.%d)"
                % (ver.major_version, ver.minor_version),
                (ver.major_version, ver.minor_version) >= (1, 5))
        mons = monitors(disp)
        r.check("XV1", "one monitor at start, on output 'screen'",
                len(mons) == 1 and mons[0][3] == ["screen"], mons)

        watch = EventWatch(disp)

        # XV2: --setmonitor builds the example layout, primary first
        r.ran("XV2", "--setmonitor right", set_monitor(disp, "right", RIGHT[1]))
        ev_set = watch.collect()
        r.ran("XV2", "--setmonitor '*left'",
              set_monitor(disp, "left", LEFT[1], output="screen", primary=True))
        watch.collect()
        mons = monitors(disp)
        r.check("XV2", "--setmonitor: example layout, primary 'left' first",
                [(n, p, g) for (n, p, g, _) in mons] ==
                [("left", True, LEFT[1]), ("right", False, RIGHT[1])], mons)
        r.check("XV2", "the monitor claiming 'screen' replaces the automatic one",
                "screen" not in [n for (n, _, _, _) in mons], mons)

        # GP2: events for --setmonitor
        r.check("GP2", "--setmonitor sends ConfigureNotify on the root",
                "ConfigureNotify(root)" in ev_set, ev_set)
        r.check("GP2", "--setmonitor sends no RandR event",
                all(n == "ConfigureNotify(root)" for n in ev_set), ev_set)

        # XV3: Xinerama is built from the same list, in the same order
        xin = xinerama(dpy)
        r.check("XV3", "Xinerama answers with the monitor list, same order",
                xin == geoms(mons), "xinerama %s, monitors %s" % (xin, geoms(mons)))

        # XV2: redefining an existing name: xorg-server 21.1.25 refuses it
        # (BadValue), unreleased sources replace the monitor
        rc, out = set_monitor(disp, "right", RIGHT[1], primary=True)
        watch.collect()
        if rc == 0:
            r.note("XV2", "--setmonitor replaced the existing monitor 'right'")
        else:
            r.note("XV2", "--setmonitor refused the existing name 'right' (%s), "
                   "--delmonitor first" % first_line(out))
            # XV2: changing the primary reorders the list
            r.ran("XV2", "--delmonitor right", del_monitor(disp, "right"))
            r.ran("XV2", "--setmonitor '*right'",
                  set_monitor(disp, "right", RIGHT[1], primary=True))
            watch.collect()
        mons = monitors(disp)
        r.check("XV2", "'*right' moves 'right' to the front",
                [n for (n, _, _, _) in mons][:1] == ["right"], mons)
        r.check("XV2", "only one primary monitor",
                [p for (_, p, _, _) in mons].count(True) == 1, mons)
        xin = xinerama(dpy)
        r.check("XV3", "Xinerama follows the new order",
                xin == geoms(mons), "xinerama %s, monitors %s" % (xin, geoms(mons)))

        # TN3: get_active leaves out monitors without an area
        rc, out = set_monitor(disp, "ghost", (0, 0, 0, 0))
        if rc != 0:
            r.note("TN3", "server refused a 0x0 monitor, get_active not checked: "
                   + out.strip())
        else:
            watch.collect()
            active = [n for (n, _, _, _) in monitors(disp, active=True)]
            every = [n for (n, _, _, _) in monitors(disp, active=False)]
            r.check("TN3", "get_active=False lists the 0x0 monitor",
                    "ghost" in every, every)
            r.check("TN3", "get_active=True leaves it out", "ghost" not in active,
                    active)
            xin = xinerama(dpy)
            r.check("TN3", "Xinerama matches the active list",
                    xin == geoms(monitors(disp, active=True)), xin)
            r.ran("TN3", "--delmonitor ghost", del_monitor(disp, "ghost"))
            watch.collect()

        # GP2: events for --delmonitor
        r.ran("XV2", "--delmonitor right", del_monitor(disp, "right"))
        ev_del = watch.collect()
        mons = monitors(disp)
        r.check("XV2", "--delmonitor removes the monitor",
                [n for (n, _, _, _) in mons] == ["left"], mons)
        r.check("GP2", "--delmonitor sends ConfigureNotify on the root",
                "ConfigureNotify(root)" in ev_del, ev_del)
        r.check("GP2", "--delmonitor sends no RandR event",
                all(n == "ConfigureNotify(root)" for n in ev_del), ev_del)
        r.check("XV3", "Xinerama follows --delmonitor",
                xinerama(dpy) == geoms(mons), xinerama(dpy))
    finally:
        xv.stop()


def check_two_screens(r):
    xv = Xvfb(screens=((1920, 1080), (1280, 1024)))
    dpy = xv.start()
    disp = xv.display
    try:
        print("Xvfb %s, two X screens" % disp)
        r.check("XV4", "two X screens", dpy.screen_count() == 2,
                dpy.screen_count())
        r.check("XV4", "no Xinerama extension with two X screens",
                xinerama(dpy) is None, xinerama(dpy))
        m0 = monitors(disp, screen=0)
        m1 = monitors(disp, screen=1)
        r.check("XV4", "RandR monitors per X screen",
                geoms(m0) == [(0, 0, 1920, 1080)] and
                geoms(m1) == [(0, 0, 1280, 1024)], (m0, m1))
    finally:
        xv.stop()


class TestWindow:
    """a plain client window, managed by the running window manager"""

    def __init__(self, dpy, x=100, y=500, w=400, h=300):
        self.dpy = dpy
        self.root = dpy.screen().root
        self.win = self.root.create_window(
            x, y, w, h, 0, X.CopyFromParent, X.InputOutput, X.CopyFromParent,
            background_pixel=dpy.screen().white_pixel)
        self.win.set_wm_name("multimonitor_test fullscreen window")
        self.win.set_wm_class("multimonitor_test", "MultimonitorTest")
        self.atom = dpy.intern_atom
        self.win.map()
        dpy.sync()

    def managed(self, timeout=5):
        wm_state = self.atom("WM_STATE")
        end = time.time() + timeout
        while time.time() < end:
            if self.win.get_full_property(wm_state, X.AnyPropertyType):
                return True
            time.sleep(0.1)
        return False

    def send(self, name, data):
        ev = xevent.ClientMessage(window=self.win, client_type=self.atom(name),
                                  data=(32, (list(data) + [0] * 5)[:5]))
        self.root.send_event(ev, event_mask=X.SubstructureRedirectMask |
                             X.SubstructureNotifyMask)
        self.dpy.sync()

    def fullscreen(self, on=True):
        # _NET_WM_STATE: 1 = add, 0 = remove; source indication 1 = normal app
        self.send("_NET_WM_STATE",
                  [1 if on else 0, self.atom("_NET_WM_STATE_FULLSCREEN"), 0, 1])

    def monitors(self, top, bottom, left, right):
        self.send("_NET_WM_FULLSCREEN_MONITORS", [top, bottom, left, right, 1])

    def geometry(self):
        """(x, y, w, h) of the client window, in root coordinates"""
        g = self.win.get_geometry()
        t = self.root.translate_coords(self.win, 0, 0)
        return (t.x, t.y, g.width, g.height)

    def property(self):
        prop = self.win.get_full_property(
            self.atom("_NET_WM_FULLSCREEN_MONITORS"), Xatom.CARDINAL)
        return list(prop.value) if prop else None

    def wait_for(self, expected, timeout=3):
        """the geometry once it equals expected, else the last one seen"""
        end = time.time() + timeout
        while True:
            geom = self.geometry()
            if geom == expected or time.time() > end:
                return geom
            time.sleep(0.1)

    def destroy(self):
        self.win.destroy()
        self.dpy.sync()


def head_of(geom, mons):
    """the monitor rectangle holding the center of geom"""
    x, y, w, h = geom
    cx, cy = x + w // 2, y + h // 2
    for (_, _, (mx, my, mw, mh), _) in mons:
        if mx <= cx < mx + mw and my <= cy < my + mh:
            return (mx, my, mw, mh)
    return None


def fluxbox_multimonitor(fluxbox):
    """the MULTIMONITOR line of 'fluxbox -info', or a note why there is none"""
    res = subprocess.run([fluxbox, "-info"], capture_output=True, text=True)
    for line in (res.stdout + res.stderr).splitlines():
        if "MULTIMONITOR" in line:
            return line.strip()
    return "no MULTIMONITOR line in 'fluxbox -info'"


def check_fullscreen_monitors(r, fluxbox):
    xv = Xvfb()
    dpy = xv.start()
    disp = xv.display
    try:
        print("Xvfb %s, example layout, %s (%s)"
              % (disp, fluxbox, fluxbox_multimonitor(fluxbox)))
        if not r.ran("FM3", "--setmonitor '*left'",
                     set_monitor(disp, "left", LEFT[1], output="screen",
                                 primary=True)) or \
           not r.ran("FM3", "--setmonitor right",
                     set_monitor(disp, "right", RIGHT[1])):
            return
        mons = monitors(disp)
        # index 0 = left (primary), index 1 = right
        if not r.check("FM3", "monitor indices: 0 = left, 1 = right",
                       [n for (n, _, _, _) in mons] == ["left", "right"], mons):
            return
        both = (0, 0, ROOT_W, ROOT_H)

        if not r.check("FM3", "fluxbox starts", xv.start_fluxbox(fluxbox, dpy),
                       "see %s" % getattr(xv, "log", "?")):
            return
        print("  fluxbox log: %s" % xv.log)

        win = TestWindow(dpy)
        if not r.check("FM3", "test window gets managed", win.managed()):
            return

        # fullscreen without monitors: the head the window is on
        one = head_of(win.geometry(), mons)
        win.fullscreen()
        geom = win.wait_for(one)
        r.check("FM3", "fullscreen alone covers one head %s" % (one,),
                geom == one, geom)

        # top: right (y 0), bottom: either (both end at 1440), left: left
        # (x 0), right: right (ends at 4480)
        win.monitors(1, 1, 0, 1)
        geom = win.wait_for(both)
        r.check("FM3", "monitors 1 1 0 1 span both heads %s" % (both,),
                geom == both, geom)
        prop = win.property()
        r.check("FM3", "property written back unchanged: 1 1 0 1",
                prop == [1, 1, 0, 1], prop)

        # edges in the wrong order, as mpv sends them when it counts
        # outputs in RandR order: the box around the heads
        win.monitors(0, 0, 1, 0)
        geom = win.wait_for(both)
        r.check("FM3", "monitors 0 0 1 0 (no box): the box around both heads",
                geom == both, geom)
        prop = win.property()
        r.check("FM3", "property written back unchanged: 0 0 1 0",
                prop == [0, 0, 1, 0], prop)

        # a monitor that doesn't exist: the request is ignored
        win.monitors(0, 0, 0, 5)
        time.sleep(0.5)
        geom = win.geometry()
        r.check("FM3", "monitor 5 doesn't exist: request ignored",
                geom == both, geom)
        prop = win.property()
        r.check("FM3", "property keeps 0 0 1 0", prop == [0, 0, 1, 0], prop)

        # head change: index 1 is gone, the monitors are dropped
        if r.ran("FM3", "--delmonitor right", del_monitor(disp, "right")):
            left = LEFT[1]
            geom = win.wait_for(left)
            r.check("FM3", "--delmonitor right: back to one head %s" % (left,),
                    geom == left, geom)
            prop = win.property()
            r.check("FM3", "--delmonitor right: property removed",
                    prop is None, prop)

        win.destroy()
    finally:
        xv.stop()


def toolbar_geometry(dpy):
    """(x, y, w, h) of fluxbox's toolbar, found by its window role"""
    root = dpy.screen().root
    role = dpy.intern_atom("WM_WINDOW_ROLE")
    for w in root.query_tree().children:
        prop = w.get_full_property(role, X.AnyPropertyType)
        if prop and prop.value in (b"fluxbox-toolbar", "fluxbox-toolbar"):
            g = w.get_geometry()
            return (g.x, g.y, g.width, g.height)
    return None


def wait_for_toolbar_on(dpy, head, mons, timeout=3):
    """the toolbar's head once it is on head, else the last one seen"""
    end = time.time() + timeout
    while True:
        geom = toolbar_geometry(dpy)
        on = head_of(geom, mons) if geom else None
        if on == head or time.time() > end:
            return on
        time.sleep(0.1)


def check_primary(r, fluxbox):
    """the toolbar's default onhead 'primary' follows the primary monitor"""
    xv = Xvfb()
    dpy = xv.start()
    disp = xv.display
    try:
        print("Xvfb %s, example layout, %s: toolbar on the primary"
              % (disp, fluxbox))
        if not r.ran("PR1", "--setmonitor '*left'",
                     set_monitor(disp, "left", LEFT[1], output="screen",
                                 primary=True)) or \
           not r.ran("PR1", "--setmonitor right",
                     set_monitor(disp, "right", RIGHT[1])):
            return
        mons = monitors(disp)
        if not r.check("PR1", "fluxbox starts", xv.start_fluxbox(fluxbox, dpy),
                       "see %s" % getattr(xv, "log", "?")):
            return
        print("  fluxbox log: %s" % xv.log)

        on = wait_for_toolbar_on(dpy, LEFT[1], mons)
        r.check("PR4", "toolbar starts on the primary 'left'",
                on == LEFT[1], on)

        # the server refuses --setmonitor on an existing name
        if r.ran("PR1", "--delmonitor right", del_monitor(disp, "right")) and \
           r.ran("PR1", "--setmonitor '*right'",
                 set_monitor(disp, "right", RIGHT[1], primary=True)):
            mons = monitors(disp)
            on = wait_for_toolbar_on(dpy, RIGHT[1], mons)
            r.check("PR2", "toolbar follows the primary to 'right'",
                    on == RIGHT[1], on)

        # 'right' was the primary: without it, head 1 ('left')
        if r.ran("PR1", "--delmonitor right", del_monitor(disp, "right")):
            mons = monitors(disp)
            on = wait_for_toolbar_on(dpy, LEFT[1], mons)
            r.check("PR2", "no primary: toolbar on head 1 'left'",
                    on == LEFT[1], on)
    finally:
        xv.stop()


# --------------------------------------------------------------------------
# menus: open them with fake input and save what they look like

def write_png(path, width, height, rgb):
    """write 8-bit RGB pixels as a PNG, without any imaging library"""
    def chunk(kind, data):
        body = kind + data
        return (struct.pack(">I", len(data)) + body +
                struct.pack(">I", zlib.crc32(body) & 0xffffffff))
    stride = width * 3
    raw = b"".join(b"\x00" + bytes(rgb[y * stride:(y + 1) * stride])
                   for y in range(height))
    with open(path, "wb") as f:
        f.write(b"\x89PNG\r\n\x1a\n")
        f.write(chunk(b"IHDR", struct.pack(">IIBBBBB", width, height,
                                           8, 2, 0, 0, 0)))
        f.write(chunk(b"IDAT", zlib.compress(raw)))
        f.write(chunk(b"IEND", b""))


def capture(dpy, geom, path):
    """save the part geom (x, y, w, h) of the root window as a PNG"""
    x, y, w, h = geom
    img = dpy.screen().root.get_image(x, y, w, h, X.ZPixmap, 0xffffffff)
    data = img.data
    if len(data) < w * h * 4:
        return False
    # 24 bit depth comes as 32 bit pixels, blue first
    rgb = bytearray(w * h * 3)
    rgb[0::3] = data[2:w * h * 4:4]
    rgb[1::3] = data[1:w * h * 4:4]
    rgb[2::3] = data[0:w * h * 4:4]
    write_png(path, w, h, rgb)
    return True


def open_menus(dpy):
    """{window id: (x, y, w, h)} of the fluxbox menus on screen"""
    root = dpy.screen().root
    role = dpy.intern_atom("WM_WINDOW_ROLE")
    found = {}
    for w in root.query_tree().children:
        prop = w.get_full_property(role, X.AnyPropertyType)
        if not prop or prop.value not in (b"fluxbox-menu", "fluxbox-menu"):
            continue
        if w.get_attributes().map_state != X.IsViewable:
            continue
        g = w.get_geometry()
        found[w.id] = (g.x, g.y, g.width, g.height)
    return found


def pointer_to(dpy, x, y, wait=0.08):
    xtest.fake_input(dpy, X.MotionNotify, x=x, y=y)
    dpy.sync()
    time.sleep(wait)


def click(dpy, button):
    xtest.fake_input(dpy, X.ButtonPress, button)
    xtest.fake_input(dpy, X.ButtonRelease, button)
    dpy.sync()


def wait_for_menus(dpy, timeout=3):
    end = time.time() + timeout
    while True:
        menus = open_menus(dpy)
        if menus or time.time() > end:
            return menus
        time.sleep(0.1)


def cmd_menu(args):
    """open the toolbar's menu and save it and each of its submenus"""
    if not os.access(args.fluxbox, os.X_OK):
        sys.exit("fluxbox binary not found: %s" % args.fluxbox)
    if not dpy_has_xtest_module:
        sys.exit("python-xlib without the XTEST extension module")
    out = args.out or tempfile.mkdtemp(prefix="fluxbox-menus-")
    os.makedirs(out, exist_ok=True)
    xv = Xvfb()
    dpy = xv.start()
    disp = xv.display
    try:
        for what, result in (
                ("--setmonitor '*left'", set_monitor(
                    disp, "left", LEFT[1], output="screen", primary=True)),
                ("--setmonitor right", set_monitor(disp, "right", RIGHT[1]))):
            if result[0] != 0:
                sys.exit("%s failed: %s" % (what, first_line(result[1])))
        rc = ["session.screen0.menuDelay: 0",
              "session.screen0.toolbar.onhead: %s" % args.onhead]
        if not xv.start_fluxbox(args.fluxbox, dpy, rc):
            sys.exit("fluxbox did not start, see %s" % xv.log)
        print("Xvfb %s, example layout, %s" % (disp, args.fluxbox))
        print("  session.screen0.toolbar.onhead: %s" % args.onhead)
        print("  fluxbox log: %s" % xv.log)

        # the toolbar shows up a moment after fluxbox
        end = time.time() + 5
        tb = toolbar_geometry(dpy)
        while not tb and time.time() < end:
            time.sleep(0.1)
            tb = toolbar_geometry(dpy)
        if not tb:
            sys.exit("no toolbar found")
        print("  toolbar at %s, on %s" % (tb, head_of(tb, monitors(disp))))

        pointer_to(dpy, tb[0] + tb[2] // 2, tb[1] + tb[3] // 2, wait=0.3)
        click(dpy, 3)
        menus = wait_for_menus(dpy)
        if len(menus) != 1:
            sys.exit("expected one menu after the click, got %d" % len(menus))
        main_id, main = list(menus.items())[0]
        path = os.path.join(out, "toolbar-menu.png")
        capture(dpy, main, path)
        print("  toolbar menu at %s: %s" % (main, path))

        # walk down the menu; every submenu that opens gets saved once
        seen = {main_id}
        mx, my, mw, mh = main
        n = 0
        for y in range(my + 2, my + mh - 1, 3):
            pointer_to(dpy, mx + mw // 3, y)
            for wid, geom in open_menus(dpy).items():
                if wid in seen:
                    continue
                seen.add(wid)
                time.sleep(0.2)  # let it draw its items and marks
                geom = open_menus(dpy).get(wid, geom)
                n += 1
                path = os.path.join(out, "submenu-%d.png" % n)
                capture(dpy, geom, path)
                print("  submenu %d at %s (pointer at y=%d): %s"
                      % (n, geom, y, path))
        print("%d submenus saved in %s" % (n, out))
    finally:
        xv.stop()
    return 0


# --------------------------------------------------------------------------
# commands

def cmd_check(args):
    if args.fluxbox and not os.access(args.fluxbox, os.X_OK):
        sys.exit("fluxbox binary not found: %s" % args.fluxbox)
    r = Results()
    check_one_screen(r)
    check_two_screens(r)
    if args.fluxbox:
        check_fullscreen_monitors(r, args.fluxbox)
        check_primary(r, args.fluxbox)
    else:
        print("○ _NET_WM_FULLSCREEN_MONITORS and the primary not checked: "
              "needs --fluxbox PATH")
    print("○ not covered by Xvfb: hotplug, mirroring (--same-as), "
          "--output ... --off")
    print("%d passed, %d failed" % (r.passed, r.failed))
    return 1 if r.failed else 0


def wait_for_ctrl_c(xv):
    try:
        while all(p.poll() is None for p in xv.procs):
            time.sleep(1)
    except KeyboardInterrupt:
        pass


def cmd_serve(args):
    if args.two_screens:
        xv = Xvfb(screens=((1920, 1080), (1280, 1024)))
    else:
        xv = Xvfb()
    dpy = xv.start()
    if not args.two_screens:
        for what, result in (
                ("--setmonitor '*left'", set_monitor(
                    xv.display, "left", LEFT[1], output="screen", primary=True)),
                ("--setmonitor right", set_monitor(xv.display, "right", RIGHT[1]))):
            if result[0] != 0:
                print("warning: %s failed: %s" % (what, first_line(result[1])))
    if args.fluxbox:
        if not os.access(args.fluxbox, os.X_OK):
            xv.stop()
            sys.exit("fluxbox binary not found: %s" % args.fluxbox)
        if not xv.start_fluxbox(args.fluxbox, dpy):
            xv.stop()
            sys.exit("fluxbox did not start, see %s" % xv.log)
        print("fluxbox log: %s" % xv.log)
    me = os.path.abspath(__file__)
    print("DISPLAY=%s\n" % xv.display)
    print("e.g.  export DISPLAY=%s" % xv.display)
    print("      %s show" % me)
    print("      xrandr --delmonitor right")
    print("      xrandr --setmonitor '*right' 2560/677x1440/381+1920+0 none\n")
    print("Ctrl-C to stop")
    wait_for_ctrl_c(xv)
    xv.stop()
    return 0


def cmd_fullscreen(args):
    """a window on $DISPLAY, fullscreen across the given monitor indices"""
    display = os.environ.get("DISPLAY")
    if not display:
        sys.exit("DISPLAY is not set")
    try:
        dpy = xdisplay.Display(display)
    except DisplayError as e:
        sys.exit("can't open display: %s" % e)
    top, bottom, left, right = args.indices
    win = TestWindow(dpy)
    if not win.managed():
        win.destroy()
        sys.exit("the window manager doesn't manage the test window")
    win.monitors(top, bottom, left, right)
    win.fullscreen()
    time.sleep(0.5)

    def report():
        mons = monitors(display)
        print("  monitors: %s" % ", ".join(
            "%d = %s %s" % (i, name, geom)
            for i, (name, prim, geom, outs) in enumerate(mons)))
        print("  window at %s, _NET_WM_FULLSCREEN_MONITORS: %s"
              % (win.geometry(), win.property()))

    print("sent _NET_WM_FULLSCREEN_MONITORS %d %d %d %d "
          "(top, bottom, left, right), then fullscreen"
          % (top, bottom, left, right))
    report()
    print("in the terminal: Enter reports again (e.g. after an xrandr "
          "change), q + Enter or Ctrl-C quits")
    print("in the window: Enter, Space or r reports again; q, Escape or a "
          "click quits")

    # the window says how to leave it, and takes the same keys
    win.win.change_attributes(event_mask=X.KeyPressMask | X.ButtonPressMask |
                              X.ExposureMask)
    screen = dpy.screen()
    try:
        font = dpy.open_font("fixed")
        gc = win.win.create_gc(foreground=screen.black_pixel,
                               background=screen.white_pixel, font=font)
    except Exception:
        gc = None
    hint = ["multimonitor_test fullscreen %d %d %d %d"
            % (top, bottom, left, right),
            "Enter, Space, r: report in the terminal",
            "q, Escape, mouse click: quit"]

    def draw():
        if gc is None:
            return
        for i, line in enumerate(hint):
            win.win.image_text(gc, 40, 40 + 20 * i, line)
        dpy.flush()

    quit_keys = (XK.XK_q, XK.XK_Escape)
    report_keys = (XK.XK_Return, XK.XK_KP_Enter, XK.XK_space, XK.XK_r)
    dpy.sync()
    draw()
    try:
        done = False
        while not done:
            ready, _, _ = select.select([sys.stdin, dpy.fileno()], [], [], 1)
            if sys.stdin in ready:
                line = sys.stdin.readline()
                if not line or line.strip() == "q":
                    break
                report()
            while dpy.pending_events():
                ev = dpy.next_event()
                if ev.type == X.Expose and ev.count == 0:
                    draw()
                elif ev.type == X.ButtonPress:
                    done = True
                elif ev.type == X.KeyPress:
                    sym = dpy.keycode_to_keysym(ev.detail, 0)
                    if sym in quit_keys:
                        done = True
                    elif sym in report_keys:
                        report()
    except KeyboardInterrupt:
        pass
    win.destroy()
    return 0


def cmd_show(args):
    display = os.environ.get("DISPLAY")
    if not display:
        sys.exit("DISPLAY is not set")
    try:
        dpy = xdisplay.Display(display)
    except DisplayError as e:
        sys.exit("can't open display: %s" % e)
    print("RandR monitors (active, server order):")
    for i, (name, prim, geom, outs) in enumerate(monitors(display)):
        print("  %d: %s%-10s %s %s" % (i, "*" if prim else " ", name, geom,
                                       " ".join(outs)))
    xin = xinerama(dpy)
    print("Xinerama: %s" % ("not available" if xin is None else ""))
    for i, geom in enumerate(xin or []):
        print("  %d: %s" % (i, geom))
    wa = workarea(dpy)
    print("_NET_WORKAREA: %s" % (wa if wa else "(not set)"))
    return 0


def main():
    p = argparse.ArgumentParser(
        description=__doc__.split("\n")[0],
        epilog=__doc__.split("\n", 2)[2],
        formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = p.add_subparsers(dest="cmd", required=True)

    s = sub.add_parser("check", help="check the server behavior in Xvfb")
    s.add_argument("--fluxbox",
                   help="also check _NET_WM_FULLSCREEN_MONITORS with this "
                        "fluxbox binary")
    s.set_defaults(func=cmd_check)

    s = sub.add_parser("serve", help="run Xvfb with the example layout")
    s.add_argument("--fluxbox", help="also run this fluxbox binary")
    s.add_argument("--two-screens", action="store_true",
                   help="two X screens instead of the example layout")
    s.set_defaults(func=cmd_serve)

    s = sub.add_parser("menu", help="save the toolbar menu and its submenus "
                                     "as PNG files")
    s.add_argument("--fluxbox", required=True, help="the fluxbox binary")
    s.add_argument("--onhead", default="primary",
                   help="session.screen0.toolbar.onhead (default: primary)")
    s.add_argument("--out", help="directory for the PNG files "
                                 "(default: a new temporary one)")
    s.set_defaults(func=cmd_menu)

    s = sub.add_parser("fullscreen", help="a window on $DISPLAY, fullscreen "
                                           "across chosen monitors")
    s.add_argument("indices", nargs=4, type=int,
                   metavar=("TOP", "BOTTOM", "LEFT", "RIGHT"),
                   help="monitor indices as in xrandr --listmonitors")
    s.set_defaults(func=cmd_fullscreen)

    s = sub.add_parser("show", help="print monitors, Xinerama, work area")
    s.set_defaults(func=cmd_show)

    args = p.parse_args()
    sys.exit(args.func(args))


if __name__ == "__main__":
    main()

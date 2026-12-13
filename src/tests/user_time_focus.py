#!/usr/bin/env python3
"""Test that fluxbox doesn't focus windows mapped with _NET_WM_USER_TIME 0.

EWMH: "The special value of zero on a newly mapped window can be used to
request that the window not be initially focused when it is mapped."

  user_time_focus.py [FLUXBOX]

Runs FLUXBOX (default: the one built in this tree) in Xephyr with a
throw-away $HOME and exits 0 when all checks pass. Needs the same packages
as fullscreen_monitors.py, whose sandbox it uses.
"""

import os
import sys
import time

from Xlib import X, Xatom, Xutil

from fullscreen_monitors import (SOURCE_PAGER, Results, Sandbox,
                                 default_fluxbox, settle, wait_for)

APPS = """\
[app] (name=ut-gain)
  [FocusProtection] {Gain}
[end]
[group]
  [app] (name=ut-tab)
[end]
"""


def run_checks(wm):
    r = Results()
    main = wm.make_window(50, 50, 400, 300, "ut-main")

    def focus_main():
        wm.activate(main, SOURCE_PAGER)
        if not wait_for(wm, lambda: wm.active() == main.id):
            sys.exit("could not focus the main window")

    def opens(what, name, user_time, focused, transient_for=None):
        focus_main()
        props = [] if user_time is None else [
            ("_NET_WM_USER_TIME", Xatom.CARDINAL, [user_time])]
        win = wm.make_window(100, 100, 200, 100, name,
                             transient_for=transient_for, props=props)
        settle(wm)
        want = win if focused else main
        r.check("open", what, wm.active() == want.id,
                "active=%s want=%s" % (wm.active(), want.id))
        return win

    # what must not change
    opens("window without a user time is focused", "ut", None, True).destroy()
    opens("window with a user time is focused", "ut", 1, True).destroy()
    opens("transient without a user time is focused", "ut", None, True,
          main).destroy()

    opens("window with user time 0 is not focused", "ut", 0, False).destroy()
    opens("[FocusProtection] {Gain} wins over user time 0", "ut-gain", 0,
          True).destroy()

    tab = opens("first tab is focused", "ut-tab", None, True)
    tab2 = opens("new tab with user time 0 is not focused", "ut-tab", 0, False)
    r.check("open", "both tabs share a frame",
            wm.frame_of(tab).id == wm.frame_of(tab2).id)
    tab2.destroy()
    tab.destroy()

    win = opens("transient with user time 0 is not focused", "ut", 0, False,
                main)
    wm.activate(win, SOURCE_PAGER)
    r.check("later", "it can still be activated",
            wait_for(wm, lambda: wm.active() == win.id), wm.active())

    # an iconified window which its client maps again
    wm.send(win, "WM_CHANGE_STATE", [Xutil.IconicState])
    r.check("later", "it can be iconified", wait_for(
        wm, lambda: win.get_attributes().map_state != X.IsViewable))
    focus_main()
    win.map()
    wait_for(wm, lambda: win.get_attributes().map_state == X.IsViewable)
    settle(wm)
    r.check("later", "mapping it again does not focus it",
            win.get_attributes().map_state == X.IsViewable
            and wm.active() == main.id, wm.active())
    return r


def main():
    sb = Sandbox(sys.argv[1] if len(sys.argv) > 1 else default_fluxbox())
    wm = sb.start()
    failed = True
    try:
        # fluxbox created this file at startup and rereads it when the next
        # window opens, if its timestamp in whole seconds has changed
        time.sleep(1.1)
        with open(os.path.join(sb.home, ".fluxbox", "apps"), "w") as f:
            f.write(APPS)
        r = run_checks(wm)
        failed = r.failed > 0
        print("%d passed, %d failed" % (r.passed, r.failed))
        if failed:
            print("--- fluxbox log (%s) ---\n%s" % (sb.log, sb.tail_log()))
    finally:
        sb.stop(keep_home=failed)
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())

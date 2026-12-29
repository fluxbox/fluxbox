#!/usr/bin/env python3
"""Test that fluxbox honours the detail of _NET_RESTACK_WINDOW.

EWMH: "Pagers wanting to restack a window SHOULD send a _NET_RESTACK_WINDOW
client message ... The meaning of the sibling and detail fields is the same
as for the XConfigureWindow request."

  restack_window.py [FLUXBOX]

Runs FLUXBOX (default: the one built in this tree) in Xephyr with a
throw-away $HOME and exits 0 when all checks pass. Needs the same packages
as fullscreen_monitors.py, whose sandbox it uses.
"""

import os
import sys

from Xlib import X

from fullscreen_monitors import (SOURCE_APP, SOURCE_PAGER, Results, Sandbox,
                                 default_fluxbox, settle)


def run_checks(wm):
    r = Results()

    def restack(what, win, sibling, detail, want, source=SOURCE_APP):
        """open windows a, b and c in turn, restack one, check the order"""
        wins = {n: wm.make_window(50 + 40 * i, 50 + 40 * i, 300, 200,
                                  "rs-" + n) for i, n in enumerate("abc")}
        settle(wm)
        frames = {wm.frame_of(w).id: n for n, w in wins.items()}

        def order():
            """the test windows, bottom to top"""
            return "".join(frames[f] for f in wm.stacking() if f in frames)

        r.check("open", what + ": windows open in order", order() == "abc",
                order())
        wm.send(wins[win], "_NET_RESTACK_WINDOW",
                [source, wins[sibling].id, detail])
        settle(wm)
        r.check("restack", what, order() == want,
                "order=%s want=%s" % (order(), want))

        # raising a window with a transient restacks every window from
        # fluxbox's own list
        extra = wm.make_window(600, 400, 100, 100, "rs-extra")
        child = wm.make_window(620, 420, 50, 50, "rs-extra",
                               transient_for=extra)
        settle(wm)
        wm.activate(extra, SOURCE_PAGER)
        settle(wm)
        r.check("restack", what + ", and stays after a full restack",
                order() == want, "order=%s want=%s" % (order(), want))
        for w in [child, extra] + list(wins.values()):
            w.destroy()
        settle(wm)

    restack("Above puts a window just above its sibling", "a", "b", X.Above,
            "bac")
    restack("Below puts a window just below its sibling", "c", "b", X.Below,
            "acb")
    restack("Above works for a pager", "a", "b", X.Above, "bac",
            SOURCE_PAGER)
    restack("Below works for a pager", "c", "a", X.Below, "cab",
            SOURCE_PAGER)
    restack("TopIf is ignored", "a", "c", X.TopIf, "abc")
    restack("restacking next to itself is ignored", "b", "b", X.Above, "abc")
    return r


def main():
    sb = Sandbox(sys.argv[1] if len(sys.argv) > 1 else default_fluxbox())
    wm = sb.start()
    failed = True
    try:
        # auto raise raises a window again after focus returns to it, which
        # hides what the restack did
        with open(os.path.join(sb.home, ".fluxbox", "init"), "a") as f:
            f.write("session.screen0.autoRaise: false\n")
        wm.remote("Reconfigure")
        settle(wm)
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

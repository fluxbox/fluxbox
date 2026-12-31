// testHeads.cc for Fluxbox Window Manager
// Copyright (c) 2026 - Mathias Gumz <akira at fluxbox dot org>
//
// Permission is hereby granted, free of charge, to any person obtaining a
// copy of this software and associated documentation files (the "Software"),
// to deal in the Software without restriction, including without limitation
// the rights to use, copy, modify, merge, publish, distribute, sublicense,
// and/or sell copies of the Software, and to permit persons to whom the
// Software is furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in
// all copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL
// THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
// FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER
// DEALINGS IN THE SOFTWARE.

#include "Heads.hh"
#include "FbTk/StringUtil.hh"

#include <cstdio>
#include <string>
#include <vector>

typedef std::vector<Heads::Monitor> Monitors;
typedef std::vector<Heads::Output> Outputs;
typedef std::vector<Heads::Head> HeadList;

using FbTk::Geometry::Rect;

namespace {

// geometry(names), a * marks the head showing the primary monitor
std::string str(const HeadList &heads) {
    std::string s;
    for (const Heads::Head &h : heads) {
        char geom[64];
        snprintf(geom, sizeof(geom), "%s%dx%d+%d+%d", s.empty() ? "" : " ",
                 h.width(), h.height(), h.x(), h.y());
        s += geom;
        s += "(" + FbTk::StringUtil::join(h.names, ",") + ")";
        if (h.primary) {
            s += "*";
        }
    }
    return s;
}

const char *str(Heads::Source source) {
    switch (source) {
    case Heads::FROM_XINERAMA: return "xinerama";
    case Heads::FROM_RANDR:    return "randr";
    default:              return "root";
    }
}

int check(unsigned int i, const char *what, const std::string &r,
          const std::string &truth) {
    const bool ok = r == truth;
    printf("  %u: %s: '%s': %s\n", i, what, r.c_str(), ok ? "ok" : "failed");
    if (!ok) {
        printf("     expected '%s'\n", truth.c_str());
    }
    return ok ? 0 : 1;
}

// the example layout: eDP-1 left and bottom aligned to DP-2, which is
// the primary monitor and so listed first
const Monitors example = {
    { "DP-2",  { 1920, 0,   2560, 1440 }, { "DP-2" }, true },
    { "eDP-1", { 0,    360, 1920, 1080 }, { "eDP-1" } },
};

// as Xinerama reports the example layout: geometry only
const HeadList example_xinerama = {
    { { 1920, 0,   2560, 1440 }, {} },
    { { 0,    360, 1920, 1080 }, {} },
};

Heads::Info info(const HeadList &xinerama, const Monitors &monitors,
                 const Outputs &outputs = Outputs(),
                 bool xinerama_failed = false) {
    Heads::Info r;
    r.root_width = 4480;
    r.root_height = 1440;
    r.xinerama_failed = xinerama_failed;
    r.xinerama = xinerama;
    r.monitors = monitors;
    r.outputs = outputs;
    return r;
}

} // anonymous namespace

int test_headsFromMonitors() {

    printf("testing Heads::headsFromMonitors()\n");

    const Monitors none;
    // two crtcs showing the same area
    const Monitors mirrored = {
        { "eDP-1",  { 0, 0, 1920, 1080 }, { "eDP-1" } },
        { "HDMI-1", { 0, 0, 1920, 1080 }, { "HDMI-1" } },
    };
    // one crtc for both outputs, and a tiled display combined into one
    const Monitors several_outputs = {
        { "eDP-1", { 0,    0, 1920, 1080 }, { "eDP-1", "HDMI-1" } },
        { "BIG",   { 1920, 0, 7680, 2160 }, { "DP-1", "DP-2" } },
    };
    // xrandr --setmonitor LEFT/RIGHT ... none: one output split in two
    const Monitors split = {
        { "LEFT",  { 0,    0, 1280, 1440 }, {} },
        { "RIGHT", { 1280, 0, 1280, 1440 }, {} },
    };
    // as with get_active = False: a defined monitor without an area
    const Monitors inactive = {
        { "GONE", { 0, 0, 0,    0    }, {} },
        { "DP-2", { 0, 0, 2560, 1440 }, { "DP-2" } },
    };
    const Monitors unnamed = {
        { "", { 0, 0, 800, 600 }, {} },
    };

    struct _t {
        const char *what;
        const Monitors *monitors;
        const char *truth;
    };

    _t tests[] = {
        { "no monitors", &none, "" },
        { "primary first, as delivered", &example,
          "2560x1440+1920+0(DP-2)* 1920x1080+0+360(eDP-1)" },
        { "mirrored: two heads", &mirrored,
          "1920x1080+0+0(eDP-1) 1920x1080+0+0(HDMI-1)" },
        { "several outputs", &several_outputs,
          "1920x1080+0+0(eDP-1,HDMI-1) 7680x2160+1920+0(BIG,DP-1,DP-2)" },
        { "split output", &split,
          "1280x1440+0+0(LEFT) 1280x1440+1280+0(RIGHT)" },
        { "no area: left out", &inactive, "2560x1440+0+0(DP-2)" },
        { "no name", &unnamed, "800x600+0+0()" },
    };

    int failed = 0;
    for (unsigned int i = 0; i < sizeof(tests)/sizeof(_t); ++i) {
        const _t &t = tests[i];
        failed += check(i, t.what, str(Heads::headsFromMonitors(*t.monitors)), t.truth);
    }

    printf("done.\n");
    return failed;
}

int test_assignFromMonitors() {

    printf("testing Heads::assignFromMonitors()\n");

    const Monitors one = { example[0] };
    // DP-2 moved between the Xinerama and the RandR query
    const Monitors moved = {
        { "DP-2",  { 1920, 100, 2560, 1440 }, { "DP-2" } },
        { "eDP-1", { 0,    360, 1920, 1080 }, { "eDP-1" } },
    };

    struct _t {
        const char *what;
        const Monitors *monitors;
        bool truth_ok;
        const char *truth;
    };

    _t tests[] = {
        { "same heads: names by index", &example, true,
          "2560x1440+1920+0(DP-2)* 1920x1080+0+360(eDP-1)" },
        { "different number: unchanged", &one, false,
          "2560x1440+1920+0() 1920x1080+0+360()" },
        { "different rectangle: unchanged", &moved, false,
          "2560x1440+1920+0() 1920x1080+0+360()" },
    };

    int failed = 0;
    for (unsigned int i = 0; i < sizeof(tests)/sizeof(_t); ++i) {
        const _t &t = tests[i];
        HeadList heads = example_xinerama;
        const bool r_ok = Heads::assignFromMonitors(heads, *t.monitors);
        std::string r = str(heads);
        if (r_ok != t.truth_ok) {
            r += r_ok ? " [named]" : " [not named]";
        }
        failed += check(i, t.what, r, t.truth);
    }

    printf("done.\n");
    return failed;
}

int test_assignFromOutputs() {

    printf("testing Heads::assignFromOutputs()\n");

    const Outputs example_outputs = {
        { "eDP-1", { 0,    360, 1920, 1080 } },
        { "DP-2",  { 1920, 0,   2560, 1440 } },
    };
    // one crtc per output, both showing the same area
    const Outputs mirrored = {
        { "eDP-1",  { 1920, 0, 2560, 1440 } },
        { "HDMI-1", { 1920, 0, 2560, 1440 } },
    };
    // a tiled display: two crtcs make up the head at 1920,0
    const Outputs tiled = {
        { "DP-1", { 1920, 0, 1280, 1440 } },
        { "DP-3", { 3200, 0, 1280, 1440 } },
    };
    // the example with DP-2 as the primary output, and a tiled display
    // with its second crtc primary: the head it lands on is primary
    const Outputs primary = {
        { "eDP-1", { 0,    360, 1920, 1080 } },
        { "DP-2",  { 1920, 0,   2560, 1440 }, true },
    };
    const Outputs tiled_primary = {
        { "DP-1", { 1920, 0, 1280, 1440 } },
        { "DP-3", { 3200, 0, 1280, 1440 }, true },
    };
    // a crtc on no head
    const Outputs outside = {
        { "VIRTUAL-1", { 9000, 9000, 100, 100 } },
    };

    struct _t {
        const char *what;
        const Outputs *outputs;
        const char *truth;
    };

    _t tests[] = {
        { "same rectangle", &example_outputs,
          "2560x1440+1920+0(DP-2) 1920x1080+0+360(eDP-1)" },
        { "mirrored", &mirrored,
          "2560x1440+1920+0(eDP-1,HDMI-1) 1920x1080+0+360()" },
        { "tiled: by center", &tiled,
          "2560x1440+1920+0(DP-1,DP-3) 1920x1080+0+360()" },
        { "on no head", &outside,
          "2560x1440+1920+0() 1920x1080+0+360()" },
        { "primary output", &primary,
          "2560x1440+1920+0(DP-2)* 1920x1080+0+360(eDP-1)" },
        { "tiled, primary by center", &tiled_primary,
          "2560x1440+1920+0(DP-1,DP-3)* 1920x1080+0+360()" },
    };

    int failed = 0;
    for (unsigned int i = 0; i < sizeof(tests)/sizeof(_t); ++i) {
        const _t &t = tests[i];
        HeadList heads = example_xinerama;
        Heads::assignFromOutputs(heads, *t.outputs);
        failed += check(i, t.what, str(heads), t.truth);
    }

    printf("done.\n");
    return failed;
}

int test_set() {

    printf("testing Heads::set()\n");

    const Outputs outputs = {
        { "eDP-1", { 0,    360, 1920, 1080 } },
        { "DP-2",  { 1920, 0,   2560, 1440 } },
    };
    const HeadList none;
    const Monitors no_monitors;

    struct _t {
        const char *what;
        Heads::Info info;
        const char *truth;
    };

    _t tests[] = {
        { "xinerama, named by monitors",
          info(example_xinerama, example),
          "xinerama: 2560x1440+1920+0(DP-2)* 1920x1080+0+360(eDP-1)" },
        { "xinerama, named by outputs",
          info(example_xinerama, no_monitors, outputs),
          "xinerama: 2560x1440+1920+0(DP-2) 1920x1080+0+360(eDP-1)" },
        { "xinerama, no names",
          info(example_xinerama, no_monitors),
          "xinerama: 2560x1440+1920+0() 1920x1080+0+360()" },
        { "no xinerama: monitors",
          info(none, example),
          "randr: 2560x1440+1920+0(DP-2)* 1920x1080+0+360(eDP-1)" },
        { "neither: the root",
          info(none, no_monitors),
          "root: 4480x1440+0+0()" },
        { "xinerama failed, no heads before: monitors",
          info(none, example, Outputs(), true),
          "randr: 2560x1440+1920+0(DP-2)* 1920x1080+0+360(eDP-1)" },
    };

    int failed = 0;
    for (unsigned int i = 0; i < sizeof(tests)/sizeof(_t); ++i) {
        const _t &t = tests[i];
        Heads heads;
        heads.set(t.info);
        const std::string r = std::string(str(heads.source())) + ": " +
                              str(heads.list());
        failed += check(i, t.what, r, t.truth);
    }

    // a failed Xinerama query keeps the Xinerama heads
    {
        Heads heads;
        heads.set(info(example_xinerama, example));
        const Heads before = heads;
        const bool taken = heads.set(info(none, no_monitors, Outputs(), true));
        const bool ok = !taken && heads == before;
        printf("  %u: xinerama failed: kept: %s\n",
               (unsigned int)(sizeof(tests)/sizeof(_t)), ok ? "ok" : "failed");
        failed += ok ? 0 : 1;
    }

    printf("done.\n");
    return failed;
}

int test_lookups() {

    printf("testing Heads lookups\n");

    Heads heads;
    heads.set(info(HeadList(), example));
    char buf[256];
    int failed = 0;
    unsigned int i = 0;

    snprintf(buf, sizeof(buf), "%d %d %d %d %d",
             heads.valid(-1), heads.valid(0), heads.valid(1),
             heads.valid(2), heads.valid(3));
    failed += check(i++, "valid -1 0 1 2 3", buf, "0 0 1 2 0");

    // head 0 and heads that don't exist are the whole screen
    snprintf(buf, sizeof(buf), "%dx%d+%d+%d %dx%d+%d+%d %dx%d+%d+%d",
             heads.width(0), heads.height(0), heads.x(0), heads.y(0),
             heads.width(2), heads.height(2), heads.x(2), heads.y(2),
             heads.width(7), heads.height(7), heads.x(7), heads.y(7));
    failed += check(i++, "geometry of 0, 2, 7", buf,
                    "4480x1440+0+0 1920x1080+0+360 4480x1440+0+0");

    snprintf(buf, sizeof(buf), "%d %d %d",
             heads.at(100, 400), heads.at(2000, 10), heads.at(100, 100));
    failed += check(i++, "at eDP-1, DP-2, dead area", buf, "2 1 0");

    // a center on DP-2, and a center in the dead area (0,0)-(1919,359):
    // eDP-1's center (960,900) is nearer than DP-2's (3200,720)
    const Rect across = { 1800, 900, 400, 200 };
    const Rect dead = { 0, 0, 200, 100 };
    snprintf(buf, sizeof(buf), "%d %d", heads.of(across), heads.of(dead));
    failed += check(i++, "of: across the border, in the dead area", buf, "1 2");

    typedef Heads::EdgeHeads EH;
    Rect a;
    bool ok = heads.area(EH{ 2, 2, 2, 1 }, a);
    snprintf(buf, sizeof(buf), "%d %dx%d+%d+%d", ok, a.width, a.height, a.x, a.y);
    failed += check(i++, "area eDP-1 to DP-2", buf, "1 4480x1080+0+360");

    // left of the box is right of its right edge: the box around both
    ok = heads.area(EH{ 1, 1, 1, 2 }, a);
    snprintf(buf, sizeof(buf), "%d %dx%d+%d+%d", ok, a.width, a.height, a.x, a.y);
    failed += check(i++, "area, edges swapped", buf, "1 4480x1440+0+0");

    ok = heads.area(EH{ 1, 1, 1, 3 }, a);
    snprintf(buf, sizeof(buf), "%d", ok);
    failed += check(i++, "area with a missing head", buf, "0");

    snprintf(buf, sizeof(buf), "%d %d",
             heads.headOfIndex(0), heads.headOfIndex(1));
    failed += check(i++, "xinerama index 0, 1", buf, "1 2");

    snprintf(buf, sizeof(buf), "%d %d",
             heads.indexOfHead(1), heads.indexOfHead(2));
    failed += check(i++, "xinerama index of head 1, 2", buf, "0 1");

    // edgeHeadsOf(): back from an area to the heads giving its edges
    EH e;
    ok = heads.edgeHeadsOf({ 0, 0, 4480, 1440 }, e);
    snprintf(buf, sizeof(buf), "%d %d %d %d %d", ok, e.top, e.bottom, e.left, e.right);
    failed += check(i++, "edgeHeadsOf both heads", buf, "1 1 1 2 1");

    // the strip area(2, 2, 2, 1) gives: DP-2 overlaps it, so it can
    // give the bottom edge; area() of the result is the strip again
    ok = heads.edgeHeadsOf({ 0, 360, 4480, 1080 }, e) && heads.area(e, a);
    snprintf(buf, sizeof(buf), "%d %d %d %d %d %dx%d+%d+%d",
             ok, e.top, e.bottom, e.left, e.right, a.width, a.height, a.x, a.y);
    failed += check(i++, "edgeHeadsOf the eDP-1 strip", buf,
                    "1 2 1 2 1 4480x1080+0+360");

    // no head ends at x 5000
    ok = heads.edgeHeadsOf({ 0, 0, 5000, 1440 }, e);
    snprintf(buf, sizeof(buf), "%d", ok);
    failed += check(i++, "edgeHeadsOf an area no heads fit", buf, "0");

    // renumbered (eDP-1 listed first): same area, other heads
    const Monitors renumbered = { example[1], example[0] };
    Heads heads2;
    heads2.set(info(HeadList(), renumbered));
    ok = heads2.edgeHeadsOf({ 0, 0, 4480, 1440 }, e) && heads2.area(e, a);
    snprintf(buf, sizeof(buf), "%d %d %d %d %d %dx%d+%d+%d",
             ok, e.top, e.bottom, e.left, e.right, a.width, a.height, a.x, a.y);
    failed += check(i++, "edgeHeadsOf after renumbering", buf,
                    "1 2 1 1 2 4480x1440+0+0");

    snprintf(buf, sizeof(buf), "%d %d %d %d %d",
             heads.resolve("eDP-1", 7), heads.resolve("2", 7),
             heads.resolve("all", 7), heads.resolve("", 7),
             heads.resolve("DP-3", 7));
    failed += check(i++, "resolve eDP-1 2 all '' DP-3", buf, "2 2 0 7 2");

    snprintf(buf, sizeof(buf), "%d %d",
             heads.isMissing("DP-2"), heads.isMissing("HDMI-1"));
    failed += check(i++, "isMissing DP-2 HDMI-1", buf, "0 1");

    // eDP-1, head 2, flagged primary (the server would list it first);
    // without a primary, "primary" is head 1
    Monitors moved_primary = example;
    moved_primary[0].primary = false;
    moved_primary[1].primary = true;
    Heads heads3;
    heads3.set(info(HeadList(), moved_primary));
    Heads no_primary;
    no_primary.set(info(HeadList(), { example[1] }));
    snprintf(buf, sizeof(buf), "%d %d %d %d %d %d",
             heads.primary(), heads3.primary(), no_primary.primary(),
             heads.resolve("primary", 7), heads3.resolve(" Primary ", 7),
             no_primary.resolve("primary", 7));
    failed += check(i++, "primary, resolve primary: heads, heads3, none", buf,
                    "1 2 0 1 2 1");

    snprintf(buf, sizeof(buf), "%d %d",
             heads.isMissing("primary"), no_primary.isMissing("primary"));
    failed += check(i++, "isMissing primary: heads, none", buf, "0 0");

    // same rectangles and names, only the primary moved: a head change,
    // so the toolbar on "primary" moves along
    snprintf(buf, sizeof(buf), "%d", heads3 != heads);
    failed += check(i++, "only the primary changed: heads differ", buf, "1");

    snprintf(buf, sizeof(buf), "%s|%s|%s",
             FbTk::StringUtil::join(heads.names(1), ",").c_str(),
             FbTk::StringUtil::join(heads.names(0), ",").c_str(),
             FbTk::StringUtil::join(heads.names(9), ",").c_str());
    failed += check(i++, "names of 1, 0, 9", buf, "DP-2||");

    printf("done.\n");
    return failed;
}

int test_strutBand() {

    printf("testing Heads: strutBand\n");

    // 1280x1024 and right of it 1024x768, aligned at the top: the
    // example of _NET_WM_STRUT_PARTIAL, with a dead area below head 2
    const Monitors uneven_monitors = {
        { "A", { 0,    0, 1280, 1024 }, { "A" }, true },
        { "B", { 1280, 0, 1024, 768 },  { "B" }, false },
    };
    Heads::Info uneven_info = info(HeadList(), uneven_monitors);
    uneven_info.root_width = 2304;
    uneven_info.root_height = 1024;
    Heads uneven;
    uneven.set(uneven_info);

    // a laptop below the right one of two bigger monitors
    const Monitors desk_monitors = {
        { "laptop", { 3200, 1440, 1920, 1200 }, { "laptop" }, true },
        { "left",   { 0,    0,    2560, 1440 }, { "left" },   false },
        { "right",  { 2560, 0,    2560, 1440 }, { "right" },  false },
    };
    Heads::Info desk_info = info(HeadList(), desk_monitors);
    desk_info.root_width = 5120;
    desk_info.root_height = 2640;
    Heads desk;
    desk.set(desk_info);

    // a head with others on all sides
    const Monitors cross_monitors = {
        { "mid",    { 100, 100, 100, 100 }, { "mid" },    true },
        { "left",   { 0,   100, 100, 100 }, { "left" },   false },
        { "right",  { 200, 100, 100, 100 }, { "right" },  false },
        { "top",    { 100, 0,   100, 100 }, { "top" },    false },
        { "bottom", { 100, 200, 100, 100 }, { "bottom" }, false },
    };
    Heads::Info cross_info = info(HeadList(), cross_monitors);
    cross_info.root_width = 300;
    cross_info.root_height = 300;
    Heads cross;
    cross.set(cross_info);

    typedef Heads::Side S;
    struct _t {
        const char *what;
        const Heads &heads;
        int head;
        S side;
        Rect strip;
        const char *truth;
    };

    const _t tests[] = {
        { "at the edge of the screen", desk,
          3, S::TOP, { 2560, 0, 2560, 26 }, "top 2560x26+2560+0" },
        { "short, at the edge of the screen", desk,
          3, S::TOP, { 3000, 0, 500, 26 }, "top 500x26+3000+0" },
        { "above a dead area", uneven,
          2, S::BOTTOM, { 1280, 718, 1024, 50 }, "bottom 1024x306+1280+718" },
        { "right of a dead area: not from the shallower bottom", desk,
          1, S::LEFT, { 3200, 1440, 26, 1200 }, "left 3226x1200+0+1440" },
        { "below another head: from the right, not across the dead area", desk,
          1, S::TOP, { 3200, 1440, 1920, 26 },
          "right 1920x26+3200+1440" },
        { "short, below another head: up to the strip's far end", desk,
          1, S::TOP, { 3660, 1440, 1000, 26 },
          "right 1460x26+3660+1440" },
        { "right of another head: from the top", uneven,
          2, S::LEFT, { 1280, 0, 30, 768 }, "top 30x768+1280+0" },
        { "above another head, one end blocked: from the right", desk,
          3, S::BOTTOM, { 2560, 1414, 2560, 26 }, "right 2560x26+2560+1414" },
        { "heads on all ways", cross,
          1, S::TOP, { 100, 100, 100, 10 }, "none" },
        { "nothing reserved", desk,
          1, S::TOP, { 0, 0, 0, 0 }, "none" },
    };

    int failed = 0;
    unsigned int i = 0;
    char buf[128];
    const char *names[] = { "left", "right", "top", "bottom" };
    for (const _t &t : tests) {
        const Heads::StrutBand band = t.heads.strutBand(t.head, t.side, t.strip);
        const Rect &r = band.rect;
        if (FbTk::Geometry::hasArea(r)) {
            snprintf(buf, sizeof(buf), "%s %dx%d+%d+%d",
                     names[static_cast<int>(band.from)],
                     r.width, r.height, r.x, r.y);
        } else {
            snprintf(buf, sizeof(buf), "none");
        }
        failed += check(i++, t.what, buf, t.truth);
    }

    printf("done.\n");
    return failed;
}

int test_workArea() {

    printf("testing Heads: workArea\n");

    typedef std::vector<Rect> V;

    // 1280x1024 and right of it 1024x768, aligned at the top: the
    // example of _NET_WM_STRUT_PARTIAL, with a dead area below head 2
    const Monitors uneven_monitors = {
        { "A", { 0,    0, 1280, 1024 }, { "A" }, true },
        { "B", { 1280, 0, 1024, 768 },  { "B" }, false },
    };
    Heads::Info uneven_info = info(HeadList(), uneven_monitors);
    uneven_info.root_width = 2304;
    uneven_info.root_height = 1024;
    Heads uneven;
    uneven.set(uneven_info);

    // two heads of the same size side by side
    const Monitors even_monitors = {
        { "A", { 0,    0, 1920, 1080 }, { "A" }, true },
        { "B", { 1920, 0, 1920, 1080 }, { "B" }, false },
    };
    Heads::Info even_info = info(HeadList(), even_monitors);
    even_info.root_width = 3840;
    even_info.root_height = 1080;
    Heads even;
    even.set(even_info);

    // four heads of the same size, two by two
    const Monitors quad_monitors = {
        { "A", { 0,    0,    1920, 1080 }, { "A" }, true },
        { "B", { 1920, 0,    1920, 1080 }, { "B" }, false },
        { "C", { 0,    1080, 1920, 1080 }, { "C" }, false },
        { "D", { 1920, 1080, 1920, 1080 }, { "D" }, false },
    };
    Heads::Info quad_info = info(HeadList(), quad_monitors);
    quad_info.root_width = 3840;
    quad_info.root_height = 2160;
    Heads quad;
    quad.set(quad_info);

    int failed = 0;
    unsigned int i = 0;
    char buf[128];

    struct _t {
        const char *what;
        const Heads &heads;
        V free_parts;
        const char *truth;
    };

    const _t tests[] = {
        { "uneven, nothing reserved: no dead area", uneven,
          V{ { 0, 0, 1280, 1024 }, { 1280, 0, 1024, 768 } },
          "2304x768+0+0" },
        { "uneven, 50 px at the bottom of the small head", uneven,
          V{ { 0, 0, 1280, 1024 }, { 1280, 0, 1024, 718 } },
          "2304x718+0+0" },
        { "30 px at the bottom of one head", even,
          V{ { 0, 0, 1920, 1080 }, { 1920, 0, 1920, 1050 } },
          "3840x1050+0+0" },
        { "30 px on the edge between the heads: ignored", even,
          V{ { 0, 0, 1920, 1080 }, { 1950, 0, 1890, 1080 } },
          "3840x1080+0+0" },
        { "a strut of 1968 px from the left", even,
          V{ { 1920, 0, 0, 1080 }, { 1968, 0, 1872, 1080 } },
          "1872x1080+1968+0" },
        { "everything reserved", even,
          V{ { 1920, 0, 0, 1080 }, { 3840, 0, 0, 1080 } },
          "0x0+0+0" },
        { "two by two, nothing reserved: all four heads", quad,
          V{ { 0, 0, 1920, 1080 }, { 1920, 0, 1920, 1080 },
             { 0, 1080, 1920, 1080 }, { 1920, 1080, 1920, 1080 } },
          "3840x2160+0+0" },
        { "two by two, 30 px at the bottom of a lower head", quad,
          V{ { 0, 0, 1920, 1080 }, { 1920, 0, 1920, 1080 },
             { 0, 1080, 1920, 1050 }, { 1920, 1080, 1920, 1080 } },
          "3840x2130+0+0" },
        { "two by two, 30 px on top of a lower head: ignored", quad,
          V{ { 0, 0, 1920, 1080 }, { 1920, 0, 1920, 1080 },
             { 0, 1110, 1920, 1050 }, { 1920, 1080, 1920, 1080 } },
          "3840x2160+0+0" },
    };
    for (const _t &t : tests) {
        const Rect r = t.heads.workArea(t.free_parts);
        snprintf(buf, sizeof(buf), "%dx%d+%d+%d", r.width, r.height, r.x, r.y);
        failed += check(i++, t.what, buf, t.truth);
    }

    printf("done.\n");
    return failed;
}

int main() {

    int failed = 0;
    failed += test_headsFromMonitors();
    failed += test_assignFromMonitors();
    failed += test_assignFromOutputs();
    failed += test_set();
    failed += test_lookups();
    failed += test_strutBand();
    failed += test_workArea();

    return failed ? 1 : 0;
}

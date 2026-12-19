// HeadsX11.cc for Fluxbox Window Manager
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

#include "HeadsX11.hh"

#ifdef XINERAMA
extern  "C" {
#include <X11/extensions/Xinerama.h>
}
#endif // XINERAMA

#ifdef HAVE_RANDR
#include <X11/extensions/Xrandr.h>
#endif // HAVE_RANDR

namespace {

#ifdef HAVE_RANDR
// @return true if the server speaks RandR major.minor or later
bool randrVersion(Display *disp, int want_major, int want_minor) {
    int event_base, error_base, major = 0, minor = 0;
    return XRRQueryExtension(disp, &event_base, &error_base) &&
           XRRQueryVersion(disp, &major, &minor) &&
           (major > want_major || (major == want_major && minor >= want_minor));
}
#endif // HAVE_RANDR

void queryXinerama(Display *disp, Heads::Info &info) {
#ifdef XINERAMA
    int number = 0;
    XineramaScreenInfo *si = XineramaQueryScreens(disp, &number);
    if (!si) {
        // number == 0: Xinerama is not (or no longer) active
        info.xinerama_failed = number != 0;
        return;
    }
    for (int i = 0; i < number; i++) {
        Heads::Head head = { { si[i].x_org, si[i].y_org, si[i].width, si[i].height },
                             FbTk::StringSeq(), false };
        info.xinerama.push_back(head);
    }
    XFree(si);
#else
    (void)disp;
    (void)info;
#endif // XINERAMA
}

#ifdef HAVE_RANDR_MONITORS
std::string atomName(Display *disp, Atom atom) {
    std::string name;
    char *s = atom != None ? XGetAtomName(disp, atom) : 0;
    if (s) {
        name = s;
        XFree(s);
    }
    return name;
}
#endif // HAVE_RANDR_MONITORS

// The RandR 1.5 monitors in the server's order: the primary first, then
// the ones from xrandr --setmonitor, then one per active crtc.
void queryMonitors(Display *disp, Window root, Heads::Info &info) {
#ifdef HAVE_RANDR_MONITORS
    if (!randrVersion(disp, 1, 5)) {
        return;
    }

    // only the active ones, like the server's own Xinerama: monitors
    // without an area would shift the numbers of the heads after them
    int n = 0;
    XRRMonitorInfo *mi = XRRGetMonitors(disp, root, True, &n);
    if (!mi) {
        return;
    }

    XRRScreenResources *res = 0;
    for (int i = 0; i < n; ++i) {
        Heads::Monitor m;
        m.name = atomName(disp, mi[i].name);
        m.rect = { mi[i].x, mi[i].y, mi[i].width, mi[i].height };
        m.primary = mi[i].primary;
        if (mi[i].noutput > 0 && !res) {
            res = XRRGetScreenResourcesCurrent(disp, root);
        }
        for (int o = 0; res && o < mi[i].noutput; ++o) {
            XRROutputInfo *oi = XRRGetOutputInfo(disp, res, mi[i].outputs[o]);
            if (oi) {
                m.outputs.push_back(std::string(oi->name, oi->nameLen));
                XRRFreeOutputInfo(oi);
            }
        }
        info.monitors.push_back(m);
    }
    if (res) {
        XRRFreeScreenResources(res);
    }
    XRRFreeMonitors(mi);
#else
    (void)disp;
    (void)root;
    (void)info;
#endif // HAVE_RANDR_MONITORS
}

// The outputs showing something, with the rectangles of their crtcs.
void queryOutputs(Display *disp, Window root, Heads::Info &info) {
#ifdef HAVE_RANDR
    // RandR 1.3 or later: a 1.2 server knows only GetScreenResources,
    // which probes the hardware on every call (and every RandR event
    // leads here). Without names the heads still go by their numbers.
    if (!randrVersion(disp, 1, 3)) {
        return;
    }

    XRRScreenResources *res = XRRGetScreenResourcesCurrent(disp, root);
    if (!res) {
        return;
    }
    // None if no output is primary; one round trip, no probing
    const RROutput primary = XRRGetOutputPrimary(disp, root);

    for (int o = 0; o < res->noutput; ++o) {
        XRROutputInfo *oi = XRRGetOutputInfo(disp, res, res->outputs[o]);
        if (!oi) {
            continue;
        }
        XRRCrtcInfo *ci = 0;
        // "unknown" counts as shown: VNC servers and virtual GPUs can't
        // tell, but their active crtc shows something
        if (oi->connection != RR_Disconnected && oi->crtc != None) {
            ci = XRRGetCrtcInfo(disp, res, oi->crtc);
        }
        if (ci && ci->mode != None && ci->width > 0 && ci->height > 0) {
            Heads::Output output = { std::string(oi->name, oi->nameLen),
                                     { ci->x, ci->y,
                                       static_cast<int>(ci->width),
                                       static_cast<int>(ci->height) },
                                     res->outputs[o] == primary };
            info.outputs.push_back(output);
        }
        if (ci) {
            XRRFreeCrtcInfo(ci);
        }
        XRRFreeOutputInfo(oi);
    }
    XRRFreeScreenResources(res);
#else
    (void)disp;
    (void)root;
    (void)info;
#endif // HAVE_RANDR
}

} // anonymous namespace

namespace HeadsX11 {

Heads::Info query(Display *disp, Window root,
                    int root_width, int root_height) {
    Heads::Info info;
    info.root_width = root_width;
    info.root_height = root_height;
    info.xinerama_failed = false;

    queryXinerama(disp, info);
    queryMonitors(disp, root, info);

    // the outputs are only needed to name Xinerama heads the monitor
    // list doesn't name: before RandR 1.5, or when the two lists changed
    // between the queries (the next event re-reads both)
    std::vector<Heads::Head> probe = info.xinerama;
    if (!probe.empty() && !Heads::assignMonitorNames(probe, info.monitors)) {
        queryOutputs(disp, root, info);
    }
    return info;
}

void pointer(Display *disp, Window root, int &x, int &y) {
    union { int i; unsigned int ui; Window w; } ignore;
    x = y = 0;
    XQueryPointer(disp, root, &ignore.w, &ignore.w, &x, &y,
                  &ignore.i, &ignore.i, &ignore.ui);
}

} // namespace HeadsX11

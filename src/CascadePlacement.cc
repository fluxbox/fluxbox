// CascadePlacement.cc
// Copyright (c) 2006 Fluxbox Team (fluxgen at fluxbox dot org)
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
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.  IN NO EVENT SHALL
// THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
// FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER
// DEALINGS IN THE SOFTWARE.

#include "CascadePlacement.hh"

#include "Window.hh"
#include "Screen.hh"

CascadePlacement::Cascade &CascadePlacement::cascadeFor(const BScreen &screen,
                                                         int head) {

    if (static_cast<size_t>(head) >= m_cascades.size()) {
        m_cascades.resize(head + 1); // the new ones match no head yet
    }

    const FbTk::Geometry::Rect now = {
        screen.getHeadX(head), screen.getHeadY(head),
        screen.getHeadWidth(head), screen.getHeadHeight(head)
    };

    Cascade &cascade = m_cascades[head];
    const FbTk::Geometry::Rect &before = cascade.head;
    if (before.x != now.x || before.y != now.y ||
        before.width != now.width || before.height != now.height) {
        cascade.head = now;
        cascade.next.x = static_cast<int>(screen.maxLeft(head));
        cascade.next.y = static_cast<int>(screen.maxTop(head));
    }
    return cascade;
}

bool CascadePlacement::placeWindow(const FluxboxWindow &win, int head,
                                   int &place_x, int &place_y) {

    int head_left = (signed) win.screen().maxLeft(head);
    int head_right = (signed) win.screen().maxRight(head);
    int head_top = (signed) win.screen().maxTop(head);
    int head_bot = (signed) win.screen().maxBottom(head);

    FbTk::Geometry::Point &next = cascadeFor(win.screen(), head).next;

    if (next.x > ((head_left + head_right) / 2)) {
        next.x = head_left;
    }
    if (next.y > ((head_top + head_bot) / 2)) {
        next.y = head_top;
    }

    place_x = next.x;
    place_y = next.y;

    // just one borderwidth, so they can share a borderwidth (looks better)
    int titlebar_height = 
        win.titlebarHeight() + win.fbWindow().borderWidth();
    if (titlebar_height < 4) // make sure it is not insignificant
        titlebar_height = 32;

    next.x += titlebar_height;
    next.y += titlebar_height;

    return true;
}


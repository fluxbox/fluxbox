// Heads.cc for Fluxbox Window Manager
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
#include "HeadSelector.hh"

#include "FbTk/RectangleUtil.hh"
#include "FbTk/StringUtil.hh"

namespace {

// the server lists a monitor with get_active = False even without an area
bool hasArea(const Heads::Monitor &m) {
    return m.rect.width > 0 && m.rect.height > 0;
}

// a monitor made from a crtc is named after its output: name it once
FbTk::StringSeq namesOf(const Heads::Monitor &m) {
    FbTk::StringSeq names;
    if (!m.name.empty()) {
        FbTk::insertUnique(names, m.name);
    }
    for (const std::string &output : m.outputs) {
        if (!output.empty()) {
            FbTk::insertUnique(names, output);
        }
    }
    return names;
}

long squareDistance(int x1, int y1, int x2, int y2) {
    const long dx = x2 - x1;
    const long dy = y2 - y1;
    return dx * dx + dy * dy;
}

// every head goes by its number, also without RandR names; numbers
// first, the first exact match wins
std::vector<HeadSelector::HeadName> nameList(const Heads &heads) {
    std::vector<HeadSelector::HeadName> names;
    for (int h = 1; h <= heads.count(); ++h) {
        names.push_back({FbTk::StringUtil::number2String(h), h});
    }
    for (int h = 1; h <= heads.count(); ++h) {
        for (const std::string &name : heads.names(h)) {
            names.push_back({name, h});
        }
    }
    return names;
}

} // anonymous namespace

int Heads::Head::x() const {
    return rect.x;
}

int Heads::Head::y() const {
    return rect.y;
}

int Heads::Head::width() const {
    return rect.width;
}

int Heads::Head::height() const {
    return rect.height;
}

bool Heads::Head::operator==(const Head &o) const {
    return FbTk::RectangleUtil::equalRectangles(rect, o.rect) &&
           names == o.names && primary == o.primary;
}

bool Heads::Head::operator!=(const Head &o) const {
    return !(*this == o);
}

Heads::Heads() :
    m_source(ROOT),
    m_root_width(0),
    m_root_height(0) {
}

bool Heads::set(const Info &info) {
    if (info.xinerama_failed && m_source == XINERAMA) {
        return false;
    }

    m_root_width = info.root_width;
    m_root_height = info.root_height;

    std::vector<Head> heads;
    Source source = ROOT;

    if (!info.xinerama.empty()) {
        heads = info.xinerama;
        for (Head &head : heads) {
            head.names.clear();
            head.primary = false;
        }
        if (!assignMonitorNames(heads, info.monitors)) {
            assignOutputNames(heads, info.outputs);
        }
        source = XINERAMA;
    } else {
        heads = headsFromMonitors(info.monitors);
        if (!heads.empty()) {
            source = RANDR;
        }
    }

    if (heads.empty()) {
        Head root = { { 0, 0, m_root_width, m_root_height }, FbTk::StringSeq(), false };
        heads.push_back(root);
    }

    m_source = source;
    m_heads = heads;
    return true;
}

Heads::Source Heads::source() const {
    return m_source;
}

int Heads::count() const {
    return m_heads.size();
}

const std::vector<Heads::Head> &Heads::list() const {
    return m_heads;
}

int Heads::valid(int head) const {
    return (head >= 1 && head <= count()) ? head : 0;
}

int Heads::x(int head) const {
    head = valid(head);
    return head ? m_heads[head - 1].x() : 0;
}

int Heads::y(int head) const {
    head = valid(head);
    return head ? m_heads[head - 1].y() : 0;
}

int Heads::width(int head) const {
    head = valid(head);
    return head ? m_heads[head - 1].width() : m_root_width;
}

int Heads::height(int head) const {
    head = valid(head);
    return head ? m_heads[head - 1].height() : m_root_height;
}

int Heads::at(int px, int py) const {
    for (size_t i = 0; i < m_heads.size(); ++i) {
        if (FbTk::RectangleUtil::insideRectangle(m_heads[i], px, py)) {
            return i + 1;
        }
    }
    return 0;
}

int Heads::of(int rx, int ry, int rwidth, int rheight) const {
    const FbTk::RectangleUtil::Rect r = { rx, ry, rwidth, rheight };
    int cx, cy;
    FbTk::RectangleUtil::center(r, cx, cy);

    int head = at(cx, cy);
    if (head != 0) {
        return head;
    }

    // the center is on no head: take the head whose center is nearest
    long dist = -1;
    for (size_t i = 0; i < m_heads.size(); ++i) {
        int hx, hy;
        FbTk::RectangleUtil::center(m_heads[i].rect, hx, hy);
        const long d = squareDistance(cx, cy, hx, hy);
        if (dist == -1 || d < dist) {
            head = i + 1;
            dist = d;
        }
    }
    return head;
}

bool Heads::area(const EdgeHeads &edge_heads,
                 FbTk::RectangleUtil::Rect &rect) const {
    const int heads[] = { edge_heads.top, edge_heads.bottom,
                          edge_heads.left, edge_heads.right };
    for (int h : heads) {
        if (!valid(h)) {
            return false;
        }
    }

    rect.x = x(edge_heads.left);
    rect.y = y(edge_heads.top);
    rect.width = x(edge_heads.right) + width(edge_heads.right) - rect.x;
    rect.height = y(edge_heads.bottom) + height(edge_heads.bottom) - rect.y;
    if (rect.width > 0 && rect.height > 0) {
        return true;
    }

    // The edges don't make a box, e.g. "left" is right of "right": the
    // client numbers the heads differently than fluxbox does (seen with
    // mpv --fs-screen=all when the primary monitor is not the top left
    // one). Take the box around the given heads instead.
    std::vector<FbTk::RectangleUtil::Rect> rects;
    for (int h : heads) {
        rects.push_back(m_heads[h - 1].rect);
    }
    rect = FbTk::RectangleUtil::boundingRectangle(rects);
    return rect.width > 0 && rect.height > 0;
}

int Heads::headOfIndex(int index, Numbering numbering) const {
    (void)numbering; // XINERAMA is the only one
    return index + 1;
}

int Heads::indexOfHead(int head, Numbering numbering) const {
    (void)numbering;
    return head - 1;
}

bool Heads::edgeHeadsOf(const FbTk::RectangleUtil::Rect &rect,
                        EdgeHeads &edge_heads) const {
    edge_heads = EdgeHeads{ 0, 0, 0, 0 };
    for (int h = 1; h <= count(); ++h) {
        const FbTk::RectangleUtil::Rect &hr = m_heads[h - 1].rect;
        if (!FbTk::RectangleUtil::overlapRectangles(
                hr.x, hr.y, hr.width, hr.height,
                rect.x, rect.y, rect.width, rect.height)) {
            continue;
        }
        if (!edge_heads.top && hr.y == rect.y) {
            edge_heads.top = h;
        }
        if (!edge_heads.bottom && hr.y + hr.height == rect.y + rect.height) {
            edge_heads.bottom = h;
        }
        if (!edge_heads.left && hr.x == rect.x) {
            edge_heads.left = h;
        }
        if (!edge_heads.right && hr.x + hr.width == rect.x + rect.width) {
            edge_heads.right = h;
        }
    }
    return edge_heads.top && edge_heads.bottom &&
           edge_heads.left && edge_heads.right;
}

const FbTk::StringSeq &Heads::names(int head) const {
    static const FbTk::StringSeq none;
    head = valid(head);
    return head ? m_heads[head - 1].names : none;
}

int Heads::primary() const {
    for (size_t i = 0; i < m_heads.size(); ++i) {
        if (m_heads[i].primary) {
            return i + 1;
        }
    }
    return 0;
}

int Heads::resolve(const std::string &value, int fallback) const {
    if (HeadSelector::isPrimary(value)) {
        return primary() ? primary() : 1;
    }
    return HeadSelector::resolve(value, nameList(*this), fallback);
}

bool Heads::isMissing(const std::string &value) const {
    if (HeadSelector::isPrimary(value)) {
        return false;
    }
    return HeadSelector::isMissing(value, nameList(*this));
}

bool Heads::operator==(const Heads &o) const {
    return m_source == o.m_source && m_heads == o.m_heads;
}

bool Heads::operator!=(const Heads &o) const {
    return !(*this == o);
}

std::vector<Heads::Head> Heads::headsFromMonitors(const std::vector<Monitor> &monitors) {
    std::vector<Head> heads;
    for (const Monitor &m : monitors) {
        if (!hasArea(m)) {
            continue;
        }
        Head head = { m.rect, namesOf(m), m.primary };
        heads.push_back(head);
    }
    return heads;
}

bool Heads::assignMonitorNames(std::vector<Head> &heads,
                               const std::vector<Monitor> &monitors) {
    const std::vector<Head> named = headsFromMonitors(monitors);
    if (named.size() != heads.size()) {
        return false;
    }
    for (size_t i = 0; i < heads.size(); ++i) {
        if (!FbTk::RectangleUtil::equalRectangles(named[i].rect,
                                                  heads[i].rect)) {
            return false;
        }
    }
    for (size_t i = 0; i < heads.size(); ++i) {
        heads[i].names = named[i].names;
        heads[i].primary = named[i].primary;
    }
    return true;
}

void Heads::assignOutputNames(std::vector<Head> &heads,
                              const std::vector<Output> &outputs) {
    for (const Output &o : outputs) {
        if (o.name.empty()) {
            continue;
        }
        bool found = false;
        for (Head &h : heads) {
            if (FbTk::RectangleUtil::equalRectangles(h.rect, o.rect)) {
                FbTk::insertUnique(h.names, o.name);
                h.primary = h.primary || o.primary;
                found = true;
            }
        }
        if (found) {
            continue;
        }
        int cx, cy;
        FbTk::RectangleUtil::center(o.rect, cx, cy);
        for (Head &h : heads) {
            if (FbTk::RectangleUtil::insideRectangle(h, cx, cy)) {
                FbTk::insertUnique(h.names, o.name);
                h.primary = h.primary || o.primary;
                break;
            }
        }
    }
}

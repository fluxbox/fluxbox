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

#include "FbTk/Geometry.hh"
#include "FbTk/StringUtil.hh"

#include <algorithm>

using FbTk::Geometry::Point;
using FbTk::Geometry::Rect;
using FbTk::Geometry::boundingRectangle;
using FbTk::Geometry::center;
using FbTk::Geometry::equalRectangles;
using FbTk::Geometry::hasArea;
using FbTk::Geometry::insideRectangle;
using FbTk::Geometry::intersection;
using FbTk::Geometry::largestFreeRectangle;
using FbTk::Geometry::overlapRectangles;
using FbTk::Geometry::squareDistance;

namespace {

// a monitor made from a crtc is named after its output: name it once
FbTk::StringSeq headNamesOf(const Heads::Monitor &m) {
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
    return equalRectangles(rect, o.rect) &&
           names == o.names && primary == o.primary;
}

bool Heads::Head::operator!=(const Head &o) const {
    return !(*this == o);
}

Heads::Heads() :
    m_source(FROM_ROOT),
    m_root_width(0),
    m_root_height(0) {
}

bool Heads::set(const Info &info) {
    if (info.xinerama_failed && m_source == FROM_XINERAMA) {
        return false;
    }

    m_root_width = info.root_width;
    m_root_height = info.root_height;

    std::vector<Head> heads;
    Source source = FROM_ROOT;

    if (!info.xinerama.empty()) {
        heads = info.xinerama;
        for (Head &head : heads) {
            head.names.clear();
            head.primary = false;
        }
        if (!assignFromMonitors(heads, info.monitors)) {
            assignFromOutputs(heads, info.outputs);
        }
        source = FROM_XINERAMA;
    } else {
        heads = headsFromMonitors(info.monitors);
        if (!heads.empty()) {
            source = FROM_RANDR;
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

FbTk::Geometry::Rect Heads::rect(int head) const {
    head = valid(head);
    if (head) {
        return m_heads[head - 1].rect;
    }
    const FbTk::Geometry::Rect root = { 0, 0, m_root_width, m_root_height };
    return root;
}

Rect Heads::beyond(int head, Side side) const {
    const Rect h = rect(head);
    switch (side) {
    case Side::LEFT:
        return Rect{ 0, h.y, h.x, h.height };
    case Side::RIGHT:
        return Rect{ h.x + h.width, h.y,
                     m_root_width - (h.x + h.width), h.height };
    case Side::TOP:
        return Rect{ h.x, 0, h.width, h.y };
    default: // Side::BOTTOM
        return Rect{ h.x, h.y + h.height,
                     h.width, m_root_height - (h.y + h.height) };
    }
}

Heads::StrutBand Heads::strutBand(int head, Side side, int depth) const {
    // the strip along that side of the head
    Rect s = rect(head);
    const bool upright = side == Side::LEFT || side == Side::RIGHT;
    if (side == Side::RIGHT) {
        s.x += s.width - depth;
    } else if (side == Side::BOTTOM) {
        s.y += s.height - depth;
    }
    (upright ? s.width : s.height) = depth;

    StrutBand best = { side, Rect{ 0, 0, 0, 0 } };
    if (!hasArea(s)) {
        return best;
    }

    const int right = s.x + s.width;
    const int bottom = s.y + s.height;
    int best_depth = 0;

    // its own side, then its two ends
    const Side from[] = { side, upright ? Side::TOP : Side::LEFT,
                          upright ? Side::BOTTOM : Side::RIGHT };
    for (Side f : from) {
        // the way from the edge of the screen to the strip, and both
        Rect way = s, band = s;
        int band_depth = 0;
        switch (f) {
        case Side::LEFT:
            way.x = band.x = 0;
            way.width = s.x;
            band_depth = band.width = right;
            break;
        case Side::RIGHT:
            way.x = right;
            way.width = m_root_width - right;
            band_depth = band.width = m_root_width - s.x;
            break;
        case Side::TOP:
            way.y = band.y = 0;
            way.height = s.y;
            band_depth = band.height = bottom;
            break;
        case Side::BOTTOM:
            way.y = bottom;
            way.height = m_root_height - bottom;
            band_depth = band.height = m_root_height - s.y;
            break;
        }

        bool blocked = false;
        for (const Head &h : m_heads) {
            blocked = blocked || hasArea(intersection(way, h.rect));
        }
        if (blocked) {
            continue;
        }
        if (f == side) {
            return StrutBand{ f, band };
        }
        if (best_depth == 0 || band_depth < best_depth) {
            best = StrutBand{ f, band };
            best_depth = band_depth;
        }
    }
    return best;
}

Rect Heads::workArea(const std::vector<Rect> &free_parts) const {
    const size_t n = std::min(m_heads.size(), free_parts.size());

    // is there free space on a head beyond this side?
    auto freeBeyond = [&](size_t head, Side side) {
        const Rect strip = beyond(static_cast<int>(head) + 1, side);
        for (size_t i = 0; i < n; ++i) {
            if (hasArea(free_parts[i]) &&
                hasArea(intersection(strip, m_heads[i].rect))) {
                return true;
            }
        }
        return false;
    };

    std::vector<Rect> regions, parts;
    for (size_t i = 0; i < n; ++i) {
        const Rect &h = m_heads[i].rect;
        const Rect &f = free_parts[i];
        int left = f.x, right = f.x + f.width;
        int top = f.y, bottom = f.y + f.height;
        // a head without free space has none to give back
        if (hasArea(f)) {
            if (freeBeyond(i, Side::LEFT)) {
                left = h.x;
            }
            if (freeBeyond(i, Side::RIGHT)) {
                right = h.x + h.width;
            }
            if (freeBeyond(i, Side::TOP)) {
                top = h.y;
            }
            if (freeBeyond(i, Side::BOTTOM)) {
                bottom = h.y + h.height;
            }
        }
        regions.push_back(h);
        parts.push_back(Rect{ left, top, right - left, bottom - top });
    }
    return largestFreeRectangle(regions, parts);
}

int Heads::at(int px, int py) const {
    for (size_t i = 0; i < m_heads.size(); ++i) {
        if (insideRectangle(m_heads[i], px, py)) {
            return i + 1;
        }
    }
    return 0;
}

int Heads::of(const Rect &r) const {
    const Point c = center(r);

    int head = at(c.x, c.y);
    if (head != 0) {
        return head;
    }

    // the center is on no head: take the head whose center is nearest
    long long dist = -1;
    for (size_t i = 0; i < m_heads.size(); ++i) {
        const long long d = squareDistance(c, center(m_heads[i].rect));
        if (dist == -1 || d < dist) {
            head = i + 1;
            dist = d;
        }
    }
    return head;
}

bool Heads::area(const EdgeHeads &edge_heads, Rect &rect) const {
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
    if (hasArea(rect)) {
        return true;
    }

    // The edges don't make a box, e.g. "left" is right of "right": the
    // client numbers the heads differently than fluxbox does (seen with
    // mpv --fs-screen=all when the primary monitor is not the top left
    // one). Take the box around the given heads instead.
    std::vector<Rect> rects;
    for (int h : heads) {
        rects.push_back(m_heads[h - 1].rect);
    }
    rect = boundingRectangle(rects);
    return hasArea(rect);
}

int Heads::headOfIndex(int index, Numbering numbering) const {
    (void)numbering; // XINERAMA_ORDER is the only one
    return index + 1;
}

int Heads::indexOfHead(int head, Numbering numbering) const {
    (void)numbering;
    return head - 1;
}

bool Heads::edgeHeadsOf(const Rect &rect, EdgeHeads &edge_heads) const {
    edge_heads = EdgeHeads{ 0, 0, 0, 0 };
    for (int h = 1; h <= count(); ++h) {
        const Rect &hr = m_heads[h - 1].rect;
        if (!overlapRectangles(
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
        // the server lists a monitor with get_active = False even
        // without an area
        if (!hasArea(m.rect)) {
            continue;
        }
        Head head = { m.rect, headNamesOf(m), m.primary };
        heads.push_back(head);
    }
    return heads;
}

bool Heads::assignFromMonitors(std::vector<Head> &heads,
                               const std::vector<Monitor> &monitors) {
    const std::vector<Head> named = headsFromMonitors(monitors);
    if (named.size() != heads.size()) {
        return false;
    }
    for (size_t i = 0; i < heads.size(); ++i) {
        if (!equalRectangles(named[i].rect, heads[i].rect)) {
            return false;
        }
    }
    for (size_t i = 0; i < heads.size(); ++i) {
        heads[i].names = named[i].names;
        heads[i].primary = named[i].primary;
    }
    return true;
}

void Heads::assignFromOutputs(std::vector<Head> &heads,
                              const std::vector<Output> &outputs) {
    for (const Output &o : outputs) {
        if (o.name.empty()) {
            continue;
        }
        bool found = false;
        for (Head &h : heads) {
            if (equalRectangles(h.rect, o.rect)) {
                FbTk::insertUnique(h.names, o.name);
                h.primary = h.primary || o.primary;
                found = true;
            }
        }
        if (found) {
            continue;
        }
        const Point c = center(o.rect);
        for (Head &h : heads) {
            if (insideRectangle(h, c.x, c.y)) {
                FbTk::insertUnique(h.names, o.name);
                h.primary = h.primary || o.primary;
                break;
            }
        }
    }
}

// HeadArea.cc for Fluxbox Window Manager
// Copyright (c) 2004 - 2006 Mathieu De Zutter (mathieu at dezutter dot org)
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

#include "HeadArea.hh"
#include "Strut.hh"

#include <algorithm>
#include <tuple>

using FbTk::Geometry::Rect;
using FbTk::Geometry::equalRectangles;
using FbTk::Geometry::hasArea;
using FbTk::Geometry::intersection;
using FbTk::Geometry::largestFreePart;

HeadArea::~HeadArea() {
}

HeadArea::HeadArea() : m_available_workspace_area(new Strut(0,0,0,0,0)) {
}

Strut *HeadArea::requestStrut(int head, const EdgeStrips &strips, Strut *next) {
    Strut *str = new Strut(head, strips, next);
    m_strutlist.push_back(str);
    return str;
}

bool HeadArea::clearStrut(Strut *str) {
    if (str == 0)
        return true;
    // find strut and erase it
    std::list<Strut *>::iterator pos = std::find(m_strutlist.begin(),
                                                 m_strutlist.end(),
                                                 str);
    if (pos == m_strutlist.end())
        return false;

    m_strutlist.erase(pos);
    delete str;
    return true;
}

/// helper class for for_each in HeadArea::updateAvailableWorkspaceArea()
namespace {
class MaxArea {
public:
    MaxArea(Strut &max_area):m_available_workspace_area(max_area) { }
    void operator ()(const Strut *str) {
        static int left, right, bottom, top;
        left = std::max(m_available_workspace_area.left(), str->left());
        right = std::max(m_available_workspace_area.right(), str->right());
        bottom = std::max(m_available_workspace_area.bottom(), str->bottom());
        top = std::max(m_available_workspace_area.top(), str->top());
        m_available_workspace_area = Strut(0, left, right, top, bottom);
    }
private:
    Strut &m_available_workspace_area;
};

} // end anonymous namespace

bool HeadArea::updateAvailableWorkspaceArea(const Rect &head) {

    std::vector<Rect> strips;
    for (const Strut *str : m_strutlist) {
        const EdgeStrips &s = str->strips();
        for (const Rect *strip : { &s.left, &s.right, &s.top, &s.bottom }) {
            const Rect r = intersection(*strip, head);
            if (hasArea(r)) {
                strips.push_back(r);
            }
        }
    }
    // the order of the requests doesn't matter, and equal strips count once
    std::sort(strips.begin(), strips.end(), [](const Rect &a, const Rect &b) {
        return std::tie(a.x, a.y, a.width, a.height) <
               std::tie(b.x, b.y, b.width, b.height);
    });
    auto equal = [](const Rect &a, const Rect &b) {
        return equalRectangles(a, b);
    };
    strips.erase(std::unique(strips.begin(), strips.end(), equal), strips.end());

    const bool strips_changed = strips.size() != m_strips.size() ||
        !std::equal(strips.begin(), strips.end(), m_strips.begin(), equal);
    m_strips.swap(strips);

    // clear old area
    Strut oldarea = *(m_available_workspace_area.get());
    m_available_workspace_area.reset(new Strut(0, 0, 0, 0, 0));

    const Rect area = largestFreePart(head, m_strips);
    if (hasArea(area)) {
        m_available_workspace_area.reset(new Strut(0,
            area.x - head.x,
            head.x + head.width - (area.x + area.width),
            area.y - head.y,
            head.y + head.height - (area.y + area.height)));
    } else {
        // nothing is free: find max of left, right, top and bottom
        std::for_each(m_strutlist.begin(),
                 m_strutlist.end(),
                 MaxArea(*m_available_workspace_area.get()));
    }

    // only notify if something changed. A window maximized in one direction
    // can depend on a strip that leaves the free area as it is
    return strips_changed || !(oldarea == *(m_available_workspace_area.get()));
}


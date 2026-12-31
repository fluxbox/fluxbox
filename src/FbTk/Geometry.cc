// Geometry.cc for FbTk - Fluxbox Toolkit
// Copyright (c) 2026 Mathias Gumz (akira at fluxbox dot org)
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

#include "Geometry.hh"

#include <algorithm>

namespace FbTk {
namespace Geometry {

bool insideRectangle(int x, int y, int width, int height, int px, int py) {

    return
        px >= x &&
        px < (x + width) &&
        py >= y &&
        py < (y + height);
}

Rect intersection(const Rect &a, const Rect &b) {

    // the overlap region, if any, spans from the larger left/top edge to
    // the smaller right/bottom edge; x + width is one past the last
    // column, so rectangles that only share an edge don't overlap
    const int left = std::max(a.x, b.x);
    const int top = std::max(a.y, b.y);
    const int right = std::min(a.x + a.width, b.x + b.width);
    const int bottom = std::min(a.y + a.height, b.y + b.height);
    if (right <= left || bottom <= top) {
        return Rect{ 0, 0, 0, 0 };
    }
    return Rect{ left, top, right - left, bottom - top };
}

bool overlapRectangles(
        int ax, int ay, int awidth, int aheight,
        int bx, int by, int bwidth, int bheight) {

    const Rect r = intersection(Rect{ ax, ay, awidth, aheight },
                                Rect{ bx, by, bwidth, bheight });
    return r.width > 0;
}

int overlapArea(
        int ax, int ay, int awidth, int aheight,
        int bx, int by, int bwidth, int bheight) {

    const Rect r = intersection(Rect{ ax, ay, awidth, aheight },
                                Rect{ bx, by, bwidth, bheight });
    return r.width * r.height;
}

namespace {

// edges, right/bottom exclusive
struct Box {
    int l, t, r, b;

    bool contains(int px, int py) const {
        return insideRectangle(l, t, r - l, b - t, px, py);
    }
};

} // end anonymous namespace

/* All region and free-part edges cut the plane into a grid of cells; each
 * cell is either wholly free or wholly not. With a handful of regions (heads)
 * the grid is tiny, so try every block of cells, with prefix sums making each
 * check O(1). Ties keep the top-left-most block.
 */
Rect largestFreeRectangle(const std::vector<Rect> &regions,
                          const std::vector<Rect> &free_parts) {

    const size_t n = std::min(regions.size(), free_parts.size());
    std::vector<Box> region(n), avail(n);
    std::vector<int> xs, ys;

    for (size_t k = 0; k < n; ++k) {
        const Rect &rr = regions[k], &fr = free_parts[k];
        region[k] = Box{ rr.x, rr.y, rr.x + rr.width, rr.y + rr.height };
        // a free part never reaches beyond its region
        avail[k] = Box{ std::max(region[k].l, fr.x),
                        std::max(region[k].t, fr.y),
                        std::min(region[k].r, fr.x + fr.width),
                        std::min(region[k].b, fr.y + fr.height) };

        const Box *bs[] = { &region[k], &avail[k] };
        for (const Box *b : bs) {
            xs.push_back(b->l); xs.push_back(b->r);
            ys.push_back(b->t); ys.push_back(b->b);
        }
    }

    std::sort(xs.begin(), xs.end());
    xs.erase(std::unique(xs.begin(), xs.end()), xs.end());
    std::sort(ys.begin(), ys.end());
    ys.erase(std::unique(ys.begin(), ys.end()), ys.end());

    Rect best = { 0, 0, 0, 0 };
    if (xs.size() < 2 || ys.size() < 2) {
        return best;
    }

    const size_t nx = xs.size() - 1, ny = ys.size() - 1;
    const size_t stride = nx + 1;

    // blocked[(j+1)*stride + (i+1)]: number of non-free cells in [0,i]x[0,j]
    std::vector<int> blocked(stride * (ny + 1), 0);
    for (size_t j = 0; j < ny; ++j) {
        for (size_t i = 0; i < nx; ++i) {
            // the cell's top-left corner stands for the whole cell
            const int x = xs[i], y = ys[j];
            bool in_avail = false, reserved = false;
            for (size_t k = 0; k < n; ++k) {
                if (avail[k].contains(x, y)) {
                    in_avail = true;
                } else if (region[k].contains(x, y)) {
                    reserved = true;
                }
            }
            const int cell_blocked = (in_avail && !reserved) ? 0 : 1;
            blocked[(j + 1)*stride + (i + 1)] =
                cell_blocked +
                blocked[j*stride + (i + 1)] +
                blocked[(j + 1)*stride + i] -
                blocked[j*stride + i];
        }
    }

    long best_area = 0;
    for (size_t j1 = 0; j1 < ny; ++j1) {
        for (size_t i1 = 0; i1 < nx; ++i1) {
            for (size_t j2 = j1; j2 < ny; ++j2) {
                for (size_t i2 = i1; i2 < nx; ++i2) {
                    const int nblocked =
                        blocked[(j2 + 1)*stride + (i2 + 1)] -
                        blocked[j1*stride + (i2 + 1)] -
                        blocked[(j2 + 1)*stride + i1] +
                        blocked[j1*stride + i1];
                    if (nblocked) {
                        break; // a wider block keeps the blocked cell
                    }
                    const int w = xs[i2 + 1] - xs[i1], h = ys[j2 + 1] - ys[j1];
                    if (long(w) * h > best_area) {
                        best_area = long(w) * h;
                        best = Rect{ xs[i1], ys[j1], w, h };
                    }
                }
            }
        }
    }

    return best;
}

Rect largestFreePart(const Rect &area, const std::vector<Rect> &obstacles) {

    // the area is a region that is free as a whole, an obstacle one that
    // has no free part
    std::vector<Rect> regions(1, area), free_parts(1, area);
    for (const Rect &o : obstacles) {
        const Rect r = intersection(o, area);
        if (hasArea(r)) {
            regions.push_back(r);
            free_parts.push_back(Rect{ r.x, r.y, 0, 0 });
        }
    }
    return largestFreeRectangle(regions, free_parts);
}

Rect freeRows(const Rect &area, int x, int width,
              const std::vector<Rect> &obstacles) {

    const Rect column = intersection(area, Rect{ x, area.y, width, area.height });
    if (!hasArea(column)) {
        return column;
    }

    std::vector<Rect> blocked;
    for (const Rect &o : obstacles) {
        const Rect r = intersection(o, column);
        if (hasArea(r)) {
            blocked.push_back(r);
        }
    }
    // the end of the area closes the last run
    blocked.push_back(Rect{ column.x, column.y + column.height, column.width, 0 });
    std::sort(blocked.begin(), blocked.end(),
              [](const Rect &a, const Rect &b) { return a.y < b.y; });

    Rect best = { 0, 0, 0, 0 };
    int top = column.y;     // the first row not known to be blocked
    for (const Rect &b : blocked) {
        if (b.y - top > best.height) {
            best = Rect{ column.x, top, column.width, b.y - top };
        }
        top = std::max(top, b.y + b.height);
    }
    return best;
}

Rect freeColumns(const Rect &area, int y, int height,
                 const std::vector<Rect> &obstacles) {

    auto turned = [](const Rect &r) {
        return Rect{ r.y, r.x, r.height, r.width };
    };
    std::vector<Rect> turned_obstacles;
    for (const Rect &o : obstacles) {
        turned_obstacles.push_back(turned(o));
    }
    return turned(freeRows(turned(area), y, height, turned_obstacles));
}

Rect gridCell(const Rect &area, unsigned int rows, unsigned int cols,
              unsigned int row, unsigned int col) {

    Rect cell = { 0, 0, 0, 0 };
    if (rows == 0 || cols == 0) {
        return cell;
    }

    const int w = area.width / static_cast<int>(cols);
    const int h = area.height / static_cast<int>(rows);
    cell.x = area.x + static_cast<int>(col) * w;
    cell.y = area.y + static_cast<int>(row) * h;
    cell.width = w;
    cell.height = h;

    // the last column and the last row get the rest of the division
    if (col + 1 >= cols) {
        cell.width = area.x + area.width - cell.x;
    }
    if (row + 1 >= rows) {
        cell.height = area.y + area.height - cell.y;
    }
    return cell;
}

Rect boundingRectangle(const std::vector<Rect> &rects) {

    if (rects.empty()) {
        return Rect{ 0, 0, 0, 0 };
    }

    int x1 = rects[0].x, y1 = rects[0].y;
    int x2 = rects[0].x + rects[0].width, y2 = rects[0].y + rects[0].height;
    for (size_t i = 1; i < rects.size(); ++i) {
        const Rect &r = rects[i];
        x1 = std::min(x1, r.x);
        y1 = std::min(y1, r.y);
        x2 = std::max(x2, r.x + r.width);
        y2 = std::max(y2, r.y + r.height);
    }

    return Rect{ x1, y1, x2 - x1, y2 - y1 };
}

bool equalRectangles(const Rect &a, const Rect &b) {
    return a.x == b.x && a.y == b.y &&
           a.width == b.width && a.height == b.height;
}

bool hasArea(const Rect &r) {
    return r.width > 0 && r.height > 0;
}

Point center(const Rect &r) {
    return Point{ r.x + r.width / 2, r.y + r.height / 2 };
}

const Vec2 Vec2::zero = { 0, 0 };

Vec2 operator-(const Point &a, const Point &b) {
    return Vec2{ a.x - b.x, a.y - b.y };
}

Point operator+(const Point &p, const Vec2 &v) {
    return Point{ p.x + v.x, p.y + v.y };
}

Point operator-(const Point &p, const Vec2 &v) {
    return Point{ p.x - v.x, p.y - v.y };
}

Vec2 operator-(const Vec2 &v) {
    return Vec2{ -v.x, -v.y };
}

bool operator==(const Vec2 &a, const Vec2 &b) {
    return a.x == b.x && a.y == b.y;
}

bool operator!=(const Vec2 &a, const Vec2 &b) {
    return !(a == b);
}

bool operator==(const Size &a, const Size &b) {
    return a.width == b.width && a.height == b.height;
}

bool operator!=(const Size &a, const Size &b) {
    return !(a == b);
}

Size size(const Rect &r) {
    const Size result = { r.width, r.height };
    return result;
}

long long squareLength(const Vec2 &v) {
    const long long x = v.x;
    const long long y = v.y;
    return x * x + y * y;
}

long long cross(const Vec2 &a, const Vec2 &b) {
    return static_cast<long long>(a.x) * b.y - static_cast<long long>(a.y) * b.x;
}

long long squareDistance(const Point &a, const Point &b) {
    return squareLength(b - a);
}

Size fitSize(const Size &box, const Size &s, bool grow) {

    if (box.width <= 0 || box.height <= 0 || s.width <= 0 || s.height <= 0) {
        return s;
    }

    const bool fits = s.width <= box.width && s.height <= box.height;
    if (fits && !grow) {
        return s;
    }

    // compare the aspect ratios: width / height against the box's
    const long long wide = static_cast<long long>(s.width) * box.height;
    const long long tall = static_cast<long long>(s.height) * box.width;
    if (wide >= tall) {
        return Size{ box.width, std::max(static_cast<int>(tall / s.width), 1) };
    }
    return Size{ std::max(static_cast<int>(wide / s.height), 1), box.height };
}

Rect centered(const Rect &area, const Size &s) {
    const Point c = center(area);
    return Rect{ c.x - s.width / 2, c.y - s.height / 2, s.width, s.height };
}

} // namespace Geometry
} // namespace FbTk

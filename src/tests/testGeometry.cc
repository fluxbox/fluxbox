#include "FbTk/Geometry.hh"

#include <cstdio>

struct Rect {

    int x() const { return m_x; }
    int y() const { return m_y; }
    int width() const { return m_width; }
    int height() const { return m_height; }

    int m_x, m_y, m_width, m_height;
};




int test_insideRectangle() {

    printf("testing FbTk::Geometry::insideRectangle()\n");

    struct _t {
        struct Rect rect;
        int x;
        int y;
        int truth;
    };

    const _t tests[] = {
        { { 0, 0, 10, 10 },  0,  0, true },  // top left corner
        { { 0, 0, 10, 10 },  9,  9, true },  // bottom right corner
        { { 0, 0, 10, 10 }, 10,  5, false }, // one past the right edge
        { { 0, 0, 10, 10 },  5, 10, false }, // one past the bottom edge
        { { 5, 5, 10, 10 },  4,  5, false }, // moved, left of it
        { { 5, 5, 10, 10 }, 14, 14, true },  // moved, bottom right corner
        { { 0, 0,  0,  0 },  0,  0, false }  // empty
    };

    int failed = 0;
    for (unsigned int i = 0; i < sizeof(tests)/sizeof(_t); ++i) {
        const _t& t = tests[i];
        int result = FbTk::Geometry::insideRectangle(t.rect, t.x, t.y);

        printf("  %u: is (%02d|%02d) inside [%d %d]-[%d %d]: %s, %s\n",
                i,
                t.x, t.y,
                t.rect.x(), t.rect.y(),
                t.rect.x() + t.rect.width(),
                t.rect.y() + t.rect.height(),
                result ? "yes" : "no", result == t.truth ? "ok" : "failed");
        if (result != t.truth) {
            ++failed;
        }
    }

    printf("done.\n");

    return failed;
}

int test_insideBorder() {

    printf("testing FbTk::Geometry::insideBorder()\n");

    struct _t {
        struct Rect rect;
        int x;
        int y;
        int bw;
        int truth;
    };

    // as with an X window, the border lies outside width and height:
    // { 0, 0, 10, 10 } with border 2 covers [0, 14), its inside is [2, 12)
    _t tests[] = {
        { { 0, 0, 10, 10 },  0,  0, 2, false }, // on the (outer) edge
        { { 0, 0, 10, 10 },  1,  1, 2, false }, // on the (inner) edge
        { { 0, 0, 10, 10 },  2,  2, 2, true },  // first pixel inside
        { { 0, 0, 10, 10 },  5,  5, 2, true },  // really inside
        { { 0, 0, 10, 10 }, 11, 11, 2, true },  // last pixel inside
        { { 0, 0, 10, 10 }, 12,  5, 2, false }, // on the right border
        { { 0, 0, 10, 10 },  5, 12, 2, false }, // on the bottom border
        { { 5, 5, 10, 10 },  6,  6, 1, true },  // moved, first pixel inside
        { { 5, 5, 10, 10 }, 16,  6, 1, false }, // moved, on the right border
        { { 0, 0, 10, 10 }, -5,  0, 2, false }, // somewhere outside
        { { 0, 0, 10, 10 }, 20, 20, 2, false }  // outside for sure
    };

    int failed = 0;
    for (unsigned int i = 0; i < sizeof(tests)/sizeof(_t); ++i) {
        const _t& t = tests[i];
        int result = FbTk::Geometry::insideBorder<Rect>(t.rect, t.x, t.y, t.bw);

        printf("  %u: is (%02d|%02d) inside [%d %d]-[%d %d] with border %d: %s, %s\n",
                i,
                t.x, t.y,
                t.rect.x(), t.rect.y(),
                t.rect.x() + (int)t.rect.width(),
                t.rect.y() + (int)t.rect.height(),
                t.bw,
                result ? "yes" : "no", result == t.truth ? "ok" : "failed");
        if (result != t.truth) {
            ++failed;
        }
    }

    printf("done.\n");

    return failed;
}

int test_overlapRectangles() {

    printf("testing FbTk::Geometry::overlapRectangles()\n");

    struct _t {
        struct Rect a;
        struct Rect b;
        int truth;
    };

    struct _test {
        bool operator()(const Rect& a, const Rect& b, int truth, unsigned int i) {

            int result = FbTk::Geometry::overlapRectangles(a, b);

            printf("  %u: [%2d %2d]-[%2d %2d] %s [%2d %2d]-[%2d %2d]: %s\n",
                    i,
                    a.x(), a.y(),
                    a.x() + (int)a.width(),
                    a.y() + (int)a.height(),
                    result ? "overlaps" : "does not overlap",
                    b.x(), b.y(),
                    b.x() + (int)b.width(),
                    b.y() + (int)b.height(),
                    result == truth ? "ok" : "failed");
            return result == truth;
        }
    };

    const _t tests[] = {

        { { 0, 0, 8, 8 }, {  0, 0, 8, 8 }, true  }, // b equals a
        { { 0, 0, 8, 8 }, {  3, 3, 3, 3 }, true  }, // b completely inside a
        { { 0, 0, 8, 8 }, {  4, 4, 8, 8 }, true  }, // b overlaps a in one corner
        { { 0, 0, 8, 8 }, {  4,-1, 2, 9 }, true  }, // b overlaps a in the middle

        { { 0, 0, 8, 8 }, { -8, 0, 5, 8 }, false }, // b completely left from a
        { { 0, 0, 8, 8 }, {  9, 0, 5, 8 }, false }, // b completely right from a
        { { 0, 0, 8, 8 }, {  0,-9, 5, 8 }, false }, // b completely down below a
        { { 0, 0, 8, 8 }, {  0, 9, 5, 8 }, false }, // b completely up above a
        { { 0, 0, 8, 8 }, {  8, 0, 5, 8 }, false }, // b touches a's right edge
        { { 0, 0, 8, 8 }, {  0, 8, 5, 8 }, false }, // b touches a's bottom edge
        { { 0, 0, 8, 8 }, {  3, 3, 0, 3 }, false }, // b is empty, inside a
    };



    _test test;
    int failed = 0;
    for (unsigned int i = 0; i < sizeof(tests)/sizeof(_t); ++i) {
        if (!test(tests[i].a, tests[i].b, tests[i].truth, i)) {
            ++failed;
        }
        if (!test(tests[i].b, tests[i].a, tests[i].truth, i)) {
            ++failed;
        }
    }

    printf("done.\n");

    return failed;
}


int test_overlapArea() {

    printf("testing FbTk::Geometry::overlapArea()\n");

    struct _t {
        struct Rect a;
        struct Rect b;
        int truth;
    };

    const _t tests[] = {
        { { 0, 0, 8, 8 }, {  0, 0, 8, 8 }, 64 }, // b equals a
        { { 0, 0, 8, 8 }, {  3, 3, 3, 3 },  9 }, // b completely inside a
        { { 0, 0, 8, 8 }, {  4, 4, 8, 8 }, 16 }, // b overlaps a in one corner
        { { 0, 0, 8, 8 }, {  4,-1, 2, 9 }, 16 }, // b overlaps a in the middle
        { { 0, 0, 8, 8 }, { -8, 0, 5, 8 },  0 }, // b completely left from a
        { { 0, 0, 8, 8 }, {  8, 0, 5, 8 },  0 }, // b touches a's right edge
        { { 0, 0, 8, 8 }, {  0, 8, 5, 8 },  0 }, // b touches a's bottom edge
        { { 0, 0, 8, 8 }, { 20,20, 5, 5 },  0 }, // b far off, both axes
        { { 0, 0, 8, 8 }, {  3, 3, 0, 3 },  0 }, // b is empty, inside a
    };

    int failed = 0;
    for (unsigned int i = 0; i < sizeof(tests)/sizeof(_t); ++i) {
        const _t& t = tests[i];
        const int ab = FbTk::Geometry::overlapArea(t.a, t.b);
        const int ba = FbTk::Geometry::overlapArea(t.b, t.a);
        const bool ok = ab == t.truth && ba == t.truth;

        printf("  %u: [%2d %2d]-[%2d %2d] and [%2d %2d]-[%2d %2d] overlap by %d|%d: %s\n",
                i,
                t.a.x(), t.a.y(),
                t.a.x() + t.a.width(),
                t.a.y() + t.a.height(),
                t.b.x(), t.b.y(),
                t.b.x() + t.b.width(),
                t.b.y() + t.b.height(),
                ab, ba, ok ? "ok" : "failed");
        if (!ok) {
            ++failed;
        }
    }

    printf("done.\n");

    return failed;
}


int test_intersection() {

    printf("testing FbTk::Geometry::intersection()\n");

    typedef FbTk::Geometry::Rect R;

    struct _t {
        const char *what;
        R a;
        R b;
        R truth;
    };

    const _t tests[] = {
        { "equal",          { 0, 0, 8, 8 }, {  0, 0, 8, 8 }, { 0, 0, 8, 8 } },
        { "b inside a",     { 0, 0, 8, 8 }, {  3, 3, 3, 3 }, { 3, 3, 3, 3 } },
        { "one corner",     { 0, 0, 8, 8 }, {  4, 4, 8, 8 }, { 4, 4, 4, 4 } },
        { "across",         { 0, 0, 8, 8 }, {  4,-1, 2, 9 }, { 4, 0, 2, 8 } },
        { "left of a",      { 0, 0, 8, 8 }, { -8, 0, 5, 8 }, { 0, 0, 0, 0 } },
        { "touches right",  { 0, 0, 8, 8 }, {  8, 0, 5, 8 }, { 0, 0, 0, 0 } },
        { "touches bottom", { 0, 0, 8, 8 }, {  0, 8, 5, 8 }, { 0, 0, 0, 0 } },
        { "b empty",        { 0, 0, 8, 8 }, {  3, 3, 0, 3 }, { 0, 0, 0, 0 } },
    };

    int failed = 0;
    for (unsigned int i = 0; i < sizeof(tests)/sizeof(_t); ++i) {
        const _t &t = tests[i];
        const R ab = FbTk::Geometry::intersection(t.a, t.b);
        const R ba = FbTk::Geometry::intersection(t.b, t.a);
        const bool ok =
            ab.x == t.truth.x && ab.y == t.truth.y &&
            ab.width == t.truth.width && ab.height == t.truth.height &&
            ba.x == ab.x && ba.y == ab.y &&
            ba.width == ab.width && ba.height == ab.height;
        printf("  %u: %s: %d,%d %dx%d: %s\n", i, t.what,
                ab.x, ab.y, ab.width, ab.height, ok ? "ok" : "failed");
        if (!ok) {
            ++failed;
        }
    }

    printf("done.\n");

    return failed;
}


int test_largestFreeRectangle() {

    printf("testing FbTk::Geometry::largestFreeRectangle()\n");

    typedef FbTk::Geometry::Rect R;
    typedef std::vector<R> V;

    struct _t {
        const char *what;
        V regions;
        V free_parts;
        R truth;
    };

    const _t tests[] = {
        { "no regions", V(), V(), { 0, 0, 0, 0 } },
        { "one head, no struts",
          V{ { 0, 0, 1920, 1080 } },
          V{ { 0, 0, 1920, 1080 } },
          { 0, 0, 1920, 1080 } },
        { "one head, left strut",
          V{ { 0, 0, 1920, 1080 } },
          V{ { 48, 0, 1872, 1080 } },
          { 48, 0, 1872, 1080 } },
        { "one head, all reserved",
          V{ { 0, 0, 1920, 1080 } },
          V{ { 0, 0, 0, 1080 } },
          { 0, 0, 0, 0 } },
        { "free part beyond its region is clamped",
          V{ { 0, 0, 100, 100 } },
          V{ { 0, 0, 200, 100 } },
          { 0, 0, 100, 100 } },
        { "two heads, no struts: spans both",
          V{ { 0, 0, 2560, 1440 }, { 2560, 0, 2560, 1440 } },
          V{ { 0, 0, 2560, 1440 }, { 2560, 0, 2560, 1440 } },
          { 0, 0, 5120, 1440 } },
        { "two heads, panel on the inner edge: the wider free head wins",
          V{ { 0, 0, 2560, 1440 }, { 2560, 0, 2560, 1440 } },
          V{ { 0, 0, 2560, 1440 }, { 2608, 0, 2512, 1440 } },
          { 0, 0, 2560, 1440 } },
        { "two heads, bottom panel on both: still spans both",
          V{ { 0, 0, 2560, 1440 }, { 2560, 0, 2560, 1440 } },
          V{ { 0, 0, 2560, 1410 }, { 2560, 0, 2560, 1410 } },
          { 0, 0, 5120, 1410 } },
        { "two heads, different heights: the wide strip wins",
          V{ { 0, 0, 1920, 1080 }, { 1920, 0, 2560, 1440 } },
          V{ { 0, 0, 1920, 1080 }, { 1920, 0, 2560, 1440 } },
          { 0, 0, 4480, 1080 } },
        { "cloned heads: one head's strut reserves for both",
          V{ { 0, 0, 1920, 1080 }, { 0, 0, 1920, 1080 } },
          V{ { 0, 0, 1920, 1080 }, { 0, 30, 1920, 1050 } },
          { 0, 30, 1920, 1050 } },
    };

    int failed = 0;
    for (unsigned int i = 0; i < sizeof(tests)/sizeof(_t); ++i) {
        const _t &t = tests[i];
        const R r = FbTk::Geometry::largestFreeRectangle(t.regions, t.free_parts);
        const bool ok = r.x == t.truth.x && r.y == t.truth.y &&
                        r.width == t.truth.width && r.height == t.truth.height;
        printf("  %u: %s: %d,%d %dx%d: %s\n", i, t.what,
                r.x, r.y, r.width, r.height, ok ? "ok" : "failed");
        if (!ok) {
            ++failed;
        }
    }

    printf("done.\n");

    return failed;
}


int test_freeParts() {

    printf("testing FbTk::Geometry::largestFreePart(), freeRows(), freeColumns()\n");

    using FbTk::Geometry::equalRectangles;
    using FbTk::Geometry::freeColumns;
    using FbTk::Geometry::freeRows;
    using FbTk::Geometry::largestFreePart;
    typedef FbTk::Geometry::Rect R;
    typedef std::vector<R> V;

    const R head = { 100, 50, 800, 600 };
    // 40 px from the left, short; 50 px at the bottom, short
    const R left = { 100, 150, 40, 101 };
    const R bottom = { 300, 600, 200, 50 };
    // a deep, thin strip across the whole head
    const R thin = { 100, 50, 800, 26 };

    struct _t {
        const char *what;
        R result;
        R truth;
    };

    const _t tests[] = {
        { "largest: no obstacles",
          largestFreePart(head, V()), head },
        { "largest: a short strip costs the whole edge",
          largestFreePart(head, V{ left }), { 140, 50, 760, 600 } },
        { "largest: a deep, thin strip costs only its thickness",
          largestFreePart(head, V{ thin }), { 100, 76, 800, 574 } },
        { "largest: an obstacle outside doesn't matter",
          largestFreePart(head, V{ { 0, 0, 100, 700 } }), head },
        { "largest: an obstacle reaching beyond the area",
          largestFreePart(head, V{ { 0, 0, 200, 700 } }), { 200, 50, 700, 600 } },
        { "largest: nothing free",
          largestFreePart(head, V{ { 0, 0, 2000, 2000 } }), { 0, 0, 0, 0 } },
        { "rows: beside the obstacles",
          freeRows(head, 550, 100, V{ left, bottom }), { 550, 50, 100, 600 } },
        { "rows: touching an obstacle",
          freeRows(head, 500, 100, V{ left, bottom }), { 500, 50, 100, 600 } },
        { "rows: one pixel above an obstacle",
          freeRows(head, 499, 100, V{ left, bottom }), { 499, 50, 100, 550 } },
        { "rows: the longer run is below",
          freeRows(head, 110, 100, V{ left, bottom }), { 110, 251, 100, 399 } },
        { "rows: partly outside of the area",
          freeRows(head, 850, 100, V{ bottom }), { 850, 50, 50, 600 } },
        { "rows: outside of the area",
          freeRows(head, 1000, 100, V()), { 0, 0, 0, 0 } },
        { "rows: overlapping obstacles",
          freeRows(head, 300, 10, V{ { 300, 50, 10, 300 }, { 300, 100, 10, 50 } }),
          { 300, 350, 10, 300 } },
        { "rows: nothing free",
          freeRows(head, 300, 10, V{ head }), { 0, 0, 0, 0 } },
        { "columns: above the obstacle",
          freeColumns(head, 60, 50, V{ left }), { 100, 60, 800, 50 } },
        { "columns: right of the obstacle",
          freeColumns(head, 160, 50, V{ left }), { 140, 160, 760, 50 } },
    };

    int failed = 0;
    for (unsigned int i = 0; i < sizeof(tests)/sizeof(_t); ++i) {
        const _t &t = tests[i];
        const R &r = t.result;
        const bool ok = equalRectangles(r, t.truth);
        printf("  %u: %s: %d,%d %dx%d: %s\n", i, t.what,
                r.x, r.y, r.width, r.height, ok ? "ok" : "failed");
        if (!ok) {
            ++failed;
        }
    }

    printf("done.\n");

    return failed;
}


int test_gridCell() {

    printf("testing FbTk::Geometry::gridCell()\n");

    typedef FbTk::Geometry::Rect R;

    struct _t {
        const char *what;
        R area;
        unsigned int rows, cols, row, col;
        R truth;
    };

    const _t tests[] = {
        { "1x1 is the area",
          { 10, 20, 1030, 766 }, 1, 1, 0, 0, { 10, 20, 1030, 766 } },
        { "2 columns, even: left",
          { 0, 0, 1030, 766 }, 1, 2, 0, 0, { 0, 0, 515, 766 } },
        { "2 columns, even: right",
          { 0, 0, 1030, 766 }, 1, 2, 0, 1, { 515, 0, 515, 766 } },
        { "3 columns: first",
          { 0, 0, 1030, 766 }, 1, 3, 0, 0, { 0, 0, 343, 766 } },
        { "3 columns: middle",
          { 0, 0, 1030, 766 }, 1, 3, 0, 1, { 343, 0, 343, 766 } },
        { "3 columns: last gets the rest",
          { 0, 0, 1030, 766 }, 1, 3, 0, 2, { 686, 0, 344, 766 } },
        { "3 rows: last gets the rest",
          { 0, 0, 1030, 766 }, 3, 1, 2, 0, { 0, 510, 1030, 256 } },
        { "2x3, moved area: bottom right",
          { 100, 50, 1030, 766 }, 2, 3, 1, 2, { 786, 433, 344, 383 } },
        { "2x3, moved area: top middle",
          { 100, 50, 1030, 766 }, 2, 3, 0, 1, { 443, 50, 343, 383 } },
        { "more columns than pixels",
          { 0, 0, 2, 2 }, 1, 3, 0, 2, { 0, 0, 2, 2 } },
        { "no rows",
          { 0, 0, 1030, 766 }, 0, 3, 0, 0, { 0, 0, 0, 0 } },
        { "no columns",
          { 0, 0, 1030, 766 }, 3, 0, 0, 0, { 0, 0, 0, 0 } },
    };

    int failed = 0;
    for (unsigned int i = 0; i < sizeof(tests)/sizeof(_t); ++i) {
        const _t &t = tests[i];
        const R r = FbTk::Geometry::gridCell(t.area, t.rows, t.cols, t.row, t.col);
        const bool ok = r.x == t.truth.x && r.y == t.truth.y &&
                        r.width == t.truth.width && r.height == t.truth.height;
        printf("  %u: %s: %d,%d %dx%d: %s\n", i, t.what,
                r.x, r.y, r.width, r.height, ok ? "ok" : "failed");
        if (!ok) {
            ++failed;
        }
    }

    printf("done.\n");

    return failed;
}


int test_boundingRectangle() {

    printf("testing FbTk::Geometry::boundingRectangle()\n");

    typedef FbTk::Geometry::Rect R;
    typedef std::vector<R> V;

    struct _t {
        const char *what;
        V rects;
        R truth;
    };

    const _t tests[] = {
        { "nothing", V(), { 0, 0, 0, 0 } },
        { "one", V{ { 10, 20, 30, 40 } }, { 10, 20, 30, 40 } },
        { "two side by side", V{ { 0, 0, 2560, 1440 }, { 2560, 0, 2560, 1440 } },
          { 0, 0, 5120, 1440 } },
        { "same two, right one first", V{ { 2560, 0, 2560, 1440 }, { 0, 0, 2560, 1440 } },
          { 0, 0, 5120, 1440 } },
        { "different heights", V{ { 0, 0, 1920, 1080 }, { 1920, -200, 1080, 1920 } },
          { 0, -200, 3000, 1920 } },
        { "one inside the other", V{ { 0, 0, 100, 100 }, { 10, 10, 5, 5 } },
          { 0, 0, 100, 100 } },
    };

    int failed = 0;
    for (unsigned int i = 0; i < sizeof(tests)/sizeof(_t); ++i) {
        const _t &t = tests[i];
        const R r = FbTk::Geometry::boundingRectangle(t.rects);
        const bool ok = r.x == t.truth.x && r.y == t.truth.y &&
                        r.width == t.truth.width && r.height == t.truth.height;
        printf("  %u: %s: %d,%d %dx%d: %s\n", i, t.what,
                r.x, r.y, r.width, r.height, ok ? "ok" : "failed");
        if (!ok) {
            ++failed;
        }
    }

    printf("done.\n");

    return failed;
}

int test_equalRectangles() {

    printf("testing FbTk::Geometry::equalRectangles()\n");

    typedef FbTk::Geometry::Rect R;

    struct _t {
        const char *what;
        R a, b;
        bool truth;
    };

    const _t tests[] = {
        { "mirrored heads", { 0, 0, 2560, 1440 }, { 0, 0, 2560, 1440 }, true },
        { "side by side", { 0, 0, 2560, 1440 }, { 2560, 0, 2560, 1440 }, false },
        { "other y", { 0, 0, 2560, 1440 }, { 0, 1, 2560, 1440 }, false },
        { "other width", { 0, 0, 2560, 1440 }, { 0, 0, 1920, 1440 }, false },
        { "other height", { 0, 0, 2560, 1440 }, { 0, 0, 2560, 1080 }, false },
        { "empty", { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, true },
    };

    int failed = 0;
    for (unsigned int i = 0; i < sizeof(tests)/sizeof(_t); ++i) {
        const _t &t = tests[i];
        const bool r = FbTk::Geometry::equalRectangles(t.a, t.b);
        const bool ok = r == t.truth;
        printf("  %u: %s: %s\n", i, t.what, ok ? "ok" : "failed");
        if (!ok) {
            ++failed;
        }
    }

    printf("done.\n");

    return failed;
}

int test_center() {

    printf("testing FbTk::Geometry::center()\n");

    typedef FbTk::Geometry::Rect R;

    struct _t {
        const char *what;
        R r;
        int cx, cy;
    };

    const _t tests[] = {
        { "head at origin", { 0, 0, 2560, 1440 }, 1280, 720 },
        { "head right of it", { 2560, 0, 1920, 1080 }, 3520, 540 },
        { "negative position", { -1920, -100, 1920, 1080 }, -960, 440 },
        { "odd size rounds down", { 10, 20, 5, 3 }, 12, 21 },
        { "empty", { 7, 9, 0, 0 }, 7, 9 },
    };

    int failed = 0;
    for (unsigned int i = 0; i < sizeof(tests)/sizeof(_t); ++i) {
        const _t &t = tests[i];
        const FbTk::Geometry::Point c = FbTk::Geometry::center(t.r);
        const bool ok = c.x == t.cx && c.y == t.cy;
        printf("  %u: %s: %s\n", i, t.what, ok ? "ok" : "failed");
        if (!ok) {
            ++failed;
        }
    }

    printf("done.\n");

    return failed;
}


int test_squareDistance() {

    printf("testing FbTk::Geometry::squareDistance()\n");

    typedef FbTk::Geometry::Point P;

    struct _t {
        const char *what;
        P a, b;
        long long truth;
    };

    const _t tests[] = {
        { "same point", { 5, 7 }, { 5, 7 }, 0 },
        { "3-4-5", { 0, 0 }, { 3, 4 }, 25 },
        { "either order", { 3, 4 }, { 0, 0 }, 25 },
        { "negative coordinates", { -3, -4 }, { 0, 0 }, 25 },
        // 2 * 100000^2 doesn't fit into 32 bits
        { "beyond int", { 0, 0 }, { 100000, 100000 }, 20000000000LL },
    };

    int failed = 0;
    for (unsigned int i = 0; i < sizeof(tests)/sizeof(_t); ++i) {
        const _t &t = tests[i];
        const long long d = FbTk::Geometry::squareDistance(t.a, t.b);
        const bool ok = d == t.truth;
        printf("  %u: %s: %s\n", i, t.what, ok ? "ok" : "failed");
        if (!ok) {
            ++failed;
        }
    }

    printf("done.\n");

    return failed;
}


int test_vec2() {

    printf("testing FbTk::Geometry::Vec2\n");

    using FbTk::Geometry::Point;
    using FbTk::Geometry::Vec2;
    using FbTk::Geometry::squareLength;
    using FbTk::Geometry::cross;

    struct _t {
        const char *what;
        bool ok;
    };

    const Point a = { 10, 20 };
    const Point b = { 13, 16 };
    const Vec2 d = b - a;

    const _t tests[] = {
        { "point - point", d == Vec2{ 3, -4 } },
        { "point + (point - point)", (a + d).x == b.x && (a + d).y == b.y },
        { "point - (point - point)", (b - d).x == a.x && (b - d).y == a.y },
        { "negation", -d == Vec2{ -3, 4 } },
        { "zero is 0,0", Vec2::zero.x == 0 && Vec2::zero.y == 0 },
        { "zero", a - a == Vec2::zero },
        { "not equal", d != Vec2{ 3, 4 } },
        { "squareLength 3-4-5", squareLength(d) == 25 },
        // 2 * 100000^2 doesn't fit into 32 bits
        { "squareLength beyond int",
          squareLength(Vec2{ 100000, -100000 }) == 20000000000LL },
        // y grows downwards: (0, 1) points down, clockwise of (1, 0)
        { "cross clockwise", cross(Vec2{ 1, 0 }, Vec2{ 0, 1 }) == 1 },
        { "cross counterclockwise", cross(Vec2{ 1, 0 }, Vec2{ 0, -1 }) == -1 },
        { "cross same line", cross(Vec2{ 2, 3 }, Vec2{ -4, -6 }) == 0 },
        { "cross beyond int",
          cross(Vec2{ 100000, 0 }, Vec2{ 0, 100000 }) == 10000000000LL },
    };

    int failed = 0;
    for (unsigned int i = 0; i < sizeof(tests)/sizeof(_t); ++i) {
        const _t &t = tests[i];
        printf("  %u: %s: %s\n", i, t.what, t.ok ? "ok" : "failed");
        if (!t.ok) {
            ++failed;
        }
    }

    printf("done.\n");

    return failed;
}

int test_size() {

    printf("testing FbTk::Geometry::Size\n");

    using FbTk::Geometry::Size;
    using FbTk::Geometry::size;

    struct _t {
        const char *what;
        bool ok;
    };

    const FbTk::Geometry::Rect plain = { 5, 7, 30, 20 };
    // the file's Rect has accessors, like FbPixmap
    const Rect accessors = { 50, 70, 30, 20 };
    const Rect other = { 5, 7, 20, 30 };

    const _t tests[] = {
        { "of a plain Rect", size(plain) == Size{ 30, 20 } },
        { "of a type with width() and height()",
          size(accessors) == Size{ 30, 20 } },
        { "position doesn't count", size(plain) == size(accessors) },
        { "width and height don't swap", size(plain) != size(other) },
        { "not equal, width", Size{ 1, 2 } != Size{ 2, 2 } },
        { "not equal, height", Size{ 1, 2 } != Size{ 1, 1 } },
    };

    int failed = 0;
    for (unsigned int i = 0; i < sizeof(tests)/sizeof(_t); ++i) {
        const _t &t = tests[i];
        printf("  %u: %s: %s\n", i, t.what, t.ok ? "ok" : "failed");
        if (!t.ok) {
            ++failed;
        }
    }

    printf("done.\n");

    return failed;
}


int test_fitSize() {

    printf("testing FbTk::Geometry::fitSize()\n");

    using FbTk::Geometry::Size;

    struct _t {
        const char *what;
        Size box;
        Size size;
        bool grow;
        Size truth;
    };

    const _t tests[] = {
        { "smaller, no grow: kept", { 24, 24 }, { 6, 9 }, false, { 6, 9 } },
        { "smaller, grow: fills the height",
          { 24, 24 }, { 6, 9 }, true, { 16, 24 } },
        { "same size", { 24, 24 }, { 24, 24 }, false, { 24, 24 } },
        { "square into square, grow",
          { 20, 20 }, { 16, 16 }, true, { 20, 20 } },
        { "too tall: shrinks to the height",
          { 24, 24 }, { 12, 40 }, false, { 7, 24 } },
        { "too wide: shrinks to the width",
          { 20, 20 }, { 32, 16 }, false, { 20, 10 } },
        { "square into a wide box",
          { 40, 20 }, { 64, 64 }, false, { 20, 20 } },
        { "thin line keeps 1 pixel",
          { 20, 20 }, { 100, 1 }, false, { 20, 1 } },
        { "too wide by one pixel",
          { 24, 24 }, { 25, 24 }, false, { 24, 23 } },
        { "empty box: unchanged", { 0, 24 }, { 6, 9 }, true, { 6, 9 } },
        { "empty size: unchanged", { 24, 24 }, { 0, 9 }, true, { 0, 9 } },
    };

    int failed = 0;
    for (unsigned int i = 0; i < sizeof(tests)/sizeof(_t); ++i) {
        const _t &t = tests[i];
        const Size r = FbTk::Geometry::fitSize(t.box, t.size, t.grow);
        const bool ok = r == t.truth;
        printf("  %u: %s: %dx%d: %s\n", i, t.what,
                r.width, r.height, ok ? "ok" : "failed");
        if (!ok) {
            ++failed;
        }
    }

    printf("done.\n");

    return failed;
}


int test_centered() {

    printf("testing FbTk::Geometry::centered()\n");

    typedef FbTk::Geometry::Rect R;
    using FbTk::Geometry::Size;

    struct _t {
        const char *what;
        R area;
        Size size;
        R truth;
    };

    const _t tests[] = {
        { "smaller, odd height", { 0, 0, 24, 24 }, { 6, 9 }, { 9, 8, 6, 9 } },
        { "same size", { 5, 5, 24, 24 }, { 24, 24 }, { 5, 5, 24, 24 } },
        { "as high as the area", { 0, 0, 24, 24 }, { 7, 24 }, { 9, 0, 7, 24 } },
        { "as wide as the area", { 0, 0, 20, 20 }, { 20, 10 }, { 0, 5, 20, 10 } },
        { "area not at the origin",
          { 100, 50, 40, 20 }, { 20, 20 }, { 110, 50, 20, 20 } },
        { "larger than the area: sticks out on both sides",
          { 10, 10, 20, 20 }, { 30, 40 }, { 5, 0, 30, 40 } },
        { "empty size", { 0, 0, 24, 24 }, { 0, 0 }, { 12, 12, 0, 0 } },
    };

    int failed = 0;
    for (unsigned int i = 0; i < sizeof(tests)/sizeof(_t); ++i) {
        const _t &t = tests[i];
        const R r = FbTk::Geometry::centered(t.area, t.size);
        const bool ok = r.x == t.truth.x && r.y == t.truth.y &&
                        r.width == t.truth.width && r.height == t.truth.height;
        printf("  %u: %s: %d,%d %dx%d: %s\n", i, t.what,
                r.x, r.y, r.width, r.height, ok ? "ok" : "failed");
        if (!ok) {
            ++failed;
        }
    }

    printf("done.\n");

    return failed;
}


int main(int argc, char **argv) {

    int failed = 0;
    failed += test_insideRectangle();
    failed += test_insideBorder();
    failed += test_overlapRectangles();
    failed += test_overlapArea();
    failed += test_intersection();
    failed += test_largestFreeRectangle();
    failed += test_freeParts();
    failed += test_gridCell();
    failed += test_boundingRectangle();
    failed += test_equalRectangles();
    failed += test_center();
    failed += test_squareDistance();
    failed += test_vec2();
    failed += test_size();
    failed += test_fitSize();
    failed += test_centered();

    return failed ? 1 : 0;
}

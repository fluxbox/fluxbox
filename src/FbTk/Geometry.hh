#ifndef FBTK_GEOMETRY_HH
#define FBTK_GEOMETRY_HH

#include <vector>

namespace FbTk {
namespace Geometry {

bool insideRectangle(int x, int y, int width, int height, int px, int py);

/*
 * Determines if a point is inside a rectangle-like object.
 * @param rect A rectangle-like object that has accessors for x, y, width, and
 *        height.
 * @returns true if (px, py) is inside [x, x + width) x [y, y + height)
 */
template <typename RectangleLike>
bool insideRectangle(const RectangleLike& rect, int px, int py) {
    return insideRectangle(rect.x(), rect.y(),
                           static_cast<int>(rect.width()),
                           static_cast<int>(rect.height()),
                           px, py);
}

/*
 * Determines if a point is inside a rectangle-like object's border.
 * As with an X window, the border lies outside width and height: the
 * object covers [x, x + width + 2*border) and the area inside its
 * border is [x + border, x + border + width), likewise for y.
 * @param rect A rectangle-like object that has accessors for x, y, width, and
 *        height.
 * @param x
 * @param y
 * @param border The size of the border.
 * @returns true if point is inside the rectangle-like object's border.
*/

template <typename RectangleLike>
bool insideBorder(const RectangleLike& rect,
                  int x, int y,
                  int border) {
    const int w = static_cast<int>(rect.width());
    const int h = static_cast<int>(rect.height());
    return insideRectangle(rect.x() + border, rect.y() + border, w, h, x, y);
}



/*
 * Determines if rectangle 'a' overlaps rectangle 'b', i.e. if their
 * intersection() is not empty. An empty rectangle overlaps nothing.
 * @returns true if 'a' overlaps 'b'
 *
 *    outside              overlap situations
 *
 *  a----a            a----a         a--------a  b--------b
 *  |    | b----b     |  b-+--b      | b----b |  | a----a |
 *  a----a |    |     a--+-a  |      | |    | |  | |    | |
 *         b----b        b----b      | b----b |  | a----a |
 *                                   a--------a  b--------b
 *
 */

bool overlapRectangles(
        int ax, int ay, int awidth, int aheight,
        int bx, int by, int bwidth, int bheight);


/*
 * Determines if rectangle 'a' overlaps rectangle 'b'
 * @param a - rectangle a
 * @param b - rectangle b
 * @returns true if 'a' overlaps 'b'
 */
template <typename RectangleLikeA, typename RectangleLikeB>
bool overlapRectangles(const RectangleLikeA& a, const RectangleLikeB& b) {

    return overlapRectangles(
            a.x(), a.y(), a.width(), a.height(),
            b.x(), b.y(), b.width(), b.height());
}

/*
 * The area of the region where rectangle 'a' overlaps rectangle 'b', i.e.
 * of their intersection()
 * @returns the area, 0 if 'a' does not overlap 'b'
 */
int overlapArea(
        int ax, int ay, int awidth, int aheight,
        int bx, int by, int bwidth, int bheight);

/*
 * The area of the region where rectangle 'a' overlaps rectangle 'b'
 * @param a - rectangle a
 * @param b - rectangle b
 * @returns the area, 0 if 'a' does not overlap 'b'
 */
template <typename RectangleLikeA, typename RectangleLikeB>
int overlapArea(const RectangleLikeA& a, const RectangleLikeB& b) {

    return overlapArea(
            a.x(), a.y(), a.width(), a.height(),
            b.x(), b.y(), b.width(), b.height());
}

/// A position, e.g. the center of a rectangle.
struct Point {
    int x, y;
};

/// A displacement, e.g. an offset or how far the pointer moved: the
/// difference of two Points.
struct Vec2 {
    int x, y;

    /// The zero vector: no displacement.
    static const Vec2 zero;
};

/// The displacement from 'b' to 'a'.
Vec2 operator-(const Point &a, const Point &b);

/// 'p' moved by 'v'.
Point operator+(const Point &p, const Vec2 &v);

/// 'p' moved back by 'v'.
Point operator-(const Point &p, const Vec2 &v);

/// 'v' in the opposite direction.
Vec2 operator-(const Vec2 &v);

bool operator==(const Vec2 &a, const Vec2 &b);
bool operator!=(const Vec2 &a, const Vec2 &b);

/// A plain rectangle, for callers without a rectangle-like type of their own.
struct Rect {
    int x, y, width, height;
};

/// Width and height, e.g. of a Rect or a pixmap, without a position.
struct Size {
    int width, height;
};

bool operator==(const Size &a, const Size &b);
bool operator!=(const Size &a, const Size &b);

/// The size of 'r'.
Size size(const Rect &r);

/// The size of a type with width() and height(), e.g. FbPixmap.
template <typename SizeLike>
Size size(const SizeLike &s) {
    const Size result = {
        static_cast<int>(s.width()),
        static_cast<int>(s.height())
    };
    return result;
}

/*
 * The region where 'a' and 'b' overlap; overlapRectangles() and
 * overlapArea() are based on it. Right and bottom edges are exclusive, so
 * rectangles that only touch don't overlap.
 * @returns the region, or one with width == height == 0 if 'a' and 'b'
 *          don't overlap
 */
Rect intersection(const Rect &a, const Rect &b);

/*
 * The largest rectangle (by area) that is free in a set of regions, e.g.
 * the heads of a screen: it lies inside the free part of some region and
 * in no region's non-free part.
 * @param regions - the regions, e.g. head rectangles
 * @param free_parts - free_parts[i] is the free part of regions[i], e.g.
 *        the head minus its struts; clamped to regions[i]
 * @returns the rectangle, or one with width == height == 0 if nothing is free
 */
Rect largestFreeRectangle(const std::vector<Rect> &regions,
                          const std::vector<Rect> &free_parts);

/*
 * The largest rectangle (by area) inside 'area' that overlaps none of
 * 'obstacles', e.g. a head without what panels reserve on it.
 * @returns the rectangle, or one with width == height == 0 if nothing is free
 */
Rect largestFreePart(const Rect &area, const std::vector<Rect> &obstacles);

/*
 * The longest run of rows of 'area' that are free in all the columns
 * [x, x + width). Obstacles beside these columns don't matter.
 *
 *   area +-------------+
 *        |   :rrrr:    |   r = the result, o = obstacles
 *        |   :rrrr:    |
 *        |   : oooo    |
 *        |oo :    :    |
 *        +-------------+
 *
 * @returns the rows in these columns, clipped to 'area', or a rectangle with
 *          width == height == 0 if no row is free
 */
Rect freeRows(const Rect &area, int x, int width,
              const std::vector<Rect> &obstacles);

/*
 * freeRows() turned by 90 degrees: the longest run of columns of 'area' that
 * are free in all the rows [y, y + height).
 */
Rect freeColumns(const Rect &area, int y, int height,
                 const std::vector<Rect> &obstacles);

/*
 * One cell of 'area' split into rows x cols cells of the same size. The
 * division leaves a rest of up to cols - 1 pixels in width and rows - 1
 * in height; the cells of the last column and of the last row get it, so
 * the cells cover the area without gaps.
 * @param area - the rectangle to split
 * @param rows, cols - the number of rows and columns
 * @param row, col - the cell, counted from 0 at the top left
 * @returns the cell, or one with width == height == 0 if rows or cols is 0
 */
Rect gridCell(const Rect &area, unsigned int rows, unsigned int cols,
              unsigned int row, unsigned int col);

/*
 * The smallest rectangle containing all of 'rects', e.g. the area spanned
 * by several heads.
 * @returns the rectangle, or one with width == height == 0 if 'rects' is
 *          empty
 */
Rect boundingRectangle(const std::vector<Rect> &rects);

/*
 * Determines if rectangle 'a' equals rectangle 'b', e.g. two heads
 * showing mirrored monitors.
 * @returns true if x, y, width and height are equal
 */
bool equalRectangles(const Rect &a, const Rect &b);

/*
 * Determines if rectangle 'r' covers any pixel, e.g. a RandR monitor
 * that is listed although nothing shows it.
 * @returns true if width and height are both greater than 0
 */
bool hasArea(const Rect &r);

/*
 * The center of rectangle 'r', rounded towards its top left corner.
 */
Point center(const Rect &r);

/*
 * The square of the length of 'v', e.g. to compare distances without
 * taking a root. Wide enough for any displacement on an X screen.
 */
long long squareLength(const Vec2 &v);

/*
 * The cross product of 'a' and 'b': which side of 'a' 'b' points to, e.g.
 * whether a pixel lies left or right of a diagonal. In screen coordinates
 * (y grows downwards):
 *   positive - 'b' is clockwise of 'a'
 *   negative - 'b' is counterclockwise of 'a'
 *   0        - 'a' and 'b' lie on the same line
 */
long long cross(const Vec2 &a, const Vec2 &b);

/*
 * The square of the distance between 'a' and 'b', e.g. to find the nearest
 * of several centers without taking a root. Wide enough for any two points
 * on an X screen.
 */
long long squareDistance(const Point &a, const Point &b);

/*
 * The size 's' takes to fit into 'box' with its aspect ratio kept, e.g. an
 * icon scaled for the space reserved for it. A side never shrinks below 1.
 * @param box - the space to fit into
 * @param s - the size to fit; a larger one shrinks
 * @param grow - whether a smaller one grows to fill 'box', else it is kept
 * @returns the fitted size; 's' unchanged if 'box' or 's' is empty
 */
Size fitSize(const Size &box, const Size &s, bool grow);

/// A rectangle of size 's' which shares its center() with 'area'.
Rect centered(const Rect &area, const Size &s);

} // namespace Geometry
} // namespace FbTk


#endif // FBTK_GEOMETRY_HH

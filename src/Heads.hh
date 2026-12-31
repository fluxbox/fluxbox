// Heads.hh for Fluxbox Window Manager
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

#ifndef HEADS_HH
#define HEADS_HH

#include "FbTk/Geometry.hh"
#include "FbTk/StringSeq.hh"

#include <string>
#include <vector>

/**
 * The heads of a screen: the monitors windows, struts, toolbar and slit
 * are placed on, numbered from 1. Head 0, and any head that doesn't
 * exist, is the whole screen.
 *
 * HeadsX11 queries what the server offers (Xinerama, the RandR 1.5
 * monitors and, if the heads need names, the outputs) into a
 * Heads::Info. set() builds the heads from it: the Xinerama heads if
 * there are any, else one head per monitor, else one head, the whole
 * screen. On RandR 1.5 servers Xinerama answers from the same monitor
 * list, so a head has the same number either way.
 *
 * Works on plain data only.
 */
class Heads {
public:

    /// A head: its rectangle and the RandR names it goes by.
    struct Head {
        FbTk::Geometry::Rect rect;
        FbTk::StringSeq names; ///< RandR monitor and output names, may be empty
        bool primary;          ///< shows the RandR primary monitor

        int x() const;
        int y() const;
        int width() const;
        int height() const;

        bool operator==(const Head &o) const;
        bool operator!=(const Head &o) const;
    };

    /// A RandR 1.5 monitor, as XRRGetMonitors() reports it.
    struct Monitor {
        std::string name;        ///< e.g. "DP-2", or the name given to --setmonitor
        FbTk::Geometry::Rect rect;
        FbTk::StringSeq outputs; ///< names of the outputs showing it, may be empty
        bool primary;            ///< the primary monitor (xrandr --primary)
    };

    /// A RandR output that shows something, with the rectangle of its crtc.
    struct Output {
        std::string name;          ///< e.g. "DP-2"
        FbTk::Geometry::Rect rect; ///< of its crtc
        bool primary;              ///< the primary output (xrandr --primary)
    };

    /// What the display server says about the monitors of one screen: the
    /// candidate sources for the heads.
    struct Info {
        int root_width, root_height;
        bool xinerama_failed;          ///< the Xinerama query failed
        std::vector<Head> xinerama;    ///< empty without Xinerama
        std::vector<Monitor> monitors; ///< empty without RandR 1.5
        std::vector<Output> outputs;   ///< only needed to name Xinerama heads
                                       ///  without a matching monitor list
    };

    /**
     * The heads giving the four edges of an area, as
     * _NET_WM_FULLSCREEN_MONITORS names them: the top edge of head @a top,
     * the bottom edge of head @a bottom, the left edge of head @a left and
     * the right edge of head @a right.
     */
    struct EdgeHeads {
        int top, bottom, left, right;
    };

    enum Source { FROM_ROOT, FROM_XINERAMA, FROM_RANDR };

    /// in the order of _NET_WM_STRUT_PARTIAL
    enum class Side { LEFT, RIGHT, TOP, BOTTOM };

    Heads();

    /**
     * Take the heads from @a info.
     * @return false if @a info is not taken: Xinerama gave the heads
     *         so far, and its query failed this time (the next event will
     *         tell again)
     */
    bool set(const Info &info);

    Source source() const;
    /// @return number of heads, at least 1 once set
    int count() const;
    const std::vector<Head> &list() const;

    /// @return head if it exists, else 0: the whole screen
    int valid(int head) const;

    int x(int head) const;
    int y(int head) const;
    int width(int head) const;
    int height(int head) const;
    /// @return the rectangle of @a head, the whole screen for head 0
    ///         and for a head that doesn't exist
    FbTk::Geometry::Rect rect(int head) const;

    /// @return the head at a position, 0 if on none
    int at(int px, int py) const;
    /// @return the head holding the center of a rectangle, else the head
    ///         whose center is nearest to it
    int of(const FbTk::Geometry::Rect &r) const;

    /**
     * The strip between a side of @a head and the same edge of the whole
     * screen. A strut in root window coordinates has to cross it to get to
     * that side of the head.
     * @return the strip, without area if the head is at the screen's edge
     */
    FbTk::Geometry::Rect beyond(int head, Side side) const;

    /// a strut as _NET_WM_STRUT_PARTIAL describes it: from one edge of the
    /// whole screen up to the reserved strip
    struct StrutBand {
        Side from;                  ///< the edge of the screen
        FbTk::Geometry::Rect rect;  ///< in root window coordinates
    };

    /**
     * How to describe @a strip, reserved along a side of @a head, without
     * claiming space of another head.
     *
     * Usually the band starts behind that side. If another head is there,
     * the strip can still be reached from one of its two ends: the
     * shallower band is taken. A dead area no head shows doesn't matter.
     * From an end, the band also covers what is free of @a head between
     * that end and a short strip.
     * @param strip in root window coordinates
     * @return the band, without area if there are heads on all three ways
     */
    StrutBand strutBand(int head, Side side,
                        const FbTk::Geometry::Rect &strip) const;

    /**
     * The largest rectangle that is free and visible: it covers no dead
     * area between heads of different sizes and nothing reserved.
     *
     * Reserved space on an inner side is ignored as long as there is
     * free space on a head beyond it: a small gap between two heads would
     * otherwise cost a whole head.
     * @param free_parts what is left of each head, in the order of list()
     * @return the rectangle, without area if nothing is free
     */
    FbTk::Geometry::Rect workArea(
        const std::vector<FbTk::Geometry::Rect> &free_parts) const;

    /**
     * The area @a edge_heads span, into @a rect. If their edges don't make
     * a box (e.g. the left head is right of the right head), the box around
     * the four heads is used instead.
     * @return false if a head does not exist or the area is empty
     */
    bool area(const EdgeHeads &edge_heads,
              FbTk::Geometry::Rect &rect) const;

    /**
     * How clients number the heads with 0-based indices.
     * XINERAMA_ORDER: the Xinerama screen order, as _NET_WM_FULLSCREEN_MONITORS
     * defines it. Without the Xinerama extension fluxbox takes it from the
     * RandR monitor order, which is the same on RandR 1.5 servers, so it is
     * head - 1 either way.
     */
    enum class Numbering { XINERAMA_ORDER };

    /// @return the head with @a index in @a numbering; it may not exist
    int headOfIndex(int index,
                    Numbering numbering = Numbering::XINERAMA_ORDER) const;
    /// @return the index of @a head in @a numbering
    int indexOfHead(int head,
                    Numbering numbering = Numbering::XINERAMA_ORDER) const;

    /**
     * The opposite of area(): heads whose edges lie on the edges of
     * @a rect and that overlap it, so that area() of them gives @a rect
     * again. Used to keep a window spanning several heads on the same
     * monitors when the heads are renumbered.
     * @return false if no head lies on one of the edges
     */
    bool edgeHeadsOf(const FbTk::Geometry::Rect &rect,
                     EdgeHeads &edge_heads) const;

    /// @return the RandR names of a head; empty if it has none
    const FbTk::StringSeq &names(int head) const;
    /// @return the head showing the RandR primary monitor, 0 if none does
    int primary() const;

    /**
     * Resolve the value of an "onhead" resource: "all" or "0" for the
     * whole screen, "primary" for the primary head (head 1 without one),
     * else a head number or a RandR name, falling back to the next name
     * (see HeadSelector::resolve()).
     * @param fallback used for an empty value
     * @return 0 for the whole screen, else the head number
     */
    int resolve(const std::string &value, int fallback) const;
    /// @return true if the "onhead" value names a head that isn't there
    bool isMissing(const std::string &value) const;

    bool operator==(const Heads &o) const;
    bool operator!=(const Heads &o) const;

    /**
     * @return one head per monitor with an area, in the order given: the
     *         server's order, which its Xinerama reports as well. A head's
     *         names are the monitor's name, then its outputs' names, each once.
     */
    static std::vector<Head> headsFromMonitors(const std::vector<Monitor> &monitors);

    /**
     * Assign names and the primary flag of monitors to heads (from
     * Xinerama): head i takes them from the i-th monitor with an area. On
     * RandR 1.5 servers that is the monitor Xinerama screen i comes from,
     * also for mirrored monitors with the same rectangle.
     * @return false, leaving the heads alone, if the numbers or the
     *         rectangles of heads and monitors differ (one of them changed
     *         between the two queries, or the server is older)
     */
    static bool assignFromMonitors(std::vector<Head> &heads,
                                   const std::vector<Monitor> &monitors);

    /**
     * Assign names and the primary flag of outputs to heads, where there
     * is no monitor list: an output belongs to the heads with the same
     * rectangle as its crtc, or else to the head holding the crtc's center
     * (e.g. a monitor tiled from several outputs). A head showing the
     * primary output becomes primary.
     */
    static void assignFromOutputs(std::vector<Head> &heads,
                                  const std::vector<Output> &outputs);

private:
    Source m_source;
    std::vector<Head> m_heads;
    int m_root_width, m_root_height;
};

#endif // HEADS_HH

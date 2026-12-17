// HeadSelector.hh for Fluxbox Window Manager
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

#ifndef HEADSELECTOR_HH
#define HEADSELECTOR_HH

#include <string>
#include <vector>

// Resolves the value of an "onhead" resource (toolbar, slit) to a head.
namespace HeadSelector {

/// A name a head goes by: its number ("2") or a RandR name ("eDP-1").
/// A head has several names, so a head number appears more than once.
struct HeadName {
    std::string name; ///< e.g. "2" or "eDP-1"
    int head;         ///< 1-based head number
};

/**
 * Resolve an "onhead" value to a head number.
 *
 * @param value "all" or "0" for the whole screen, else a name of a head:
 *        its number or a RandR name; "primary" is up to the caller,
 *        see isPrimary()
 * @param names every name of every head, head numbers first
 * @param fallback the head to use for an empty value or without heads
 * @return 0 for the whole screen, else the 1-based head number
 *
 * A value that names no head falls back to the next name in natural
 * order, wrapping around at the end. Head numbers sort before RandR
 * names, so the wrap-around ends on head 1.
 */
int resolve(const std::string &value,
            const std::vector<HeadName> &names,
            int fallback);

/**
 * @return true if value names a head that isn't there, i.e. resolve()
 *         falls back to another head; false for an empty value, "all",
 *         "0", and a value some head goes by
 */
bool isMissing(const std::string &value, const std::vector<HeadName> &names);

/// @return true for the value "primary", in any case: the head showing
///         the RandR primary monitor
bool isPrimary(const std::string &value);

} // namespace HeadSelector

#endif // HEADSELECTOR_HH

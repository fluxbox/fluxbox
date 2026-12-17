// StringSeq.hh for FbTk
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

#ifndef FBTK_STRINGSEQ_HH
#define FBTK_STRINGSEQ_HH

#include <algorithm>
#include <string>
#include <vector>

namespace FbTk {

/// An ordered sequence of strings: pieces of split text, a command's
/// arguments, the tools a toolbar shows.
typedef std::vector<std::string> StringSeq;

/// Appends @a s to @a seq unless it is already in there.
/// @return true if @a s was appended
inline bool insertUnique(StringSeq &seq, const std::string &s) {
    if (std::find(seq.begin(), seq.end(), s) != seq.end()) {
        return false;
    }
    seq.push_back(s);
    return true;
}

} // namespace FbTk

#endif // FBTK_STRINGSEQ_HH

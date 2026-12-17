// HeadSelector.cc for Fluxbox Window Manager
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

#include "HeadSelector.hh"

#include "FbTk/StringUtil.hh"

namespace {

std::string trimmed(const std::string &value) {
    std::string v = value;
    FbTk::StringUtil::removeFirstWhitespace(v);
    FbTk::StringUtil::removeTrailingWhitespace(v);
    return v;
}

bool isAll(const std::string &v) {
    return v == "0" || FbTk::StringUtil::toLower(v) == "all";
}

} // anonymous namespace

namespace HeadSelector {

int resolve(const std::string &value,
            const std::vector<HeadName> &names,
            int fallback) {
    using FbTk::StringUtil::naturalCompare;

    const std::string v = trimmed(value);
    if (v.empty()) {
        return fallback;
    }

    if (isAll(v)) {
        return 0;
    }

    // the first exact match wins: head numbers come first in names, so
    // "2" stays head 2 even if a RandR monitor is named "2"
    const HeadName *next = nullptr, *lowest = nullptr;
    for (const HeadName &n : names) {
        if (n.name == v) {
            return n.head;
        }
        if (naturalCompare(n.name, v) > 0 &&
            (!next || naturalCompare(n.name, next->name) < 0)) {
            next = &n;
        }
        if (!lowest || naturalCompare(n.name, lowest->name) < 0) {
            lowest = &n;
        }
    }
    if (next) {
        return next->head;
    }
    return lowest ? lowest->head : fallback;
}

bool isMissing(const std::string &value, const std::vector<HeadName> &names) {
    const std::string v = trimmed(value);
    if (v.empty() || isAll(v)) {
        return false;
    }
    for (const HeadName &n : names) {
        if (n.name == v) {
            return false;
        }
    }
    return true;
}

bool isPrimary(const std::string &value) {
    return FbTk::StringUtil::toLower(trimmed(value)) == "primary";
}

} // namespace HeadSelector

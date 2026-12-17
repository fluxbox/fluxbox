// testHeadSelector.cc for Fluxbox Window Manager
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

#include <cstdio>
#include <string>
#include <vector>

typedef std::vector<HeadSelector::HeadName> Heads;

int test_resolve() {

    printf("testing HeadSelector::resolve()\n");

    // as BScreen::resolveHead() builds it: head numbers first
    const Heads none; // no Xinerama
    const Heads no_randr = { {"1", 1}, {"2", 2} };
    const Heads three = { {"1", 1}, {"2", 2}, {"3", 3},
                          {"eDP-1", 1}, {"DP-10", 2}, {"DP-2", 3} };
    const Heads mirrored = { {"1", 1}, {"2", 2},
                             {"eDP-1", 1}, {"HDMI-1", 1}, {"DP-1", 2} };
    const Heads only_edp = { {"1", 1}, {"eDP-1", 1} };
    // xrandr --setmonitor 2 ...: a monitor named "2" on head 1
    const Heads collision = { {"1", 1}, {"2", 2}, {"2", 1} };

    struct _t {
        const char *what;
        const char *value;
        const Heads *heads;
        int fallback;
        int truth;
    };

    _t tests[] = {
        { "empty is fallback",        "",       &three, 7, 7 },
        { "blank is fallback",        "  ",     &three, 7, 7 },
        { "all",                      "all",    &three, 7, 0 },
        { "all, trimmed",             " all\t", &three, 7, 0 },
        { "0",                        "0",      &three, 7, 0 },
        { "1",                        "1",      &three, 7, 1 },
        { "2",                        "2",      &three, 7, 2 },
        { "3",                        "3",      &three, 7, 3 },
        { "number without RandR",     "2",      &no_randr, 7, 2 },
        { "02 -> next is 2",          "02",     &three, 7, 2 },
        { "missing 9 -> DP-2",        "9",      &three, 7, 3 },
        { "missing 9, wraps to 1",    "9",      &no_randr, 7, 1 },
        { "huge number, wraps to 1",  "99999999999999999999", &no_randr, 0, 1 },
        { "number beats monitor 2",   "2",      &collision, 7, 2 },
        { "exact name",               "DP-2",   &three, 7, 3 },
        { "exact name, trimmed",      " eDP-1 ", &three, 7, 1 },
        { "missing DP-3 -> DP-10",    "DP-3",   &three, 7, 2 },
        { "missing DP-1 -> DP-2",     "DP-1",   &three, 7, 3 },
        { "missing DP-11 -> eDP-1",   "DP-11",  &three, 7, 1 },
        { "missing eDP-2, wraps to 1", "eDP-2", &three, 7, 1 },
        { "mirrored, second name",    "HDMI-1", &mirrored, 7, 1 },
        { "mirrored, missing DP-0",   "DP-0",   &mirrored, 7, 2 },
        { "only output wraps to 1",   "DP-1",   &only_edp, 7, 1 },
        { "name without RandR -> 1",  "eDP-1",  &no_randr, 0, 1 },
        { "no heads: fallback",       "2",      &none,  7, 7 },
        { "no heads: slit fallback",  "eDP-1",  &none,  0, 0 },
    };

    int failed = 0;
    for (unsigned int i = 0; i < sizeof(tests)/sizeof(_t); ++i) {
        const _t &t = tests[i];
        const int r = HeadSelector::resolve(t.value, *t.heads, t.fallback);
        const bool ok = r == t.truth;
        printf("  %u: %s: '%s' -> %d: %s\n", i, t.what, t.value, r, ok ? "ok" : "failed");
        if (!ok) {
            ++failed;
        }
    }

    printf("done.\n");
    return failed;
}

int test_isMissing() {

    printf("testing HeadSelector::isMissing()\n");

    const Heads none;
    const Heads two = { {"1", 1}, {"2", 2}, {"eDP-1", 1}, {"DP-2", 2} };

    struct _t {
        const char *value;
        const Heads *heads;
        bool truth;
    };

    _t tests[] = {
        { "",       &two,  false },
        { "  ",     &two,  false },
        { "all",    &two,  false },
        { "ALL",    &two,  false },
        { "0",      &two,  false },
        { "2",      &two,  false },
        { "DP-2",   &two,  false },
        { " DP-2 ", &two,  false },
        { "3",      &two,  true },
        { "02",     &two,  true },  // resolves to head 2, but by fallback
        { "HDMI-1", &two,  true },
        { "dp-2",   &two,  true },  // names are case sensitive
        { "1",      &none, true },
        { "all",    &none, false },
    };

    int failed = 0;
    for (unsigned int i = 0; i < sizeof(tests)/sizeof(_t); ++i) {
        const _t &t = tests[i];
        const bool r = HeadSelector::isMissing(t.value, *t.heads);
        const bool ok = r == t.truth;
        printf("  %u: '%s' -> %s: %s\n", i, t.value, r ? "missing" : "there",
               ok ? "ok" : "failed");
        if (!ok) {
            ++failed;
        }
    }

    printf("done.\n");
    return failed;
}

int main() {

    int failed = 0;
    failed += test_resolve();
    failed += test_isMissing();

    return failed ? 1 : 0;
}

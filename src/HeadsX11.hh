// HeadsX11.hh for Fluxbox Window Manager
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

#ifndef HEADSX11_HH
#define HEADSX11_HH

#include "Heads.hh"

#include <X11/Xlib.h>

// Asks the X server what Heads works with: Xinerama, RandR monitors and
// outputs, the pointer.
namespace HeadsX11 {

/// @return what Xinerama and RandR report for the screen of @a root
Heads::Info query(Display *disp, Window root,
                    int root_width, int root_height);

/// @return the pointer position on the screen of @a root
void pointer(Display *disp, Window root, int &x, int &y);

} // namespace HeadsX11

#endif // HEADSX11_HH

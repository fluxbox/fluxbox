// PngWriter.hh for the fluxbox tests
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

#ifndef PNGWRITER_HH
#define PNGWRITER_HH

#include <string>
#include <vector>

namespace PngWriter {

/*
 * Writes 'rgb' as an uncompressed PNG file, without libpng or zlib: what a
 * test renders can be looked at in any image viewer, and two runs compared
 * byte by byte (same pixels, same file).
 * @param rgb - width * height * 3 bytes: red, green, blue per pixel, rows
 *              from top to bottom
 * @returns false if the file can't be written or 'rgb' has the wrong size
 */
bool write(const std::string &path, unsigned int width, unsigned int height,
           const std::vector<unsigned char> &rgb);

} // namespace PngWriter

#endif // PNGWRITER_HH

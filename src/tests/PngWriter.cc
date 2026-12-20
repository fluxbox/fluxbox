// PngWriter.cc for the fluxbox tests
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

#include "PngWriter.hh"

#include <cstdio>
#include <stdint.h>

// A PNG file is a signature and chunks: IHDR (size, pixel format), IDAT
// (the pixels as a zlib stream) and IEND. Each chunk carries a CRC-32. The
// zlib stream here uses only "stored" deflate blocks, i.e. no compression,
// followed by an Adler-32 of the uncompressed data. Each row of pixels
// starts with filter type 0 (none).

namespace {

typedef std::vector<unsigned char> Bytes;

uint32_t crc32(const unsigned char *data, size_t len) {
    static uint32_t table[256];
    static bool have_table = false;
    if (!have_table) {
        for (uint32_t n = 0; n < 256; ++n) {
            uint32_t c = n;
            for (int k = 0; k < 8; ++k) {
                if (c & 1) {
                    c = 0xedb88320u ^ (c >> 1);
                } else {
                    c >>= 1;
                }
            }
            table[n] = c;
        }
        have_table = true;
    }

    uint32_t crc = 0xffffffffu;
    for (size_t i = 0; i < len; ++i) {
        crc = table[(crc ^ data[i]) & 0xff] ^ (crc >> 8);
    }
    return crc ^ 0xffffffffu;
}

uint32_t adler32(const Bytes &data) {
    uint32_t a = 1;
    uint32_t b = 0;
    for (size_t i = 0; i < data.size(); ++i) {
        a = (a + data[i]) % 65521;
        b = (b + a) % 65521;
    }
    return (b << 16) | a;
}

// PNG and zlib numbers are big-endian
void put32(Bytes &out, uint32_t v) {
    out.push_back((v >> 24) & 0xff);
    out.push_back((v >> 16) & 0xff);
    out.push_back((v >> 8) & 0xff);
    out.push_back(v & 0xff);
}

void putChunk(Bytes &out, const char *type, const Bytes &data) {
    put32(out, static_cast<uint32_t>(data.size()));
    const size_t start = out.size();
    out.insert(out.end(), type, type + 4);
    out.insert(out.end(), data.begin(), data.end());
    put32(out, crc32(&out[start], out.size() - start));
}

// 'raw' wrapped as a zlib stream of uncompressed deflate blocks
Bytes storedZlib(const Bytes &raw) {
    Bytes z;
    // CMF: deflate, 32K window; FLG: no dictionary, (CMF * 256 + FLG) % 31 == 0
    z.push_back(0x78);
    z.push_back(0x01);

    const size_t max_block = 65535;
    size_t pos = 0;
    do {
        const size_t len = raw.size() - pos < max_block ? raw.size() - pos : max_block;
        const bool last = pos + len == raw.size();
        // block header: BFINAL, BTYPE 00 (stored); then LEN and NLEN,
        // little-endian, unlike the rest
        z.push_back(last ? 1 : 0);
        z.push_back(len & 0xff);
        z.push_back((len >> 8) & 0xff);
        z.push_back(~len & 0xff);
        z.push_back((~len >> 8) & 0xff);
        z.insert(z.end(), raw.begin() + pos, raw.begin() + pos + len);
        pos += len;
    } while (pos < raw.size());

    put32(z, adler32(raw));
    return z;
}

} // anonymous namespace

namespace PngWriter {

bool write(const std::string &path, unsigned int width, unsigned int height,
           const std::vector<unsigned char> &rgb) {

    const size_t row_bytes = static_cast<size_t>(width) * 3;
    if (rgb.size() != row_bytes * height) {
        return false;
    }

    Bytes png;
    const unsigned char signature[] = { 137, 'P', 'N', 'G', '\r', '\n', 26, '\n' };
    png.insert(png.end(), signature, signature + sizeof(signature));

    Bytes ihdr;
    put32(ihdr, width);
    put32(ihdr, height);
    ihdr.push_back(8); // bits per channel
    ihdr.push_back(2); // color type: RGB
    ihdr.push_back(0); // compression: deflate
    ihdr.push_back(0); // filter method: adaptive (only type 0 used)
    ihdr.push_back(0); // no interlace
    putChunk(png, "IHDR", ihdr);

    Bytes raw;
    raw.reserve((row_bytes + 1) * height);
    for (unsigned int y = 0; y < height; ++y) {
        raw.push_back(0); // filter type: none
        raw.insert(raw.end(), rgb.begin() + y * row_bytes,
                   rgb.begin() + (y + 1) * row_bytes);
    }
    putChunk(png, "IDAT", storedZlib(raw));
    putChunk(png, "IEND", Bytes());

    FILE *f = fopen(path.c_str(), "wb");
    if (f == 0) {
        return false;
    }
    const bool ok = fwrite(&png[0], 1, png.size(), f) == png.size();
    return fclose(f) == 0 && ok;
}

} // namespace PngWriter

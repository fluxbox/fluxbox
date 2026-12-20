// texturetest.cc a test app for Textures
// Copyright (c) 2004 - 2006 Henrik Kinnunen (fluxgen at fluxbox dot org)

#include "FbTk/ImageControl.hh"
#include "FbTk/Color.hh"
#include "FbTk/GContext.hh"
#include "FbTk/FbPixmap.hh"
#include "FbTk/Texture.hh"
#include "FbTk/FbWindow.hh"
#include "FbTk/EventHandler.hh"
#include "FbTk/EventManager.hh"
#include "FbTk/Theme.hh"
#include "FbTk/Font.hh"
#include "FbTk/App.hh"
#include "PngWriter.hh"

#include <X11/Xutil.h>

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <memory>
#include <string>
#include <vector>

using namespace std;
using namespace FbTk;

class TestTheme: public Theme {
public:
    TestTheme(int screen):Theme(screen) { }
    bool fallback(ThemeItem_base &item) { return false; }
    void reconfigTheme() { } 
};

class Application: public FbTk::FbWindow, public FbTk::EventHandler {
public:
    Application(int box_size, int num, const string &theme_file):
        FbWindow(0,  0, 0, 640, ((5+box_size)*num)/9 + 5, ExposureMask | KeyPressMask),
        m_box_size(box_size),
        m_num(num),
        m_theme_file(theme_file),
        m_font("fixed"),
        m_imgctrl(screenNumber()),
        m_background(*this, width(), height(), depth()),
        m_gc(m_background) {
        setName("Texture Test");
        setBackgroundPixmap(m_background.drawable());

        FbTk::EventManager::instance()->add(*this, *this);

        renderPixmaps();

        show();        
    }
    void keyPressEvent(XKeyEvent &ev) {
        //App::instance()->end();
    }
    void exposeEvent(XExposeEvent &ev) {
        clear();
    }

    // the rendered textures as they are on the X server, written as PNG
    bool writePng(const string &path) {
        XImage *image = XGetImage(display(), m_background.drawable(), 0, 0,
                                  width(), height(), AllPlanes, ZPixmap);
        if (image == 0) {
            return false;
        }
        // an image of a pixmap has no color masks (only windows have a
        // visual on the server), so take those the textures were made for
        const Visual *visual = m_imgctrl.visual();
        if (visual->red_mask == 0 || visual->green_mask == 0 || visual->blue_mask == 0) {
            fprintf(stderr, "-o needs a TrueColor visual\n");
            XDestroyImage(image);
            return false;
        }

        vector<unsigned char> rgb;
        rgb.reserve(static_cast<size_t>(width()) * height() * 3);
        for (unsigned int y = 0; y < height(); ++y) {
            for (unsigned int x = 0; x < width(); ++x) {
                const unsigned long pixel = XGetPixel(image, x, y);
                rgb.push_back(channel(pixel, visual->red_mask));
                rgb.push_back(channel(pixel, visual->green_mask));
                rgb.push_back(channel(pixel, visual->blue_mask));
            }
        }
        XDestroyImage(image);

        return PngWriter::write(path, width(), height(), rgb);
    }

private:

    // the bits of 'mask' in 'pixel', scaled to 0..255
    static unsigned char channel(unsigned long pixel, unsigned long mask) {
        int shift = 0;
        while (((mask >> shift) & 1) == 0) {
            ++shift;
        }
        int bits = 0;
        while (((mask >> (shift + bits)) & 1) != 0) {
            ++bits;
        }
        const unsigned long value = (pixel & mask) >> shift;
        if (bits >= 8) {
            return static_cast<unsigned char>(value >> (bits - 8));
        }
        return static_cast<unsigned char>(value * 255 / ((1ul << bits) - 1));
    }

    void renderPixmap(const Texture &text, int x, int y) {
        Pixmap pm = m_imgctrl.renderImage(2*m_box_size, m_box_size,
                                          text);

        m_background.copyArea(pm, m_gc.gc(),
                              0, 0,
                              x, y,
                              2*m_box_size, m_box_size);
        m_imgctrl.removeImage(pm);
    }

    void renderPixmaps() {

        m_gc.setForeground(Color("gray", screenNumber()));

        m_background.fillRectangle(m_gc.gc(),
                                   0, 0,
                                   width(), height());
        // for text color
        m_gc.setForeground(Color("black", screenNumber()));

        const int step_size = m_box_size + 5;
        unsigned int next_x = 5;
        unsigned int next_y = 5;

        TestTheme tm(screenNumber());
        std::unique_ptr<ThemeItem<Texture> > text;
        char value[18];
        for (int i=0; i<m_num; ++i) {
            sprintf(value, "%d", i);
            text.reset(new ThemeItem<Texture> (tm, string("texture") + value, string("Texture") + value));

            if (!ThemeManager::instance().load(m_theme_file, "")) {
                fprintf(stderr, "can't load %s, see -theme\n", m_theme_file.c_str());
                exit(1);
            }
            renderPixmap(**text.get(), next_x, next_y);

            next_x += (step_size + m_box_size);
            if (next_x + 2*m_box_size > width()) {
                m_font.drawText(m_background,
                                screenNumber(),
                                m_gc.gc(),
                                value, strlen(value),
                                next_x, next_y + m_box_size/2);
                next_x = 5;
                next_y += step_size;
            }

        }


    }


    const int m_box_size;
    const int m_num;
    const string m_theme_file;
    FbTk::Font m_font;
    ImageControl m_imgctrl;
    FbPixmap m_background;
    FbTk::GContext m_gc;
};

int main(int argc, char **argv) {
    int boxsize= 30;
    int num = 63;
    // the textures texture0, texture1, ... to show; relative to the current
    // folder, so the default only works when started in src/tests
    string theme_file = "test.theme";
    // write the textures to this PNG file and exit, instead of showing them
    string png_file;
    for (int i=1; i<argc; ++i) {
        if (strcmp(argv[i], "-boxsize") == 0 && i + 1 < argc) {
            boxsize = atoi(argv[++i]);
        } else if (strcmp(argv[i], "-num") == 0 && i + 1 < argc) {
            num = atoi(argv[++i]);
        } else if (strcmp(argv[i], "-theme") == 0 && i + 1 < argc) {
            theme_file = argv[++i];
        } else if (strcmp(argv[i], "-o") == 0 && i + 1 < argc) {
            png_file = argv[++i];
        } else {
            fprintf(stderr, "usage: %s [-boxsize n] [-num n] [-theme path/to/test.theme] [-o file.png]\n", argv[0]);
            return 1;
        }
    }
    App realapp;
    Application app(boxsize, num, theme_file);

    if (!png_file.empty()) {
        if (!app.writePng(png_file)) {
            fprintf(stderr, "can't write %s\n", png_file.c_str());
            return 1;
        }
        return 0;
    }

    realapp.eventLoop();

}

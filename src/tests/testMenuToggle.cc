// testMenuToggle.cc: toggle marks follow a mouse click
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
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.  IN NO EVENT SHALL
// THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
// FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER
// DEALINGS IN THE SOFTWARE.

// The menu frame keeps a background pixmap with every item drawn into it,
// toggle marks included. Redrawing an item restores that background first:
// without the clean background under the mark kept aside, a mark that was
// "on" at the last rebuild stays visible after the item is turned off.
//
// Needs an X server (e.g. Xvfb :5 & DISPLAY=:5 ./testMenuToggle).
// Exit code: 0 pass, 1 fail, 77 skipped (no display).

#include "FbTk/App.hh"
#include "FbTk/Accessor.hh"
#include "FbTk/BoolMenuItem.hh"
#include "FbTk/Color.hh"
#include "FbTk/EventManager.hh"
#include "FbTk/FbWindow.hh"
#include "FbTk/ImageControl.hh"
#include "FbTk/Menu.hh"
#include "FbTk/MenuTheme.hh"
#include "FbTk/RadioMenuItem.hh"
#include "FbTk/Theme.hh"

#include <X11/Xlib.h>
#include <X11/Xutil.h>

#include <cstdlib>
#include <cstring>
#include <iostream>

namespace {

// flat colors, no toggle pixmaps: the mark is a square in the hilite color
const char STYLE[] =
    "menu.frame: flat solid\n"
    "menu.frame.color: #000000\n"
    "menu.frame.textColor: #ffffff\n"
    "menu.hilite: flat solid\n"
    "menu.hilite.color: #ff0000\n"
    "menu.hilite.textColor: #ffffff\n"
    "menu.title: flat solid\n"
    "menu.title.color: #000000\n"
    "menu.bullet.position: left\n";

int failures = 0;

class Radio: public FbTk::RadioMenuItem {
public:
    Radio(int &selected, int me):
        FbTk::RadioMenuItem(FbTk::FbString("radio")),
        m_selected(selected), m_me(me) {
        setCloseOnClick(false);
    }
    bool isSelected() const { return m_selected == m_me; }
    void click(int button, int time, unsigned int mods) {
        m_selected = m_me;
        FbTk::RadioMenuItem::click(button, time, mods);
    }
private:
    int &m_selected;
    int m_me;
};

// handle what the server sent so far, expose events above all: mapping
// the menu shows its frame background, Menu::exposeEvent() redraws the
// items on top of it
void processEvents() {
    Display *disp = FbTk::App::instance()->display();
    XSync(disp, False);
    while (XPending(disp) > 0) {
        XEvent ev;
        XNextEvent(disp, &ev);
        FbTk::EventManager::instance()->handleEvent(ev);
    }
}

// the pixel in the middle of the toggle mark of item 'index'
unsigned long markPixel(FbTk::Menu &menu, FbTk::MenuTheme &theme,
                        unsigned int index) {
    Display *disp = FbTk::App::instance()->display();
    processEvents();

    const int h = static_cast<int>(theme.itemHeight());
    const int x = h / 2;
    const int y = static_cast<int>(index) * h + h / 2;

    XImage *img = XGetImage(disp, menu.frameWindow().window(),
                            x, y, 1, 1, AllPlanes, ZPixmap);
    if (img == 0) {
        std::cerr << "  XGetImage failed\n";
        ++failures;
        return 0;
    }
    unsigned long pixel = XGetPixel(img, 0, 0);
    XDestroyImage(img);
    return pixel;
}

void check(const char *what, unsigned long got, unsigned long want) {
    if (got == want) {
        std::cout << "  ok:   " << what << "\n";
    } else {
        std::cout << "  FAIL: " << what << " (pixel 0x" << std::hex << got
                  << ", want 0x" << want << std::dec << ")\n";
        ++failures;
    }
}

// a button release on item 'index', as Menu sees a mouse click
void clickItem(FbTk::Menu &menu, FbTk::MenuTheme &theme, unsigned int index) {
    const int h = static_cast<int>(theme.itemHeight());

    menu.setActiveIndex(index);

    XButtonEvent ev;
    std::memset(&ev, 0, sizeof(ev));
    ev.type = ButtonRelease;
    ev.display = FbTk::App::instance()->display();
    ev.window = menu.frameWindow().window();
    ev.button = 1;
    ev.x = 1;
    ev.y = static_cast<int>(index) * h + h / 2;
    menu.buttonReleaseEvent(ev);
}

void testBool(FbTk::MenuTheme &theme, FbTk::ImageControl &imgctrl,
              unsigned long on, unsigned long off) {
    std::cout << "BoolMenuItem\n";

    bool value = true;
    FbTk::SimpleAccessor<bool> accessor(value);

    FbTk::Menu menu(theme, imgctrl);
    menu.insertItem(new FbTk::BoolMenuItem(FbTk::FbString("bool"), accessor));
    menu.insert(FbTk::FbString("other"));
    menu.show();

    check("mark shown while on", markPixel(menu, theme, 0), on);

    clickItem(menu, theme, 0);
    if (value) {
        std::cout << "  FAIL: click didn't turn the value off\n";
        ++failures;
    }
    menu.setActiveIndex(1); // pointer moves on: item 0 drawn plain again
    check("mark gone after click off", markPixel(menu, theme, 0), off);

    menu.hide();
    menu.show();
    check("mark gone after reopening", markPixel(menu, theme, 0), off);

    clickItem(menu, theme, 0);
    menu.setActiveIndex(1);
    check("mark back after click on", markPixel(menu, theme, 0), on);
    menu.hide();
}

void testRadio(FbTk::MenuTheme &theme, FbTk::ImageControl &imgctrl,
               unsigned long on, unsigned long off) {
    std::cout << "RadioMenuItem\n";

    int selected = 0;

    FbTk::Menu menu(theme, imgctrl);
    menu.insertItem(new Radio(selected, 0));
    menu.insertItem(new Radio(selected, 1));
    menu.insert(FbTk::FbString("other"));
    menu.show();

    check("item 0 marked at start", markPixel(menu, theme, 0), on);

    clickItem(menu, theme, 1);
    if (selected != 1) {
        std::cout << "  FAIL: click didn't select item 1\n";
        ++failures;
    }
    menu.setActiveIndex(2);
    check("item 0 unmarked after selecting item 1",
          markPixel(menu, theme, 0), off);
    check("item 1 marked after selecting it", markPixel(menu, theme, 1), on);
    menu.hide();
}

} // end anonymous namespace

int main() {
    const char *display_name = std::getenv("DISPLAY");
    if (display_name == 0 || *display_name == '\0') {
        std::cerr << "testMenuToggle: no DISPLAY, skipped\n";
        return 77;
    }
    Display *probe = XOpenDisplay(display_name);
    if (probe == 0) {
        std::cerr << "testMenuToggle: can't open " << display_name
                  << ", skipped\n";
        return 77;
    }
    XCloseDisplay(probe);

    FbTk::App app(display_name);
    const int screen = DefaultScreen(app.display());

    FbTk::ImageControl imgctrl(screen);
    FbTk::MenuTheme theme(screen);
    FbTk::ThemeManager::instance().loadString(STYLE, "", screen);
    // loading sets the raw style values only; fluxbox derives the rest
    // (clamped heights, GC colors) in Fluxbox::reconfigThemes()
    theme.reconfigTheme();

    const unsigned long on = FbTk::Color("#ff0000", screen).pixel();
    const unsigned long off = FbTk::Color("#000000", screen).pixel();

    testBool(theme, imgctrl, on, off);
    testRadio(theme, imgctrl, on, off);

    if (failures != 0) {
        std::cout << failures << " check(s) failed\n";
        return 1;
    }
    std::cout << "all checks passed\n";
    return 0;
}

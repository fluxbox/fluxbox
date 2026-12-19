// IconButton.cc
// Copyright (c) 2003 - 2006 Henrik Kinnunen (fluxgen at fluxbox dot org)
//                and Simon Bowden    (rathnor at users.sourceforge.net)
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

#include "IconButton.hh"
#include "IconbarTool.hh"
#include "IconbarTheme.hh"

#include "Screen.hh"
#include "Window.hh"
#include "ToolbarItem.hh"

#include "FbTk/App.hh"
#include "FbTk/Command.hh"
#include "FbTk/EventManager.hh"
#include "FbTk/ImageControl.hh"
#include "FbTk/RectangleUtil.hh"
#include "FbTk/TextUtils.hh"

#include <X11/Xutil.h>
#ifdef SHAPE
#include <X11/extensions/shape.h>
#endif // SHAPE

#include <algorithm>

namespace {

// gap between the button edge and an icon of 'size' pixels, centering
// the icon in a button 'height' pixels high (unrotated)
int iconInset(unsigned int height, unsigned int size) {
    return (height > size) ? static_cast<int>((height - size) / 2) : 0;
}

} // end anonymous namespace

IconButton::IconButton(const FbTk::FbWindow &parent,
        FbTk::ThemeProxy<IconbarTheme> &focused_theme,
        FbTk::ThemeProxy<IconbarTheme> &unfocused_theme, Focusable &win):
    FbTk::TextButton(parent, focused_theme->text().font(), win.title()),
    m_win(win),
    m_icon_window(*this, 1, 1, 1, 1,
                  ExposureMask |EnterWindowMask | LeaveWindowMask |
                  ButtonPressMask | ButtonReleaseMask),
    m_use_pixmap(true),
    m_has_tooltip(false),
    m_theme(win, focused_theme, unfocused_theme),
    m_pm(win.screen().imageControl()) {

    m_title_update_timer.setTimeout(updateLaziness());
    m_title_update_timer.fireOnce(true);
    FbTk::RefCount<FbTk::Command<void> > ets(new FbTk::SimpleCommand<IconButton>(*this, &IconButton::clientTitleChanged));
    m_title_update_timer.setCommand(ets);
    m_signals.join(m_win.titleSig(),
                   MemFunIgnoreArgs(m_title_update_timer, &FbTk::Timer::start));

    if (m_win.fbwindow())
        m_signals.join(m_win.fbwindow()->stateSig(),
                       MemFunIgnoreArgs(*this, &IconButton::clientTitleChanged));

    m_signals.join(m_win.focusSig(),
                   MemFunIgnoreArgs(*this, &IconButton::reconfigAndClear));

    m_signals.join(m_win.attentionSig(),
                   MemFunIgnoreArgs(*this, &IconButton::reconfigAndClear));

    FbTk::EventManager::instance()->add(*this, m_icon_window);

    reconfigTheme();
    refreshEverything(false);
}

IconButton::~IconButton() {
    // ~FbWindow cleans event manager
    if (m_has_tooltip)
        m_win.screen().hideTooltip();
}


void IconButton::exposeEvent(XExposeEvent &event) {
    if (m_icon_window == event.window)
        m_icon_window.clear();
    else
        FbTk::TextButton::exposeEvent(event);
}

void IconButton::enterNotifyEvent(XCrossingEvent &ev) {
    m_has_tooltip = true;
    showTooltip();
}

void IconButton::leaveNotifyEvent(XCrossingEvent &ev) {
    m_has_tooltip = false;
    m_win.screen().hideTooltip();
}

// The background texture and the icon depend on the size only. The
// iconbar moves and resizes every button whenever a window comes or
// goes, so skip the rerender and the icon rescale on a plain move.
// (This compared the icon window with the button before, which never
// matched, so every move redid both.)
void IconButton::moveResize(int x, int y,
                            unsigned int width, unsigned int height) {

    const bool resized = (width != FbTk::Button::width() ||
                          height != FbTk::Button::height());

    FbTk::TextButton::moveResize(x, y, width, height);

    if (resized) {
        reconfigTheme();
        refreshEverything(false); // update icon window
    }
}

void IconButton::resize(unsigned int width, unsigned int height) {

    const bool resized = (width != FbTk::Button::width() ||
                          height != FbTk::Button::height());

    FbTk::TextButton::resize(width, height);

    if (resized) {
        reconfigTheme();
        refreshEverything(false); // update icon window
    }
}

void IconButton::showTooltip() {
   int xoffset = 1;
   if (m_icon_pixmap.drawable() != 0)
       xoffset = m_icon_window.x() + m_icon_window.width() + 1;

    if (FbTk::TextButton::textExceeds(xoffset))
        m_win.screen().showTooltip(m_win.title());
    else
        m_win.screen().hideTooltip();
}

void IconButton::clear() {
    setupWindow();
}

void IconButton::clearArea(int x, int y,
                           unsigned int width, unsigned int height,
                           bool exposure) {
    FbTk::TextButton::clearArea(x, y,
                                width, height, exposure);
}

void IconButton::setPixmap(bool use) {
    if (m_use_pixmap != use) {
        m_use_pixmap = use;
        refreshEverything(false);
    }
}

void IconButton::reconfigTheme() {

    setFont(m_theme->text().font());
    setGC(m_theme->text().textGC());
    setBorderWidth(m_theme->border().width());
    setBorderColor(m_theme->border().color());
    setJustify(m_theme->text().justify());
    setAlpha(parent()->alpha());

    if (m_theme->texture().usePixmap()) {
        m_pm.reset(m_win.screen().imageControl().renderImage(
                           width(), height(), m_theme->texture(),
                           orientation()));
        setBackgroundPixmap(m_pm);
    } else{
        m_pm.reset(0);
        setBackgroundColor(m_theme->texture().color());
    }

    updateBackground(false);
}

void IconButton::reconfigAndClear() {
    reconfigTheme();
    clear();
}

void IconButton::refreshEverything(bool setup) {

    Display *display = FbTk::App::instance()->display();
    int screen = m_win.screen().screenNumber();

    if (m_use_pixmap && m_win.icon().pixmap().drawable() != None) {
        // setup icon window
        m_icon_window.show();
        unsigned int w = width();
        unsigned int h = height();
        FbTk::translateSize(orientation(), w, h);
        // same size as the systray icons, centered vertically
        unsigned int newh = std::max(ToolbarItem::iconSize(h), 1u);
        unsigned int neww = newh;
        int iconx = iconInset(h, newh);
        int icony = iconx;

        FbTk::translateCoords(orientation(), iconx, icony, w, h);
        FbTk::translatePosition(orientation(), iconx, icony, neww, newh, 0);

        m_icon_window.moveResize(iconx, icony, neww, newh);

        m_icon_pixmap.copy(m_win.icon().pixmap().drawable(),
                           DefaultDepth(display, screen), screen);
        if (m_win.icon().mask().drawable() != None) {
            m_icon_mask.copy(m_win.icon().mask().drawable(), 0, 0);
        } else {
            m_icon_mask = 0;
        }
        // fill the square icon window, keeping the aspect ratio; the
        // window keeps its size, so center the icon in a pixmap of it
        const FbTk::RectangleUtil::Rect area = { 0, 0,
                static_cast<int>(m_icon_window.width()),
                static_cast<int>(m_icon_window.height()) };
        const FbTk::RectangleUtil::Rect fit = FbTk::RectangleUtil::fitCentered(area,
                static_cast<int>(m_icon_pixmap.width()),
                static_cast<int>(m_icon_pixmap.height()), true);
        m_icon_pixmap.scaleWithMask(m_icon_mask, fit.width, fit.height);
        m_icon_pixmap.centerWithMask(m_icon_mask,
                                     m_icon_window.width(), m_icon_window.height());

        m_icon_pixmap.rotate(orientation());
        if (m_icon_mask.drawable() != None) {
            m_icon_mask.rotate(orientation());
        }

        m_icon_window.setBackgroundPixmap(m_icon_pixmap.drawable());
    } else {
        // no icon pixmap
        m_icon_window.move(0, 0);
        m_icon_window.hide();
        m_icon_pixmap = 0;
        m_icon_mask = 0;
    }

#ifdef SHAPE

    XShapeCombineMask(display,
                      m_icon_window.drawable(),
                      ShapeBounding,
                      0, 0,
                      m_icon_mask.drawable(),
                      ShapeSet);

#endif // SHAPE

    if (setup) {
        setupWindow();
    } else {
        m_icon_window.clear();
    }


}

void IconButton::clientTitleChanged() {
    refreshEverything(true);
    m_title_changed.emit();

    if (m_has_tooltip)
        showTooltip();
}

void IconButton::setupWindow() {
    m_icon_window.clear();
    FbTk::FbString title = m_win.title().logical();
    if (m_win.fbwindow() && m_win.fbwindow()->isIconic())
        title = IconbarTool::iconifiedPrefix() + title + IconbarTool::iconifiedSuffix();
    setText(title);
    FbTk::TextButton::clear();
}

void IconButton::drawText(int x, int y, FbTk::FbDrawable *drawable) {

    // offset text
    if (m_icon_pixmap.drawable() != 0)
        FbTk::TextButton::drawText(m_icon_window.x() + m_icon_window.width() + 1, y, drawable);
    else
        FbTk::TextButton::drawText(1, y, drawable);
}

bool IconButton::setOrientation(FbTk::Orientation orient) {
    if (orientation() == orient)
        return true;

    if (FbTk::TextButton::setOrientation(orient)) {
        unsigned int tmpw = width(), tmph = height();
        FbTk::translateSize(orient, tmpw, tmph);
        int iconx = iconInset(tmph, m_icon_window.height());
        int icony = iconx;
        FbTk::translateCoords(orient, iconx, icony, tmpw, tmph);
        FbTk::translatePosition(orient, iconx, icony, m_icon_window.width(), m_icon_window.height(), 0);
        m_icon_window.move(iconx, icony);
        return true;
    }
    return false;
}

unsigned int IconButton::preferredWidth() const {
    IconButton *that = const_cast<IconButton*>(this);
    that->setFont(that->m_theme.focusedTheme()->text().font());
    unsigned int r = TextButton::preferredWidth();
    that->setFont(that->m_theme.unfocusedTheme()->text().font());
    unsigned int r2 = TextButton::preferredWidth();
    that->setFont(that->m_theme->text().font());
    r = std::max(r, r2);
    if (m_icon_pixmap.drawable()) {
        // drawText() starts the text right of the icon, which sits
        // iconInset() away from the button edge
        unsigned int w = width(), h = height();
        FbTk::translateSize(orientation(), w, h);
        r += iconInset(h, m_icon_window.height()) + m_icon_window.width() + 1;
    }
    return r;
}


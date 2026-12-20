// MenuItem.cc for FbTk - Fluxbox Toolkit
// Copyright (c) 2003 - 2006 Henrik Kinnunen (fluxgen at fluxbox dot org)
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

#include "MenuItem.hh"
#include "Menu.hh"
#include "MenuTheme.hh"
#include "App.hh"
#include "Command.hh"
#include "Image.hh"
#include "GContext.hh"
#include "PixmapWithMask.hh"
#include "StringUtil.hh"
#include "Geometry.hh"
// the menu item headers' inline code needs Menu and Accessor complete: keep last
#include "Accessor.hh"
#include "IntMenuItem.hh"
#include "BoolMenuItem.hh"
#include "RadioMenuItem.hh"

#include <X11/keysym.h>
#include <algorithm>


namespace FbTk {

MenuItem::MenuItem()
    : m_label(BiDiString("")),
      m_menu(0),
      m_submenu(0),
      m_enabled(true),
      m_selected(false),
      m_close_on_click(true),
      m_toggle_item(false),
      m_mark_drawn(false),
      m_mark_selected(false)
{ }

MenuItem::MenuItem(const BiDiString &label)
    : m_label(label),
      m_menu(0),
      m_submenu(0),
      m_enabled(true),
      m_selected(false),
      m_close_on_click(true),
      m_toggle_item(false),
      m_mark_drawn(false),
      m_mark_selected(false)
{ }

MenuItem::MenuItem(const BiDiString &label, Menu &host_menu)
    : m_label(label),
      m_menu(&host_menu),
      m_submenu(0),
      m_enabled(true),
      m_selected(false),
      m_close_on_click(true),
      m_toggle_item(false),
      m_mark_drawn(false),
      m_mark_selected(false)
{ }

MenuItem::MenuItem(const BiDiString &label, RefCount<Command<void> > &cmd, Menu *menu)
    : m_label(label),
      m_menu(menu),
      m_submenu(0),
      m_command(cmd),
      m_enabled(true),
      m_selected(false),
      m_close_on_click(true),
      m_toggle_item(false),
      m_mark_drawn(false),
      m_mark_selected(false)
{ }

MenuItem::MenuItem(const BiDiString &label, Menu *submenu, Menu *host_menu)
    : m_label(label),
      m_menu(host_menu),
      m_submenu(submenu),
      m_enabled(true),
      m_selected(false),
      m_close_on_click(true),
      m_toggle_item(false),
      m_mark_drawn(false),
      m_mark_selected(false)
{ }

MenuItem::~MenuItem() { }

void MenuItem::setSelected(bool selected) { m_selected = selected; }
void MenuItem::setEnabled(bool enabled) { m_enabled = enabled; }
void MenuItem::setToggleItem(bool val) { m_toggle_item = val; }

Menu *MenuItem::submenu() { return m_submenu; }
const Menu *MenuItem::submenu() const { return m_submenu; }
const BiDiString &MenuItem::label() const { return m_label; }
const PixmapWithMask *MenuItem::icon() const {
    return m_icon.get() ? m_icon->pixmap.get() : 0;
}
bool MenuItem::isEnabled() const { return m_enabled; }
bool MenuItem::isSelected() const { return m_selected; }
bool MenuItem::isToggleItem() const { return m_toggle_item; }

void MenuItem::setLabel(const BiDiString &label) {
    m_label = label;
}

// IntMenuItem is header-only otherwise; its label building lives here so
// the string concatenation is compiled once, not in every user's file
void IntMenuItem::updateLabel() {
    setLabel(m_org_label.logical() + ":  " + StringUtil::number2String(m_res));
}

// Key functions: a polymorphic class whose virtual functions are all inline
// gets its vtable, and every inline virtual (MenuItem's included), emitted in
// each file using it. One out-of-line virtual destructor emits them here once.
IntMenuItem::~IntMenuItem() { }
BoolMenuItem::~BoolMenuItem() { }
RadioMenuItem::~RadioMenuItem() { }

void MenuItem::click(int button, int time, unsigned int mods) {
    if (m_command.get() != 0) {
        if (m_menu && m_close_on_click && (mods & ControlMask) == 0)
            m_menu->hide();
        // we need a local variable, since the command may destroy this object
        RefCount<Command<void> > tmp(m_command);
        tmp->execute();
    }
}

void MenuItem::drawLine(FbDrawable &draw,
                        const FbTk::ThemeProxy<MenuTheme> &theme, size_t n_chars,
                        int text_x, int text_y, unsigned int width,
                        size_t skip_chars) const {

    // avoid drawing an ugly dot
    if (n_chars == 0) {
        return;
    }

    const FbString& text = m_label.visual();
    const size_t n = std::min(n_chars, text.size());
    const FbTk::Font& font = theme->hiliteFont();
    int font_height = static_cast<int>(font.height());
    int height = static_cast<int>(theme->itemHeight());
    int font_top = (height - font_height)/2;
    int bevel_width = static_cast<int>(theme->bevelWidth());
    int underline_height = font_top + font.ascent() + 2;
    int bottom = height - bevel_width - 1;
    int text_w = font.textWidth(label());
    int text_pixels = font.textWidth(text.c_str()+skip_chars, n);
    int skip_pixels = 0;
    if (skip_chars > 0) {
        skip_pixels = font.textWidth(text.c_str(), skip_chars);
    }

    text_y += std::min(bottom, underline_height);

    // pay attention to the text justification
    switch(theme->hiliteFontJustify()) {
    case FbTk::LEFT:
        text_x += bevel_width + height + 1;
        break;
    case FbTk::RIGHT:
        text_x += width - (height + bevel_width + text_w);
        break;
    default: //center
        text_x += ((width + 1 - text_w) / 2);
        break;
    }

    text_x += skip_pixels;

    draw.drawLine(theme->hiliteUnderlineGC().gc(),
                  text_x, text_y, text_x + text_pixels, text_y);

}

void MenuItem::draw(FbDrawable &draw,
                    const FbTk::ThemeProxy<MenuTheme> &theme,
                    bool highlight, bool draw_foreground, bool draw_background,
                    int x, int y,
                    unsigned int width, unsigned int height) const {

    // text and submenu icon are background
    // selected pixmaps are foreground

    int h = static_cast<int>(height);
    int bevel = theme->bevelWidth();
    Display *disp = App::instance()->display();

    //
    // Icon
    //
    if (draw_background) {
        const int box = h - 2*bevel;
        const PixmapWithMask *scaled = scaledIcon(box);
        if (scaled != 0) {
            const FbPixmap &tmp_pixmap = scaled->pixmap();
            const FbPixmap &tmp_mask = scaled->mask();

            if (tmp_pixmap.drawable() != 0) {
                GC gc = theme->frameTextGC().gc();
                // center the icon in its box
                const Geometry::Rect area = { x + bevel, y + bevel, box, box };
                const Geometry::Rect pos = Geometry::centered(area,
                        Geometry::size(tmp_pixmap));
                const int icon_x = pos.x;
                const int icon_y = pos.y;
                // enable clip mask
                XSetClipMask(disp, gc, tmp_mask.drawable());
                XSetClipOrigin(disp, gc, icon_x, icon_y);

                if (draw.depth() == tmp_pixmap.depth()) {
                    draw.copyArea(tmp_pixmap.drawable(),
                                  gc,
                                  0, 0,
                                  icon_x, icon_y,
                                  tmp_pixmap.width(), tmp_pixmap.height());
                } else { // TODO: wrong in soon-to-be-common circumstances
                    XGCValues backup;
                    XGetGCValues(draw.display(), gc, GCForeground|GCBackground,
                                 &backup);
                    XSetForeground(draw.display(), gc,
                                   Color("black", theme->screenNum()).pixel());
                    XSetBackground(draw.display(), gc,
                                   Color("white", theme->screenNum()).pixel());
                    XCopyPlane(draw.display(), tmp_pixmap.drawable(),
                               draw.drawable(), gc,
                               0, 0, tmp_pixmap.width(), tmp_pixmap.height(),
                               icon_x, icon_y, 1);
                    XSetForeground(draw.display(), gc, backup.foreground);
                    XSetBackground(draw.display(), gc, backup.background);
                }

                // restore clip mask
                XSetClipMask(disp, gc, None);
            }
        }
    }

    if (label().logical().empty())
        return;

    // text is background
    if (draw_background) {
        const GContext &tgc =
            (highlight ? theme->hiliteTextGC() :
             (isEnabled() ? theme->frameTextGC() : theme->disableTextGC() ) );
        const Font& font = (highlight ? theme->hiliteFont() : theme->frameFont());

        //
        // Text
        //
        int text_y = y;
        int text_x = x;
        int text_w = font.textWidth(label());

        int height_offset = theme->itemHeight() - (font.height() + 2*bevel);
        text_y = y + bevel + font.ascent() + height_offset/2;

        switch(highlight ? theme->hiliteFontJustify() : theme->frameFontJustify()) {
        case FbTk::LEFT:
            text_x = x + bevel + h + 1;
            break;

        case FbTk::RIGHT:
            text_x = x +  width - (h + bevel + text_w);
            break;
        default: //center
            text_x = x + ((width + 1 - text_w) / 2);
            break;
        }

        font.drawText(draw, theme->screenNum(), tgc.gc(), label(), text_x, text_y);
    }

    GC gc = (highlight) ? theme->hiliteTextGC().gc() :
        theme->frameTextGC().gc();
    const Geometry::Rect mark = markArea(theme, x, y, width, height);
    int sel_x = mark.x;
    int sel_y = mark.y;
    int item_pm_height = static_cast<int>(theme->itemHeight());

    // the toggle mark is foreground: it changes with the item's state.
    // Menu::drawItem() draws it into the frame background too, after
    // keeping what is under it (saveMarkBackground())
    if (draw_foreground && isToggleItem()) {

        m_mark_drawn = true;
        m_mark_selected = isSelected();

        const PixmapWithMask *pm = 0;

        if (isSelected()) {
            if (highlight && theme->highlightSelectedPixmap().pixmap().drawable() != 0)
                pm = &theme->highlightSelectedPixmap();
            else
                pm = &theme->selectedPixmap();
        } else {
            if (highlight && theme->highlightUnselectedPixmap().pixmap().drawable() != 0)
                pm = &theme->highlightUnselectedPixmap();
            else
                pm = &theme->unselectedPixmap();
        }

        if (pm != 0 && pm->pixmap().drawable() != 0) {
            int selw = static_cast<int>(pm->width());
            int selh = static_cast<int>(pm->height());
            int offset_x = 0;
            int offset_y = 0;
            if (selw < item_pm_height)
                offset_x += (item_pm_height - selw) / 2;
            if (selh < item_pm_height)
                offset_y += (item_pm_height - selh) / 2;

            XSetClipMask(disp, gc, pm->mask().drawable());
            XSetClipOrigin(disp, gc, sel_x+offset_x, sel_y+offset_y);
            // copy bullet pixmap to drawable
            draw.copyArea(pm->pixmap().drawable(),
                          gc,
                          0, 0,
                          sel_x+offset_x, sel_y+offset_y,
                          selw,
                          selh);
            // disable clip mask
            XSetClipMask(disp, gc, None);
        } else if (isSelected()) {
            draw.fillRectangle(theme->hiliteGC().gc(),
                               sel_x+item_pm_height/4, sel_y+item_pm_height/4, item_pm_height/2, item_pm_height/2);
        }
    }

    //
    // Submenu (background)
    //
    if (draw_background && submenu()) {

        const PixmapWithMask *pm = 0;

        if (highlight && theme->highlightBulletPixmap().pixmap().drawable() != 0)
            pm = &theme->highlightBulletPixmap();
        else
            pm = &theme->bulletPixmap();

        if (pm && pm->pixmap().drawable() != 0) {
            int selw = static_cast<int>(pm->width());
            int selh = static_cast<int>(pm->height());
            int offset_x = 0;
            int offset_y = 0;
            if (selw < item_pm_height)
                offset_x += (item_pm_height - selw) / 2;
            if (selh < item_pm_height)
                offset_y += (item_pm_height - selh) / 2;

            XSetClipMask(disp, gc, pm->mask().drawable());
            XSetClipOrigin(disp, gc, sel_x+offset_x, sel_y+offset_y);
            // copy bullet pixmap to drawable
            draw.copyArea(pm->pixmap().drawable(),
                          gc,
                          0, 0,
                          sel_x+offset_x, sel_y+offset_y,
                          selw,
                          selh);
            // disable clip mask
            XSetClipMask(disp, gc, None);

        } else {
            int half_w = item_pm_height / 2;
            int quarter_w = item_pm_height / 4;
            switch (theme->bullet()) {
            case MenuTheme::SQUARE:
                draw.drawRectangle(gc, sel_x+quarter_w, y+quarter_w, half_w, half_w);
                break;

            case MenuTheme::TRIANGLE:
                    draw.drawTriangle(gc, ((theme->bulletPos() == FbTk::RIGHT)?
                                           FbTk::FbDrawable::RIGHT:
                                           FbTk::FbDrawable::LEFT),
                                      sel_x, sel_y,
                                      item_pm_height,
                                      item_pm_height,
                                      300); // 33% triangle
                break;

            case MenuTheme::DIAMOND:
                XPoint dia[4];

                dia[0].x = sel_x + half_w - 3;
                dia[0].y = sel_y + half_w;
                dia[1].x = 3;
                dia[1].y = -3;
                dia[2].x = 3;
                dia[2].y = 3;
                dia[3].x = -3;
                dia[3].y = 3;

                draw.fillPolygon(gc, dia, 4, Convex,
                                 CoordModePrevious);
                break;
            default:
                break;
            }
        }
    }


}

const PixmapWithMask *MenuItem::scaledIcon(int box) const {
    const PixmapWithMask *src = icon();
    if (src == 0) {
        m_scaled_icon.reset(0);
        return 0;
    }

    ScaledIcon *c = m_scaled_icon.get();
    if (c != 0 && c->box == box &&
        c->src_pixmap == src->pixmap().drawable() &&
        c->src_mask == src->mask().drawable() &&
        c->src_width == src->width() && c->src_height == src->height()) {
        return &c->pixmap;
    }

    if (c == 0) {
        c = new ScaledIcon;
        m_scaled_icon.reset(c);
    }
    c->src_pixmap = src->pixmap().drawable();
    c->src_mask = src->mask().drawable();
    c->src_width = src->width();
    c->src_height = src->height();
    c->box = box;

    // copy, so we don't resize the original
    c->pixmap.pixmap().copy(src->pixmap());
    c->pixmap.mask().copy(src->mask());

    // fill a square box of the item height minus the bevels
    c->pixmap.fitInto(box, true);
    return &c->pixmap;
}

void MenuItem::setIcon(const std::string &filename, int screen_num) {
    m_scaled_icon.reset(0);
    if (filename.empty()) {
        m_icon.reset(0);
        return;
    }

    if (m_icon.get() == 0)
        m_icon.reset(new Icon);

    m_icon->filename = FbTk::StringUtil::expandFilename(filename);
    m_icon->pixmap.reset(Image::load(m_icon->filename.c_str(),
                         screen_num));
}

unsigned int MenuItem::height(const FbTk::ThemeProxy<MenuTheme> &theme) const {
    const unsigned int bevel = theme->bevelWidth();
    return std::max(theme->itemHeight(),
                    std::max(theme->frameFont().height() + 2*bevel,
                             theme->hiliteFont().height() + 2*bevel));
}

unsigned int MenuItem::width(const FbTk::ThemeProxy<MenuTheme> &theme) const {
    // textwidth + bevel width on each side of the text
    const unsigned int icon_width = height(theme);
    const unsigned int normal = 2 * (theme->bevelWidth() + icon_width) +
                                std::max(theme->frameFont().textWidth(label()),
                                         theme->hiliteFont().textWidth(label()));
    return m_icon.get() == 0 ? normal : normal + icon_width;
}

Geometry::Rect MenuItem::markArea(const FbTk::ThemeProxy<MenuTheme> &theme,
                                  int x, int y,
                                  unsigned int width,
                                  unsigned int height) const {
    const int h = static_cast<int>(height);
    const int side = static_cast<int>(theme->itemHeight());
    Geometry::Rect area = { x, y, side, side };
    if (theme->bulletPos() == FbTk::RIGHT) {
        area.x += static_cast<int>(width) - h -
            static_cast<int>(theme->bevelWidth());
    }
    return area;
}

void MenuItem::saveMarkBackground(const FbDrawable &src, GC gc,
                                  const Geometry::Rect &area) {
    if (area.width <= 0 || area.height <= 0) {
        m_mark_background.reset(0);
        return;
    }
    FbPixmap *pm = m_mark_background.get();
    if (pm == 0 || Geometry::size(*pm) != Geometry::size(area) ||
        pm->depth() != src.depth()) {
        pm = new FbPixmap(src, static_cast<unsigned int>(area.width),
                          static_cast<unsigned int>(area.height),
                          src.depth());
        m_mark_background.reset(pm);
    }
    pm->copyArea(src.drawable(), gc, area.x, area.y, 0, 0,
                 pm->width(), pm->height());
}

void MenuItem::restoreMarkBackground(FbDrawable &dest, GC gc,
                                     const Geometry::Rect &area) const {
    const FbPixmap *pm = m_mark_background.get();
    if (pm == 0 || pm->drawable() == 0 ||
        Geometry::size(*pm) != Geometry::size(area) ||
        pm->depth() != dest.depth()) {
        return;
    }
    dest.copyArea(pm->drawable(), gc, 0, 0, area.x, area.y,
                  pm->width(), pm->height());
}

bool MenuItem::markOutdated() const {
    return m_mark_drawn && m_mark_selected != isSelected();
}

void MenuItem::updateTheme(const FbTk::ThemeProxy<MenuTheme> &theme) {
    m_scaled_icon.reset(0);
    if (m_icon.get() == 0)
        return;

    m_icon->pixmap.reset(Image::load(m_icon->filename.c_str(), theme->screenNum()));


}

void MenuItem::showSubmenu() {
    if (submenu() != 0)
        submenu()->show();
}

} // end namespace FbTk

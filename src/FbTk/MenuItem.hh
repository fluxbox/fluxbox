// MenuItem.hh for FbTk - Fluxbox Toolkit
// Copyright (c) 2003-2004 Henrik Kinnunen (fluxgen at fluxbox dot org)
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

#ifndef FBTK_MENUITEM_HH
#define FBTK_MENUITEM_HH

#include "RefCount.hh"
#include "Command.hh"
#include "PixmapWithMask.hh"
#include "ITypeAheadable.hh"
#include "FbString.hh"
#include "Geometry.hh"

#include <memory>

namespace FbTk {

class Menu;
class MenuTheme;
class FbDrawable;
template <class T> class ThemeProxy;

///   An interface for a menu item in Menu
class MenuItem : public FbTk::ITypeAheadable {
public:
    // The constructors and the virtual accessors are defined in MenuItem.cc:
    // menu items are created in many files, and every MenuItem subclass's
    // vtable references the virtuals, so inline versions were compiled again
    // in each of those files.
    MenuItem();
    explicit MenuItem(const BiDiString &label);
    MenuItem(const BiDiString &label, Menu &host_menu);
    /// create a menu item with a specific command to be executed on click
    MenuItem(const BiDiString &label, RefCount<Command<void> > &cmd, Menu *menu = 0);
    MenuItem(const BiDiString &label, Menu *submenu, Menu *host_menu = 0);
    virtual ~MenuItem();

    void setCommand(RefCount<Command<void> > &cmd) { m_command = cmd; }
    virtual void setSelected(bool selected);
    virtual void setEnabled(bool enabled);
    virtual void setLabel(const BiDiString &label);
    virtual void setToggleItem(bool val);
    void setCloseOnClick(bool val) { m_close_on_click = val; }
    void setIcon(const std::string &filename, int screen_num);
    virtual Menu *submenu();
    /**
        @name accessors
    */
    //@{
    virtual const FbTk::BiDiString& label() const;
    virtual const PixmapWithMask *icon() const;
    virtual const Menu *submenu() const;
    virtual bool isEnabled() const;
    virtual bool isSelected() const;
    virtual bool isToggleItem() const;

    // iType functions
    const FbString &iTypeString() const { return m_label.visual(); }
    virtual void drawLine(FbDrawable &draw,
                      const FbTk::ThemeProxy<MenuTheme> &theme,
                      size_t n_chars,
                      int text_x, int text_y,
                      unsigned int width, size_t skip_chars = 0) const;

    virtual unsigned int width(const FbTk::ThemeProxy<MenuTheme> &theme) const;
    virtual unsigned int height(const FbTk::ThemeProxy<MenuTheme> &theme) const;
    virtual void draw(FbDrawable &drawable,
                      const FbTk::ThemeProxy<MenuTheme> &theme,
                      bool highlight,
                      // "foreground" is the transient bits - more likely to change
                      bool draw_foreground, bool draw_background,
                      int x, int y,
                      unsigned int width, unsigned int height) const;
    virtual void updateTheme(const FbTk::ThemeProxy<MenuTheme> &theme);

    /// the square draw() puts the toggle mark into, for an item drawn at
    /// x, y with the given size
    Geometry::Rect markArea(const FbTk::ThemeProxy<MenuTheme> &theme,
                            int x, int y,
                            unsigned int width, unsigned int height) const;
    /**
       The menu draws the toggle mark into its frame background. To show a
       state change without rebuilding that background, it keeps what was
       under the mark before it was drawn and puts that back first.
       @param src the drawable becoming the frame background, item drawn
                  without its mark
       @param area from markArea()
    */
    void saveMarkBackground(const FbDrawable &src, GC gc,
                            const Geometry::Rect &area);
    /// copies what saveMarkBackground() kept to 'area' of 'dest'; does
    /// nothing if nothing of that size was kept
    void restoreMarkBackground(FbDrawable &dest, GC gc,
                               const Geometry::Rect &area) const;
    /**
       The state behind a toggle item can change without the item being
       told, e.g. the radio item that was selected before another one got
       clicked. draw() records the state it drew the mark in.
       @returns true if the mark was drawn and isSelected() differs now
    */
    bool markOutdated() const;

    /**
       Called when the item was clicked with a specific button
       @param button the button number
       @param time the time stamp
    */
    virtual void click(int button, int time, unsigned int mods);
    /// must use this to show submenu to ensure consistency for object like window menu in ClientMenu (see Workspace.cc)
    virtual void showSubmenu();
    RefCount<Command<void> > &command() { return m_command; }
    const RefCount<Command<void> > &command() const { return m_command; }
    //@}

    void setMenu(Menu &menu) { m_menu = &menu; }
    Menu *menu() { return m_menu; }

private:
    BiDiString m_label; ///< label of this item
    Menu *m_menu; ///< the menu we live in
    Menu *m_submenu; ///< a submenu, 0 if we don't have one
    RefCount<Command<void> > m_command; ///< command to be executed
    bool m_enabled, m_selected;
    bool m_close_on_click, m_toggle_item;
    /// the toggle state the mark was last drawn in, see markOutdated()
    mutable bool m_mark_drawn, m_mark_selected;

    struct Icon {
        std::unique_ptr<PixmapWithMask> pixmap;
        std::string filename;
    };
    std::unique_ptr<Icon> m_icon;

    /// icon() fitted into a box, kept until the icon or the box changes
    struct ScaledIcon {
        PixmapWithMask pixmap;
        Pixmap src_pixmap, src_mask;
        unsigned int src_width, src_height;
        int box;
    };
    const PixmapWithMask *scaledIcon(int box) const;
    mutable std::unique_ptr<ScaledIcon> m_scaled_icon;

    /// the frame background under the toggle mark, see saveMarkBackground()
    std::unique_ptr<FbPixmap> m_mark_background;
};

} // end namespace FbTk

#endif // FBTK_MENUITEM_HH

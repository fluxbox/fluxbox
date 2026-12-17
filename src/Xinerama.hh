// Xinerama.hh for Fluxbox - helpful tools for multiple heads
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

#ifndef XINERAMA_HH
#define XINERAMA_HH

#include "FbMenu.hh"
#include "fluxbox.hh"
#include "HeadSelector.hh"
#include "Screen.hh"

#include "FbTk/RefCount.hh"
#include "FbTk/SimpleCommand.hh"
#include "FbTk/RadioMenuItem.hh"
#include "FbTk/StringUtil.hh"
#include "FbTk/Geometry.hh"

#include <algorithm>

// provides a generic way for giving an object a xinerama head menu
// The object must have these functions:
// int getOnHead(): the head the onhead value resolves to,
// const std::string &onHeadValue(): the onhead value as configured, and
// void saveOnHead(const std::string &value)

/// this class holds the xinerama items
template <typename ItemType>
class XineramaHeadMenuItem : public FbTk::RadioMenuItem {
public:
    /// @param heads the heads this item stands for: more than one if they
    ///        share a rectangle, e.g. mirrored monitors
    /// @param value what a click saves: the head's name or number
    XineramaHeadMenuItem(const FbTk::FbString &label, ItemType &object,
                  const std::vector<int> &heads, const std::string &value,
                  FbTk::RefCount<FbTk::Command<void> > &cmd):
        FbTk::RadioMenuItem(label,cmd), m_object(object), m_heads(heads),
        m_value(value) {}

    bool isSelected() const {
        return std::find(m_heads.begin(), m_heads.end(),
                         m_object.getOnHead()) != m_heads.end();
    }
    void click(int button, int time, unsigned int mods) {
        m_object.saveOnHead(m_value);
        FbTk::RadioMenuItem::click(button, time, mods);
    }

private:
    ItemType &m_object;
    std::vector<int> m_heads;
    std::string m_value;
};


/// saves "primary": the object follows the RandR primary monitor
template <typename ItemType>
class XineramaPrimaryMenuItem : public FbTk::RadioMenuItem {
public:
    XineramaPrimaryMenuItem(const FbTk::FbString &label, ItemType &object,
                  FbTk::RefCount<FbTk::Command<void> > &cmd):
        FbTk::RadioMenuItem(label, cmd), m_object(object) {}

    bool isSelected() const {
        return HeadSelector::isPrimary(m_object.onHeadValue());
    }
    void click(int button, int time, unsigned int mods) {
        m_object.saveOnHead("primary");
        FbTk::RadioMenuItem::click(button, time, mods);
    }

private:
    ItemType &m_object;
};


/// Create a xinerama menu
template <typename ItemType>
class XineramaHeadMenu : public ToggleMenu {
public:
    XineramaHeadMenu(FbTk::ThemeProxy<FbTk::MenuTheme> &tm, BScreen &screen,
                     FbTk::ImageControl &imgctrl, FbTk::Layer &layer,
                     ItemType &item, const FbTk::FbString & title = "");
    void reloadHeads();

    // the line about a missing head follows the onhead value, which a
    // click or a config reload changes
    void show() {
        if (missingValue() != m_missing) {
            reloadHeads();
        }
        ToggleMenu::show();
    }
    void buttonReleaseEvent(XButtonEvent &ev) {
        ToggleMenu::buttonReleaseEvent(ev);
        if (missingValue() != m_missing) {
            reloadHeads();
        }
    }

private:
    /// @return the onhead value if it names a head that isn't there
    std::string missingValue() const {
        const std::string &value = m_object.onHeadValue();
        return m_screen.isHeadMissing(value) ? value : std::string();
    }

    FbTk::Geometry::Rect headRect(int head) const {
        FbTk::Geometry::Rect r = {
            m_screen.getHeadX(head), m_screen.getHeadY(head),
            m_screen.getHeadWidth(head), m_screen.getHeadHeight(head) };
        return r;
    }

    bool equalHeadRects(int a, int b) const {
        return FbTk::Geometry::equalRectangles(headRect(a), headRect(b));
    }

    bool equalsEarlierHead(int head) const {
        for (int h = 1; h < head; ++h) {
            if (equalHeadRects(h, head)) {
                return true;
            }
        }
        return false;
    }

    ItemType &m_object;
    BScreen &m_screen;
    std::string m_missing; ///< missingValue() when the menu was built
};


template <typename ItemType>
XineramaHeadMenu<ItemType>::XineramaHeadMenu(
        FbTk::ThemeProxy<FbTk::MenuTheme> &tm, BScreen &screen,
        FbTk::ImageControl &imgctrl, FbTk::Layer &layer, ItemType &item,
        const FbTk::FbString & title):
    ToggleMenu(tm, imgctrl, layer),
    m_object(item), m_screen(screen)
{
    setLabel(title);
    reloadHeads();
}

template <typename ItemType>
void XineramaHeadMenu<ItemType>::reloadHeads()
{
    removeAll();
    FbTk::RefCount<FbTk::Command<void> > saverc_cmd(new FbTk::SimpleCommand<Fluxbox>(
                                     *Fluxbox::instance(),
                                     &Fluxbox::save_rc));

    // a configured head that isn't there: the tick shows where the
    // fallback went, this line what was asked for
    m_missing = missingValue();
    if (!m_missing.empty()) {
        // TODO: nls
        FbTk::MenuItem *missing = new FbTk::MenuItem(m_missing + " (missing)");
        missing->setEnabled(false);
        insertItem(missing);
    }

    for (int i=1; i <= m_screen.numHeads(); ++i) {
        // TODO: nls
/*
        sprintf(tname, I18n::instance()->
                getMessage(
                    FBNLS::ScreenSet, 
                    FBNLS::XineramaDefaultHeadFormat,
                    "Head %d"), i); //m_id starts at 0
*/
        // mirrored monitors are separate heads at the same place: one
        // item for all of them, listed where the first one is
        if (equalsEarlierHead(i)) {
            continue;
        }
        std::vector<int> heads;
        FbTk::StringSeq names;
        for (int j = i; j <= m_screen.numHeads(); ++j) {
            if (j == i || equalHeadRects(i, j)) {
                heads.push_back(j);
                const FbTk::StringSeq &n = m_screen.headNames(j);
                names.insert(names.end(), n.begin(), n.end());
            }
        }
        // in natural order, not the server's: a mirrored head then shows
        // and saves the same name first, whatever order RandR lists them
        std::sort(names.begin(), names.end(),
                  [](const std::string &a, const std::string &b) {
                      return FbTk::StringUtil::naturalCompare(a, b) < 0;
                  });
        // without a monitor list each mirrored head has all the names
        names.erase(std::unique(names.begin(), names.end()), names.end());
        // the label marks the primary head; the saved value stays a name
        FbTk::StringSeq label = names;
        if (std::find(heads.begin(), heads.end(),
                      m_screen.heads().primary()) != heads.end()) {
            label.push_back("primary");
        }
        std::string tname("Head ");
        tname += FbTk::StringUtil::number2String(i);
        if (!label.empty()) {
            tname += " (" + FbTk::StringUtil::join(label, ", ") + ")";
        }
        // save the head's name if it has one: unlike its number, the
        // name stays with the monitor when heads are renumbered
        const std::string value = names.empty() ?
            FbTk::StringUtil::number2String(i) : names.front();
        insertItem(new XineramaHeadMenuItem<ItemType>(
                   tname.c_str(), m_object, heads, value, saverc_cmd));
    }
    // TODO: nls
    insertItem(new XineramaPrimaryMenuItem<ItemType>(
               "Primary Head", m_object, saverc_cmd));
    // TODO: nls
    insertItem(new XineramaHeadMenuItem<ItemType>(
               "All Heads", m_object, std::vector<int>(1, 0), "0", saverc_cmd));
    updateMenu();
}

#endif // XINERAMA_HH

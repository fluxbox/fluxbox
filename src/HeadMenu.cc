// HeadMenu.cc for Fluxbox - the "On Head..." menu of the toolbar and the slit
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


#include "HeadMenu.hh"

#include "HeadSelector.hh"
#include "Screen.hh"
#include "fluxbox.hh"

#include "FbTk/Geometry.hh"
#include "FbTk/RadioMenuItem.hh"
#include "FbTk/RefCount.hh"
#include "FbTk/SimpleCommand.hh"
#include "FbTk/StringSeq.hh"
#include "FbTk/StringUtil.hh"

#include <algorithm>
#include <vector>

namespace {

/// one entry for one head, or for several heads at the same place
class HeadMenuItem : public FbTk::RadioMenuItem {
public:
    /// @param heads the heads this item stands for: more than one if they
    ///        share a rectangle, e.g. mirrored monitors
    /// @param value what a click saves: the head's name or number
    HeadMenuItem(const FbTk::FbString &label, HeadMenu::Owner &owner,
                 const std::vector<int> &heads, const std::string &value,
                 FbTk::RefCount<FbTk::Command<void> > &cmd):
        FbTk::RadioMenuItem(label, cmd), m_owner(owner), m_heads(heads),
        m_value(value) {}

    bool isSelected() const;
    void click(int button, int time, unsigned int mods);

private:
    HeadMenu::Owner &m_owner;
    std::vector<int> m_heads;
    std::string m_value;
};

bool HeadMenuItem::isSelected() const {
    // "primary" is ticked on its own item; the label of the head
    // already tells which one is the primary
    if (HeadSelector::isPrimary(m_owner.onHeadValue())) {
        return false;
    }
    return std::find(m_heads.begin(), m_heads.end(),
                     m_owner.getOnHead()) != m_heads.end();
}

void HeadMenuItem::click(int button, int time, unsigned int mods) {
    m_owner.saveOnHead(m_value);
    FbTk::RadioMenuItem::click(button, time, mods);
}


/// saves "primary": the owner follows the RandR primary monitor
class PrimaryHeadMenuItem : public FbTk::RadioMenuItem {
public:
    PrimaryHeadMenuItem(const FbTk::FbString &label, HeadMenu::Owner &owner,
                        FbTk::RefCount<FbTk::Command<void> > &cmd):
        FbTk::RadioMenuItem(label, cmd), m_owner(owner) {}

    bool isSelected() const;
    void click(int button, int time, unsigned int mods);

private:
    HeadMenu::Owner &m_owner;
};

bool PrimaryHeadMenuItem::isSelected() const {
    return HeadSelector::isPrimary(m_owner.onHeadValue());
}

void PrimaryHeadMenuItem::click(int button, int time, unsigned int mods) {
    m_owner.saveOnHead("primary");
    FbTk::RadioMenuItem::click(button, time, mods);
}

} // anonymous namespace


HeadMenu::HeadMenu(FbTk::ThemeProxy<FbTk::MenuTheme> &tm, BScreen &screen,
                   FbTk::ImageControl &imgctrl, FbTk::Layer &layer,
                   Owner &owner, const FbTk::FbString &title):
    ToggleMenu(tm, imgctrl, layer),
    m_owner(owner), m_screen(screen)
{
    setLabel(title);
    reloadHeads();
}

void HeadMenu::show() {
    if (missingValue() != m_missing) {
        reloadHeads();
    }
    ToggleMenu::show();
}

void HeadMenu::buttonReleaseEvent(XButtonEvent &ev) {
    ToggleMenu::buttonReleaseEvent(ev);
    if (missingValue() != m_missing) {
        reloadHeads();
    }
}

std::string HeadMenu::missingValue() const {
    const std::string &value = m_owner.onHeadValue();
    return m_screen.isHeadMissing(value) ? value : std::string();
}

bool HeadMenu::equalHeadRects(int a, int b) const {
    const FbTk::Geometry::Rect ra = {
        m_screen.getHeadX(a), m_screen.getHeadY(a),
        m_screen.getHeadWidth(a), m_screen.getHeadHeight(a) };
    const FbTk::Geometry::Rect rb = {
        m_screen.getHeadX(b), m_screen.getHeadY(b),
        m_screen.getHeadWidth(b), m_screen.getHeadHeight(b) };
    return FbTk::Geometry::equalRectangles(ra, rb);
}

bool HeadMenu::equalsEarlierHead(int head) const {
    for (int h = 1; h < head; ++h) {
        if (equalHeadRects(h, head)) {
            return true;
        }
    }
    return false;
}

void HeadMenu::reloadHeads()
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
        insertItem(new HeadMenuItem(
                   tname.c_str(), m_owner, heads, value, saverc_cmd));
    }
    // TODO: nls
    insertItem(new PrimaryHeadMenuItem(
               "Primary Head", m_owner, saverc_cmd));
    // TODO: nls
    insertItem(new HeadMenuItem(
               "All Heads", m_owner, std::vector<int>(1, 0), "0", saverc_cmd));
    updateMenu();
}

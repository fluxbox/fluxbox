// HeadMenu.hh for Fluxbox - the "On Head..." menu of the toolbar and the slit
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


#ifndef HEADMENU_HH
#define HEADMENU_HH

#include "ToggleMenu.hh"

#include <string>

class BScreen;

/// the "On Head..." menu of the toolbar and the slit: an entry per head,
/// "Primary Head" and "All Heads"; a click saves the onhead resource
class HeadMenu : public ToggleMenu {
public:
    /// what the menu needs from the toolbar or slit it belongs to
    class Owner {
    public:
        virtual ~Owner() {}
        /// @return the head the value of the onhead resource resolves to
        virtual int getOnHead() const = 0;
        /// @return the onhead resource as configured
        virtual const std::string &onHeadValue() const = 0;
        /// set the onhead resource: a head number, a name, "primary" or "0"
        virtual void saveOnHead(const std::string &value) = 0;
    };

    HeadMenu(FbTk::ThemeProxy<FbTk::MenuTheme> &tm, BScreen &screen,
             FbTk::ImageControl &imgctrl, FbTk::Layer &layer,
             Owner &owner, const FbTk::FbString &title = "");

    /// build the entries again, after a head change
    void reloadHeads();

    // the line about a missing head follows the onhead value, which a
    // click or a config reload changes
    void show();
    void buttonReleaseEvent(XButtonEvent &ev);

private:
    /// @return the onhead value if it names a head that isn't there
    std::string missingValue() const;
    bool equalHeadRects(int a, int b) const;
    /// @return true if a head before @a head has the same rectangle
    bool equalsEarlierHead(int head) const;

    Owner &m_owner;
    BScreen &m_screen;
    std::string m_missing; ///< missingValue() when the menu was built
};

#endif // HEADMENU_HH

#include "MenuSearch.hh"
#include "MenuItem.hh"
#include "StringUtil.hh"
#include "Resource.hh"

namespace {

using FbTk::StringUtil::isUtf8Continuation;
using FbTk::StringUtil::toLowerByte;

size_t search_str_nowhere(const std::string& text, const std::string& pattern) {
    return std::string::npos;
}

// finds 'pattern' at beginning of 'text'
size_t search_str_textstart(const std::string& text, const std::string& pattern) {

    // a text shorter than the pattern can not start with it
    const size_t l = pattern.size();
    if (l == 0 || l > text.size()) {
        return std::string::npos;
    }

    size_t i;
    for (i = l; i > 0; i--) {
        if (toLowerByte(text[i-1]) != toLowerByte(pattern[i-1])) {
            return std::string::npos;
        }
    }

    return i;
}

// finds 'pattern' anywhere in 'text'
size_t search_str_somewhere(const std::string& text, const std::string& pattern) {
    return FbTk::StringUtil::findNoCase(text, pattern);
}


// actually search function, depends on Mode
size_t (*search_str)(const std::string&, const std::string&) = search_str_textstart;

} // anonymous



namespace FbTk {


void MenuSearch::setMode(MenuSearch::Mode m) {
    if (m == NOWHERE) {
        search_str = search_str_nowhere;
    } else if (m == SOMEWHERE) {
        search_str = search_str_somewhere;
    } else {
        search_str = search_str_textstart;
    }
}



MenuSearch::MenuSearch(const std::vector<FbTk::MenuItem*>& items) : 
    m_items(items) {
}

size_t MenuSearch::size() const { 
    return pattern.size();
}

void MenuSearch::clear() { 
    pattern.clear();
}

void MenuSearch::add(const std::string& s) {
    pattern += s;
}

void MenuSearch::backspace() {
    // remove bytes from the end, up to and including the first byte of the
    // last UTF-8 character
    for (bool more = true; more && !pattern.empty(); ) {
        more = isUtf8Continuation(pattern.back());
        pattern.pop_back();
    }
}

// is 'pattern' matching something?
bool MenuSearch::has_match() {
    size_t l = m_items.size();
    size_t i;
    for (i = 0; i < l; i++) {
        if (!m_items[i]->isEnabled())
            continue;
        if (search_str(m_items[i]->iTypeString(), pattern) != std::string::npos) {
            return true;
        }
    }
    return false;
}

// would 'the_pattern' match something?
bool MenuSearch::would_match(const std::string& the_pattern) {
    size_t l = m_items.size();
    size_t i;
    for (i = 0; i < l; i++) {
        if (!m_items[i]->isEnabled())
            continue;
        if (search_str(m_items[i]->iTypeString(), the_pattern) != std::string::npos) {
            return true;
        }
    }
    return false;
}

size_t MenuSearch::num_matches() {
    size_t l = m_items.size();
    size_t i, n;
    for (i = 0, n = 0; i < l; i++) {
        if (!m_items[i]->isEnabled())
            continue;
        if (search_str(m_items[i]->iTypeString(), pattern) != std::string::npos) {
            n++;
        }
    }
    return n;
}


// returns true if m_text matches against m_items[i] and stores
// the position where it matches in the string. an empty
// 'pattern' always matches
bool MenuSearch::get_match(size_t i, size_t& idx) {
    if (i >= m_items.size()) {
        return false;
    }

    if (pattern.empty())
        return true;

    idx = search_str(m_items[i]->iTypeString(), pattern);
    return idx != std::string::npos;
}




//
// resource-implementation related

template<>
std::string FbTk::Resource<FbTk::MenuSearch::Mode>::getString() const {

    switch (m_value) {
    case FbTk::MenuSearch::NOWHERE:
        return "nowhere";
    case FbTk::MenuSearch::SOMEWHERE:
        return "somewhere";
    default:
        return "itemstart";
    };
}

template<>
void FbTk::Resource<FbTk::MenuSearch::Mode>::setFromString(const char *strval) {

    std::string val = FbTk::StringUtil::toLower(strval);
    if (val == "nowhere") {
        m_value = FbTk::MenuSearch::NOWHERE;
    } else if (val == "somewhere") {
        m_value = FbTk::MenuSearch::SOMEWHERE;
    } else {
        setDefaultValue();
    }
}

}

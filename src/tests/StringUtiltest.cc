// StringUtiltest.cc
// Copyright (c) 2001 - 2006 Henrik Kinnunen (fluxgen at fluxbox dot org)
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

#include "FbTk/StringUtil.hh"
#include "FbTk/StringSeq.hh"

#include <cstring>
#include <cstdlib>
#include <iostream>
#include <memory>

using namespace std;
using namespace FbTk;

void testStringtok() {
    FbTk::StringSeq ls;
    StringUtil::stringtok(ls, "   arg1   arg2   \targ3\n  arg4 arg5\t\t\t\targ6\n\n \n\n \t\t\narg7");
    cerr<<"Size:  "<<ls.size()<<". Should be: 7."<<endl;
    for (FbTk::StringSeq::const_iterator i = ls.begin();
         i != ls.end(); ++i) {
        cerr << ':' << (*i) << ":\n";
    }
}

void testExpandFilename() {
    string filename(StringUtil::expandFilename("~/filename/~filename2/file3~/file4"));
    cerr<<"test ";
    const char* home = getenv("HOME");
    if (home) {
        string test = string(home)+"/filename/~filename2/file3~/file4";
        if (test == filename)
            cerr<<"ok.";
        else
            cerr<<"failed";
    } else {
        cerr << "failed, can't get $HOME.";
    }
    cerr<<endl;
}

void testFindNoCase() {
    const size_t npos = string::npos;
    const struct {
        const char *text;
        const char *pattern;
        size_t pos;
        size_t expected;
    } tests[] = {
        { "Test", "TEST", 0, 0 },
        { "abcTeStabc", "tEsT", 0, 3 },
        { "xfce4-terminal", "TERM", 0, 6 },
        { "aab", "AB", 0, 1 },           // overlapping start
        { "Test", "TESTabc", 0, npos },  // pattern longer than text
        { "Test", "x", 0, npos },
        { "", "x", 0, npos },
        { "", "", 0, 0 },
        { "Test", "", 0, 0 },
        { "test Test", "TEST", 1, 5 },   // starts at pos
        { "test", "test", 1, npos },
        { "test", "t", 4, npos },
        { "test", "t", npos, npos },     // pos outside of text
        { "Gr\xc3\xb6\xc3\x9f" "e", "\xc3\x9f" "E", 0, 4 }, // UTF-8
    };
    for (size_t i = 0; i < sizeof(tests) / sizeof(tests[0]); ++i) {
        const size_t found = StringUtil::findNoCase(tests[i].text, tests[i].pattern, tests[i].pos);
        cerr<<"test"<<i + 1<<" ";
        if (found == tests[i].expected) {
            cerr<<"ok."<<endl;
        } else {
            cerr<<"faild: "<<found<<endl;
        }
    }
}

void testIsUtf8Continuation() {
    const struct {
        char c;
        bool expected;
    } tests[] = {
        { 'a', false },
        { '\x7f', false },
        { '\x80', true },
        { '\xbf', true },
        { '\xc3', false },
        { '\xe2', false },
        { '\xf0', false },
    };
    for (size_t i = 0; i < sizeof(tests) / sizeof(tests[0]); ++i) {
        cerr<<"test"<<i + 1<<" ";
        if (StringUtil::isUtf8Continuation(tests[i].c) == tests[i].expected) {
            cerr<<"ok."<<endl;
        } else {
            cerr<<"faild."<<endl;
        }
    }
}

void testShellQuote() {
    const char *tests[][2] = {
        { "", "''" },
        { "plain", "'plain'" },
        { "with space", "'with space'" },
        { "it's", "'it'\\''s'" },
        { "$(x)`y`\"z\\", "'$(x)`y`\"z\\'" },
    };
    for (size_t i = 0; i < sizeof(tests) / sizeof(tests[0]); ++i) {
        cerr<<"test"<<i + 1<<" ";
        if (StringUtil::shellQuote(tests[i][0]) == tests[i][1])
            cerr<<"ok."<<endl;
        else
            cerr<<"faild: "<<StringUtil::shellQuote(tests[i][0])<<endl;
    }
}

void showError(int line, int pos, string& instr) {

    cerr<<"Error on line: "<<line<<endl;
    cerr<<instr<<endl;
    for (int c=0; c<pos; c++) {
        if (instr[c]=='\t')
            cerr<<'\t';
        else
            cerr<<" ";
    }
    cerr<<"^ here"<<endl;

}

void testGetStringBetween() {
    string out;
    FbTk::StringSeq stringlist;
    stringlist.push_back(" \t\t\t   \t[(in \\)\t haha )]  \t\t ");
    stringlist.push_back("(in\\)) {_  _  my_ _}");
    stringlist.push_back("(in) {_  _  my_ _}");
    stringlist.push_back("(in){_  _  my_ _}");
    stringlist.push_back("\t      \t \t (    in     )    {haha}");
    stringlist.push_back("\t      \t \t (( 	in  \\) )  {haha}");
    stringlist.push_back("\t      \t \t (( 	in  \\) ){hihi}");
    stringlist.push_back("\t      \t \t (( 	in  \\) )|{hihi}");
    for (unsigned int i=0; i<stringlist.size(); i++) {
        int pos = StringUtil::getStringBetween(out, stringlist[i].c_str(), '(', ')');
        int total_pos = 0;
        if (pos<0) {
            showError(i+1, -pos, stringlist[i]);
            continue;
        }
        cerr<<"string="<<stringlist[i]<<endl;
        cerr<<"pos="<<pos<<" ::"<<out;
        total_pos += pos;
        pos = StringUtil::getStringBetween(out, stringlist[i].c_str()+total_pos, '{', '}');
        if (pos<=0) {
            pos=-pos;
            showError(i+1, total_pos+pos, stringlist[i]);
            continue;
        }
        cerr<<"::"<<out<<"::"<<endl;
        total_pos += pos;
    }
}

int main() {
    try {
        string replaceme = "something((((otherthanthis)could[be]changed";

        string newstr = StringUtil::replaceString(replaceme, "(", "\\(");

        newstr = StringUtil::replaceString(newstr, ")", "\\)");
        newstr = StringUtil::replaceString(newstr, "be", "not be");

        cerr<<"original =  "<<replaceme<<endl;
        cerr<<"newstr   =  "<<newstr<<endl;
    } catch (std::exception & e) {
        cerr<<"exception: "<<e.what()<<endl;
    }
    cerr<<"Testing stringtok."<<endl;
    testStringtok();
    cerr<<"Testing expandFilename."<<endl;
    testExpandFilename();
    cerr<<"Testing findNoCase."<<endl;
    testFindNoCase();
    cerr<<"Testing isUtf8Continuation."<<endl;
    testIsUtf8Continuation();
    cerr<<"Testing shellQuote."<<endl;
    testShellQuote();
}

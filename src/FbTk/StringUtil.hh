// StringUtil.hh for fluxbox 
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

#ifndef FBTK_STRINGUTIL_HH
#define FBTK_STRINGUTIL_HH

#include "StringSeq.hh"

#include <string>

namespace FbTk {

namespace StringUtil {

/// \@{
/// @param in - input string, might be 0xab or 0123
/// @param out - result if extraction was ok
/// @return 1 - ok, result stored in 'out'
int extractNumber(const std::string& in, unsigned int& out);
int extractNumber(const std::string& in, int& out);
int extractNumber(const std::string& in, long& out);
int extractNumber(const std::string& in, long long& out);
int extractNumber(const std::string& in, unsigned long& out);
int extractNumber(const std::string& in, unsigned long long& out);
/// \@}

/// creates a number to a string
std::string number2String(long long num);
std::string number2HexString(long long num);

/// Similar to text.find(pattern, pos) but ignores the case of ASCII letters
/// @return position of the first match at or after pos, std::string::npos if none
size_t findNoCase(const std::string &text, const std::string &pattern, size_t pos = 0);

/// expands ~ to value of ${HOME} enviroment variable
std::string expandFilename(const std::string &filename);

/// @return extension of filename (ex: filename.txt will return txt)
std::string findExtension(const std::string &filename);

/// is the char after a 'trigger' part of an alphabet?
/// @param in - string to analyze
/// @param trigger - check for char after trigger
/// @param alphabet - contains chars to search for
/// @param len_alphabet - length of alphabet
/// @param found - position of found char in alphabet (optional)
/// @return position of trigger if found
/// @return std::string::npos if nothing found
std::string::size_type findCharFromAlphabetAfterTrigger(const std::string& in,
    char trigger,
    const char alphabet[], size_t len_alphabet, size_t* found, const char ignore_after_trigger[] = "", size_t len_ignore_after_trigger = 0);

/// @return copy of original with find_string replaced with "replace"
std::string replaceString(const std::string &original,
                          const char *find_string,
                          const char *replace);

/// @return str in single quotes for a POSIX shell; a ' inside becomes '\''
std::string shellQuote(const std::string &str);

///  returns string between character first and last
int getStringBetween(std::string& out, const char *instr,
                     char first, char last,
                     const char *ok_chars=" \t\n", bool allow_nesting = false);

/// @return lower case letters of conv
std::string toLower(const std::string &conv);
/// @return lower case of a single byte; unsigned, so it is usable as an index
unsigned char toLowerByte(char c);
/// @return true if c is a byte of a UTF-8 character, but not its first one
bool isUtf8Continuation(char c);
/// @return upper case letters of conv
std::string toUpper(const std::string &conv);

/// Compare two strings in natural order: runs of digits compare by their
/// numeric value, everything else byte-wise, so "DP-2" < "DP-10".
/// Strings equal that way ("DP-02", "DP-2") fall back to byte-wise order.
/// The order doesn't depend on the locale.
/// @return <0, 0 or >0, like strcmp()
int naturalCompare(const std::string &a, const std::string &b);
#ifdef basename
#undef basename
#endif // basename
std::string basename(const std::string &basename);

#ifdef dirname
#undef dirname
#endif // dirname
/// @return directory part of 'filename': "." if it has none, "/" for
/// files in the root directory
std::string dirname(const std::string &filename);


/// removes the first whitespace characters of the string
std::string::size_type removeFirstWhitespace(std::string &str);
std::string::size_type removeTrailingWhitespace(std::string &str);

/// splits input at first non-leading whitespace and returns both parts
void getFirstWord(const std::string &in, std::string &first, std::string &rest);

/// Appends every string between first and last ("{a} {b}") to tokens,
/// in order, and leaves whatever follows the last one in rest.
void stringTokensBetween(StringSeq &tokens, const std::string &in,
        std::string &rest, char first, char last,
        const char *ok_chars = " \t\n", bool allow_nesting = true);

/// Breaks in into tokens at delimiters and appends them to tokens, in
/// order. Runs of delimiters count as one; no empty tokens are added.
void stringtok(StringSeq &tokens, const std::string &in,
               const char *delimiters = " \t\n");

/// Joins the strings of seq, with separator between them
std::string join(const StringSeq &seq, const std::string &separator);

/// Parse token, which might be in formats as follows: <int>, <int>% or *.
/// @param relative - parsed relative value (percentage suffix)
/// @param ignore - this token should be ignored (asterisk)
/// @return parsed integer value or 0 if not applicable
int parseSizeToken(const std::string &token, bool &relative, bool &ignore);

} // end namespace StringUtil

} // end namespace FbTk


#endif // FBTK_STRINGUTIL_HH

// cl:
// The part of the editor's StringBase that WorldBuilder compiled for speed: the
// 0x0012B8A0-0x0012DC40 block, where strlen is expanded in place, against the
// size-optimised COMDATs in StringBase.cpp. A target source has one profile per
// row, and the verifier wants each file to emit exactly the bodies it claims, so
// the two sets live in two files.
#include "string_base.h"

// The CRT calls go through the import table, as in StringBase.cpp.
#define _DLL
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// str() returns this constant for an empty string. It is a static inside the
// header's str(), exported by the editor, and the members below reach it with str()
// expanded in place. Calling str() or getLength() here would make this file emit its
// own copies of two bodies StringBase.cpp already claims, so the expansion is
// written out and the constant is named by its export.
extern "C" const char __identifier("?TheNullChr@?1??str@?$StringBase@D@@QBEPBDXZ@4DB");
extern "C" const wchar_t __identifier("?TheNullChr@?1??str@?$StringBase@G@@QBEPBGXZ@4GB");
#define EMPTY_TEXT __identifier("?TheNullChr@?1??str@?$StringBase@D@@QBEPBDXZ@4DB")
#define EMPTY_WIDE_TEXT __identifier("?TheNullChr@?1??str@?$StringBase@G@@QBEPBGXZ@4GB")

template <typename T>
StringBase<T>::StringBase(T c) : m_data(0)
{
    ensureUniqueBufferOfSize(1, false, &c, 1, 0, 0);
}

template <typename T>
StringBase<T>::StringBase(const StringBase<T> &src, int start, int len) : m_data(0)
{
    set(src, start, len);
}

template <typename T>
StringBase<T> &StringBase<T>::operator=(const StringBase<T> &src)
{
    set(src);
    return *this;
}

template <typename T>
bool StringBase<T>::isNotEmpty() const
{
    // Retail is !isEmpty() with isEmpty() expanded in place: the flag is set as a
    // whole register and tested as a byte. isEmpty() is StringBase.cpp's body, so
    // the expansion is written out.
    int empty = m_data == 0 || m_data->length == 0;
    return !(char)empty;
}

template <typename T>
void StringBase<T>::concat(const T *str, int len)
{
    if (len == 0) {
        return;
    }
    if (m_data) {
        ensureUniqueBufferOfSize(m_data->length + len, true, 0, 0, str, len);
    } else {
        set(str, len);
    }
}

template <typename T>
void __cdecl StringBase<T>::format(const T *fmt, ...)
{
    format_va(fmt, (char *)(&fmt + 1));
}

template <>
StringBase<char>::StringBase(const char *str) : m_data(0)
{
    set(str, str ? (int)strlen(str) : 0);
}

template <>
StringBase<wchar_t>::StringBase(const wchar_t *str) : m_data(0)
{
    set(str, str ? (int)wcslen(str) : 0);
}

template <>
const wchar_t *StringBase<wchar_t>::find(wchar_t c) const
{
    const wchar_t *p = m_data ? peek() : &EMPTY_WIDE_TEXT;
    const wchar_t *end = p + (m_data ? m_data->length : 0);
    for (; p != end; ++p) {
        if (*p == c) {
            return p;
        }
    }
    return 0;
}

template <>
const char *StringBase<char>::reverseFind(char c) const
{
    const char *start = m_data ? peek() : &EMPTY_TEXT;
    const char *p = start + (m_data ? m_data->length : 0);
    while (p != start) {
        if (*--p == c) {
            return p;
        }
    }
    return 0;
}

template <>
const wchar_t *StringBase<wchar_t>::reverseFind(wchar_t c) const
{
    const wchar_t *start = m_data ? peek() : &EMPTY_WIDE_TEXT;
    const wchar_t *p = start + (m_data ? m_data->length : 0);
    while (p != start) {
        if (*--p == c) {
            return p;
        }
    }
    return 0;
}

template <>
bool StringBase<wchar_t>::endsWith(const wchar_t *str) const
{
    return endsWith(str, str ? (int)wcslen(str) : 0);
}

template <>
bool StringBase<wchar_t>::endsWithNoCase(const wchar_t *str) const
{
    return endsWithNoCase(str, str ? (int)wcslen(str) : 0);
}

template <>
void StringBase<char>::toLower()
{
    if (!m_data) {
        return;
    }
    ensureUniqueBufferOfSize(m_data->length, true, 0, 0, 0, 0);
    for (char *p = &m_data->data[0], *end = p + m_data->length; p != end; ++p) {
        char c = *p;
        *p = (char)tolower(c);
    }
}

template <>
void StringBase<wchar_t>::toLower()
{
    if (!m_data) {
        return;
    }
    ensureUniqueBufferOfSize(m_data->length, true, 0, 0, 0, 0);
    for (wchar_t *p = &m_data->data[0], *end = p + m_data->length; p != end; ++p) {
        wchar_t c = *p;
        *p = (wchar_t)towlower(c);
    }
}

template <>
void StringBase<char>::toUpper()
{
    if (!m_data) {
        return;
    }
    ensureUniqueBufferOfSize(m_data->length, true, 0, 0, 0, 0);
    for (char *p = &m_data->data[0], *end = p + m_data->length; p != end; ++p) {
        char c = *p;
        *p = (char)toupper(c);
    }
}

template <>
void StringBase<wchar_t>::toUpper()
{
    if (!m_data) {
        return;
    }
    ensureUniqueBufferOfSize(m_data->length, true, 0, 0, 0, 0);
    for (wchar_t *p = &m_data->data[0], *end = p + m_data->length; p != end; ++p) {
        wchar_t c = *p;
        *p = (wchar_t)towupper(c);
    }
}

template <>
void StringBase<char>::format_va(const StringBase<char> &fmt, char *args)
{
    format_va(fmt.m_data ? fmt.peek() : &EMPTY_TEXT, args);
}

template <>
void StringBase<wchar_t>::format_va(const StringBase<wchar_t> &fmt, char *args)
{
    format_va(fmt.m_data ? fmt.peek() : &EMPTY_WIDE_TEXT, args);
}

// The editor compares without case through _memicmp (IAT 0x01087068), and takes the
// text pointer before it evaluates the comparison's other arguments.
template <>
bool StringBase<char>::startsWith(const char *str, int len) const
{
    if (*str == 0) {
        return true;
    }
    if ((m_data ? m_data->length : 0) < len) {
        return false;
    }
    const char *text = peek();
    return memcmp(text, str, len) == 0;
}

template <>
bool StringBase<char>::startsWithNoCase(const char *str, int len) const
{
    if (*str == 0) {
        return true;
    }
    if ((m_data ? m_data->length : 0) < len) {
        return false;
    }
    const char *text = peek();
    return _memicmp(text, str, len) == 0;
}

template <>
bool StringBase<char>::endsWith(const char *str, int len) const
{
    if (*str == 0) {
        return true;
    }
    if ((m_data ? m_data->length : 0) < len) {
        return false;
    }
    const char *text = peek() + ((m_data ? m_data->length : 0) - len);
    return memcmp(text, str, len) == 0;
}

template <>
bool StringBase<char>::endsWithNoCase(const char *str, int len) const
{
    if (*str == 0) {
        return true;
    }
    if ((m_data ? m_data->length : 0) < len) {
        return false;
    }
    const char *text = peek() + ((m_data ? m_data->length : 0) - len);
    return _memicmp(text, str, len) == 0;
}

// startsWithNoCase(const char *, int) above, expanded in place. An empty argument
// goes straight to `return true` at 0x0012C247 without loading a pointer.
template <>
bool StringBase<char>::startsWithNoCase(const StringBase<char> &str) const
{
    return startsWithNoCase(str.m_data ? str.peek() : "", str.m_data ? str.m_data->length : 0);
}

template <typename T>
void StringBase<T>::removeLastChar()
{
    if (!m_data) {
        return;
    }
    ensureUniqueBufferOfSize(m_data->length, true, 0, 0, 0, 0);
    int len = m_data->length - 1;
    if (len > 0) {
        m_data->data[len] = 0;
        m_data->length = len;
    } else {
        releaseBuffer();
    }
}

template <>
void StringBase<char>::trim()
{
    if (!m_data) {
        return;
    }
    const char *start = peek();
    while (*start && isspace(*start)) {
        ++start;
    }
    if (start != peek()) {
        set(start, peek() + (m_data ? m_data->length : 0) - start);
    }
    for (int i = m_data ? m_data->length : 0; i > 0;) {
        --i;
        if (!isspace(getCharAt(i))) {
            break;
        }
        removeLastChar();
    }
}

template StringBase<char>::StringBase(char);
template StringBase<wchar_t>::StringBase(wchar_t);
template StringBase<char>::StringBase(const StringBase<char> &, int, int);
template StringBase<wchar_t>::StringBase(const StringBase<wchar_t> &, int, int);
template StringBase<char> &StringBase<char>::operator=(const StringBase<char> &);
template StringBase<wchar_t> &StringBase<wchar_t>::operator=(const StringBase<wchar_t> &);
template bool StringBase<wchar_t>::isNotEmpty() const;
template void StringBase<char>::concat(const char *, int);
template void StringBase<wchar_t>::concat(const wchar_t *, int);
template void __cdecl StringBase<char>::format(const char *, ...);
template void __cdecl StringBase<wchar_t>::format(const wchar_t *, ...);
template void StringBase<char>::removeLastChar();
template void StringBase<wchar_t>::removeLastChar();

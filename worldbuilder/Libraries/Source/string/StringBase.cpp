// cl:
// The WorldBuilder target links the engine statically and keeps its assertion
// paths, so this TU compiles the engine-profile copy of StringBase without the
// game target's /DNDEBUG. It exists because the target profiles own the compiler
// settings: the game TU's `// cl:` line carries non-include flags that
// target_verify refuses, and dropping them from the game build would change the
// verified game rows over the same functions.
//
// Only the bodies whose WorldBuilder rows this file claims are instantiated: the
// verifier requires the compile's authored PROC set to equal the claimed set
// exactly, so each instantiation is added with its row.
#include "string_base.h"

#define _DLL
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

template <typename T>
void StringBase<T>::debugIgnoreLeaks()
{
}

template <typename T>
void StringBase<T>::concat(T c)
{
    concat(&c, 1);
}

template <typename T>
void StringBase<T>::set(T c)
{
    set(&c, 1);
}

template <typename T>
bool StringBase<T>::isNotNone() const
{
    return compareNoCase(sizeof(T) == 1 ? (const T *)"None" : (const T *)L"None") != 0;
}

// The editor's set(const T *) takes the length inline - `test str; push str;
// call strlen; xor eax,eax` at 0x1E433 - so each instantiation is specialised
// here instead of sharing a helper PROC the verifier cannot claim.
template <>
void StringBase<char>::set(const char *str)
{
    set(str, str ? (int)strlen(str) : 0);
}

template <>
void StringBase<wchar_t>::set(const wchar_t *str)
{
    set(str, str ? (int)wcslen(str) : 0);
}

template <>
void StringBase<char>::concat(const char *str)
{
    concat(str, str ? (int)strlen(str) : 0);
}

template <>
void StringBase<wchar_t>::concat(const wchar_t *str)
{
    concat(str, str ? (int)wcslen(str) : 0);
}

template <>
bool operator==(const StringBase<char> &left, const StringBase<char> &right)
{
    return left.compare(right) == 0;
}

template <>
bool operator!=(const StringBase<char> &left, const StringBase<char> &right)
{
    return left.compare(right) != 0;
}

template <>
bool operator<(const StringBase<char> &left, const StringBase<char> &right)
{
    return left.compare(right) < 0;
}

// str() and getLength() are the header's; the members below pass both straight on.
// The editor evaluates the length first and reaches the text through peek().
template <typename T>
bool StringBase<T>::isEmpty() const
{
    return m_data == 0 || m_data->length == 0;
}

template <typename T>
bool StringBase<T>::isNotEmpty() const
{
    return !isEmpty();
}

template <typename T>
int StringBase<T>::compare(const StringBase<T> &str) const
{
    return compare(str.str(), str.getLength());
}

template <typename T>
int StringBase<T>::compareNoCase(const StringBase<T> &str) const
{
    return compareNoCase(str.str(), str.getLength());
}

template <typename T>
void StringBase<T>::concat(const StringBase<T> &str)
{
    concat(str.str(), str.getLength());
}

template <typename T>
const T *StringBase<T>::find(T c) const
{
    const T *p = str();
    const T *end = p + getLength();
    for (; p != end; ++p) {
        if (*p == c) {
            return p;
        }
    }
    return 0;
}

template <typename T>
bool operator==(const StringBase<T> &left, const T *right)
{
    return left.compare(right) == 0;
}

template <typename T>
bool operator==(const T *left, const StringBase<T> &right)
{
    return right.compare(left) == 0;
}

template <typename T>
bool operator!=(const StringBase<T> &left, const T *right)
{
    return left.compare(right) != 0;
}

template <>
int StringBase<char>::compare(const char *str) const
{
    return compare(str, str ? (int)strlen(str) : 0);
}

template <>
int StringBase<char>::compareNoCase(const char *str) const
{
    return compareNoCase(str, str ? (int)strlen(str) : 0);
}

template <>
bool StringBase<char>::startsWith(const char *str) const
{
    return startsWith(str, str ? (int)strlen(str) : 0);
}

template <>
bool StringBase<char>::startsWithNoCase(const char *str) const
{
    return startsWithNoCase(str, str ? (int)strlen(str) : 0);
}

template <>
bool StringBase<char>::endsWith(const char *str) const
{
    return endsWith(str, str ? (int)strlen(str) : 0);
}

template <>
bool StringBase<char>::endsWithNoCase(const char *str) const
{
    return endsWithNoCase(str, str ? (int)strlen(str) : 0);
}

template <>
bool operator==(const StringBase<wchar_t> &left, const StringBase<wchar_t> &right)
{
    return left.compare(right) == 0;
}

// The stream call is the fifteenth virtual of the editor's Debug (0x0001F232 calls
// through +0x38), the slot the game's StringBase.cpp reaches with the same shim.
class DebugStringOutputShim
{
public:
    virtual void pad00();
    virtual void pad01();
    virtual void pad02();
    virtual void pad03();
    virtual void pad04();
    virtual void pad05();
    virtual void pad06();
    virtual void pad07();
    virtual void pad08();
    virtual void pad09();
    virtual void pad10();
    virtual void pad11();
    virtual void pad12();
    virtual void pad13();
    virtual DebugStringOutputShim &write(const char *text);
};

// A template in the editor's export table, unlike the game's plain overload.
template <typename T>
Debug &operator<<(Debug &debug, const StringBase<T> &str)
{
    ((DebugStringOutputShim &)debug).write(str.str());
    return debug;
}

template void StringBase<char>::debugIgnoreLeaks();
template void StringBase<wchar_t>::debugIgnoreLeaks();
template void StringBase<wchar_t>::clear();
template void StringBase<char>::concat(char);
template void StringBase<wchar_t>::concat(wchar_t);
template void StringBase<char>::set(char);
template void StringBase<wchar_t>::set(wchar_t);
template bool StringBase<char>::isNotNone() const;
template bool StringBase<wchar_t>::isNotNone() const;
template void StringBase<char>::swap(StringBase<char> &);
template void StringBase<wchar_t>::swap(StringBase<wchar_t> &);
template int StringBase<char>::getLength() const;
template int StringBase<wchar_t>::getLength() const;
template const char *StringBase<char>::str() const;
template const wchar_t *StringBase<wchar_t>::str() const;
template bool StringBase<char>::isEmpty() const;
template bool StringBase<wchar_t>::isEmpty() const;
template bool StringBase<char>::isNotEmpty() const;
template int StringBase<char>::compare(const StringBase<char> &) const;
template int StringBase<wchar_t>::compare(const StringBase<wchar_t> &) const;
template int StringBase<char>::compareNoCase(const StringBase<char> &) const;
template int StringBase<wchar_t>::compareNoCase(const StringBase<wchar_t> &) const;
template void StringBase<char>::concat(const StringBase<char> &);
template void StringBase<wchar_t>::concat(const StringBase<wchar_t> &);
template const char *StringBase<char>::find(char) const;
template bool operator==(const StringBase<char> &, const char *);
template bool operator==(const char *, const StringBase<char> &);
template bool operator!=(const StringBase<char> &, const char *);
template Debug &operator<<(Debug &, const StringBase<char> &);

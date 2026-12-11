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
#include "../../../../game/Libraries/Source/WWVegas/WWLib/string_base.h"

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

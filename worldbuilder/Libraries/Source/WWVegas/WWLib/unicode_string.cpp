// cl: -Igame/Libraries/Source/WWVegas/WWLib
// The WorldBuilder target keeps the engine's assertion paths, so this TU
// compiles the engine-profile copy of the UnicodeString ctors and assignments
// without the game TU's /MD /EHsc directive, which target_verify refuses for a
// target profile. Only the bodies whose WorldBuilder rows this file claims are
// defined: the verifier requires the compile's authored PROC set to equal the
// claimed set exactly, so each body is added with its row.
#include "ascii_string.h"
#include "unicode_string.h"
#include "string_base.h"

UnicodeString::UnicodeString(wchar_t c)
{
    ((StringBase<wchar_t> *)this)->StringBase<wchar_t>::StringBase(c);
}

UnicodeString::UnicodeString(const wchar_t *str)
{
    ((StringBase<wchar_t> *)this)->StringBase<wchar_t>::StringBase(str);
}

UnicodeString::UnicodeString(const wchar_t *str, int len)
{
    ((StringBase<wchar_t> *)this)->StringBase<wchar_t>::StringBase(str, len);
}

UnicodeString::UnicodeString(const UnicodeString &that)
{
    ((StringBase<wchar_t> *)this)->StringBase<wchar_t>::StringBase(*(const StringBase<wchar_t> *)&that);
}

UnicodeString::UnicodeString(const UnicodeString &that, int start, int len)
{
    ((StringBase<wchar_t> *)this)->StringBase<wchar_t>::StringBase(*(const StringBase<wchar_t> *)&that, start, len);
}

UnicodeString &UnicodeString::operator=(wchar_t c)
{
    wchar_t ch = c;
    ((StringBase<wchar_t> *)this)->set(&ch, 1);
    return *this;
}

UnicodeString &UnicodeString::operator=(const wchar_t *str)
{
    ((StringBase<wchar_t> *)this)->set(str);
    return *this;
}

UnicodeString &UnicodeString::operator=(const UnicodeString &that)
{
    ((StringBase<wchar_t> *)this)->set(*(const StringBase<wchar_t> *)&that);
    return *this;
}

UnicodeString &UnicodeString::operator+=(const wchar_t *str)
{
    ((StringBase<wchar_t> *)this)->concat(str);
    return *this;
}

UnicodeString &UnicodeString::operator+=(const UnicodeString &that)
{
    ((StringBase<wchar_t> *)this)->concat(*(const StringBase<wchar_t> *)&that);
    return *this;
}

UnicodeString &UnicodeString::operator+=(wchar_t c)
{
    wchar_t ch = c;
    ((StringBase<wchar_t> *)this)->concat(&ch, 1);
    return *this;
}

// cl: /MD /EHsc
// readable body of ??0UnicodeString@@: game/GameEngine/Source/Common/System/UnicodeString.cpp
// readable body of ?translate@UnicodeString@@: game/GameEngine/Source/Common/System/UnicodeString.cpp
#include "ascii_string.h"
#include "unicode_string.h"
#include "../../string/StringBase.h"

inline UnicodeString::UnicodeString()
{
    m_text = 0;
}

UnicodeString::UnicodeString(wchar_t c)
{
    ((StringBase<wchar_t> *)this)->StringBase<wchar_t>::StringBase(c);
}

inline UnicodeString::UnicodeString(const wchar_t *str)
{
    ((StringBase<wchar_t> *)this)->StringBase<wchar_t>::StringBase(str);
}

// Select-any COMDAT: a strong definition would collide in the link with the
// inline copies in GameInfoToByteBuffer.cpp,
// Palantir_rva005900C0.cpp,
// Rva00435A40SubtitleWordWrap.cpp.
inline __declspec(noinline) UnicodeString::UnicodeString(const wchar_t *str, int len)
{
    ((StringBase<wchar_t> *)this)->StringBase<wchar_t>::StringBase(str, len);
}

// The exported copy constructor is emitted inline by
// GameEngine/Source/Common/System/UnicodeStringConstruct.cpp.

// Select-any COMDAT: a strong definition would collide in the link with the
// inline copies in InGameUISubtitleRva00441D30.cpp,
// MapMetaData_getDescriptionFirstLine.cpp,
// MilesAudioManagerRva006AF840.cpp,
// others.
inline __declspec(noinline) UnicodeString::UnicodeString(const UnicodeString &that, int start, int len)
{
    ((StringBase<wchar_t> *)this)->StringBase<wchar_t>::StringBase(*(const StringBase<wchar_t> *)&that, start, len);
}

UnicodeString &UnicodeString::operator=(wchar_t c)
{
    wchar_t ch = c;
    ((StringBase<wchar_t> *)this)->set(&ch, 1);
    return *this;
}

// Select-any COMDAT: a strong definition would collide in the link with the
// inline copies in AptDisplayStringAllocation_ctor.cpp,
// GameInfoParseOptions.cpp,
// GameText.cpp,
// others.
inline __declspec(noinline) UnicodeString &UnicodeString::operator=(const wchar_t *str)
{
    ((StringBase<wchar_t> *)this)->set(str, str ? (int)wcslen(str) : 0);
    return *this;
}

// Select-any COMDAT: a strong definition would collide in the link with the
// inline copy in Rva0048FAC0AppendWord.cpp.
inline __declspec(noinline) UnicodeString &UnicodeString::operator+=(wchar_t c)
{
    wchar_t ch = c;
    ((StringBase<wchar_t> *)this)->concat(&ch, 1);
    return *this;
}

// Select-any COMDAT: a strong definition would collide in the link with the
// inline copies in ArmySummaryHelpText.cpp,
// ControlBarRva004C1C30.cpp.
inline __declspec(noinline) UnicodeString &UnicodeString::operator+=(const wchar_t *str)
{
    ((StringBase<wchar_t> *)this)->concat(str, str ? (int)wcslen(str) : 0);
    return *this;
}

// Select-any COMDAT: a strong definition would collide in the link with the
// inline copies in ArmySummaryHelpText.cpp,
// ControlBarRva004C1C30.cpp,
// OnlineCustomMatchGameListTooltip.cpp,
// others.
inline __declspec(noinline) UnicodeString &UnicodeString::operator+=(const UnicodeString &that)
{
    const StringBase<wchar_t> *s = (const StringBase<wchar_t> *)&that;
    ((StringBase<wchar_t> *)this)->concat(s->m_data ? &s->m_data->data[0] : (const wchar_t *)L"",
                                          s->m_data ? s->m_data->length : 0);
    return *this;
}

inline UnicodeString::~UnicodeString()
{
    ((StringBase<wchar_t> *)this)->releaseBuffer();
}

inline UnicodeString &UnicodeString::operator=(const UnicodeString &that)
{
    ((StringBase<wchar_t> *)this)->set(*(const StringBase<wchar_t> *)&that);
    return *this;
}

// Pick-any like the copy that Rva005B5E50Translate.cpp compiles for its own use.
inline __declspec(noinline) void __cdecl UnicodeString::format(UnicodeString fmt, ...)
{
    const StringBase<wchar_t> *f = (const StringBase<wchar_t> *)&fmt;
    ((StringBase<wchar_t> *)this)->format_va(f->m_data ? &f->m_data->data[0] : (const wchar_t *)L"",
                                             (char *)(&fmt + 1));
}

void UnicodeString::translate(const AsciiString &that)
{
    const StringBase<char> *a = (const StringBase<char> *)&that;
    format(UnicodeString(L"%hs"), a->m_data ? &a->m_data->data[0] : (const char *)"");
}

// ?forceUnicodeStringFormat@@YAXAAVUnicodeString@@0@Z absent-from-retail
// Emits the pick-any body above for the link.
void forceUnicodeStringFormat(UnicodeString &out, UnicodeString &fmt) { out.format(fmt); }

struct ForceUnicodeStringUnicodeStringTag {};
inline void *operator new(unsigned int, void *memory, ForceUnicodeStringUnicodeStringTag *)
{
	return memory;
}

// ?forceUnicodeStringUnicodeString@@YAXPAXABVUnicodeString@@HH@Z absent-from-retail
void forceUnicodeStringUnicodeString(void *memory, const UnicodeString &that, int start, int len)
{
	new (memory, (ForceUnicodeStringUnicodeStringTag *)0) UnicodeString(that, start, len);
}

struct ForceUnicodeStringUnicodeString2Tag {};
inline void *operator new(unsigned int, void *memory, ForceUnicodeStringUnicodeString2Tag *)
{
	return memory;
}

// ?forceUnicodeStringUnicodeString2@@YAXPAXPBGH@Z absent-from-retail
void forceUnicodeStringUnicodeString2(void *memory, const wchar_t *str, int len)
{
	new (memory, (ForceUnicodeStringUnicodeString2Tag *)0) UnicodeString(str, len);
}

// ?forceUnicodeStringAssign@@YAPAXXZ absent-from-retail
void *forceUnicodeStringAssign()
{
	UnicodeString & (UnicodeString::*function)(const wchar_t *str) = &UnicodeString::operator=;
	return *(void **)&function;
}

// ?forceUnicodeStringAppend@@YAPAXXZ absent-from-retail
void *forceUnicodeStringAppend()
{
	UnicodeString & (UnicodeString::*function)(const UnicodeString &that) = &UnicodeString::operator+=;
	return *(void **)&function;
}

// ?forceUnicodeStringAppend2@@YAPAXXZ absent-from-retail
void *forceUnicodeStringAppend2()
{
	UnicodeString & (UnicodeString::*function)(wchar_t c) = &UnicodeString::operator+=;
	return *(void **)&function;
}

// ?forceUnicodeStringAppend3@@YAPAXXZ absent-from-retail
void *forceUnicodeStringAppend3()
{
	UnicodeString & (UnicodeString::*function)(const wchar_t *str) = &UnicodeString::operator+=;
	return *(void **)&function;
}

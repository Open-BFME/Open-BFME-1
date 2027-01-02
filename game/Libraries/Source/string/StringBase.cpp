// cl: /DNDEBUG /MD /EHsc
// readable body of ??1AIUpdateModuleData@@: game/GameEngine/Source/GameLogic/Object/Update/AIUpdate.cpp
// readable body of ??4AudioEventRTS@@: game/GameEngine/Source/Common/Audio/AudioEventRTS.cpp
// readable body of ?format_va@AsciiString@@: game/GameEngine/Source/Common/System/AsciiString.cpp
// readable body of ?format_va@UnicodeString@@: game/GameEngine/Source/Common/System/UnicodeString.cpp
// readable body of ?freeBytes@AsciiString@@: game/GameEngine/Source/Common/System/AsciiString.cpp
// readable body of ?set@UnicodeString@@: game/GameEngine/Source/Common/System/UnicodeString.cpp
#include "StringBase.h"

// The original translation unit linked the dynamic CRT, so CRT calls that are
// not compiler intrinsics (e.g. wcslen) go through the import table. Defining
// _DLL before the CRT headers reproduces that dllimport linkage.
#define _DLL
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stddef.h>
#include <stdio.h>
#include <stdarg.h>

// Retail 0x00886FC0 (narrow) and 0x00886FE0 (wide): file-static
// single-character whitespace predicates. File-static scope is what
// keeps the argument in EAX (push eax / movsx eax,al) instead of
// loading it from the stack.

// iswspace's IAT cell (0x01359438) read as a plain pointer: a dllimport
// declaration lets MSVC hoist the cell into a register across the wide trim's
// removeLastChar loop, which retail does not do.
extern "C" int (__cdecl *_imp__iswspace)(unsigned short);

static bool Rva00886FC0(char value)
{
	return isspace(value) != 0;
}

static bool Rva00886FE0(unsigned short value)
{
	return _imp__iswspace(value) != 0;
}

// Retail 0x00887000 (14 B narrow tolower) and 0x00887010 (11 B wide
// towlower): file-static single-character case wrappers. File-static
// scope is what keeps the narrow argument as (movsx eax,al / push
// eax) instead of loading it from the stack. The wide one returns
// towlower's unsigned short unchanged (no movzx), so it is declared
// that way.

static int Rva00887000Narrow(char value)
{
	return tolower(value);
}

static unsigned short Rva00887010Wide(unsigned short value)
{
	return towlower(value);
}

// Retail 0x00887020 (14 B narrow toupper) and 0x00887030 (11 B wide
// towupper): file-static single-character case wrappers. File-static
// scope is what keeps the narrow argument as (movsx eax,al / push
// eax) instead of loading it from the stack. The wide one returns
// towupper's unsigned short unchanged (no movzx).

static int Rva00887020Narrow(char value)
{
	return toupper(value);
}

static unsigned short Rva00887030Wide(unsigned short value)
{
	return towupper(value);
}

// Retail 0x00887040 (narrow _vsnprintf) and 0x00887060 (wide vswprintf):
// file-static va_list forwarders. File-static scope is what keeps the
// incoming va_list in EAX (push eax / mov eax,[esp+8]).

// Retail imports the wide formatter by its C++ mangled name
// ?vswprintf@@YAHPAGIPBGPAD@Z (IAT 0x01359228, targets/game/reverse/imports.csv),
// so the declaration carries C++ linkage and that signature (wchar_t is
// unsigned short without /Zc:wchar_t, and mangles as PAG / PBG exactly as the
// import table spells it). Declaring it extern "C" names `__imp__vswprintf`,
// an import slot retail's table does not have.

static int Rva00887040Narrow(char *buffer, unsigned int size, const char *format, va_list args)
{
	return _vsnprintf(buffer, size, format, args);
}

static int Rva00887060Wide(unsigned short *buffer, unsigned int size, const unsigned short *format, va_list args)
{
	return vswprintf(buffer, size, format, args);
}

// Retail 0x008872E0 (narrow) and 0x00887300 (wide): file-static character scans
// used by skipSeps and skipNonSeps below. Found first in the BFME 2 donor
// Code/Libraries/Source/WWVegas/WWLib/WideStrLenSource.cpp (open-bfme-2
// 20a0cb6173, its 0x00035840); the loops are BFME 1's own.
static const char *Rva008872E0Scan(const char *s, char c)
{
	for (; *s; ++s)
		if (*s == c)
			return s;
	return 0;
}

static const unsigned short *Rva00887300Scan(const unsigned short *s, unsigned short c)
{
	for (; *s; ++s)
		if (*s == c)
			return s;
	return 0;
}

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

static int stringLength(const char *s)
{
    return (int)strlen(s);
}

static int stringLength(const wchar_t *s)
{
    return (int)wcslen(s);
}

// The two ways to compare, and the comparison with lengths that takes either. In the original they are in
// a header: retail expands them in other sources, and its copies lie at the front of .text. Which header is
// unproven (StringBase.h or one that it includes), so they stay here. EA's names are confirmed by retail's
// thunk table. See targets/game/reverse/identity_evidence/string-comparers.md.
struct StringComparer
{
	int operator()(const char *a, const char *b, int count) const { return memcmp(a, b, count); }
	int operator()(const wchar_t *a, const wchar_t *b, int count) const;
};

struct StringNoCaseComparer
{
	int operator()(const char *a, const char *b, int count) const { return _memicmp(a, b, count); }
	int operator()(const wchar_t *a, const wchar_t *b, int count) const;
};

inline int StringComparer::operator()(const wchar_t *a, const wchar_t *b, int count) const
{
	while (count > 0)
	{
		if (*a != *b)
			return (int)*a - (int)*b;
		++a;
		++b;
		--count;
	}
	return 0;
}

inline int StringNoCaseComparer::operator()(const wchar_t *a, const wchar_t *b, int count) const
{
	while (count > 0)
	{
		const wchar_t left = towlower(*a);
		const wchar_t right = towlower(*b);
		if (left != right)
			return (int)left - (int)right;
		++a;
		++b;
		--count;
	}
	return 0;
}

template <typename T, typename Comparer>
int Compare(const T *a, int aLen, const T *b, int bLen, Comparer comparer)
{
	int result = comparer(a, b, aLen < bLen ? aLen : bLen);
	if (result != 0)
		return result;
	return aLen - bLen;
}

// Per-character-type buffer lock. Retail guards each instantiation's shared
// buffers with its own critical-section singleton: 0x008876E0 for char and
// 0x008877A0 for wchar_t. Both standalone copies and their .text$yd atexit
// thunks (0x00C70EE0, 0x00C70EC0) are this object's; the getters are inlined
// into every user here. The
// imports are retail's KERNEL32 IAT cells (imports.csv): 0x01358E4C
// InitializeCriticalSection, 0x01358D0C DeleteCriticalSection, 0x01358D18
// EnterCriticalSection, 0x01358E74 LeaveCriticalSection; the buffer release
// calls MSVCR71 free (0x013593D4).
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void *section);
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void *section);
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *section);

class Rva008877A0Type
{
public:
	char m_pad0[0x18];
	bool m_flag18;

	Rva008877A0Type()
	{
		m_flag18 = true;
		InitializeCriticalSection(this);
	}
	~Rva008877A0Type()
	{
		DeleteCriticalSection(this);
		m_flag18 = false;
	}
};

class Rva008876E0Type
{
public:
	char m_pad0[0x18];
	bool m_flag18;

	Rva008876E0Type()
	{
		m_flag18 = true;
		InitializeCriticalSection(this);
	}
	~Rva008876E0Type()
	{
		DeleteCriticalSection(this);
		m_flag18 = false;
	}
};

inline void *getRva008877A0Singleton()
{
	static Rva008877A0Type obj;
	return &obj;
}

inline void *getRva008876E0Singleton()
{
	static Rva008876E0Type obj;
	return &obj;
}

template <typename T> struct StringBaseLock;
template <> struct StringBaseLock<char>
{
	typedef Rva008876E0Type Type;
	static Type *get() { return (Type *)getRva008876E0Singleton(); }
};
template <> struct StringBaseLock<wchar_t>
{
	typedef Rva008877A0Type Type;
	static Type *get() { return (Type *)getRva008877A0Singleton(); }
};

template <typename L>
class StringBaseScopedLock
{
public:
	StringBaseScopedLock(L *lock) : m_lock(lock)
	{
		if (m_lock->m_flag18)
			EnterCriticalSection(m_lock);
	}
	~StringBaseScopedLock()
	{
		if (m_lock->m_flag18)
			LeaveCriticalSection(m_lock);
	}

private:
	L *m_lock;
};

template <typename T>
void StringBase<T>::releaseBuffer()
{
	StringBaseScopedLock<typename StringBaseLock<T>::Type> lock(StringBaseLock<T>::get());
	if (m_data)
	{
		if (--m_data->ref_count == 0)
			free(m_data);
		m_data = 0;
	}
}

template <typename T>
StringBase<T>::StringBase(const StringBase<T> &src)
{
	StringBaseScopedLock<typename StringBaseLock<T>::Type> lock(StringBaseLock<T>::get());
	m_data = src.m_data;
	if (m_data)
		++m_data->ref_count;
}

template <typename T>
void StringBase<T>::set(const StringBase<T> &src)
{
	StringBaseScopedLock<typename StringBaseLock<T>::Type> lock(StringBaseLock<T>::get());
	if (&src != this)
	{
		releaseBuffer();
		m_data = src.m_data;
		if (m_data)
			++m_data->ref_count;
	}
}

// Retail 0x008881B0 / 0x00888A90 (exports 594, 595), inside this block.
template <typename T>
StringBase<T> &StringBase<T>::operator=(const StringBase<T> &src)
{
	set(src);
	return *this;
}

template <typename T>
StringBase<T>::StringBase(const T *str)
{
	m_data = 0;
	int len = str ? stringLength(str) : 0;
	if (m_data != 0 && str == &m_data->data[0])
		return;
	if (len != 0)
		ensureUniqueBufferOfSize(len, false, str, len, 0, 0);
	else
		releaseBuffer();
}

template <typename T>
void StringBase<T>::set(const StringBase<T> &src, int start, int len)
{
	if (start + len < 0 || start >= src.getLength())
	{
		releaseBuffer();
		return;
	}
	if (start < 0)
	{
		len += start;
		start = 0;
	}
	if (start + len >= src.getLength())
		len = src.getLength() - start;

	const T *str = src.str() + start;
	if (m_data != 0 && str == &m_data->data[0])
		return;
	if (len != 0)
		ensureUniqueBufferOfSize(len, false, str, len, 0, 0);
	else
		releaseBuffer();
}

template <typename T>
StringBase<T>::StringBase(T c)
{
	m_data = 0;
	const T *str = &c;
	int len = 1;
	if (m_data != 0 && str == &m_data->data[0])
		return;
	if (len != 0)
		ensureUniqueBufferOfSize(len, false, str, len, 0, 0);
	else
		releaseBuffer();
}

template <typename T>
void StringBase<T>::debugIgnoreLeaks()
{
}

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
const T *StringBase<T>::find(T c) const
{
    const T *start = m_data ? &m_data->data[0] : sizeof(T) == 1 ? (const T *)"" : (const T *)L"";
    const T *end = start + (m_data ? m_data->length : 0);

    for (const T *p = start; p != end; ++p) {
        if (*p == c) {
            return p;
        }
    }

    return 0;
}

template <typename T>
T StringBase<T>::getCharAt(int index) const
{
    return m_data ? m_data->data[index] : 0;
}

// Retail's copies of compare, compareNoCase, concat(const StringBase &),
// startsWith/startsWithNoCase(const char *, const StringBase<char> &) and
// endsWith(const char *) lie outside this file's block (0x00887080-0x00888F84):
// header-inline COMDATs that other TUs emitted. Inline here as well, so this
// object's copies are SELECT_ANY rather than exclusive definitions that collide
// with theirs. noinline keeps the out-of-line calls retail's callers make.
template <>
inline __declspec(noinline) int StringBase<char>::compare(const char *str) const
{
    const int strLen = str ? stringLength(str) : 0;
    const int len = m_data ? m_data->length : 0;
    const char *data = m_data ? &m_data->data[0] : "";
    int result = memcmp(data, str, len < strLen ? len : strLen);
    if (result == 0) {
        result = len - strLen;
    }
    return result;
}

template <typename T>
void StringBase<T>::concat(T c)
{
    concat(&c, 1);
}

template <typename T>
const T *StringBase<T>::reverseFind(T c) const
{
    const T *start = m_data ? &m_data->data[0] : sizeof(T) == 1 ? (const T *)"" : (const T *)L"";
    const T *p = start + (m_data ? m_data->length : 0);

    while (p != start) {
        --p;
        if (*p == c) {
            return p;
        }
    }

    return 0;
}

template <>
inline int StringBase<char>::compare(const StringBase<char> &str) const
{
    const int len = str.m_data ? str.m_data->length : 0;
    const char *data = str.m_data ? &str.m_data->data[0] : "";
    return compare(data, len);
}

template <>
inline int StringBase<char>::compare(const char *str, int len) const
{
    const int myLen = m_data ? m_data->length : 0;
    const char *data = m_data ? &m_data->data[0] : "";
    int result = memcmp(data, str, myLen < len ? myLen : len);
    if (result == 0) {
        result = myLen - len;
    }
    return result;
}

template <>
inline int StringBase<wchar_t>::compare(const wchar_t *str, int len) const
{
    return Compare(this->str(), getLength(), str, len, StringComparer());
}

template <>
inline __declspec(noinline) int StringBase<wchar_t>::compare(const StringBase<wchar_t> &str) const
{
    int len = str.m_data ? str.m_data->length : 0;
    const wchar_t *data = str.str();
    return compare(data, len);
}

template <>
inline __declspec(noinline) int StringBase<wchar_t>::compare(const wchar_t *str) const
{
    return compare(str, str ? stringLength(str) : 0);
}

template <>
inline int StringBase<char>::compareNoCase(const StringBase<char> &str) const
{
    const int len = str.m_data ? str.m_data->length : 0;
    const char *data = str.m_data ? &str.m_data->data[0] : "";
    return compareNoCase(data, len);
}

template <>
inline int StringBase<char>::compareNoCase(const char *str) const
{
    return compareNoCase(str, str ? stringLength(str) : 0);
}

template <>
inline int StringBase<char>::compareNoCase(const char *str, int len) const
{
    const int myLen = m_data ? m_data->length : 0;
    const char *data = m_data ? &m_data->data[0] : "";
    int result = _memicmp(data, str, myLen < len ? myLen : len);
    if (result == 0) {
        result = myLen - len;
    }
    return result;
}

template <>
inline int StringBase<wchar_t>::compareNoCase(const wchar_t *str, int len) const
{
    return Compare(this->str(), getLength(), str, len, StringNoCaseComparer());
}

template <>
inline __declspec(noinline) int StringBase<wchar_t>::compareNoCase(const StringBase<wchar_t> &str) const
{
    int len = str.m_data ? str.m_data->length : 0;
    const wchar_t *data = str.str();
    return compareNoCase(data, len);
}

template <>
inline __declspec(noinline) int StringBase<wchar_t>::compareNoCase(const wchar_t *str) const
{
    return compareNoCase(str, str ? stringLength(str) : 0);
}

template <>
bool StringBase<char>::endsWith(const StringBase<char> &str) const
{
    const int len = str.m_data ? str.m_data->length : 0;
    const char *data = str.m_data ? &str.m_data->data[0] : "";
    return endsWith(data, len);
}

// The retail build does not inline endsWith(const char *, int) here but does
// inline it into the StringBase overload below, so the depth has to be turned
// off around this one call site rather than on the callee.
#pragma inline_depth(0)
template <>
inline __declspec(noinline) bool StringBase<char>::endsWith(const char *str) const
{
    return endsWith(str, str ? (int)strlen(str) : 0);
}
#pragma inline_depth()

template <>
bool StringBase<char>::endsWith(const char *str, int len) const
{
    if (str[0] == '\0') {
        return true;
    }
    int myLen = m_data ? m_data->length : 0;
    if (myLen < len) {
        return false;
    }
    int length = m_data ? m_data->length : 0;
    const char *addr = (const char *)m_data - len + length + 8;
    return memcmp(addr, str, len) == 0;
}

template <>
bool StringBase<wchar_t>::endsWith(const wchar_t *str, int len) const
{
    if (str[0] == L'\0') {
        return true;
    }
    int myLen = m_data ? m_data->length : 0;
    if (myLen < len) {
        return false;
    }
    int length = m_data ? m_data->length : 0;
    const wchar_t *addr = &m_data->data[length - len];
    return StringComparer()(addr, str, len) == 0;
}

template <>
bool StringBase<wchar_t>::endsWith(const StringBase<wchar_t> &str) const
{
    int len = str.m_data ? str.m_data->length : 0;
    const wchar_t *data = str.str();
    return endsWith(data, len);
}

template <>
__declspec(noinline) bool StringBase<char>::endsWithNoCase(const char *str, int len) const
{
    if (str[0] == '\0') {
        return true;
    }
    int myLen = m_data ? m_data->length : 0;
    if (myLen < len) {
        return false;
    }
    int length = m_data ? m_data->length : 0;
    const char *addr = (const char *)m_data - len + length + 8;
    return _memicmp(addr, str, len) == 0;
}

template <>
bool StringBase<wchar_t>::endsWithNoCase(const wchar_t *str, int len) const
{
    if (str[0] == L'\0') {
        return true;
    }
    int myLen = m_data ? m_data->length : 0;
    if (myLen < len) {
        return false;
    }
    int length = m_data ? m_data->length : 0;
    const wchar_t *addr = &m_data->data[length - len];
    return StringNoCaseComparer()(addr, str, len) == 0;
}

template <typename T>
void StringBase<T>::ensureUniqueBufferOfSize(int newLen, bool keepData, const T *src1, int src1Len, const T *src2, int src2Len)
{
	if (m_data)
	{
		if (m_data->capacity > newLen)
		{
			if (m_data->ref_count == 1)
			{
				if (src1)
				{
					memcpy(m_data->data, src1, src1Len * sizeof(T));
					m_data->length = src1Len;
				}
				if (src2)
				{
					memcpy(m_data->data + m_data->length, src2, src2Len * sizeof(T));
					m_data->length += src2Len;
				}
				m_data->data[m_data->length] = 0;
				return;
			}
		}
		else if (src2)
		{
			unsigned grown = m_data->capacity + m_data->capacity / 2;
			if ((int)grown - 1 > newLen)
				newLen = (int)grown - 1;
		}
	}

	int bytes = sizeof(int) + 2 * sizeof(unsigned short) + (newLen + 1) * sizeof(T);
	if (bytes > 0x7fff)
		throw 1;
	bytes = (bytes + 3) / 4 * 4;

	Header *newData = (Header *)malloc(bytes);
	newData->ref_count = 1;
	newData->capacity = (unsigned short)((bytes - 8) / sizeof(T));
	if (m_data && keepData)
	{
		memcpy(newData->data, m_data->data, m_data->length * sizeof(T));
		newData->length = m_data->length;
	}
	else
	{
		newData->length = 0;
	}
	if (src1)
	{
		memcpy(newData->data, src1, src1Len * sizeof(T));
		newData->length = src1Len;
	}
	if (src2)
	{
		memcpy(newData->data + newData->length, src2, src2Len * sizeof(T));
		newData->length += src2Len;
	}
	newData->data[newData->length] = 0;

	releaseBuffer();
	m_data = newData;
}

// Retail 00887BE0/00888480 allocates a fresh buffer when capacity or
// uniqueness is insufficient, then sets the requested length and terminator.
// Allocation includes the eight-byte header and rounds to a four-byte boundary.
// The bound failure throws int(1), matching retail ThrowInfo VA 012454C0.
// Volatile initialization preserves the retail header-store order before
// releaseBuffer; it does not change the Header layout or sharing contract.
template <typename T>
T *StringBase<T>::getBufferForRead(int len)
{
	if (m_data == 0 || m_data->capacity <= len || m_data->ref_count != 1)
	{
		int bytes = (len + 1) * (int)sizeof(T) + 8;
		if (bytes > 32767)
			throw 1;
		bytes = ((bytes + 3) / 4) * 4;
		Header *data = (Header *)malloc(bytes);
		((volatile int *)&data->ref_count)[0] = 1;
		((volatile unsigned short *)&data->capacity)[0] = (unsigned short)((bytes - 8) / sizeof(T));
		((volatile unsigned short *)&data->length)[0] = 0;
		((volatile T *)&data->data[0])[0] = 0;
		releaseBuffer();
		m_data = data;
	}
	else
	{
		m_data->data[m_data->length] = 0;
	}
	if (m_data)
	{
		m_data->length = (unsigned short)len;
		m_data->data[len] = 0;
	}
	return &m_data->data[0];
}

template <>
bool StringBase<wchar_t>::startsWith(const wchar_t *str, int len) const
{
    if (str[0] == L'\0') {
        return true;
    }
    int myLen = m_data ? m_data->length : 0;
    if (myLen < len) {
        return false;
    }
    return StringComparer()(&m_data->data[0], str, len) == 0;
}

template <>
bool StringBase<wchar_t>::startsWith(const StringBase<wchar_t> &str) const
{
    int len = str.m_data ? str.m_data->length : 0;
    const wchar_t *data = str.m_data ? &str.m_data->data[0] : L"";
    return startsWith(data, len);
}

template <>
bool StringBase<wchar_t>::startsWith(const wchar_t *str) const
{
    return startsWith(str, str ? stringLength(str) : 0);
}

template <>
__declspec(noinline) bool StringBase<char>::startsWithNoCase(const char *str, int len) const
{
    if (str[0] == '\0') {
        return true;
    }
    int myLen = m_data ? m_data->length : 0;
    if (myLen < len) {
        return false;
    }
    const char *data = &m_data->data[0];
    return _memicmp(data, str, len) == 0;
}

template <>
bool StringBase<wchar_t>::startsWithNoCase(const wchar_t *str, int len) const
{
    if (str[0] == L'\0') {
        return true;
    }
    int myLen = m_data ? m_data->length : 0;
    if (myLen < len) {
        return false;
    }
    return StringNoCaseComparer()(&m_data->data[0], str, len) == 0;
}

template <>
bool StringBase<wchar_t>::startsWithNoCase(const StringBase<wchar_t> &str) const
{
    int len = str.m_data ? str.m_data->length : 0;
    const wchar_t *data = str.m_data ? &str.m_data->data[0] : L"";
    return startsWithNoCase(data, len);
}

template <>
bool StringBase<wchar_t>::startsWithNoCase(const wchar_t *str) const
{
    return startsWithNoCase(str, str ? stringLength(str) : 0);
}

template <typename T>
void StringBase<T>::concat(const T *str)
{
    concat(str, str ? stringLength(str) : 0);
}

template <typename T>
bool StringBase<T>::endsWith(const T *str) const
{
    return endsWith(str, str ? stringLength(str) : 0);
}

template <typename T>
bool StringBase<T>::endsWithNoCase(const T *str) const
{
    return endsWithNoCase(str, str ? stringLength(str) : 0);
}

template <typename T>
void StringBase<T>::set(const T *str)
{
    set(str, str ? stringLength(str) : 0);
}

template <typename T>
bool StringBase<T>::isNone() const
{
    // The compile-time-constant condition folds away, leaving one literal push of
    // the correct element type for each instantiation ("None" / L"None").
    return compareNoCase(sizeof(T) == 1 ? (const T *)"None" : (const T *)L"None") == 0;
}

template <typename T>
void __cdecl StringBase<T>::format(const T *fmt, ...)
{
    format_va(fmt, (char *)(&fmt + 1));
}

template <typename T>
__declspec(noinline) void StringBase<T>::set(const T *str, int len)
{
    if (m_data != 0 && str == &m_data->data[0])
        return;
    if (len != 0)
        ensureUniqueBufferOfSize(len, false, str, len, 0, 0);
    else
        releaseBuffer();
}

template <typename T>
__declspec(noinline) void StringBase<T>::concat(const T *str, int len)
{
    if (len == 0)
        return;
    if (m_data != 0)
        ensureUniqueBufferOfSize(m_data->length + len, true, 0, 0, str, len);
    else
        ensureUniqueBufferOfSize(len, false, str, len, 0, 0);
}

template <typename T>
void StringBase<T>::format_va(const StringBase<T> &fmt, char *args)
{
    format_va(fmt.str(), args);
}

template <typename T>
bool StringBase<T>::isNotNone() const
{
    return compareNoCase(sizeof(T) == 1 ? (const T *)"None" : (const T *)L"None") != 0;
}

template <typename T>
void StringBase<T>::set(T c)
{
    set(&c, 1);
}

// Retail 0x00887240 (char) and 0x00887290 (wchar_t): StringBase::swap's exchange of
// the two buffer pointers. WorldBuilder exports swap itself but not this helper.
template <typename H>
inline void Rva00887240Swap(H *&left, H *&right)
{
	H *tmp = left;
	left = right;
	right = tmp;
}

static inline char *skipWhitespace(char *p)
{
	while (*p && Rva00886FC0(*p))
		++p;
	return p;
}

template <>
void StringBase<char>::trim()
{
	if (m_data)
	{
		// strip leading white space
		char *c = skipWhitespace(peek());
		if (c != peek())
		{
			int len = getLength() - (int)(c - peek());
			if (len != 0)
				ensureUniqueBufferOfSize(len, false, c, len, 0, 0);
			else
				releaseBuffer();
		}

		// clip trailing white space
		if (m_data)
		{
			for (int index = m_data->length; index > 0; )
			{
				--index;
				if (!Rva00886FC0(getCharAt(index)))
					break;
				removeLastChar();
			}
		}
	}
}

// Retail 0x008872B0: file-static scan the wide trim calls (MSVC passes its
// pointer in EAX and returns it in EAX).
static __declspec(noinline) wchar_t *skipWhitespace(wchar_t *p)
{
	while (*p && Rva00886FE0(*p))
		++p;
	return p;
}

template <>
void StringBase<wchar_t>::trim()
{
	if (m_data)
	{
		// strip leading white space
		wchar_t *c = skipWhitespace(peek());
		if (c != peek())
		{
			int len = getLength() - (int)(c - peek());
			if (len != 0)
				ensureUniqueBufferOfSize(len, false, c, len, 0, 0);
			else
				releaseBuffer();
		}

		// clip trailing white space
		if (m_data)
		{
			for (int index = m_data->length; index > 0; )
			{
				--index;
				if (!Rva00886FE0(getCharAt(index)))
					break;
				removeLastChar();
			}
		}
	}
}

template <>
StringBase<char>::StringBase(const char *str, int len)
{
    m_data = 0;
    if (len)
        ensureUniqueBufferOfSize(len, false, str, len, 0, 0);
    else
        releaseBuffer();
}

template <>
StringBase<wchar_t>::StringBase(const wchar_t *str, int len)
{
    m_data = 0;
    if (len)
        ensureUniqueBufferOfSize(len, false, str, len, 0, 0);
    else
        releaseBuffer();
}
template <>
StringBase<char>::StringBase(const StringBase<char> &src, int start, int len)
{
    m_data = 0;
    set(src, start, len);
}

template <>
StringBase<wchar_t>::StringBase(const StringBase<wchar_t> &src, int start, int len)
{
    m_data = 0;
    set(src, start, len);
}
template <>
void StringBase<char>::format_va(const char *fmt, char *args)
{
    char buffer[8192];
    int len = Rva00887040Narrow(buffer, 8192, fmt, args);
    if (m_data && buffer == &m_data->data[0])
        return;
    if (len)
        ensureUniqueBufferOfSize(len, false, buffer, len, 0, 0);
    else
        releaseBuffer();
}

// Pick-any like the copy that Rva005B5E50Translate.cpp compiles for its own use.
template <>
inline __declspec(noinline) void StringBase<wchar_t>::format_va(const wchar_t *fmt, char *args)
{
    wchar_t buffer[8192];
    int len = Rva00887060Wide(buffer, 8192, fmt, args);
    if (m_data && buffer == &m_data->data[0])
        return;
    if (len)
        ensureUniqueBufferOfSize(len, false, buffer, len, 0, 0);
    else
        releaseBuffer();
}

// ?forceWideFormatVa@@YAXAAV?$StringBase@G@@PBGPAD@Z absent-from-retail
// Emits the pick-any body above for the link.
void forceWideFormatVa(StringBase<wchar_t> &out, const wchar_t *fmt, char *args) { out.format_va(fmt, args); }
// Case operations. Retail inlines ensureUniqueBufferOfSize into each of them.

template <>
void StringBase<char>::removeLastChar()
{
    if (m_data) {
        ensureUniqueBufferOfSize(m_data->length, true, 0, 0, 0, 0);
        int len = m_data->length - 1;
        if (len > 0) {
            m_data->data[len] = 0;
            m_data->length = len;
        } else releaseBuffer();
    }
}

template <>
void StringBase<char>::toLower()
{
    if (m_data) {
        ensureUniqueBufferOfSize(m_data->length, true, 0, 0, 0, 0);
        char *p = m_data->data;
        char *end = p + m_data->length;
        while (p != end) {
            *p = (char)Rva00887000Narrow(*p);
            ++p;
        }
    }
}

template <>
void StringBase<char>::toUpper()
{
    if (m_data) {
        ensureUniqueBufferOfSize(m_data->length, true, 0, 0, 0, 0);
        char *p = m_data->data;
        char *end = p + m_data->length;
        while (p != end) {
            *p = (char)Rva00887020Narrow(*p);
            ++p;
        }
    }
}

template <>
void StringBase<wchar_t>::removeLastChar()
{
    if (m_data) {
        ensureUniqueBufferOfSize(m_data->length, true, 0, 0, 0, 0);
        int len = m_data->length - 1;
        if (len > 0) {
            m_data->data[len] = 0;
            m_data->length = len;
        } else releaseBuffer();
    }
}

template <>
void StringBase<wchar_t>::toLower()
{
    if (m_data) {
        ensureUniqueBufferOfSize(m_data->length, true, 0, 0, 0, 0);
        wchar_t *p = m_data->data;
        wchar_t *end = p + m_data->length;
        while (p != end) {
            wchar_t c = *p;
            *p = Rva00887010Wide(c);
            ++p;
        }
    }
}

template <>
void StringBase<wchar_t>::toUpper()
{
    if (m_data) {
        ensureUniqueBufferOfSize(m_data->length, true, 0, 0, 0, 0);
        wchar_t *p = m_data->data;
        wchar_t *end = p + m_data->length;
        while (p != end) {
            wchar_t c = *p;
            *p = Rva00887030Wide(c);
            ++p;
        }
    }
}
//
// File-static skipSeps / skipNonSeps for StringBase::nextToken.
// Retail calls them with the string in EAX and the separator set in EDI:
// MSVC 7.1's private convention for a static whose every call site it can
// see: StringBase<char>::nextToken below.

static char *skipSeps(char *p, const char *seps);
static char *skipNonSeps(char *p, const char *seps);

// Retail 0x008880E0.
template <>
bool StringBase<char>::nextToken(StringBase<char> *tok, const char *seps)
{
	if (m_data == 0 || m_data->length == 0 || tok == this)
		return false;
	if (seps == 0)
		seps = " \n\r\t";
	char *start = skipSeps(&m_data->data[0], seps);
	char *end = skipNonSeps(start, seps);
	if (end > start)
	{
		int len = end - start;
		char *tmp = tok->getBufferForRead(len);
		memcpy(tmp, start, len);
		tmp[len] = 0;
		set(end, (m_data ? m_data->length : 0) - (int)(end - &m_data->data[0]));
		return true;
	}
	releaseBuffer();
	tok->releaseBuffer();
	return false;
}

// Retail 0x00887720 and 0x00887760.
static char *skipSeps(char *p, const char *seps)
{
	while (*p && Rva008872E0Scan(seps, *p))
		++p;
	return p;
}

static char *skipNonSeps(char *p, const char *seps)
{
	while (*p && !Rva008872E0Scan(seps, *p))
		++p;
	return p;
}
//
// File-static wchar skipSeps / skipNonSeps for StringBase<wchar_t>::nextToken.
// Retail calls them with the string in EAX and the separator set in EBX.

static unsigned short *skipSepsW(unsigned short *p, const unsigned short *seps);
static unsigned short *skipNonSepsW(unsigned short *p, const unsigned short *seps);

// Retail 0x008889B0.
template <>
bool StringBase<wchar_t>::nextToken(StringBase<wchar_t> *tok, const wchar_t *seps)
{
	if (m_data == 0 || m_data->length == 0 || tok == this)
		return false;
	if (seps == 0)
		seps = L" \n\r\t";
	wchar_t *start = skipSepsW(&m_data->data[0], seps);
	wchar_t *end = skipNonSepsW(start, seps);
	if (end > start)
	{
		int len = end - start;
		wchar_t *tmp = tok->getBufferForRead(len);
		memcpy(tmp, start, len * sizeof(wchar_t));
		tmp[len] = 0;
		set(end, (m_data ? m_data->length : 0) - (int)(end - &m_data->data[0]));
		return true;
	}
	releaseBuffer();
	tok->releaseBuffer();
	return false;
}

static unsigned short *skipSepsW(unsigned short *p, const unsigned short *seps)
{
	while (*p && Rva00887300Scan(seps, *p))
		++p;
	return p;
}

static unsigned short *skipNonSepsW(unsigned short *p, const unsigned short *seps)
{
	while (*p && !Rva00887300Scan(seps, *p))
		++p;
	return p;
}
template <>
inline void StringBase<char>::swap(StringBase<char> &other)
{
	Rva00887240Swap(m_data, other.m_data);
}

template <>
inline void StringBase<wchar_t>::swap(StringBase<wchar_t> &other)
{
	Rva00887240Swap(m_data, other.m_data);
}

template class StringBase<char>;
template class StringBase<wchar_t>;

bool operator<(const StringBase<char> &left, const StringBase<char> &right)
{
    return left.compare(right) < 0;
}

bool operator<(const StringBase<wchar_t> &left, const StringBase<wchar_t> &right)
{
    return left.compare(right) < 0;
}

bool operator!=(const StringBase<char> &left, const char *right)
{
    return left.compare(right) != 0;
}

// COMDAT, because the Apt and menu files emit equal copies of 0x000AA230.
inline __declspec(noinline) bool operator==(const StringBase<char> &left, const char *right)
{
    return left.compare(right) == 0;
}

// The call below keeps the COMDAT in this object.
// ?forceStringBaseEqualsLiteral@@YA_NABV?$StringBase@D@@PBD@Z absent-from-retail
bool forceStringBaseEqualsLiteral(const StringBase<char> &left, const char *right)
{
    return left == right;
}

bool operator==(const StringBase<char> &left, const StringBase<char> &right)
{
    return left.compare(right) == 0;
}

bool operator==(const StringBase<wchar_t> &left, const StringBase<wchar_t> &right)
{
    return left.compare(right) == 0;
}

bool operator!=(const StringBase<char> &left, const StringBase<char> &right)
{
    return left.compare(right) != 0;
}

bool operator!=(const StringBase<wchar_t> &left, const StringBase<wchar_t> &right)
{
    return left.compare(right) != 0;
}

Debug &operator<<(Debug &debug, const StringBase<char> &str)
{
    DebugStringOutputShim &output = *(DebugStringOutputShim *)&debug;
    output.write(str.str());
    return debug;
}

template <>
bool operator!=<char>(const char *left, const StringBase<char> &right)
{
    return right.compare(left) != 0;
}

template <>
__declspec(noinline) bool StringBase<char>::startsWith(const char *str, int len) const
{
    if (str[0] == '\0') {
        return true;
    }
    int myLen = m_data ? m_data->length : 0;
    if (myLen < len) {
        return false;
    }
    return memcmp(&m_data->data[0], str, len) == 0;
}

template <>
inline __declspec(noinline) bool StringBase<char>::startsWith(const char *str) const
{
    return startsWith(str, str ? stringLength(str) : 0);
}

template <>
inline __declspec(noinline) bool StringBase<char>::startsWith(const StringBase<char> &str) const
{
    int len = str.m_data ? str.m_data->length : 0;
    const char *data = str.m_data ? str.m_data->data : "";
    return startsWith(data, len);
}
template <>
inline __declspec(noinline) bool StringBase<char>::startsWithNoCase(const StringBase<char> &str) const
{
    const int len = str.m_data ? str.m_data->length : 0;
    const char *data = str.m_data ? &str.m_data->data[0] : "";
    return startsWithNoCase(data, len);
}

template <>
inline __declspec(noinline) void StringBase<char>::concat(const StringBase<char> &str)
{
    const int len = str.m_data ? str.m_data->length : 0;
    const char *data = str.m_data ? &str.m_data->data[0] : "";
    concat(data, len);
}

template <>
inline __declspec(noinline) void StringBase<wchar_t>::concat(const StringBase<wchar_t> &str)
{
    const int len = str.m_data ? str.m_data->length : 0;
    const wchar_t *data = str.m_data ? &str.m_data->data[0] : L"";
    concat(data, len);
}

template <>
bool StringBase<char>::endsWithNoCase(const StringBase<char> &str) const
{
    const int len = str.m_data ? str.m_data->length : 0;
    const char *data = str.m_data ? &str.m_data->data[0] : "";
    return endsWithNoCase(data, len);
}

template <>
inline __declspec(noinline) bool StringBase<char>::startsWithNoCase(const char *str) const
{
    return startsWithNoCase(str, str ? stringLength(str) : 0);
}

template <>
bool StringBase<wchar_t>::endsWithNoCase(const StringBase<wchar_t> &str) const
{
    const int len = str.m_data ? str.m_data->length : 0;
    const wchar_t *data = str.m_data ? &str.m_data->data[0] : L"";
    return endsWithNoCase(data, len);
}
// Retail 0x00887920: wide less-than through StringBase<wchar_t>::
// compareNoCase. The callee rides the ILT thunk j_0001609f (route
// b_0009efe0) to the wide compareNoCase at 0x0009EFE0, declared out
// of line the way the languagefilter shim routes retail's call.
// __stdcall is what makes the epilogue (ret 8) and size (26 B);
// the cdecl template operator< at 0x0054EB50 ends in a bare ret.

bool __stdcall Rva00887920LessNoCase(const StringBase<unsigned short> &left, const StringBase<unsigned short> &right)
{
	return left.compareNoCase(right) < 0;
}

// Retail has these copies. The narrow ones and the wide comparison without case have no caller left here.
template int Compare(const char *, int, const char *, int, StringComparer);
template int Compare(const wchar_t *, int, const wchar_t *, int, StringComparer);
template int Compare(const char *, int, const char *, int, StringNoCaseComparer);
template int Compare(const wchar_t *, int, const wchar_t *, int, StringNoCaseComparer);
// ?forceNarrowComparer@@YAP8StringComparer@@BEHPBD0H@ZXZ absent-from-retail
int (StringComparer::*forceNarrowComparer())(const char *, const char *, int) const { return &StringComparer::operator(); }
// ?forceNarrowNoCaseComparer@@YAP8StringNoCaseComparer@@BEHPBD0H@ZXZ absent-from-retail
int (StringNoCaseComparer::*forceNarrowNoCaseComparer())(const char *, const char *, int) const { return &StringNoCaseComparer::operator(); }

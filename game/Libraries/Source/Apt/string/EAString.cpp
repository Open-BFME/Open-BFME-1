// cl: /O2 /DNDEBUG /MD /EHsc

// Retail 0x0089F730 compares a suffix with an EAStringC buffer and replaces
// the object with Left(size - suffixSize) when the suffix matches. The address
// derived method name keeps the original Apt string identity unresolved.

#include "../../../../GameEngine/Include/Common/ScalarTypes.h"

#define _CRTIMP
#include <stdio.h>
#include <string.h>
#include <stdarg.h>
#pragma intrinsic(strlen,memcmp,memcpy)

struct EAStringData
{
	unsigned short refCount;
	unsigned short size;
	unsigned short maxSize;
	unsigned short hash;
};

struct BfmeStringPool3AF0
{
	void *(__cdecl *allocate)(unsigned int);
	void (__cdecl *free)(void *);
};

extern BfmeStringPool3AF0 *g_rva01337A30AllocPair;

class Rva8CD130String;
class EAStringC
{
	EAStringData *data;
	enum CBPushZero { CB_NO_PUSH_ZERO, CB_PUSH_ZERO };
	__declspec(noinline) void ChangeBuffer(unsigned int reserve, unsigned int offset,
		unsigned int copy, CBPushZero pushZero, unsigned int internalSize);
	friend class Rva8CD130String;

	EAStringC(EAStringData *value) : data(value) { ++data->refCount; }
	EAStringC(const EAStringC &other) : data(other.data) { ++data->refCount; }

public:
	class StringDataC;

	EAStringC();

	__forceinline EAStringC &operator=(const EAStringC &other)
	{
		++other.data->refCount;
		EAStringData *old = data;
		if (--old->refCount == 0)
			g_rva01337A30AllocPair->free(old);
		data = other.data;
		return *this;
	}

	int Find(const char *s, int start);
	int Find(char c, int start);
	EAStringC Mid(int start) const;
	EAStringC Mid(int start, int count) const;
	void rva0089ECD0(const char *format, ...);
	__declspec(noinline) EAStringC(unsigned int nSize);
	~EAStringC()
	{
		EAStringData *old = data;
		if (--old->refCount == 0)
			g_rva01337A30AllocPair->free(old);
	}

	EAStringC rva0089E0C0(const EAStringC &other) const;
	EAStringC rva0089E930(const char *other) const;
	friend EAStringC rva0089EB30(const char *prefix, const EAStringC &text);
	EAStringC(const char *text);
	EAStringC Left(int count) const;
	char *GetInternalBuffer() const { return reinterpret_cast<char *>(data) + 8; }
	Bool rva0089F730(const char *suffix);
	int rva0089E2B0(const char *find, const char *replacement);
};

// The static empty block has an eight-byte header and eight bytes of text.
// A dynamically allocated string only guarantees the header before its text.
extern EAStringC::StringDataC g_rva012D5298Empty;
static inline EAStringData *sharedEmptyString012D5298()
{
	return (EAStringData *)&g_rva012D5298Empty;
}

inline EAStringC::EAStringC()
{
	data = sharedEmptyString012D5298();
	++data->refCount;
}

Bool EAStringC::rva0089F730(const char *suffix)
{
	unsigned int size = data->size;
	unsigned int suffixSize = strlen(suffix);
	if (size < suffixSize)
		return false;
	if (memcmp(GetInternalBuffer() + size - suffixSize, suffix, suffixSize) == 0)
	{
		*this = Left(size - suffixSize);
		return true;
	}
	return false;
}

// Address-derived emission view. Original class and member identities unknown.
// Native wrapper: entry ECX, one stack byte, RET4; forwards callee EAX.
class Rva0089EFE0
{
public:
    int method(char value);
};

int Rva0089EFE0::method(char value)
{
    char text[2] = "*";
    text[0] = value;
    return reinterpret_cast<EAStringC *>(this)->rva0089E2B0(text, "");
}

class BfmeStrVKI
{
public:
	__declspec(noinline) void bfmeSetVKI(const char *s);
	BfmeStrVKI &assignRva00891B50(const char *s);
	EAStringData *m_bfme00;
};

void BfmeStrVKI::bfmeSetVKI(const char *s)
{
	if (*s == 0)
	{
		m_bfme00 = sharedEmptyString012D5298();
		++sharedEmptyString012D5298()->refCount;
		return;
	}
	int len = strlen(s);
	unsigned sz = (len + 0xc) & ~3;
	m_bfme00 = (EAStringData *)g_rva01337A30AllocPair->allocate(sz);
	m_bfme00->refCount = 1;
	m_bfme00->maxSize = (unsigned short)(sz - 9);
	m_bfme00->size = (unsigned short)len;
	m_bfme00->hash = 0;
	memcpy((char *)m_bfme00 + 8, s, len + 1);
}

BfmeStrVKI &BfmeStrVKI::assignRva00891B50(const char *s)
{
	bfmeSetVKI(s);
	return *this;
}

class Rva8CD130String
{
    EAStringData *m_data;
public:
    Rva8CD130String(const char *text) { ((BfmeStrVKI *)this)->bfmeSetVKI(text); }
    ~Rva8CD130String()
    {
        EAStringData *old = m_data;
        if (--old->refCount == 0) g_rva01337A30AllocPair->free(old);
    }
    Rva8CD130String &operator=(const Rva8CD130String &other)
    {
        ++other.m_data->refCount;
        EAStringData *old = m_data;
        if (--old->refCount == 0) g_rva01337A30AllocPair->free(old);
        m_data = other.m_data;
        return *this;
    }
    Rva8CD130String &rva0089EA60Append(const char *text);
};

// Open BFME 2: Code/Libraries/Source/EA/Apt/AptString/EAStringCRefCount.cpp.
Rva8CD130String &Rva8CD130String::rva0089EA60Append(const char *text)
{
    unsigned oldSize = m_data->size;
    if (oldSize == 0)
    {
        Rva8CD130String tmp(text);
        operator=(tmp);
        return *this;
    }
    unsigned len = strlen(text);
    if (len == 0) return *this;
    unsigned newSize = oldSize + len;
    ((EAStringC *)this)->ChangeBuffer(newSize, 0, oldSize, EAStringC::CB_NO_PUSH_ZERO, newSize);
    memcpy((char *)m_data + sizeof(EAStringData) + oldSize, text, len + 1);
    return *this;
}

int EAStringC::Find(const char *s, int start)
{
	if (start >= (int)data->size)
		return -1;
	if (start < 0)
		start = 0;
	char *found = strstr(GetInternalBuffer() + start, s);
	if (found)
		return found - GetInternalBuffer();
	return -1;
}

int EAStringC::Find(char c, int start)
{
	if (start >= (int)data->size)
		return -1;
	if (start < 0)
		start = 0;
	char *found = strchr(GetInternalBuffer() + start, c);
	if (found)
		return found - GetInternalBuffer();
	return -1;
}

// Pick-any copy: Mid, Left and Suffix all carry this retail body (0x0089E570).
inline __declspec(noinline) void EAStringC::ChangeBuffer(unsigned int reserve, unsigned int offset,
	unsigned int copy, CBPushZero pushZero, unsigned int internalSize)
{
	EAStringData *oldData = data;
	EAStringC *self = this;
	if (oldData->refCount == 1 && reserve <= oldData->maxSize)
	{
		if (offset != 0)
			memmove((char *)oldData + sizeof(EAStringData),
				(char *)oldData + sizeof(EAStringData) + offset, copy);

		self->data->size = (unsigned short)internalSize;
		self->data->hash = 0;
		if (pushZero != CB_NO_PUSH_ZERO)
			((char *)self->data + sizeof(EAStringData))[internalSize] = 0;
		return;
	}

	if (reserve != 0)
	{
		unsigned int allocationSize = (reserve + (reserve >> 3) + 0xc) & ~3;
		self->data = (EAStringData *)g_rva01337A30AllocPair->allocate(allocationSize);
		self->data->refCount = 1;
		self->data->maxSize = (unsigned short)(allocationSize - 9);
		self->data->size = (unsigned short)internalSize;
		self->data->hash = 0;
		memcpy((char *)self->data + sizeof(EAStringData),
			(char *)oldData + sizeof(EAStringData) + offset, copy);
		if (pushZero != CB_NO_PUSH_ZERO)
			((char *)self->data + sizeof(EAStringData))[internalSize] = 0;
	}
	else
	{
		self->data = sharedEmptyString012D5298();
		++sharedEmptyString012D5298()->refCount;
	}

	if (--oldData->refCount == 0)
		g_rva01337A30AllocPair->free(oldData);
}

EAStringC EAStringC::Mid(int start) const
{
	if (start <= 0)
		return *this;

	int size = data->size - start;
	if (size <= 0)
		return EAStringC();

	EAStringC result(data);
	result.ChangeBuffer(size, start, size, CB_PUSH_ZERO, size);
	return result;
}

EAStringC EAStringC::Mid(int start, int count) const
{
	int effectiveStart = start;
	int adjustedCount = count;
	if (start < 0)
	{
		adjustedCount += start;
		effectiveStart = 0;
	}
	if (adjustedCount <= 0)
		return EAStringC();

	int size = data->size - effectiveStart;
	if (size <= 0)
		return EAStringC();
	if (adjustedCount < size)
		size = adjustedCount;

	EAStringC result(data);
	result.ChangeBuffer(size, start, size, CB_PUSH_ZERO, size);
	return result;
}

// The formatting paths inline the buffer change with zero copy length.
struct EAStringView
{
	enum CBPushZero
	{
		CB_NO_PUSH_ZERO,
		CB_PUSH_ZERO
	};

	__forceinline void ChangeBuffer(unsigned int reserve, unsigned int offset,
		unsigned int copy, CBPushZero pushZero, unsigned int internalSize)
	{
		EAStringData *oldData = data;
		EAStringView *self = this;
		if (oldData->refCount == 1 && reserve <= oldData->maxSize)
		{
			self->data->size = (unsigned short)internalSize;
			self->data->hash = 0;
			if (pushZero != CB_NO_PUSH_ZERO)
				((char *)(self->data + 1))[internalSize] = 0;
			return;
		}

		// The null test folds away, but it keeps the address in a register of its
		// own across the allocation, as retail does.
		const char *source = oldData ? (char *)(oldData + 1) + offset : 0;
		if (reserve != 0)
		{
			unsigned int allocationSize = (reserve + (reserve >> 3) + 0xc) & ~3;
			self->data = (EAStringData *)g_rva01337A30AllocPair->allocate(allocationSize);
			self->data->refCount = 1;
			self->data->maxSize = (unsigned short)(allocationSize - 9);
			self->data->size = (unsigned short)internalSize;
			self->data->hash = 0;
			memcpy((char *)(self->data + 1), source, copy);
			if (pushZero != CB_NO_PUSH_ZERO)
				((char *)(self->data + 1))[internalSize] = 0;
		}
		else
		{
			self->data = sharedEmptyString012D5298();
			++sharedEmptyString012D5298()->refCount;
		}

		if (--oldData->refCount == 0)
			g_rva01337A30AllocPair->free(oldData);
	}

	EAStringData *data;
};

void EAStringC::rva0089ECD0(const char *format, ...)
{
	unsigned int extra = strlen(format) * 4;
	unsigned int oldSize = data->size;
	va_list args;
	va_start(args, format);
	char *buffer;
	int written;
	for (;;)
	{
		((EAStringView *)this)->ChangeBuffer(oldSize + extra, 0, 0, EAStringView::CB_NO_PUSH_ZERO, 0);
		buffer = (char *)(data + 1);
		written = _vsnprintf(buffer + oldSize, data->maxSize - oldSize, format, args);
		if (written >= 0)
			break;
		extra *= 2;
	}
	buffer[oldSize + written] = 0;
	data->size = (unsigned short)(oldSize + written);
	data->hash = 0;
	va_end(args);
}

void rva0089EDF0(BfmeStrVKI *self, const char *format, ...)
{
	EAStringView *string = (EAStringView *)self;
	unsigned int extra = strlen(format) * 4;
	va_list args;
	va_start(args, format);
	char *buffer;
	int written;
	for (;;)
	{
		string->ChangeBuffer(extra, 0, 0, EAStringView::CB_NO_PUSH_ZERO, 0);
		buffer = (char *)(string->data + 1);
		written = _vsnprintf(buffer, string->data->maxSize, format, args);
		if (written >= 0)
			break;
		extra *= 2;
	}
	buffer[written] = 0;
	string->data->size = (unsigned short)written;
	string->data->hash = 0;
	va_end(args);
}

inline __declspec(noinline) EAStringC::EAStringC(unsigned int nSize)
{
	if (nSize)
	{
		unsigned int alloc = (nSize + 12) & ~3u;
		data = (EAStringData *)g_rva01337A30AllocPair->allocate(alloc);
		data->refCount = 1;
		data->maxSize = (unsigned short)(alloc - 9);
		data->size = 0;
		data->hash = 0;
		reinterpret_cast<char *>(data)[sizeof(EAStringData)] = 0;
	}
	else
	{
		data = sharedEmptyString012D5298();
		++sharedEmptyString012D5298()->refCount;
	}
}

// Replaces every "find" in the string and returns how many there were.
int EAStringC::rva0089E2B0(const char *find, const char *replacement)
{
	int findLength = strlen(find);
	if (findLength == 0)
		return 0;

	int replacementLength = strlen(replacement);

	int count = 0;
	const char *next = GetInternalBuffer();
	while ((next = strstr(next, find)) != 0)
	{
		++count;
		next += findLength;
	}
	if (count == 0)
		return 0;

	int newLength = data->size;
	newLength += (replacementLength - findLength) * count;
	EAStringC result(newLength);
	const char *source = GetInternalBuffer();
	char *destinationStart = result.GetInternalBuffer();
	char *destination = destinationStart;

	for (int i = 0; i < count; ++i)
	{
		const char *match = strstr(source, find);
		int prefixLength = static_cast<int>(match - source);
		if (prefixLength != 0)
		{
			memcpy(destination, source, prefixLength);
			destination += prefixLength;
		}
		source = match + findLength;
		memcpy(destination, replacement, replacementLength);
		destination += replacementLength;
	}

	int tailLength = newLength - static_cast<int>(destination - destinationStart);
	if (tailLength != 0)
	{
		memcpy(destination, source, tailLength);
		destination += tailLength;
	}
	*destination = 0;
	result.data->size = static_cast<unsigned short>(newLength);
	result.data->hash = 0;

	*this = result;
	return count;
}

inline EAStringC::EAStringC(const char *text) { ((BfmeStrVKI *)this)->bfmeSetVKI(text); }

EAStringC EAStringC::rva0089E0C0(const EAStringC &other) const
{
	unsigned int thisSize = data->size;
	if (thisSize == 0)
		return other;

	unsigned int otherSize = other.data->size;
	if (otherSize == 0)
		return *this;

	EAStringC result(thisSize + otherSize);
	EAStringData *resultData = result.data;
	char *dst = (char *)(resultData + 1);
	memcpy(dst, GetInternalBuffer(), thisSize);
	memcpy(dst + thisSize, other.GetInternalBuffer(), otherSize);
	(dst + otherSize)[thisSize] = 0;
	resultData->size = thisSize + otherSize;
	data->hash = 0;
	return result;
}

EAStringC EAStringC::rva0089E930(const char *other) const
{
	unsigned int thisSize = data->size;
	if (thisSize == 0)
		return EAStringC(other);

	unsigned int otherSize = strlen(other);
	if (otherSize == 0)
		return *this;

	EAStringC result(thisSize + otherSize);
	const char *source = GetInternalBuffer();
	EAStringData *resultData = result.data;
	char *dst = (char *)(resultData + 1);
	memcpy(dst, source, thisSize);
	memcpy(dst + thisSize, other, otherSize);
	(dst + otherSize)[thisSize] = 0;
	resultData->size = thisSize + otherSize;
	data->hash = 0;
	return EAStringC(resultData);
}

// Retail 0x0089EB30: the C-string prefix followed by text, returned by value.
EAStringC rva0089EB30(const char *prefix, const EAStringC &text)
{
	unsigned int textSize = text.data->size;
	if (textSize == 0)
		return EAStringC(prefix);
	unsigned int prefixSize = strlen(prefix);
	if (prefixSize == 0)
		return text;
	EAStringC result(prefixSize + textSize);
	EAStringData *resultData = result.data;
	char *dst = (char *)(resultData + 1);
	memcpy(dst, prefix, prefixSize);
	char *tail = dst + prefixSize;
	memcpy(tail, text.GetInternalBuffer(), textSize);
	tail[textSize] = 0;
	resultData->size = textSize + prefixSize;
	resultData->hash = 0;
	return result;
}

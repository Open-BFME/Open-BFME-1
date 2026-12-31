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
	friend class BfmeUtf8String008A01F0;
	friend class BfmeUtf8String008A00C0;
	friend class BfmeBufVKG;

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

	void setCodepoint0089DE40(int cp);
	int rva0089EEF0(int start, int count);
	EAStringC rva0089F0E0(int count) const;
	EAStringC &MakeLower();
	EAStringC &MakeUpper();
	EAStringC &rva0089F420( const char *characters );
	EAStringC &TrimRight(const char *pStrText);
	EAStringC &rva0089F640(const char *pStrText);
	bool rva0089F660(const char *pStrText);
	int bfmeUtf8Length() const;
	EAStringC utf8Suffix0089FAC0(int start) const;
	EAStringC utf8Mid0089FBC0(int start, int count) const;
	EAStringC &rva0089FDA0(const char *source, int limit);
	EAStringC &UTF8_Initialize008A0320(int value);
	EAStringC &Assign(const EAStringC &other);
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
    Int find0089FF80(const char *text, Int start);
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

	__forceinline void append(const char *text, unsigned int limit)
	{
		const char *next = text;
		unsigned int count = 0;
		while (count < limit)
		{
			if (*next++ == 0)
				break;
			++count;
		}
		if (count == 0)
			return;
		unsigned int oldSize = data->size;
		unsigned int newSize = oldSize + count;
		ChangeBuffer(newSize, 0, oldSize, CB_PUSH_ZERO, newSize);
		memcpy((char *)(data + 1) + oldSize, text, count);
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

// ?utf8SeqLenFromLead@@YAHPBD@Z
int utf8SeqLenFromLead(const char* s)
{
	unsigned char c = *(const unsigned char*)s;
	if (c <= 0x7f) return 1;
	if ((c & 0xe0) == 0xc0) return 2;
	return (c & 0xf0) != 0xe0 ? 4 : 3;
}

// ?utf8EncodedLength@@YAHH@Z
// Open-BFME7: UTF-8 encoded length of a code point (46 B at 0x0089DD10; the
// lead-byte twin at 0x0089DCE0 appears above).
int utf8EncodedLength(int c)
{
	if (c < 0x80)
		return 1;
	if (c < 0x800)
		return 2;
	if (c < 0x10000)
		return 3;
	return 4;
}

// RVA0089DD40..0089DDBC, 124 bytes. Prior native leaf ends RET89DD3D,
// then two INT3; this complete stack-argument entry ends RET89DDBB, then
// four INT3 before the separate encoder at89DDC0. No caller/name witness.
// The address keeps the identity opaque. See identity_evidence/0089dd40.md.
// Preserve retail: every remaining non-ASCII lead takes the four-byte arm;
// this does not validate continuation bytes or malformed sequences.
int rva0089DD40(const char* src)
{
	const unsigned char* p = (const unsigned char*)src;
	unsigned char c = p[0];
	int value;
	if (c <= 0x7F) {
		value = c;
	} else if ((c & 0xE0) == 0xC0) {
		value = ((c & 0x1F) << 6) | (p[1] & 0x3F);
	} else if ((c & 0xF0) == 0xE0) {
		value = ((((c & 0x0F) << 6) | (p[1] & 0x3F)) << 6) | (p[2] & 0x3F);
	} else {
		value = ((((((c & 0x07) << 6) | (p[1] & 0x3F)) << 6) | (p[2] & 0x3F)) << 6) | (p[3] & 0x3F);
	}
	return value;
}

// ?encodeUtf8Rva0089DDC0@@YAXPADH@Z
void encodeUtf8Rva0089DDC0(char* dst, int cp)
{
	if (cp < 0x80) {
		*dst = (char)cp;
		return;
	}
	if (cp < 0x800) {
		dst[0] = (char)(0xC0 | (cp >> 6));
		dst[1] = (char)(0x80 | (cp & 0x3F));
		return;
	}
	if (cp < 0x10000) {
		dst[0] = (char)(0xE0 | (cp >> 12));
		dst[1] = (char)(0x80 | ((cp >> 6) & 0x3F));
		dst[2] = (char)(0x80 | (cp & 0x3F));
		return;
	}
	dst[0] = (char)(0xF0 | (cp >> 18));
	dst[1] = (char)(0x80 | ((cp >> 12) & 0x3F));
	dst[2] = (char)(0x80 | ((cp >> 6) & 0x3F));
	dst[3] = (char)(0x80 | (cp & 0x3F));
}

void EAStringC::setCodepoint0089DE40(int cp)
{
	char *text = reinterpret_cast<char *>(data) + 8;
	if (cp < 0x80)
	{
		text[0] = (char)cp;
		text[1] = 0;
		data->size = 1;
		data->hash = 0;
		return;
	}
	if (cp < 0x800)
	{
		text[0] = (char)((cp >> 6) | 0xC0);
		text[1] = (char)((cp & 0x3F) | 0x80);
		text[2] = 0;
		data->size = 2;
		data->hash = 0;
		return;
	}
	if (cp < 0x10000)
	{
		text[0] = (char)((cp >> 12) | 0xE0);
		text[1] = (char)(((cp >> 6) & 0x3F) | 0x80);
		text[2] = (char)((cp & 0x3F) | 0x80);
		text[3] = 0;
		data->size = 3;
		data->hash = 0;
		return;
	}
	text[0] = (char)((cp >> 18) | 0xF0);
	text[1] = (char)(((cp >> 12) & 0x3F) | 0x80);
	text[2] = (char)(((cp >> 6) & 0x3F) | 0x80);
	text[3] = (char)((cp & 0x3F) | 0x80);
	text[4] = 0;
	data->size = 4;
	data->hash = 0;
}

// ?decodeUtf8Rva0089DF20@@YAPBDPBDPAH@Z
// UTF-8 decode of one code point (162 B at 0x0089DF20), the reverse of
// encodeUtf8Rva0089DDC0 above.
// Reads a 1-4 byte sequence, stores the code point and returns the byte after
// it. Retail stores through `cp` once, at a shared exit that the compiler
// duplicated into each arm. No direct callers, so the name keeps the address.
const char* decodeUtf8Rva0089DF20(const char* src, int* cp)
{
	const unsigned char* p = (const unsigned char*)src;
	unsigned char c = p[0];
	int value;
	const char* next;
	if (c <= 0x7F) {
		value = c;
		next = src + 1;
	} else if ((c & 0xE0) == 0xC0) {
		value = ((c & 0x1F) << 6) | (p[1] & 0x3F);
		next = src + 2;
	} else if ((c & 0xF0) == 0xE0) {
		value = ((((c & 0x0F) << 6) | (p[1] & 0x3F)) << 6) | (p[2] & 0x3F);
		next = src + 3;
	} else {
		value = ((((((c & 0x07) << 6) | (p[1] & 0x3F)) << 6) | (p[2] & 0x3F)) << 6) | (p[3] & 0x3F);
		next = src + 4;
	}
	*cp = value;
	return next;
}

const char *utf8Advance0089E750(const char *s, int n)
{
	int count = 0;
	volatile const unsigned char *p = reinterpret_cast<const unsigned char *>(s);
	if (n <= 0)
		return s;
	for (;;)
	{
		unsigned char c = *p;
		int value;
		if (c <= 0x7f)
		{
			value = c;
			++p;
		}
		else if ((c & 0xe0) == 0xc0)
		{
			value = c & 0x1f;
			value <<= 6;
			value |= p[1] & 0x3f;
			p += 2;
		}
		else if ((c & 0xf0) == 0xe0)
		{
			value = c & 0x0f;
			value <<= 6;
			value |= p[1] & 0x3f;
			value <<= 6;
			value |= p[2] & 0x3f;
			p += 3;
		}
		else
		{
			value = c & 7;
			value <<= 6;
			value |= p[1] & 0x3f;
			value <<= 6;
			value |= p[2] & 0x3f;
			value <<= 6;
			value |= p[3] & 0x3f;
			p += 4;
		}
		if (value == 0)
			return 0;
		if (++count >= n)
			return reinterpret_cast<const char *>(const_cast<const unsigned char *>(p));
	}
}

int utf8Count0089E800(const char *s)
{
	int count = 0;
	volatile const unsigned char *p = reinterpret_cast<const unsigned char *>(s);
	for (;;)
	{
		unsigned char c = *p;
		int value;
		if (c <= 0x7f)
		{
			value = c;
			++p;
		}
		else if ((c & 0xe0) == 0xc0)
		{
			value = c & 0x1f;
			value <<= 6;
			value |= p[1] & 0x3f;
			p += 2;
		}
		else if ((c & 0xf0) == 0xe0)
		{
			value = c & 0x0f;
			value <<= 6;
			value |= p[1] & 0x3f;
			value <<= 6;
			value |= p[2] & 0x3f;
			p += 3;
		}
		else
		{
			value = c & 7;
			value <<= 6;
			value |= p[1] & 0x3f;
			value <<= 6;
			value |= p[2] & 0x3f;
			value <<= 6;
			value |= p[3] & 0x3f;
			p += 4;
		}
		if (value == 0)
			return count;
		++count;
	}
}

// ?bfmeAppendVKG@BfmeBufVKG@@QAEPAV1@PBDI@Z

extern "C" void *__cdecl memcpy(void *, const void *, unsigned int);
#pragma intrinsic(memcpy)

// The reserve call retail makes here is EAStringC::ChangeBuffer at 0x0089E570.

class BfmeBufVKG : public EAStringC
{
public:
	BfmeBufVKG *bfmeAppendVKG(const char *source, unsigned int limit);
};

BfmeBufVKG *BfmeBufVKG::bfmeAppendVKG(const char *source, unsigned int limit)
{
	unsigned int count = 0;
	const char *scan = source;
	if (limit > 0)
	{
		while (*scan++ != 0 && ++count < limit)
			;
	}
	if (count != 0)
	{
		unsigned int oldSize = data->size;
		unsigned int newSize = oldSize + count;
		ChangeBuffer(newSize, 0, oldSize, EAStringC::CB_PUSH_ZERO, newSize);
		memcpy(reinterpret_cast<char *>(data) + 8 + oldSize,
			source, count);
	}
	return this;
}

int EAStringC::rva0089EEF0(int start, int count)
{
	int end = count + start;
	if (count <= 0)
	{
		EAStringData *oldData = data;
		if (--oldData->refCount == 0)
			g_rva01337A30AllocPair->free(oldData);
		data = (EAStringData *)&g_rva012D5298Empty;
		++((EAStringData *)&g_rva012D5298Empty)->refCount;
		return 0;
	}
	if (end <= 0)
	{
		EAStringData *oldData = data;
		if (--oldData->refCount == 0)
			g_rva01337A30AllocPair->free(oldData);
		data = (EAStringData *)&g_rva012D5298Empty;
		++((EAStringData *)&g_rva012D5298Empty)->refCount;
		return 0;
	}

	if (start < 0)
		start = 0;

	EAStringData *oldData = data;
	int size = oldData->size;
	if (end >= size)
		end = size;

	if (start == 0)
	{
		int newSize = size - end;
		ChangeBuffer(newSize, end, newSize, CB_PUSH_ZERO, newSize);
		return newSize;
	}

	if (end == size)
	{
		ChangeBuffer(start, 0, start, CB_PUSH_ZERO, start);
		return start;
	}

	count = start + (size - end);
	ChangeBuffer(count, 0, start, CB_NO_PUSH_ZERO, count);
	memcpy(reinterpret_cast<char *>(data) + sizeof(EAStringData) + start,
		reinterpret_cast<char *>(oldData) + sizeof(EAStringData) + end, size - end + 1);
	return count;
}

EAStringC EAStringC::Left(int count) const
{
	if (count <= 0)
		return EAStringC();

	unsigned size = data->size;
	if (count >= size)
		return EAStringC(*this);

	EAStringC result(data);
	result.ChangeBuffer(count, 0, count, CB_PUSH_ZERO, count);
	return result;
}

EAStringC EAStringC::rva0089F0E0(int count) const
{
	if (count <= 0)
		return EAStringC();

	int remaining = data->size - count;
	if (remaining <= 0)
		return *this;

	EAStringC result(*this);
	result.ChangeBuffer(count, remaining, count, CB_PUSH_ZERO, count);
	return result;
}

EAStringC &EAStringC::MakeLower()
{
	const unsigned int size = data->size;
	ChangeBuffer(size, 0, size, CB_PUSH_ZERO, size);
	_strlwr(GetInternalBuffer());
	return *this;
}

EAStringC &EAStringC::MakeUpper()
{
	const unsigned int size = data->size;
	ChangeBuffer(size, 0, size, CB_PUSH_ZERO, size);
	_strupr(GetInternalBuffer());
	return *this;
}

EAStringC &EAStringC::rva0089F420( const char *characters )
{
	unsigned int size = data->size;
	const char *character = GetInternalBuffer();
	unsigned int count = 0;
	while (count < size)
	{
		char value = *character;
		++character;
		if (strchr( characters, value ) == 0)
			break;
		++count;
	}
	EAStringC result;
	result = Mid(count);
	*this = result;
	return *this;
}

EAStringC &EAStringC::TrimRight(const char *pStrText)
{
	const unsigned int uSize = data->size;
	const char *p = GetInternalBuffer() + uSize - 1;
	unsigned int uTrim = 0;
	while (uTrim < uSize)
	{
		char c = *p;
		--p;
		if (!strchr(pStrText, c))
			break;
		++uTrim;
	}
	EAStringC result;
	result = Left(static_cast<int>(uSize - uTrim));
	*this = result;
	return *this;
}

// 0x0089F640: unreferenced, directly after the trim above: runs the forward
// character-set scan 0x0089F420 and then this trim with
// the same set, returning the trim's result. Address-qualified name.
EAStringC &EAStringC::rva0089F640(const char *pStrText)
{
	rva0089F420(pStrText);
	return TrimRight(pStrText);
}

bool EAStringC::rva0089F660(const char *pStrText)
{
	unsigned int uLength = strlen(pStrText);
	if (data->size >= uLength && memcmp(GetInternalBuffer(), pStrText, uLength) == 0)
	{
		*this = Mid(static_cast<int>(uLength));
		return true;
	}
	return false;
}

class BfmeUtf8Cursor0089F810
{
	struct StringData
	{
		unsigned short m_refCount;
		unsigned short m_size;
		unsigned short m_maxSize;
		unsigned short m_hash;
	};

	StringData *m_data;

public:
	const unsigned char *after(int index) const;
};

const unsigned char *BfmeUtf8Cursor0089F810::after(int index) const
{
	int value;
	volatile const unsigned char *p = reinterpret_cast<const unsigned char *>(m_data) + 8;
	int count = 0;
	if (index <= 0)
		return const_cast<const unsigned char *>(p);
	for (;;)
	{
		unsigned char c = *p;
		if (c <= 0x7f)
		{
			value = c;
			++p;
		}
		else if ((c & 0xe0) == 0xc0)
		{
			value = c & 0x1f;
			value <<= 6;
			value |= p[1] & 0x3f;
			p += 2;
		}
		else if ((c & 0xf0) == 0xe0)
		{
			value = ((c & 0x0f) << 6) | (p[1] & 0x3f);
			value = (p[2] & 0x3f) | (value << 6);
			p += 3;
		}
		else
		{
			value = c & 7;
			value <<= 6;
			value |= p[1] & 0x3f;
			value <<= 6;
			value |= p[2] & 0x3f;
			value <<= 6;
			value |= p[3] & 0x3f;
			p += 4;
		}
		if (value == 0)
			return 0;
		++count;
		if (count >= index)
			return const_cast<const unsigned char *>(p);
	}
}

class BfmeUtf8Cursor0089F8D0
{
	// Opaque 8-byte string header; the UTF-8 bytes follow it.
	struct StringData;

	StringData *m_data;

public:
	int charAt(int index) const;
};

int BfmeUtf8Cursor0089F8D0::charAt(int index) const
{
	int value;
	if (index < 0)
		return -1;
	volatile const unsigned char *p = reinterpret_cast<const unsigned char *>(m_data) + 8;
	int count = 0;
	if (index > 0)
	{
		for (;;)
		{
			unsigned char c = *p;
			if (c <= 0x7f)
			{
				value = c;
				++p;
			}
			else if ((c & 0xe0) == 0xc0)
			{
				value = c & 0x1f;
				value <<= 6;
				value |= p[1] & 0x3f;
				p += 2;
			}
			else if ((c & 0xf0) == 0xe0)
			{
				value = ((c & 0x0f) << 6) | (p[1] & 0x3f);
				value = (p[2] & 0x3f) | (value << 6);
				p += 3;
			}
			else
			{
				value = c & 7;
				value <<= 6;
				value |= p[1] & 0x3f;
				value <<= 6;
				value |= p[2] & 0x3f;
				value <<= 6;
				value |= p[3] & 0x3f;
				p += 4;
			}
			if (value == 0)
			{
				p = 0;
				break;
			}
			++count;
			if (count >= index)
				break;
		}
	}
	if (p == 0)
		return -1;
	unsigned char c = *p;
	if (c <= 0x7f)
		return c;
	if ((c & 0xe0) == 0xc0)
	{
		value = c & 0x1f;
		value <<= 6;
		value |= p[1] & 0x3f;
		return value;
	}
	if ((c & 0xf0) == 0xe0)
	{
		value = ((c & 0x0f) << 6) | (p[1] & 0x3f);
		value = (p[2] & 0x3f) | (value << 6);
		return value;
	}
	value = (((c & 7) << 12) | ((p[1] & 0x3f) << 6) | (p[2] & 0x3f)) << 6 | (p[3] & 0x3f);
	return value;
}

int EAStringC::bfmeUtf8Length() const
{
	int count = 0;
	volatile const unsigned char *p = reinterpret_cast<const unsigned char *>(data) + 8;
	int value;
	for (;;)
	{
		unsigned char c = *p;
		if (c <= 0x7f)
		{
			value = c;
			++p;
		}
		else if ((c & 0xe0) == 0xc0)
		{
			value = c & 0x1f;
			value <<= 6;
			value |= p[1] & 0x3f;
			p += 2;
		}
		else if ((c & 0xf0) == 0xe0)
		{
			value = c & 0x0f;
			value <<= 6;
			value |= p[1] & 0x3f;
			value <<= 6;
			value |= p[2] & 0x3f;
			p += 3;
		}
		else
		{
			value = c & 7;
			value <<= 6;
			value |= p[1] & 0x3f;
			value <<= 6;
			value |= p[2] & 0x3f;
			value <<= 6;
			value |= p[3] & 0x3f;
			p += 4;
		}
		if (value == 0)
			break;
		++count;
	}
	return count;
}

static __forceinline const unsigned char *utf8Advance0089FAC0(const unsigned char *s, int n)
{
	volatile const unsigned char *p = s;
	for (int i = 0; i < n; ++i)
	{
		unsigned char c = *p;
		int value;
		if (c <= 0x7f)
		{
			value = c;
			++p;
		}
		else if ((c & 0xe0) == 0xc0)
		{
			value = c & 0x1f;
			value <<= 6;
			value |= p[1] & 0x3f;
			p += 2;
		}
		else if ((c & 0xf0) == 0xe0)
		{
			value = c & 0x0f;
			value <<= 6;
			value |= p[1] & 0x3f;
			value <<= 6;
			value |= p[2] & 0x3f;
			p += 3;
		}
		else
		{
			value = c & 7;
			value <<= 6;
			value |= p[1] & 0x3f;
			value <<= 6;
			value |= p[2] & 0x3f;
			value <<= 6;
			value |= p[3] & 0x3f;
			p += 4;
		}
		if (value == 0)
			return 0;
	}
	return const_cast<const unsigned char *>(p);
}

EAStringC EAStringC::utf8Suffix0089FAC0(int start) const
{
	int effectiveStart = start;
	if (effectiveStart < 0)
		effectiveStart = 0;

	// The non-null hint keeps the buffer load and header skip as retail schedules them.
	const unsigned char *buffer = reinterpret_cast<const unsigned char *>(data);
	__assume(buffer != 0);
	buffer += 8;
	const unsigned char *first = utf8Advance0089FAC0(buffer, effectiveStart);
	if (first == 0)
		return EAStringC();
	return Mid((int)(first - buffer));
}

static __forceinline const unsigned char *utf8Advance0089FBC0(const unsigned char *s, int n)
{
	volatile const unsigned char *p = s;
	for (int i = 0; i < n; ++i)
	{
		unsigned char c = *p;
		int value;
		if (c <= 0x7f)
		{
			value = c;
			++p;
		}
		else if ((c & 0xe0) == 0xc0)
		{
			value = c & 0x1f;
			value <<= 6;
			value |= p[1] & 0x3f;
			p += 2;
		}
		else if ((c & 0xf0) == 0xe0)
		{
			value = c & 0x0f;
			value <<= 6;
			value |= p[1] & 0x3f;
			value <<= 6;
			value |= p[2] & 0x3f;
			p += 3;
		}
		else
		{
			value = c & 7;
			value <<= 6;
			value |= p[1] & 0x3f;
			value <<= 6;
			value |= p[2] & 0x3f;
			value <<= 6;
			value |= p[3] & 0x3f;
			p += 4;
		}
		if (value == 0)
			return 0;
	}
	return const_cast<const unsigned char *>(p);
}

EAStringC EAStringC::utf8Mid0089FBC0(int start, int count) const
{
	int effectiveStart = start;
	int adjustedCount = count;
	if (start < 0)
	{
		adjustedCount -= start;
		effectiveStart = 0;
	}
	if (adjustedCount <= 0)
		return EAStringC();

	// The non-null hint keeps the buffer load and header skip as retail schedules them.
	const unsigned char *buffer = reinterpret_cast<const unsigned char *>(data);
	__assume(buffer != 0);
	buffer += 8;
	const unsigned char *first = utf8Advance0089FBC0(buffer, effectiveStart);
	if (first == 0)
		return EAStringC();
	const unsigned char *last = utf8Advance0089FBC0(first, adjustedCount);
	if (last == 0)
		return Mid((int)(first - buffer));
	return Mid((int)(first - buffer), (int)(last - first));
}

static __forceinline const char *decodeCodepoint(const char *source, int *codepoint)
{
	const unsigned char *bytes = (const unsigned char *)source;
	unsigned char lead = bytes[0];
	int value;
	const char *next;
	if (lead <= 0x7f)
	{
		value = lead;
		next = source + 1;
	}
	else if ((lead & 0xe0) == 0xc0)
	{
		value = ((lead & 0x1f) << 6) | (bytes[1] & 0x3f);
		next = source + 2;
	}
	else if ((lead & 0xf0) == 0xe0)
	{
		value = ((((lead & 0x0f) << 6) | (bytes[1] & 0x3f)) << 6) | (bytes[2] & 0x3f);
		next = source + 3;
	}
	else
	{
		value = ((((((lead & 0x07) << 6) | (bytes[1] & 0x3f)) << 6) | (bytes[2] & 0x3f)) << 6)
			| (bytes[3] & 0x3f);
		next = source + 4;
	}
	*codepoint = value;
	return next;
}

EAStringC &EAStringC::rva0089FDA0(const char *source, int limit)
{
	const char *scan = source;
	for (int i = 0; i < limit; ++i)
	{
		int codepoint;
		scan = decodeCodepoint(scan, &codepoint);
		if (codepoint == 0)
			break;
	}
	((EAStringView *)this)->append(source, scan - source);
	return *this;
}

Int Rva8CD130String::find0089FF80(const char *text, Int start)
{
	EAStringData *data = m_data;
	unsigned char *buffer = (unsigned char *)data + 8;
	volatile const unsigned char *scan = buffer;
	Int characterIndex = 0;

	while (characterIndex < start)
	{
		unsigned char c = *scan;
		Int value;
		if (c <= 0x7f)
		{
			value = c;
			++scan;
		}
		else if ((c & 0xe0) == 0xc0)
		{
			value = c & 0x1f;
			value <<= 6;
			value |= scan[1] & 0x3f;
			scan += 2;
		}
		else if ((c & 0xf0) == 0xe0)
		{
			value = c & 0x0f;
			value <<= 6;
			value |= scan[1] & 0x3f;
			value <<= 6;
			value |= scan[2] & 0x3f;
			scan += 3;
		}
		else
		{
			value = c & 7;
			value <<= 6;
			value |= scan[1] & 0x3f;
			value <<= 6;
			value |= scan[2] & 0x3f;
			value <<= 6;
			value |= scan[3] & 0x3f;
			scan += 4;
		}

		if (value == 0)
			return -1;
		++characterIndex;
	}

	if (scan == 0)
		return -1;

	Int startByte = scan - buffer;
	if (startByte >= data->size)
		return -1;

	Int searchOffset = startByte;
	if (searchOffset < 0)
		searchOffset = 0;
	char *found = strstr((char *)m_data + searchOffset + 8, text);
	if (found == 0)
		return -1;

	Int foundByte = (Int)found - (Int)m_data - 8;
	if (foundByte < 0)
		return -1;
	Int result = start;
	Int offset = startByte;
	volatile const unsigned char *cursor = buffer;
	if (offset < foundByte)
	{
		do
		{
			unsigned char c = *cursor;
			Int width;
			if (c <= 0x7f)
				width = 1;
			else if ((c & 0xe0) == 0xc0)
				width = 2;
			else if ((c & 0xf0) == 0xe0)
				width = 3;
			else
				width = 4;
			cursor += width;
			offset += width;
			++result;
		} while (offset < foundByte);
	}
	return result;
}

extern "C" int __cdecl tolower(int character);

class BfmeUtf8String008A00C0;

template<int (__cdecl *convert)(int)>
static __forceinline void map(unsigned char *p)
{
	for (;;)
	{
		unsigned char c = *p;
		unsigned char *start = p;
		int value;
		if (c <= 0x7f)
		{
			value = c;
			++p;
		}
		else if ((c & 0xe0) == 0xc0)
		{
			value = c & 0x1f;
			value <<= 6;
			value |= p[1] & 0x3f;
			p += 2;
		}
		else if ((c & 0xf0) == 0xe0)
		{
			value = c & 0x0f;
			value <<= 6;
			value |= p[1] & 0x3f;
			value <<= 6;
			value |= p[2] & 0x3f;
			p += 3;
		}
		else
		{
			value = c & 7;
			value <<= 6;
			value |= p[1] & 0x3f;
			value <<= 6;
			value |= p[2] & 0x3f;
			value <<= 6;
			value |= p[3] & 0x3f;
			p += 4;
		}

		if (value == 0)
			break;
		value = convert(value);
		if (value < 0x80)
		{
			start[0] = (unsigned char)value;
			continue;
		}
		if (value < 0x800)
		{
			start[0] = (unsigned char)((value >> 6) | 0xc0);
			start[1] = (unsigned char)((value & 0x3f) | 0x80);
			continue;
		}
		if (value < 0x10000)
		{
			start[0] = (unsigned char)((value >> 12) | 0xe0);
			start[1] = (unsigned char)(((value >> 6) & 0x3f) | 0x80);
			start[2] = (unsigned char)((value & 0x3f) | 0x80);
			continue;
		}
		start[0] = (unsigned char)((value >> 18) | 0xf0);
		start[1] = (unsigned char)(((value >> 12) & 0x3f) | 0x80);
		start[2] = (unsigned char)(((value >> 6) & 0x3f) | 0x80);
		start[3] = (unsigned char)((value & 0x3f) | 0x80);
	}
}

class BfmeUtf8String008A00C0 : public EAStringC
{
public:
	BfmeUtf8String008A00C0 &map();
};

BfmeUtf8String008A00C0 &BfmeUtf8String008A00C0::map()
{
	BfmeUtf8String008A00C0 *self = this;
	unsigned int size = self->data->size;
	(reinterpret_cast<EAStringC *>(self))->ChangeBuffer(
		size, 0, size, EAStringC::CB_PUSH_ZERO, size);

	unsigned char *p = reinterpret_cast<unsigned char *>(self->GetInternalBuffer());
	::map<tolower>(p);
	return *this;
}

extern "C" int __cdecl toupper(int character);

class BfmeUtf8String008A01F0;

class BfmeUtf8String008A01F0 : public EAStringC
{
public:
	BfmeUtf8String008A01F0 &map();
};

BfmeUtf8String008A01F0 &BfmeUtf8String008A01F0::map()
{
	BfmeUtf8String008A01F0 *self = this;
	unsigned int size = self->data->size;
	(reinterpret_cast<EAStringC *>(self))->ChangeBuffer(
		size, 0, size, EAStringC::CB_PUSH_ZERO, size);

	unsigned char *p = reinterpret_cast<unsigned char *>(self->GetInternalBuffer());
	::map<toupper>(p);
	return *this;
}

EAStringC &EAStringC::UTF8_Initialize008A0320(int value)
{
	EAStringData *oldData = data;
	--oldData->refCount;
	if (oldData->refCount == 0)
		g_rva01337A30AllocPair->free(oldData);

	data = sharedEmptyString012D5298();
	++sharedEmptyString012D5298()->refCount;

	int count;
	if (value < 0x80)
		count = 1;
	else if (value < 0x800)
		count = 2;
	else
		count = 3 + (value >= 0x10000);

	unsigned int size = data->size;
	if (size > (unsigned int)count)
		size = count;
	ChangeBuffer(count, 0, size, EAStringC::CB_PUSH_ZERO, size);

	char *buffer = reinterpret_cast<char *>(data) + sizeof(EAStringData);
	if (value < 0x80)
	{
		buffer[0] = (char)value;
		buffer[1] = 0;
		data->size = 1;
	}
	else if (value < 0x800)
	{
		buffer[0] = (char)((value >> 6) | 0xc0);
		buffer[2] = 0;
		buffer[1] = (char)((value & 0x3f) | 0x80);
		data->size = 2;
	}
	else if (value < 0x10000)
	{
		buffer[0] = (char)((value >> 12) | 0xe0);
		buffer[1] = (char)(((value >> 6) & 0x3f) | 0x80);
		buffer[3] = 0;
		buffer[2] = (char)((value & 0x3f) | 0x80);
		data->size = 3;
	}
	else
	{
		buffer[0] = (char)((value >> 18) | 0xf0);
		buffer[1] = (char)(((value >> 12) & 0x3f) | 0x80);
		buffer[2] = (char)(((value >> 6) & 0x3f) | 0x80);
		buffer[4] = 0;
		buffer[3] = (char)((value & 0x3f) | 0x80);
		data->size = 4;
	}
	data->hash = 0;
	return *this;
}

EAStringC &EAStringC::Assign(const EAStringC &other)
{
	unsigned otherSize = other.data->size;
	unsigned n = data->size;
	if (n > otherSize)
		n = otherSize;
	ChangeBuffer(otherSize, 0, n, CB_PUSH_ZERO, n);
	char *dst = GetInternalBuffer();
	memcpy(dst, other.GetInternalBuffer(), otherSize);
	dst[otherSize] = 0;
	data->size = (unsigned short)otherSize;
	data->hash = other.data->hash;
	return *this;
}

// EAStringC, the Apt library's shared string: one pointer to a counted block
// whose eight-byte header is followed by the text. The class is the one
// string/EAString.cpp, which holds the out-of-line members, is built from.
// Members named after an address are unidentified.
#ifndef EASTRINGC_H
#define EASTRINGC_H

#include "../../../../GameEngine/Include/Common/ScalarTypes.h"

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
	friend class AptString;
	friend class AptValue;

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

	// Members found as separate bodies under other class names. They work on
	// this class's block (reference count, size, capacity, hash, then text).
	EAStringC(int character, unsigned int count);           // 0x0089E030: count copies of one byte
	void allocate(int length);                           // allocates a block for length characters
	bool equalsHashed(const EAStringC *other);               // same block, or same hash and equal ignoring case
	unsigned char cmp(int value);                   // value is below the capacity
	void *replaceChar(char from, char to);                  // replaces every from by to
	bool equalsChars(const char *text);                     // the string starts with text
	bool endsWith(const char *suffix) const;             // the string ends with suffix
	void rva0089E700();                                     // stores the case-folded FNV-1 hash of the text
	int rva0089EFE0(char value);                            // rva0089E2B0 with a one-character pattern and ""
	EAStringC *rva0089F3D0();                               // reverses the text in place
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

#endif

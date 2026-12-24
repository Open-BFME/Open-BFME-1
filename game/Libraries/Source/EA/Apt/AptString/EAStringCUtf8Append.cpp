// cl: /O2 /DNDEBUG /MD
//
// EA Apt string 0x0089FDA0: appends at most `limit` UTF-8 characters of
// `source`.  The decoder only finds the byte where the last character ends; it
// is the body matched out of line at 0x0089DF20.  The buffer change is the one
// matched out of line at 0x0089E570.

#include <string.h>
#pragma intrinsic(memcpy)

struct EAStringData
{
	unsigned short m_refCount;
	unsigned short m_size;
	unsigned short m_maxSize;
	unsigned short m_hash;
};

struct BfmeAllocVKJ
{
	void *(__cdecl *allocate)(unsigned int);
	void (__cdecl *free)(void *);
};

struct BfmeStringPool3AF0;
extern BfmeStringPool3AF0 *g_rva01337A30AllocPair;
#define g_eaStringAllocator ( *(BfmeAllocVKJ **)&g_rva01337A30AllocPair )

class EAStringC
{
public:
	class StringDataC;

	EAStringC &rva0089FDA0(const char *source, int limit);

private:
	EAStringData *m_data;
};

extern EAStringC::StringDataC g_rva012D5298Empty;
#define g_eaEmptyString ( *(EAStringData *)&g_rva012D5298Empty )

// The string's fields with its buffer change inline.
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
		EAStringData *oldData = m_data;
		EAStringView *self = this;
		if (oldData->m_refCount == 1 && reserve <= oldData->m_maxSize)
		{
			self->m_data->m_size = (unsigned short)internalSize;
			self->m_data->m_hash = 0;
			if (pushZero != CB_NO_PUSH_ZERO)
				((char *)(self->m_data + 1))[internalSize] = 0;
			return;
		}

		// The null test folds away, but it keeps the address in a register of its
		// own across the allocation, as retail does.
		const char *source = oldData ? (char *)(oldData + 1) + offset : 0;
		if (reserve != 0)
		{
			unsigned int allocationSize = (reserve + (reserve >> 3) + 0xc) & ~3;
			self->m_data = (EAStringData *)g_eaStringAllocator->allocate(allocationSize);
			self->m_data->m_refCount = 1;
			self->m_data->m_maxSize = (unsigned short)(allocationSize - 9);
			self->m_data->m_size = (unsigned short)internalSize;
			self->m_data->m_hash = 0;
			memcpy((char *)(self->m_data + 1), source, copy);
			if (pushZero != CB_NO_PUSH_ZERO)
				((char *)(self->m_data + 1))[internalSize] = 0;
		}
		else
		{
			self->m_data = &g_eaEmptyString;
			++g_eaEmptyString.m_refCount;
		}

		if (--oldData->m_refCount == 0)
			g_eaStringAllocator->free(oldData);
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
		unsigned int oldSize = m_data->m_size;
		unsigned int newSize = oldSize + count;
		ChangeBuffer(newSize, 0, oldSize, CB_PUSH_ZERO, newSize);
		memcpy((char *)(m_data + 1) + oldSize, text, count);
	}

	EAStringData *m_data;
};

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

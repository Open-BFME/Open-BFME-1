// cl: /O2 /DNDEBUG /MD
//
// EA Apt string printf helpers: 0x0089ECD0 appends formatted text to the string
// and 0x0089EDF0 replaces the string with it.  Both guess the size from the
// format's length and double the guess until _vsnprintf reports that it fits.
// Their inlined buffer change is the body matched out of line at 0x0089E570.

// Retail calls _vsnprintf through its import thunk, not through the IAT slot.
#define _CRTIMP
#include <stdio.h>
#include <string.h>
#include <stdarg.h>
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

	void rva0089ECD0(const char *format, ...);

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

	EAStringData *m_data;
};

void EAStringC::rva0089ECD0(const char *format, ...)
{
	unsigned int extra = strlen(format) * 4;
	unsigned int oldSize = m_data->m_size;
	va_list args;
	va_start(args, format);
	char *buffer;
	int written;
	for (;;)
	{
		((EAStringView *)this)->ChangeBuffer(oldSize + extra, 0, 0, EAStringView::CB_NO_PUSH_ZERO, 0);
		buffer = (char *)(m_data + 1);
		written = _vsnprintf(buffer + oldSize, m_data->m_maxSize - oldSize, format, args);
		if (written >= 0)
			break;
		extra *= 2;
	}
	buffer[oldSize + written] = 0;
	m_data->m_size = (unsigned short)(oldSize + written);
	m_data->m_hash = 0;
	va_end(args);
}

class BfmeStrVKI;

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
		buffer = (char *)(string->m_data + 1);
		written = _vsnprintf(buffer, string->m_data->m_maxSize, format, args);
		if (written >= 0)
			break;
		extra *= 2;
	}
	buffer[written] = 0;
	string->m_data->m_size = (unsigned short)written;
	string->m_data->m_hash = 0;
	va_end(args);
}

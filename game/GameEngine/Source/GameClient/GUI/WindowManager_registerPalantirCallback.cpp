// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/stringinline /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS
// stlport
//
// WindowManager keeps the first Palantir callback registered for each name.
// Retail stores the callback map at WindowManager+0x94.

#include "StringInline.h"
#include <hash_map>
#include <string.h>
#pragma intrinsic(memcmp)

class FunctorWrapperHead
{
public:
	virtual ~FunctorWrapperHead();

	int m_refCount;
};

class Rva0050F8B0FunctorHolder
{
public:
	Rva0050F8B0FunctorHolder( const Rva0050F8B0FunctorHolder &other )
		: m_ptr( other.m_ptr )
	{
		if( m_ptr )
			++m_ptr->m_refCount;
	}

	~Rva0050F8B0FunctorHolder()
	{
		FunctorWrapperHead *p = m_ptr;
		if( p && ( p->m_refCount = p->m_refCount - 1 ) <= 0 )
			delete p;
	}

	FunctorWrapperHead *m_ptr;
};

struct Rva0046AF20Mapped
{
	Rva0046AF20Mapped() : m_ptr( 0 ) {}
	FunctorWrapperHead *m_ptr;
};

namespace rts
{
	template <class T> struct hash;
	template <class T> struct equal_to;

	template <> struct hash<AsciiString>
	{
		unsigned int operator()( AsciiString value ) const;
	};

// Retail's lookups (0x0046A130, 0x0046A200, 0x0046A610) inline this compare: the
// length halfword at +4 and the characters at +8, as RvaHashFindAsciiString.cpp has it.
struct StringBody
{
	int m_refCount;
	unsigned short m_length;
	unsigned short m_capacity;
	char m_text[1];
};

struct StringView
{
	StringBody *m_data;

	__forceinline int compare( const StringView &other ) const
	{
		const int length = other.m_data ? other.m_data->m_length : 0;
		const char *text = other.m_data ? &other.m_data->m_text[0] : "";
		const int ownLength = m_data ? m_data->m_length : 0;
		const char *ownText = m_data ? &m_data->m_text[0] : "";
		int result = memcmp( ownText, text, ownLength < length ? ownLength : length );
		return result != 0 ? result : ownLength - length;
	}
};

template <> struct equal_to<AsciiString>
{
	__forceinline int operator()( const AsciiString &left, const AsciiString &right ) const
	{
		return reinterpret_cast<const StringView &>( left ).compare(
			reinterpret_cast<const StringView &>( right ) ) == 0;
	}
};
}

typedef std::hash_map<AsciiString, Rva0046AF20Mapped,
	rts::hash<AsciiString>, rts::equal_to<AsciiString> > Rva0046AF20Map;

class WindowManager
{
public:
	void registerPalantirCallback( const AsciiString &name,
		Rva0050F8B0FunctorHolder callback );

private:
	unsigned char m_pad[0x94];
	Rva0046AF20Map m_callbacks;
};

// ?registerPalantirCallback@WindowManager@@QAEXABVAsciiString@@VRva0050F8B0FunctorHolder@@@Z
void WindowManager::registerPalantirCallback( const AsciiString &name,
	Rva0050F8B0FunctorHolder callback )
{
	if( callback.m_ptr == 0 )
		return;

	Rva0046AF20Mapped *slot = &m_callbacks[name];
	if( slot->m_ptr != 0 )
		return;

	if( slot != reinterpret_cast<Rva0046AF20Mapped *>( &callback ) )
	{
		FunctorWrapperHead *incoming = callback.m_ptr;
		if( incoming )
			++incoming->m_refCount;
		FunctorWrapperHead *old = slot->m_ptr;
		if( old && ( old->m_refCount = old->m_refCount - 1 ) <= 0 )
			delete old;
		slot->m_ptr = incoming;
	}
}

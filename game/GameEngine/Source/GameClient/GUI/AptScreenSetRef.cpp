// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
//
// Retail 0x004628E0, 144 bytes. Free function: find-or-insert the named
// holder slot on the map at 0x012F1990, then assign the by-value functor
// holder (addref incoming, release the stored pointer through vslot 0).

#include "ascii_string.h"

class FunctorWrapperHead
{
public:
	virtual ~FunctorWrapperHead();

	int m_refCount;
};

class Rva0050F840FunctorHolder
{
public:
	~Rva0050F840FunctorHolder()
	{
		FunctorWrapperHead *p = m_ptr;
		if( p && ( p->m_refCount = p->m_refCount - 1 ) <= 0 )
			delete p;
	}

	FunctorWrapperHead *m_ptr;
};

class AptScreenRefMap
{
public:
	Rva0050F840FunctorHolder *findOrInsert( const AsciiString &name );
};
// Nothing defines this view's name; the 212-byte retail body at 0x00461A00 is the
// matched _STL hash_map operator[] row (game/GameEngine/Source/Common/Rva00461A00HashIndex.cpp),
// so bind the view's spelling there.
#pragma comment(linker, "/alternatename:?findOrInsert@AptScreenRefMap@@QAEPAVRva0050F840FunctorHolder@@ABVAsciiString@@@Z=??A?$hash_map@VAsciiString@@URva00461A00Mapped@@U?$hash@VAsciiString@@@rts@@U?$equal_to@VAsciiString@@@4@V?$allocator@U?$pair@$$CBVAsciiString@@URva00461A00Mapped@@@_STL@@@_STL@@@_STL@@QAEAAURva00461A00Mapped@@ABVAsciiString@@@Z")

class Gen_00C70090Target;
extern Gen_00C70090Target TheBfmeObject_00C70090;

AptScreenRefMap *const g_theAptScreenRefMap = (AptScreenRefMap *)&TheBfmeObject_00C70090;

void _bfme_setAptScreenRef( const AsciiString &name,
	Rva0050F840FunctorHolder incoming )
{
	FunctorWrapperHead *p;
	Rva0050F840FunctorHolder *slot = g_theAptScreenRefMap->findOrInsert( name );
	p = incoming.m_ptr;
	if( slot != &incoming )
	{
		if( p )
			++p->m_refCount;
		FunctorWrapperHead *old = slot->m_ptr;
		if( old && ( old->m_refCount = old->m_refCount - 1 ) <= 0 )
			delete old;
		slot->m_ptr = p;
	}
}

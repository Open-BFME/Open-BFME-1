// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc

// FILE: EvaCheckInfoDtor.cpp /////////////////////////////////////////////////
//
// EvaCheckInfo::~EvaCheckInfo, retail 0x0089A830.
//
// Not written into Eva.cpp, which already owns 45 byte-matched rows through the
// reference GameClient/Eva.h: retail destroys m_evaSideSounds at +0x8, and that
// header puts it at +0x14 behind m_framesBetweenChecks, m_framesToExpire and
// m_priority.  BFME's EvaCheckInfo carries m_message and then the vector, so
// the layout is a TU-local fact and gets spelled here rather than in a header
// eighteen sources include.
//
///////////////////////////////////////////////////////////////////////////////

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?Rva0089A790Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva00891810Object@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva0089A7E0@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva0089A7F0@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?value@Rva0089A7D0True@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?field@Rva0089A7B0FieldAddress@@QAEPAHXZ" )() throw( ... );
extern "C" void __identifier( "?value@Rva00891850Zero@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?body@Rva00891860Body@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?value@Rva0089A7C0True@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva008D2AA0@Rva89A6E0Derived@@QAEHHH@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGo1024D@BfmeD1024@@QAEDHHH@Z" )() throw( ... );
extern "C" void __identifier( "?apply@Rva008918A0@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "??_GRva0089A800HeaderedDeleting@@UAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?Rva008918B0Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva0089A7A0@@QAEXXZ" )() throw( ... );

// The member at +0x8 is NOT an STLport vector, which is what the work packet
// guessed.  Its destructor at 0x0089C900 (reached through the thunk at
// 0x0089CC70) walks a count at +0x0 over an array at +0x4 with an element
// stride of eight, releases two more owned pointers at +0x8 and +0xC through
// vtable slot 1 behind a tagged-pointer test, and frees the array with the
// CRT free import rather than an allocator.  STLport's vector has three
// pointers and no count.  So the type is spelled provisionally, by shape, and
// its name is marked Bfme* the way the other structurally-named pins in
// targets/game/reverse/symbols.csv are: nothing here depends on the name being right, only
// on the call landing at 0x0089CC70.
//
// What the same destructor does prove about the element type: the first dword
// of each eight-byte element is an AsciiString buffer (it is compared against
// the empty-string singleton at 0x012D5298, then its UnsignedShort refcount is
// decremented and the buffer returned to the pool at 0x01337A30), and the
// second is an owned object released through vtable slot 1.  ZH's
// EvaSideSounds is sixteen bytes -- an AsciiString plus a vector<AsciiString>
// -- so BFME collapsed the sound list to a single owned pointer.
class BfmeEvaSideSoundsArray
{
public:
	~BfmeEvaSideSoundsArray();
private:
	int m_count;
	void *m_elements;
	void *m_owned1;
	void *m_owned2;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/GameMemory.h
class MemoryPoolObject
{
protected:
	// Inline and empty, which is all retail keeps of it: the second store of a
	// vtable pointer into [esi] is this destructor.
	virtual ~MemoryPoolObject() {}
public:
	BFME_TABLE_BASE
	virtual void memoryPoolObjectSlot01() = 0;
	virtual void memoryPoolObjectSlot02() = 0;
	virtual void memoryPoolObjectSlot03() = 0;
	virtual void memoryPoolObjectSlot04() = 0;
	virtual void memoryPoolObjectSlot05() = 0;
	virtual void memoryPoolObjectSlot06() = 0;
	virtual void memoryPoolObjectSlot07() = 0;
	virtual void memoryPoolObjectSlot08() = 0;
	virtual void memoryPoolObjectSlot09() = 0;
	virtual void memoryPoolObjectSlot10() = 0;
	virtual void memoryPoolObjectSlot11() = 0;
	virtual void memoryPoolObjectSlot12() = 0;
	virtual void memoryPoolObjectSlot13() = 0;
	virtual void memoryPoolObjectSlot14() = 0;
	virtual void memoryPoolObjectSlot15() = 0;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/Eva.h
class EvaCheckInfo : public MemoryPoolObject
{
public:

	int m_message;																	// @0x4
	BfmeEvaSideSoundsArray m_evaSideSounds;					// @0x8

protected:

	virtual ~EvaCheckInfo();

public:
	BFME_TABLE_SLOT( memoryPoolObjectSlot01, MemoryPoolObject, "?Rva0089A790Noop@@YAXXZ" )
	BFME_TABLE_SLOT( memoryPoolObjectSlot02, MemoryPoolObject, "?invoke@Rva00891810Object@@QAEXXZ" )
	BFME_TABLE_SLOT( memoryPoolObjectSlot03, MemoryPoolObject, "?invoke@Rva0089A7E0@@QAEXXZ" )
	BFME_TABLE_SLOT( memoryPoolObjectSlot04, MemoryPoolObject, "?invoke@Rva0089A7F0@@QAEXXZ" )
	BFME_TABLE_SLOT( memoryPoolObjectSlot05, MemoryPoolObject, "?value@Rva0089A7D0True@@QBE_NXZ" )
	BFME_TABLE_SLOT( memoryPoolObjectSlot06, MemoryPoolObject, "?field@Rva0089A7B0FieldAddress@@QAEPAHXZ" )
	BFME_TABLE_SLOT( memoryPoolObjectSlot07, MemoryPoolObject, "?value@Rva00891850Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( memoryPoolObjectSlot08, MemoryPoolObject, "?body@Rva00891860Body@@QAEXH@Z" )
	BFME_TABLE_SLOT( memoryPoolObjectSlot09, MemoryPoolObject, "?value@Rva0089A7C0True@@QBE_NXZ" )
	BFME_TABLE_SLOT( memoryPoolObjectSlot10, MemoryPoolObject, "?rva008D2AA0@Rva89A6E0Derived@@QAEHHH@Z" )
	BFME_TABLE_SLOT( memoryPoolObjectSlot11, MemoryPoolObject, "?bfmeGo1024D@BfmeD1024@@QAEDHHH@Z" )
	BFME_TABLE_SLOT( memoryPoolObjectSlot12, MemoryPoolObject, "?apply@Rva008918A0@@QAEXXZ" )
	BFME_TABLE_SLOT( memoryPoolObjectSlot13, MemoryPoolObject, "??_GRva0089A800HeaderedDeleting@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( memoryPoolObjectSlot14, MemoryPoolObject, "?Rva008918B0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( memoryPoolObjectSlot15, MemoryPoolObject, "?invoke@Rva0089A7A0@@QAEXXZ" )
};

EvaCheckInfo::~EvaCheckInfo()
{
}

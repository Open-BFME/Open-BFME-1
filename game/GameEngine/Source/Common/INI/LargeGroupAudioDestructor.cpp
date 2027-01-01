// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /DBFME_STLP_NODE_ALLOC /Igame/GameEngine/Include/Precompiled /Igame/GameEngine/Source/Common/System /Igame/Libraries/Source/WWVegas/WWLib

// The first base of this dtor's owner is SubsystemInterface: its destructor
// body is the 14 bytes at 0x009A1A40 that ??1SubsystemInterface@@UAE@XZ owns.
// SubsystemInterface is vptr + m_name, eight bytes, which is what leaves the
// second base's vptr at +0x08 and the first vector at +0x0C.
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/SubsystemInterface.h
#include "PreRTS.h"

#include "../../../../Libraries/Source/subsystem/SubsystemInterface.h"

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?init@Rva003CDF50@@QAEXXZ")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?name@Rva003CEFF0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?run@Rva003D0EE0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?update@LargeGroupAudio@@UAEXXZ")() throw(...);
extern "C" void __identifier("?xfer@Rva003D1020@@QAEXPAVXfer@@@Z")() throw(...);

namespace _STL
{

template <bool threads, int instance>
class __node_alloc
{
public:
	static void _M_deallocate( void *memory, unsigned int bytes );
};

}

void __cdecl operator delete( void *memory );
extern "C" void __identifier("?_M_deallocate@?$__node_alloc@$00$0A@@_STL@@CAXPAXI@Z")() throw(...);
static __forceinline void Gen0082E5F0(void *memory, unsigned int bytes)
{
    typedef void (__cdecl *Function)(void *, unsigned int);
    reinterpret_cast<Function>(&__identifier("?_M_deallocate@?$__node_alloc@$00$0A@@_STL@@CAXPAXI@Z"))(memory, bytes);
}

// The dtor's first base release call goes through retail's ILT thunk at
// 0x0004A5A7, so it is referenced by address, not by a spelled-out member.
extern void j_0004a5a7();

extern "C" void __identifier("?Rva003CEFE0NoOp@@YAXXZ")() throw(...);
class HordeContainModuleDataBase
{
public:
	virtual ~HordeContainModuleDataBase() {}
	virtual void bfmeSlot0()
	{
		union { void (*symbol)(); void (HordeContainModuleDataBase::*member)(); } call;
		call.symbol = &__identifier("?Rva003CEFE0NoOp@@YAXXZ");
		(this->*call.member)();
	}
	BFME_TABLE_BASE
	virtual void tableSlot02() = 0;
	virtual void tableSlot03() = 0;
};

class GenLargeGroupAudioElement
{
public:
	virtual ~GenLargeGroupAudioElement();
};

class AudioVector
{
public:
	~AudioVector()
	{
		if ( m_begin )
		{
			unsigned int bytes = (unsigned int)( m_capacity - m_begin ) * sizeof( void * );
			if ( bytes > 128 )
				::operator delete( m_begin );
			else
				Gen0082E5F0( m_begin, bytes );
		}
	}

	void **m_begin;
	void **m_end;
	void **m_capacity;
};

// Cast target for the ILT-routed release call below; the member signature is
// the one retail resolved at the thunk, so it is expressed as a member
// function pointer type rather than a named member.
class Gen_003CFC90
{
};

// The first base is spelled Rva004948B0Base: retail's own vftable mangling
// at 0x010EE13C is ??_7LargeGroupAudio@@6BRva004948B0Base@@@ (the dir32 record
// owns it), so that base spelling is what the emitted primary vftable must
// carry; it retires the ??_7LargeGroupAudio@@6BSubsystemInterface@@@ gate debt.
// Same layout as SubsystemInterface (vptr + m_name, 8 bytes); its destructor
// resolves to the same matched 14-byte body at 0x009A1A40 via the existing
// ??1Rva004948B0Base@@UAE@XZ pin.
class Rva004948B0Base
{
public:
	virtual ~Rva004948B0Base();

	char m_name[4];
	BFME_TABLE_BASE
	virtual void table2Slot01() = 0;
	virtual void table2Slot02() = 0;
	virtual void table2Slot03() = 0;
	virtual void table2Slot04() = 0;
	virtual void table2Slot05() = 0;
	virtual void table2Slot06() = 0;
	virtual void table2Slot07() = 0;
	virtual void table2Slot08() = 0;
};

class LargeGroupAudio : public Rva004948B0Base,
	public HordeContainModuleDataBase
{
public:
	virtual ~LargeGroupAudio();

	AudioVector m_0C;
	AudioVector m_18;
	AudioVector m_24;
	GenLargeGroupAudioElement *m_unusedKnownKeys;
	BFME_TABLE_SLOT( tableSlot02, HordeContainModuleDataBase, "?name@Rva003CEFF0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, HordeContainModuleDataBase, "?xfer@Rva003D1020@@QAEXPAVXfer@@@Z" )
	BFME_TABLE_SLOT( table2Slot01, Rva004948B0Base, "?init@Rva003CDF50@@QAEXXZ" )
	BFME_TABLE_SLOT( table2Slot02, Rva004948B0Base, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( table2Slot03, Rva004948B0Base, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( table2Slot04, Rva004948B0Base, "?run@Rva003D0EE0@@QAEXXZ" )
	BFME_TABLE_SLOT( table2Slot05, Rva004948B0Base, "?update@LargeGroupAudio@@UAEXXZ" )
	BFME_TABLE_SLOT( table2Slot06, Rva004948B0Base, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( table2Slot07, Rva004948B0Base, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( table2Slot08, Rva004948B0Base, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
};

// ??1LargeGroupAudio@@UAE@XZ
LargeGroupAudio::~LargeGroupAudio()
{
	typedef void (Gen_003CFC90::*Fn)();
	union { void (*fn)(); Fn call; } u = { j_0004a5a7 };
	( ( (Gen_003CFC90 *)this )->*u.call )();

	void **it = m_18.m_begin;
	void **end = m_18.m_end;
	while ( it != end )
	{
		delete (GenLargeGroupAudioElement *)*it;
		++it;
		end = m_18.m_end;
	}

	delete m_unusedKnownKeys;
}

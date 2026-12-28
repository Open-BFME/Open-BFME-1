// Four constructors that only forward, over hierarchies with several vftables.
//
// Each hands its two arguments to a base and does nothing else; everything
// after the call is vptr bookkeeping. Where a secondary base has no
// constructor of its own, its store folds in ahead of the most-derived set --
// that is the lone store that precedes the rest in three of these. A zeroed
// field in that same stretch belongs to the folded base, not to the derived
// class: MSVC writes the most-derived vptrs after every base is built, so a
// member initialiser of its own would land after them, not before.
//
// The offsets give the widths away: 0x0C, 0x10 and 0x18 for the first, 0x14
// and 0x18 for the next two, 0x70 and 0x74 for the last.

#include "../../Include/Common/bfme_table_slot.h"

extern "C" void __identifier("??_EButterflyDrawModuleInfo@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?LoadPostProcess@ButterflyDrawModuleInfo@FXParticleSystem@@UAEXXZ")() throw(...);
extern "C" void __identifier("?GetSnapshotName@ButterflyDrawModuleInfo@FXParticleSystem@@UAEPBDXZ")() throw(...);
extern "C" void __identifier("?DoXfer@ButterflyDrawModuleInfo@FXParticleSystem@@UAEXAAVXfer@@@Z")() throw(...);
extern "C" void __identifier("??_GGen_dtor_005ebb00@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E2670Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva005F0CC0Caller@@QAEXPAVRva005F0CC0Target@@@Z")() throw(...);
extern "C" void __identifier("?render@Rva005F1370Owner@@UAEHIABVAABoxClass@@PAH@Z")() throw(...);
extern "C" void __identifier("?bfmeGoEIBa@BfmeThingEIB@@QAEPAVBfmeOtherEIB@@PAV2@@Z")() throw(...);
extern "C" void __identifier("?get@Rva005F0CA0@@QAEHXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005EBAF0@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("?b_005f0910@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva005E2680Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E2690@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("??_EQuadDrawModuleInfo@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?LoadPostProcess@QuadDrawModuleInfo@FXParticleSystem@@UAEXXZ")() throw(...);
extern "C" void __identifier("?GetSnapshotName@QuadDrawModuleInfo@FXParticleSystem@@UAEPBDXZ")() throw(...);
extern "C" void __identifier("?DoXfer@QuadDrawModuleInfo@FXParticleSystem@@UAEXAAVXfer@@@Z")() throw(...);
extern "C" void __identifier("??_GGen_dtor_005eba00@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E25F0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva005F54B0Caller@@QAEXPAVRva005F54B0Target@@@Z")() throw(...);
extern "C" void __identifier("?Rva005F5570Draw@QuadDrawModule@FXParticleSystem@@UAEHAAVRenderInfoClass@@ABVAABoxClass@@PAH@Z")() throw(...);
extern "C" void __identifier("?bfmeGoEIBd@BfmeThingEIB@@QAEPAVBfmeOtherEIB@@PAV2@@Z")() throw(...);
extern "C" void __identifier("?get@Rva005F5490@@QAEHXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005EB9F0@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("?Rva005F5430@@YAXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_005e2600@@QAEIXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E2620@@WBI@AEXXZ")() throw(...);

class BfmeQ0 { public: virtual void bfmeSlot0(void); private: int m_bfmeFields[2]; };
class BfmeQA { public: virtual void bfmeSlotA(void); };
class BfmeQB { public: virtual void bfmeSlotB(void); private: int m_bfmeField; };
class BfmeQC { public: virtual void bfmeSlotC(void); };

class BfmeQMiddle : public BfmeQ0, public BfmeQA, public BfmeQB, public BfmeQC
{
public:
	BfmeQMiddle(void *first, void *second);			// retail 0x0000C315
};

class Gen_002D7770 : public BfmeQMiddle
{
public:
	Gen_002D7770(void *first, void *second);
	virtual void bfmeSlot0(void);
	virtual void bfmeSlotA(void);
	virtual void bfmeSlotB(void);
	virtual void bfmeSlotC(void);
};

class BfmeR0 { public: BFME_TABLE_BASE virtual void r0() = 0; virtual void r1() = 0; virtual void r2() = 0; virtual void r3() = 0; virtual void r4() = 0; virtual void r5() = 0; virtual void r6() = 0; private: int m_bfmeFields[4]; };
class BfmeRA { public: BFME_TABLE_BASE virtual void a0() = 0; };
class BfmeRB_005F2D20 { public: BFME_TABLE_BASE BFME_TABLE_SLOT( b0, BfmeRB_005F2D20, "??_EButterflyDrawModuleInfo@FXParticleSystem@@UAEPAXI@Z" ) BFME_TABLE_SLOT( b1, BfmeRB_005F2D20, "?LoadPostProcess@ButterflyDrawModuleInfo@FXParticleSystem@@UAEXXZ" ) BFME_TABLE_SLOT( b2, BfmeRB_005F2D20, "?GetSnapshotName@ButterflyDrawModuleInfo@FXParticleSystem@@UAEPBDXZ" ) BFME_TABLE_SLOT( b3, BfmeRB_005F2D20, "?DoXfer@ButterflyDrawModuleInfo@FXParticleSystem@@UAEXAAVXfer@@@Z" ) };
class BfmeRB_005F6530 { public: BFME_TABLE_BASE BFME_TABLE_SLOT( b0, BfmeRB_005F6530, "??_EQuadDrawModuleInfo@FXParticleSystem@@UAEPAXI@Z" ) BFME_TABLE_SLOT( b1, BfmeRB_005F6530, "?LoadPostProcess@QuadDrawModuleInfo@FXParticleSystem@@UAEXXZ" ) BFME_TABLE_SLOT( b2, BfmeRB_005F6530, "?GetSnapshotName@QuadDrawModuleInfo@FXParticleSystem@@UAEPBDXZ" ) BFME_TABLE_SLOT( b3, BfmeRB_005F6530, "?DoXfer@QuadDrawModuleInfo@FXParticleSystem@@UAEXAAVXfer@@@Z" ) };

class ParticleModule005F2CA0 : public BfmeR0, public BfmeRA
{
public:
	ParticleModule005F2CA0(void *first, void *second);			// retail 0x00041CBD
};

class Gen_005F2D20 : public ParticleModule005F2CA0, public BfmeRB_005F2D20
{
public:
	BFME_TABLE_SLOT( r0, BfmeR0, "??_GGen_dtor_005ebb00@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( r1, BfmeR0, "?Rva005E2670Noop@@YAXXZ" )
	virtual void r2() = 0;
	BFME_TABLE_SLOT( r3, BfmeR0, "?invoke@Rva005F0CC0Caller@@QAEXPAVRva005F0CC0Target@@@Z" )
	BFME_TABLE_SLOT( r4, BfmeR0, "?render@Rva005F1370Owner@@UAEHIABVAABoxClass@@PAH@Z" )
	BFME_TABLE_SLOT( r5, BfmeR0, "?bfmeGoEIBa@BfmeThingEIB@@QAEPAVBfmeOtherEIB@@PAV2@@Z" )
	BFME_TABLE_SLOT( r6, BfmeR0, "?get@Rva005F0CA0@@QAEHXZ" )
	virtual void a0() = 0;
	BFME_TABLE_SLOT( b0, BfmeRB_005F2D20, "?handle@Rva005EBAF0@@WBI@AEXXZ" )
	BFME_TABLE_SLOT( b1, BfmeRB_005F2D20, "?b_005f0910@@YAXXZ" )
	BFME_TABLE_SLOT( b2, BfmeRB_005F2D20, "?name@Rva005E2680Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( b3, BfmeRB_005F2D20, "?handle@Rva005E2690@@WBI@AEXXZ" )
	Gen_005F2D20(void *first, void *second);
};

class Gen_005F6530 : public ParticleModule005F2CA0, public BfmeRB_005F6530
{
public:
	BFME_TABLE_SLOT( r0, BfmeR0, "??_GGen_dtor_005eba00@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( r1, BfmeR0, "?Rva005E25F0Noop@@YAXXZ" )
	virtual void r2() = 0;
	BFME_TABLE_SLOT( r3, BfmeR0, "?invoke@Rva005F54B0Caller@@QAEXPAVRva005F54B0Target@@@Z" )
	BFME_TABLE_SLOT( r4, BfmeR0, "?Rva005F5570Draw@QuadDrawModule@FXParticleSystem@@UAEHAAVRenderInfoClass@@ABVAABoxClass@@PAH@Z" )
	BFME_TABLE_SLOT( r5, BfmeR0, "?bfmeGoEIBd@BfmeThingEIB@@QAEPAVBfmeOtherEIB@@PAV2@@Z" )
	BFME_TABLE_SLOT( r6, BfmeR0, "?get@Rva005F5490@@QAEHXZ" )
	virtual void a0() = 0;
	BFME_TABLE_SLOT( b0, BfmeRB_005F6530, "?handle@Rva005EB9F0@@WBI@AEXXZ" )
	BFME_TABLE_SLOT( b1, BfmeRB_005F6530, "?Rva005F5430@@YAXXZ" )
	BFME_TABLE_SLOT( b2, BfmeRB_005F6530, "?m@Gen_005e2600@@QAEIXZ" )
	BFME_TABLE_SLOT( b3, BfmeRB_005F6530, "?handle@Rva005E2620@@WBI@AEXXZ" )
	Gen_005F6530(void *first, void *second);
};

class BfmeS0 { public: virtual void bfmeSlot0(void); private: char m_bfmePad[0x6C]; };
class BfmeSX
{
public:
	BfmeSX(void) : m_bfmeField(0) {}
	virtual void bfmeSlotX(void);

private:
	int m_bfmeField;					// +0x04
};

class BfmeSMiddle : public BfmeS0
{
public:
	BfmeSMiddle(void *first, void *second);			// retail 0x00025306
};

class Gen_006949B0 : public BfmeSMiddle, public BfmeSX
{
public:
	Gen_006949B0(void *first, void *second);
	virtual void bfmeSlot0(void);
	virtual void bfmeSlotX(void);
};

// ??0Gen_002D7770@@QAE@PAX0@Z
Gen_002D7770::Gen_002D7770(void *first, void *second)
	: BfmeQMiddle(first, second)
{
}

// ??0Gen_005F2D20@@QAE@PAX0@Z
Gen_005F2D20::Gen_005F2D20(void *first, void *second)
	: ParticleModule005F2CA0(first, second)
{
}

// ??0Gen_005F6530@@QAE@PAX0@Z
Gen_005F6530::Gen_005F6530(void *first, void *second)
	: ParticleModule005F2CA0(first, second)
{
}

// ??0Gen_006949B0@@QAE@PAX0@Z
Gen_006949B0::Gen_006949B0(void *first, void *second)
	: BfmeSMiddle(first, second)
{
}

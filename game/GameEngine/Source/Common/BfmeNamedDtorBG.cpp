// cl: /DNDEBUG /MD /EHsc /O2 /Ob2 /Iinputs/reference/shims/stringinline
//
// Open-BFME5: named object destructor at retail 0x0060AB40, 149 bytes; shares
// the vftable constant 0x01115C60 with the constructor at 0x0060AAE0
// (BfmeNamedCtorBG.cpp), proving the same class.

#include "StringInline.h"

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?createRenderObject@BfmeRenderObjectHolder@@QAEPAVRenderObjClass@@VAsciiString@@@Z" )() throw( ... );
extern "C" void __identifier( "?createNonEmptyRenderObject@BfmeRenderObjectHolder@@QAEPAVRenderObjClass@@VAsciiString@@@Z" )() throw( ... );
extern "C" void __identifier( "?setAnimationByName@BfmeAnimationHolder@@QAEPAVHAnimClass@@VAsciiString@@@Z" )() throw( ... );
extern "C" void __identifier( "?refresh@Gen0060BE20@@AAEXXZ" )() throw( ... );
extern "C" void __identifier( "?rva0061DF60@BfmeAnimationHolder@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0061E080@Rva0061E080Owner@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0061E230@Rva0061E230Owner@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?applyPayloadOverrides@BfmeAnimationHolder@@QAEXHHH@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0061d140@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeAdvanceDY@BfmeThingDY@@QAEXXZ" )() throw( ... );

class BfmeHostCA
{
public:
	void bfmeRemoveCA(const char *name);
};

// The singleton at 0x012F706C is DEFINED as
// `LivingWorldManager *TheLivingWorldManager` (?TheLivingWorldManager@@3PAV
// LivingWorldManager@@A, targets/game/reverse/data_rows.csv); nothing defines
// ?g_bfmeGameCW@@3PAVBfmeGameCW@@A, so only a reference to the defining
// spelling links. bfmeRemoveCA is matched on BfmeHostCA (0x00616320), so the
// pointer is cast at the use.
class LivingWorldManager;
extern LivingWorldManager *TheLivingWorldManager;

// The base destructor is retail 0x0061E3E0, defined in
// GameLogic/LivingWorld/Rva0061DA30BaseDestructor.cpp. The base introduces the
// vtable, so its vfptr and this both sit at offset 0.
class Rva01117624Owner
{
public:
	~Rva01117624Owner();
	virtual void slot0() = 0;
public:
	virtual void rva01117624OwnerSlot01() = 0;
	virtual void rva01117624OwnerSlot02() = 0;
	virtual void rva01117624OwnerSlot03() = 0;
	virtual void rva01117624OwnerSlot04() = 0;
	virtual void rva01117624OwnerSlot05() = 0;
	virtual void rva01117624OwnerSlot06() = 0;
	virtual void rva01117624OwnerSlot07() = 0;
	virtual void rva01117624OwnerSlot08() = 0;
	virtual void rva01117624OwnerSlot09() = 0;
	BFME_TABLE_BASE
};

class BfmeNamedBG : public Rva01117624Owner
{
public:
	virtual ~BfmeNamedBG();

	__declspec(noinline) AsciiString bfmeGetKeyBG() const;

	char m_bfmePadBG[0x9c];
	volatile char m_bfmeFlagBG;
	char m_bfmePadBBG[3];
	volatile int m_bfmeABG;
	volatile int m_bfmeBBG;
	AsciiString m_bfmeKeyBG;
public:
	BFME_TABLE_SLOT( slot0, Rva01117624Owner, "?createRenderObject@BfmeRenderObjectHolder@@QAEPAVRenderObjClass@@VAsciiString@@@Z" )
	BFME_TABLE_SLOT( rva01117624OwnerSlot01, Rva01117624Owner, "?createNonEmptyRenderObject@BfmeRenderObjectHolder@@QAEPAVRenderObjClass@@VAsciiString@@@Z" )
	BFME_TABLE_SLOT( rva01117624OwnerSlot02, Rva01117624Owner, "?setAnimationByName@BfmeAnimationHolder@@QAEPAVHAnimClass@@VAsciiString@@@Z" )
	BFME_TABLE_SLOT( rva01117624OwnerSlot03, Rva01117624Owner, "?refresh@Gen0060BE20@@AAEXXZ" )
	BFME_TABLE_SLOT( rva01117624OwnerSlot04, Rva01117624Owner, "?rva0061DF60@BfmeAnimationHolder@@UAEXXZ" )
	BFME_TABLE_SLOT( rva01117624OwnerSlot05, Rva01117624Owner, "?Rva0061E080@Rva0061E080Owner@@QAEXXZ" )
	BFME_TABLE_SLOT( rva01117624OwnerSlot06, Rva01117624Owner, "?Rva0061E230@Rva0061E230Owner@@QAEXXZ" )
	BFME_TABLE_SLOT( rva01117624OwnerSlot07, Rva01117624Owner, "?applyPayloadOverrides@BfmeAnimationHolder@@QAEXHHH@Z" )
	BFME_TABLE_SLOT( rva01117624OwnerSlot08, Rva01117624Owner, "?m@Gen_0061d140@@QAEXXZ" )
	BFME_TABLE_SLOT( rva01117624OwnerSlot09, Rva01117624Owner, "?bfmeAdvanceDY@BfmeThingDY@@QAEXXZ" )
};

// ?bfmeGetKeyBG@BfmeNamedBG@@QBE?AVAsciiString@@XZ: retail body 0x60aa10 lives in game/GameEngine/Source/GameNetwork/Rva003A4390NameGetter.cpp;
// the Zero Hour body here was a second strong definition.
#pragma comment(linker, "/alternatename:?bfmeGetKeyBG@BfmeNamedBG@@QBE?AVAsciiString@@XZ=?j_0000510f@@YAXXZ")

BfmeNamedBG::~BfmeNamedBG()
{
	((BfmeHostCA *)TheLivingWorldManager)->bfmeRemoveCA(bfmeGetKeyBG().str());
}

// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: W3DGhostObjectManager scalar-deleting destructor at retail RVA
// 0x006BDBE0 (30 bytes). The exact constructor at 0x006BC8C0 installs vtable
// 0x0111CFE0, whose slot zero routes through ILT 0x0000A3CB to this wrapper.
// Recovered ghost-object methods corroborate identity; dtor ILT 0x0000C694.

#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?loadPostProcess@W3DGhostObjectManager@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva006BC8E0Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?DoXfer@W3DGhostObjectManager@@MAEXAAVXfer@@@Z" )() throw( ... );
extern "C" void __identifier( "?drain@Rva006BDB00@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?setLocalPlayerIndex@W3DGhostObjectManager@@UAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeWalkZX@BfmeOwnerZX@@QAEXPAX0@Z" )() throw( ... );
extern "C" void __identifier( "?addGhostObject@W3DGhostObjectManager@@UAEPAVGhostObject@@PAVObject@@@Z" )() throw( ... );

class W3DGhostObjectManager
{
public:
	virtual ~W3DGhostObjectManager();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( w3DGhostObjectManagerSlot01, W3DGhostObjectManager, "?loadPostProcess@W3DGhostObjectManager@@MAEXXZ" )
	BFME_TABLE_SLOT( w3DGhostObjectManagerSlot02, W3DGhostObjectManager, "?name@Rva006BC8E0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( w3DGhostObjectManagerSlot03, W3DGhostObjectManager, "?DoXfer@W3DGhostObjectManager@@MAEXAAVXfer@@@Z" )
	BFME_TABLE_SLOT( w3DGhostObjectManagerSlot04, W3DGhostObjectManager, "?drain@Rva006BDB00@@QAEXXZ" )
	BFME_TABLE_SLOT( w3DGhostObjectManagerSlot05, W3DGhostObjectManager, "?setLocalPlayerIndex@W3DGhostObjectManager@@UAEXH@Z" )
	BFME_TABLE_SLOT( w3DGhostObjectManagerSlot06, W3DGhostObjectManager, "?bfmeWalkZX@BfmeOwnerZX@@QAEXPAX0@Z" )
	BFME_TABLE_SLOT( w3DGhostObjectManagerSlot07, W3DGhostObjectManager, "?addGhostObject@W3DGhostObjectManager@@UAEPAVGhostObject@@PAVObject@@@Z" )
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceW3DGhostObjectManagerDeletingDestructor(const W3DGhostObjectManager &that)
{
	W3DGhostObjectManager value(that);
}

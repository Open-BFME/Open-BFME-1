// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: protected scalar-deleting destructor for Player.
// Vtable 0x00C840CC slots name this class (?checkBridges@Player@@UAE_NPAVObject@@PAVWaypoint@@@Z and ?getAiBaseCenter@Player@@UAE_NPAUCoord3D@@@Z); its slot zero routes
// through ILT 0x000167C0 to this 30-byte wrapper, whose complete destructor
// route ILT 0x0003C038 reaches cleanup body 0x000DD440.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?bfmeForward@Gen_000C9510@@QAEXPAX@Z")() throw(...);
extern "C" void __identifier("?call@Rva000C9400@@QAEXHHHH@Z")() throw(...);
extern "C" void __identifier("?checkBridges@Player@@UAE_NPAVObject@@PAVWaypoint@@@Z")() throw(...);
extern "C" void __identifier("?getAiBaseCenter@Player@@UAE_NPAUCoord3D@@@Z")() throw(...);
extern "C" void __identifier("?loadPostProcess@Player@@MAEXXZ")() throw(...);
extern "C" void __identifier("?name@Rva000DD970Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?xfer@Rva000DC270Player@@UAEXPAVXfer@@@Z")() throw(...);

class Player
{
protected:
	virtual ~Player();
private:
	friend void forcePlayerDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, Player, "?loadPostProcess@Player@@MAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, Player, "?name@Rva000DD970Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, Player, "?xfer@Rva000DC270Player@@UAEXPAVXfer@@@Z" )
	BFME_TABLE_SLOT( tableSlot04, Player, "?call@Rva000C9400@@QAEXHHHH@Z" )
	BFME_TABLE_SLOT( tableSlot05, Player, "?checkBridges@Player@@UAE_NPAVObject@@PAVWaypoint@@@Z" )
	BFME_TABLE_SLOT( tableSlot06, Player, "?getAiBaseCenter@Player@@UAE_NPAUCoord3D@@@Z" )
	BFME_TABLE_SLOT( tableSlot07, Player, "?bfmeForward@Gen_000C9510@@QAEXPAX@Z" )
};

void forcePlayerDeletingDestructor()
{
	Player value;
}

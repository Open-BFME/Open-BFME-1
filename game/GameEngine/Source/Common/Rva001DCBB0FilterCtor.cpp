// cl: /DNDEBUG /MD /EHsc
// Constructor installing vtable 0x0109685C (same family as
// Rva00160BB0VptrZeroObject). Arg1 is an Object whose controlling player
// is stored at +8; arg2 is a flag at +0xC. Null object stores a null player.
// Virtual dtor on the head is what buys the constructor EH frame.

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?AllowPlayer@PartitionFilter@@UBEIXZ")() throw(...);
extern "C" void __identifier("?allow@Rva001DCC20Filter@@QAE_NPAVObject@@@Z")() throw(...);

// __declspec(novtable) suppresses VptrZeroHead's vtable store; the derived
// constructor installs Rva001DCBB0Filter's own vtable directly.
class __declspec(novtable) VptrZeroHead
{
public:
	VptrZeroHead() : m_unmodelled_04(0) {}
	virtual ~VptrZeroHead();
	unsigned int m_unmodelled_04;
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	BFME_TABLE_SLOT( tableSlot02, VptrZeroHead, "?AllowPlayer@PartitionFilter@@UBEIXZ" )
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Object.h
class Object
{
public:
	class Player *getControllingPlayer(void) const;
};

class Rva001DCBB0Filter : public VptrZeroHead
{
public:
	Rva001DCBB0Filter(Object *object, unsigned char match);
	virtual ~Rva001DCBB0Filter();

	class Player *m_player;
	unsigned char m_match;
	BFME_TABLE_SLOT( tableSlot01, VptrZeroHead, "?allow@Rva001DCC20Filter@@QAE_NPAVObject@@@Z" )
};

Rva001DCBB0Filter::Rva001DCBB0Filter(Object *object, unsigned char match)
	: m_player(object ? object->getControllingPlayer() : 0), m_match(match)
{
}

// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: GameSpyPeerMessageQueue scalar-deleting destructor at retail RVA
// 0x0064D750 (30 bytes). The exact constructor at 0x0064D650 installs vtable
// 0x01119688, whose slot zero routes through ILT 0x0001E12D to this wrapper.
// The recovered queue method family corroborates identity; dtor ILT 0x0002D93E.

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?startThread@GameSpyPeerMessageQueue@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?shutdown@Rva00644950@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?isThreadRunning@GameSpyPeerMessageQueue@@UAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva00642C80@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva00642CA0@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?addRequest@GameSpyPeerMessageQueue@@UAEXABVPeerRequest@@@Z" )() throw( ... );
extern "C" void __identifier( "?getRequest@GameSpyPeerMessageQueue@@UAE_NAAVPeerRequest@@@Z" )() throw( ... );
extern "C" void __identifier( "?addResponse@GameSpyPeerMessageQueue@@UAEXABVPeerResponse@@@Z" )() throw( ... );
extern "C" void __identifier( "?getResponse@GameSpyPeerMessageQueue@@UAE_NAAVPeerResponse@@@Z" )() throw( ... );
extern "C" void __identifier( "?getSerialAuthResult@GameSpyPeerMessageQueue@@UAE?AW4SerialAuthResult@@XZ" )() throw( ... );

class GameSpyPeerMessageQueue
{
public:
	virtual ~GameSpyPeerMessageQueue();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( gameSpyPeerMessageQueueSlot01, GameSpyPeerMessageQueue, "?startThread@GameSpyPeerMessageQueue@@UAEXXZ" )
	BFME_TABLE_SLOT( gameSpyPeerMessageQueueSlot02, GameSpyPeerMessageQueue, "?shutdown@Rva00644950@@QAEXXZ" )
	BFME_TABLE_SLOT( gameSpyPeerMessageQueueSlot03, GameSpyPeerMessageQueue, "?isThreadRunning@GameSpyPeerMessageQueue@@UAE_NXZ" )
	BFME_TABLE_SLOT( gameSpyPeerMessageQueueSlot04, GameSpyPeerMessageQueue, "?get@Rva00642C80@@QAE_NXZ" )
	BFME_TABLE_SLOT( gameSpyPeerMessageQueueSlot05, GameSpyPeerMessageQueue, "?get@Rva00642CA0@@QAE_NXZ" )
	BFME_TABLE_SLOT( gameSpyPeerMessageQueueSlot06, GameSpyPeerMessageQueue, "?addRequest@GameSpyPeerMessageQueue@@UAEXABVPeerRequest@@@Z" )
	BFME_TABLE_SLOT( gameSpyPeerMessageQueueSlot07, GameSpyPeerMessageQueue, "?getRequest@GameSpyPeerMessageQueue@@UAE_NAAVPeerRequest@@@Z" )
	BFME_TABLE_SLOT( gameSpyPeerMessageQueueSlot08, GameSpyPeerMessageQueue, "?addResponse@GameSpyPeerMessageQueue@@UAEXABVPeerResponse@@@Z" )
	BFME_TABLE_SLOT( gameSpyPeerMessageQueueSlot09, GameSpyPeerMessageQueue, "?getResponse@GameSpyPeerMessageQueue@@UAE_NAAVPeerResponse@@@Z" )
	BFME_TABLE_SLOT( gameSpyPeerMessageQueueSlot10, GameSpyPeerMessageQueue, "?getSerialAuthResult@GameSpyPeerMessageQueue@@UAE?AW4SerialAuthResult@@XZ" )
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceGameSpyPeerMessageQueueDeletingDestructor(const GameSpyPeerMessageQueue &that)
{
	GameSpyPeerMessageQueue value(that);
}

// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: Pinger scalar-deleting destructor at retail RVA 0x00661160
// (30 bytes). The exact constructor at 0x00660FD0 installs vtable 0x0111A1D0,
// whose slot zero routes through ILT 0x00047E97 to this wrapper. The recovered
// Pinger method family corroborates identity; destructor ILT is 0x00038785.

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?startThreads@Pinger@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeClearVHX@BfmeThingVHX@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?areThreadsRunning@Pinger@@UAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?addRequest@Pinger@@UAEXABVPingRequest@@@Z" )() throw( ... );
extern "C" void __identifier( "?getRequest@Pinger@@UAE_NAAVPingRequest@@@Z" )() throw( ... );
extern "C" void __identifier( "?addResponse@Pinger@@UAEXABVPingResponse@@@Z" )() throw( ... );
extern "C" void __identifier( "?getResponse@Pinger@@UAE_NAAVPingResponse@@@Z" )() throw( ... );
extern "C" void __identifier( "?arePingsInProgress@Pinger@@UAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?getPing@Pinger@@UAEHVAsciiString@@@Z" )() throw( ... );
extern "C" void __identifier( "?clearPingMap@Pinger@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?getPingString@Pinger@@UAE?AVAsciiString@@H@Z" )() throw( ... );

class Pinger
{
public:
	virtual ~Pinger();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( pingerSlot01, Pinger, "?startThreads@Pinger@@UAEXXZ" )
	BFME_TABLE_SLOT( pingerSlot02, Pinger, "?bfmeClearVHX@BfmeThingVHX@@QAEXXZ" )
	BFME_TABLE_SLOT( pingerSlot03, Pinger, "?areThreadsRunning@Pinger@@UAE_NXZ" )
	BFME_TABLE_SLOT( pingerSlot04, Pinger, "?addRequest@Pinger@@UAEXABVPingRequest@@@Z" )
	BFME_TABLE_SLOT( pingerSlot05, Pinger, "?getRequest@Pinger@@UAE_NAAVPingRequest@@@Z" )
	BFME_TABLE_SLOT( pingerSlot06, Pinger, "?addResponse@Pinger@@UAEXABVPingResponse@@@Z" )
	BFME_TABLE_SLOT( pingerSlot07, Pinger, "?getResponse@Pinger@@UAE_NAAVPingResponse@@@Z" )
	BFME_TABLE_SLOT( pingerSlot08, Pinger, "?arePingsInProgress@Pinger@@UAE_NXZ" )
	BFME_TABLE_SLOT( pingerSlot09, Pinger, "?getPing@Pinger@@UAEHVAsciiString@@@Z" )
	BFME_TABLE_SLOT( pingerSlot10, Pinger, "?clearPingMap@Pinger@@UAEXXZ" )
	BFME_TABLE_SLOT( pingerSlot11, Pinger, "?getPingString@Pinger@@UAE?AVAsciiString@@H@Z" )
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forcePingerDeletingDestructor(const Pinger &that)
{
	Pinger value(that);
}

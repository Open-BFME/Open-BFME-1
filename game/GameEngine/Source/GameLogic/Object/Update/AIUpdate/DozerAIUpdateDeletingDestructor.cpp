// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME5: DozerAIUpdate scalar-deleting destructor at retail RVA
// 0x002B6B50 (30 bytes).  The exact instance constructor at 0x002B8680
// installs primary vtable 0x010C6A90, whose slot zero reaches this wrapper
// through ILT 0x00026BED.  The complete destructor at 0x002B6640 is reached
// through ILT 0x0001E092; the Dozer factory, pool glue, and recovered method
// family independently establish the class identity.

#include "../../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?get@Rva002B6E70@@QBEMXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva002B6E80@@QBEMXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGo956@BfmeScale956@@QAEMXZ" )() throw( ... );
extern "C" void __identifier( "?construct@Rva002B7C80DozerAIInterface@@UAEPAVObject@@PBVThingTemplate@@PBUCoord3D@@MPAVPlayer@@_N@Z" )() throw( ... );
extern "C" void __identifier( "?getMostRecentCommand@DozerAIUpdate@@UAE?AW4DozerTask@@XZ" )() throw( ... );
extern "C" void __identifier( "?isTaskPending@DozerAIUpdate@@UAE_NW4DozerTask@@@Z" )() throw( ... );
extern "C" void __identifier( "?getTaskTarget@DozerAIUpdate@@UAE?AW4ObjectID@@W4DozerTask@@@Z" )() throw( ... );
extern "C" void __identifier( "?isAnyTaskPending@DozerAIUpdate@@UAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva002B6830@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?setAudioPriority@AudioEventRTS@@QAEXW4AudioPriority@@@Z" )() throw( ... );
extern "C" void __identifier( "?getValue@Offset94ByteGetterThunk@@QBEEXZ" )() throw( ... );
extern "C" void __identifier( "?newTask@DozerAIUpdate@@UAEXW4DozerTask@@PAVObject@@@Z" )() throw( ... );
extern "C" void __identifier( "?update@Rva002B6880Object@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?internalTaskComplete@DozerAIUpdateView@@UAEXW4DozerTask@@@Z" )() throw( ... );
extern "C" void __identifier( "?internalCancelTask@Rva002B9B10DozerTaskView@@UAEXW4DozerTask@@@Z" )() throw( ... );
extern "C" void __identifier( "?onExit@Rva002B7F40@@QAEXW4StateExitType@@@Z" )() throw( ... );
extern "C" void __identifier( "?getDockPoint@DozerAIUpdateView@@QAEPBUCoord3D@@W4DozerTask@@W4DozerDockPoint@@@Z" )() throw( ... );
extern "C" void __identifier( "?set@Rva002B6860@@QAEXI@Z" )() throw( ... );
extern "C" void __identifier( "?get@Rva002B6870@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?canAcceptNewRepair@Rva002B7F80Update@@UAEEPAVObject@@@Z" )() throw( ... );
extern "C" void __identifier( "?notifyOwnerObject@@YGXH@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeGoEVBa@@YGXPAX@Z" )() throw( ... );
extern "C" void __identifier( "?startBuildingSound@DozerAIUpdate@@UAEXPBVAudioEventRTS@@W4ObjectID@@@Z" )() throw( ... );
extern "C" void __identifier( "?apply@Rva002B6A60@@QAEXXZ" )() throw( ... );

class DozerAIUpdate
{
public:
	virtual ~DozerAIUpdate();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( dozerAIUpdateSlot01, DozerAIUpdate, "?get@Rva002B6E70@@QBEMXZ" )
	BFME_TABLE_SLOT( dozerAIUpdateSlot02, DozerAIUpdate, "?get@Rva002B6E80@@QBEMXZ" )
	BFME_TABLE_SLOT( dozerAIUpdateSlot03, DozerAIUpdate, "?bfmeGo956@BfmeScale956@@QAEMXZ" )
	BFME_TABLE_SLOT( dozerAIUpdateSlot04, DozerAIUpdate, "?construct@Rva002B7C80DozerAIInterface@@UAEPAVObject@@PBVThingTemplate@@PBUCoord3D@@MPAVPlayer@@_N@Z" )
	BFME_TABLE_SLOT( dozerAIUpdateSlot05, DozerAIUpdate, "?getMostRecentCommand@DozerAIUpdate@@UAE?AW4DozerTask@@XZ" )
	BFME_TABLE_SLOT( dozerAIUpdateSlot06, DozerAIUpdate, "?isTaskPending@DozerAIUpdate@@UAE_NW4DozerTask@@@Z" )
	BFME_TABLE_SLOT( dozerAIUpdateSlot07, DozerAIUpdate, "?getTaskTarget@DozerAIUpdate@@UAE?AW4ObjectID@@W4DozerTask@@@Z" )
	BFME_TABLE_SLOT( dozerAIUpdateSlot08, DozerAIUpdate, "?isAnyTaskPending@DozerAIUpdate@@UAE_NXZ" )
	BFME_TABLE_SLOT( dozerAIUpdateSlot09, DozerAIUpdate, "?get@Rva002B6830@@QBEHXZ" )
	BFME_TABLE_SLOT( dozerAIUpdateSlot10, DozerAIUpdate, "?setAudioPriority@AudioEventRTS@@QAEXW4AudioPriority@@@Z" )
	BFME_TABLE_SLOT( dozerAIUpdateSlot11, DozerAIUpdate, "?getValue@Offset94ByteGetterThunk@@QBEEXZ" )
	BFME_TABLE_SLOT( dozerAIUpdateSlot12, DozerAIUpdate, "?newTask@DozerAIUpdate@@UAEXW4DozerTask@@PAVObject@@@Z" )
	BFME_TABLE_SLOT( dozerAIUpdateSlot13, DozerAIUpdate, "?update@Rva002B6880Object@@QAEXH@Z" )
	BFME_TABLE_SLOT( dozerAIUpdateSlot14, DozerAIUpdate, "?internalTaskComplete@DozerAIUpdateView@@UAEXW4DozerTask@@@Z" )
	BFME_TABLE_SLOT( dozerAIUpdateSlot15, DozerAIUpdate, "?internalCancelTask@Rva002B9B10DozerTaskView@@UAEXW4DozerTask@@@Z" )
	BFME_TABLE_SLOT( dozerAIUpdateSlot16, DozerAIUpdate, "?onExit@Rva002B7F40@@QAEXW4StateExitType@@@Z" )
	BFME_TABLE_SLOT( dozerAIUpdateSlot17, DozerAIUpdate, "?getDockPoint@DozerAIUpdateView@@QAEPBUCoord3D@@W4DozerTask@@W4DozerDockPoint@@@Z" )
	BFME_TABLE_SLOT( dozerAIUpdateSlot18, DozerAIUpdate, "?set@Rva002B6860@@QAEXI@Z" )
	BFME_TABLE_SLOT( dozerAIUpdateSlot19, DozerAIUpdate, "?get@Rva002B6870@@QBEHXZ" )
	BFME_TABLE_SLOT( dozerAIUpdateSlot20, DozerAIUpdate, "?canAcceptNewRepair@Rva002B7F80Update@@UAEEPAVObject@@@Z" )
	BFME_TABLE_SLOT( dozerAIUpdateSlot21, DozerAIUpdate, "?notifyOwnerObject@@YGXH@Z" )
	BFME_TABLE_SLOT( dozerAIUpdateSlot22, DozerAIUpdate, "?bfmeGoEVBa@@YGXPAX@Z" )
	BFME_TABLE_SLOT( dozerAIUpdateSlot23, DozerAIUpdate, "?startBuildingSound@DozerAIUpdate@@UAEXPBVAudioEventRTS@@W4ObjectID@@@Z" )
	BFME_TABLE_SLOT( dozerAIUpdateSlot24, DozerAIUpdate, "?apply@Rva002B6A60@@QAEXXZ" )
};

void forceDozerAIUpdateDeletingDestructor()
{
	DozerAIUpdate value;
}

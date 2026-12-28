// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
//
// Open-BFME: scalar-deleting destructor for the BFME game-results queue.
// Its named constructor at 0x00642300 and matching 237-byte destructor at
// 0x00641C60 install/use vtable 0x01119380; slot zero routes through ILT
// 0x0001E3DF to this 30-byte wrapper.  The wrapper's complete-dtor call uses
// ILT 0x00012A2B, which reaches the named queue destructor body.

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Rva00641DA0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?addRequest@GameResultsQueue@@UAEXABVGameResultsRequest@@@Z")() throw(...);
extern "C" void __identifier("?addResponse@GameResultsQueue@@UAEXABVGameResultsResponse@@@Z")() throw(...);
extern "C" void __identifier("?areGameResultsBeingSent@GameResultsQueue@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?areThreadsRunning@GameResultsQueue@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?b_00641d90@@YAXXZ")() throw(...);
extern "C" void __identifier("?b_00641db0@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeStartTF@BfmeHostTF@@QAEXXZ")() throw(...);
extern "C" void __identifier("?getRequest@GameResultsQueue@@UAE_NAAVGameResultsRequest@@@Z")() throw(...);
extern "C" void __identifier("?getResponse@GameResultsQueue@@UAE_NAAVGameResultsResponse@@@Z")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?shutdown@Rva006407D0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);

class Rva00641C60Queue
{
public:
	virtual ~Rva00641C60Queue();

private:
	friend void forceRva00641C60QueueDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, Rva00641C60Queue, "?b_00641d90@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot02, Rva00641C60Queue, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot03, Rva00641C60Queue, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot04, Rva00641C60Queue, "?Rva00641DA0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot05, Rva00641C60Queue, "?b_00641db0@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot06, Rva00641C60Queue, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( tableSlot07, Rva00641C60Queue, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot08, Rva00641C60Queue, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot09, Rva00641C60Queue, "?bfmeStartTF@BfmeHostTF@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot10, Rva00641C60Queue, "?shutdown@Rva006407D0@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot11, Rva00641C60Queue, "?areThreadsRunning@GameResultsQueue@@UAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot12, Rva00641C60Queue, "?addRequest@GameResultsQueue@@UAEXABVGameResultsRequest@@@Z" )
	BFME_TABLE_SLOT( tableSlot13, Rva00641C60Queue, "?getRequest@GameResultsQueue@@UAE_NAAVGameResultsRequest@@@Z" )
	BFME_TABLE_SLOT( tableSlot14, Rva00641C60Queue, "?addResponse@GameResultsQueue@@UAEXABVGameResultsResponse@@@Z" )
	BFME_TABLE_SLOT( tableSlot15, Rva00641C60Queue, "?getResponse@GameResultsQueue@@UAE_NAAVGameResultsResponse@@@Z" )
	BFME_TABLE_SLOT( tableSlot16, Rva00641C60Queue, "?areGameResultsBeingSent@GameResultsQueue@@UAE_NXZ" )
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceRva00641C60QueueDeletingDestructor(const Rva00641C60Queue &that)
{
	Rva00641C60Queue value(that);
}

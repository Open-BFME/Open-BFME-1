// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: protected scalar-deleting destructor for SpecialPowerModule.
// Vtable 0x00CB7C3C slots name this class (?loadPostProcess@SpecialPowerModule@@MAEXXZ); its slot zero routes
// through ILT 0x000138CC to this 30-byte wrapper, whose complete destructor
// route ILT 0x0002041E reaches cleanup body 0x00268F30.

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?isReady@Rva00269340Owner@@UBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?getPercentReady@SpecialPowerModule@@UBEMXZ" )() throw( ... );
extern "C" void __identifier( "?isPositive@Rva002582B@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?getReadyFrame@Rva00268E90Owner@@UBEIXZ" )() throw( ... );
extern "C" void __identifier( "?getPowerName@SpecialPowerModule@@UBE?AVAsciiString@@XZ" )() throw( ... );
extern "C" void __identifier( "?getSpecialPowerTemplate@SpecialPowerModule@@UBEPBVSpecialPowerTemplate@@XZ" )() throw( ... );
extern "C" void __identifier( "?getRequiredScience@SpecialPowerModule@@UBE?AW4ScienceType@@XZ" )() throw( ... );
extern "C" void __identifier( "?onSpecialPowerCreation@SpecialPowerModule@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?assignSecond@ConditionalPointerStoreThunk@@QAEXPAX@Z" )() throw( ... );
extern "C" void __identifier( "?pauseCountdown@SpecialPowerModule@@UAEX_N@Z" )() throw( ... );
extern "C" void __identifier( "?doSpecialPower@SpecialPowerModule@@UAEXI@Z" )() throw( ... );
extern "C" void __identifier( "?doSpecialPowerAtObject@SpecialPowerModule@@UAEXPAVObject@@I@Z" )() throw( ... );
extern "C" void __identifier( "?doSpecialPowerAtLocation@SpecialPowerModule@@UAEXPBVCoord3D@@I@Z" )() throw( ... );
extern "C" void __identifier( "?doSpecialPowerAtMultipleLocations@SpecialPowerModule@@UAEXPBVCoord3D@@HI@Z" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva0026A190@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?startPowerRecharge@SpecialPowerModule@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva00268780BackOffset@@QBEPADXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva00268790BackOffset@@QBEPADXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva002687A0BackOffset@@QBEPADXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva002687B0BackOffset@@QBEPADXZ" )() throw( ... );
extern "C" void __identifier( "?clear@Rva002582E0ByteClear@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeAskLF@BfmeThingLF@@QAEEPAX@Z" )() throw( ... );
extern "C" void __identifier( "?clear@Rva00267FE0ByteClear@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva002582D0Dword@@QBEIXZ" )() throw( ... );

class SpecialPowerModule
{
protected:
	virtual ~SpecialPowerModule();
private:
	friend void forceSpecialPowerModuleDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( specialPowerModuleSlot01, SpecialPowerModule, "?isReady@Rva00269340Owner@@UBE_NXZ" )
	BFME_TABLE_SLOT( specialPowerModuleSlot02, SpecialPowerModule, "?getPercentReady@SpecialPowerModule@@UBEMXZ" )
	BFME_TABLE_SLOT( specialPowerModuleSlot03, SpecialPowerModule, "?isPositive@Rva002582B@@QBE_NXZ" )
	BFME_TABLE_SLOT( specialPowerModuleSlot04, SpecialPowerModule, "?getReadyFrame@Rva00268E90Owner@@UBEIXZ" )
	BFME_TABLE_SLOT( specialPowerModuleSlot05, SpecialPowerModule, "?getPowerName@SpecialPowerModule@@UBE?AVAsciiString@@XZ" )
	BFME_TABLE_SLOT( specialPowerModuleSlot06, SpecialPowerModule, "?getSpecialPowerTemplate@SpecialPowerModule@@UBEPBVSpecialPowerTemplate@@XZ" )
	BFME_TABLE_SLOT( specialPowerModuleSlot07, SpecialPowerModule, "?getRequiredScience@SpecialPowerModule@@UBE?AW4ScienceType@@XZ" )
	BFME_TABLE_SLOT( specialPowerModuleSlot08, SpecialPowerModule, "?onSpecialPowerCreation@SpecialPowerModule@@UAEXXZ" )
	BFME_TABLE_SLOT( specialPowerModuleSlot09, SpecialPowerModule, "?assignSecond@ConditionalPointerStoreThunk@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( specialPowerModuleSlot10, SpecialPowerModule, "?pauseCountdown@SpecialPowerModule@@UAEX_N@Z" )
	BFME_TABLE_SLOT( specialPowerModuleSlot11, SpecialPowerModule, "?doSpecialPower@SpecialPowerModule@@UAEXI@Z" )
	BFME_TABLE_SLOT( specialPowerModuleSlot12, SpecialPowerModule, "?doSpecialPowerAtObject@SpecialPowerModule@@UAEXPAVObject@@I@Z" )
	BFME_TABLE_SLOT( specialPowerModuleSlot13, SpecialPowerModule, "?doSpecialPowerAtLocation@SpecialPowerModule@@UAEXPBVCoord3D@@I@Z" )
	BFME_TABLE_SLOT( specialPowerModuleSlot14, SpecialPowerModule, "?doSpecialPowerAtMultipleLocations@SpecialPowerModule@@UAEXPBVCoord3D@@HI@Z" )
	BFME_TABLE_SLOT( specialPowerModuleSlot15, SpecialPowerModule, "?invoke@Rva0026A190@@QAEXXZ" )
	BFME_TABLE_SLOT( specialPowerModuleSlot16, SpecialPowerModule, "?startPowerRecharge@SpecialPowerModule@@UAEXXZ" )
	BFME_TABLE_SLOT( specialPowerModuleSlot17, SpecialPowerModule, "?get@Rva00268780BackOffset@@QBEPADXZ" )
	BFME_TABLE_SLOT( specialPowerModuleSlot18, SpecialPowerModule, "?get@Rva00268790BackOffset@@QBEPADXZ" )
	BFME_TABLE_SLOT( specialPowerModuleSlot19, SpecialPowerModule, "?get@Rva002687A0BackOffset@@QBEPADXZ" )
	BFME_TABLE_SLOT( specialPowerModuleSlot20, SpecialPowerModule, "?get@Rva002687B0BackOffset@@QBEPADXZ" )
	BFME_TABLE_SLOT( specialPowerModuleSlot21, SpecialPowerModule, "?clear@Rva002582E0ByteClear@@QAEXXZ" )
	BFME_TABLE_SLOT( specialPowerModuleSlot22, SpecialPowerModule, "?bfmeAskLF@BfmeThingLF@@QAEEPAX@Z" )
	BFME_TABLE_SLOT( specialPowerModuleSlot23, SpecialPowerModule, "?clear@Rva00267FE0ByteClear@@QAEXXZ" )
	BFME_TABLE_SLOT( specialPowerModuleSlot24, SpecialPowerModule, "?get@Rva002582D0Dword@@QBEIXZ" )
};

void forceSpecialPowerModuleDeletingDestructor()
{
	SpecialPowerModule value;
}

// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME5: LuaScriptEngine scalar-deleting destructor at retail RVA
// 0x002EB990 (30 bytes). The exact constructor at 0x002EB4A0, complete
// destructor at 0x002EB5C0, subsystem registration, global, and vtable
// 0x010CFAC4 establish the class. The destructor ILT is 0x0000AC22.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?DoXfer@ButterflyDrawModuleInfo@FXParticleSystem@@UAEXAAVXfer@@@Z")() throw(...);
extern "C" void __identifier("?Rva002EB5A0@@YAXXZ")() throw(...);
extern "C" void __identifier("?d_002e2860@@YAXXZ")() throw(...);
extern "C" void __identifier("?init@LuaScriptEngine@@UAEXXZ")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?name@Rva002EB5B0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?reset@LuaScriptEngine@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);

class LuaScriptEngine
{
public:
	virtual ~LuaScriptEngine();
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, LuaScriptEngine, "?init@LuaScriptEngine@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, LuaScriptEngine, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot03, LuaScriptEngine, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot04, LuaScriptEngine, "?reset@LuaScriptEngine@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot05, LuaScriptEngine, "?d_002e2860@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot06, LuaScriptEngine, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( tableSlot07, LuaScriptEngine, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot08, LuaScriptEngine, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot09, LuaScriptEngine, "?Rva002EB5A0@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot10, LuaScriptEngine, "?name@Rva002EB5B0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot11, LuaScriptEngine, "?DoXfer@ButterflyDrawModuleInfo@FXParticleSystem@@UAEXAAVXfer@@@Z" )
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceLuaScriptEngineDeletingDestructor(const LuaScriptEngine &that)
{
	LuaScriptEngine value(that);
}

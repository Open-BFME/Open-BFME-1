// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: W3DFunctionLexicon scalar-deleting destructor at retail RVA
// 0x006C0670 (30 bytes). The exact constructor at 0x006C05D0 installs vtable
// 0x0111D740, whose slot zero routes through ILT 0x0002B17F to this wrapper.
// The wrapper calls the complete destructor through ILT 0x0001830E.

#include "../../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?forwardSlot1@AddressThunk00105360@@QAEXXZ")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00105370@@QAEXXZ")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?registerDescriptors@Rva006C0600Registry@@QAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);

class W3DFunctionLexicon
{
public:
	virtual ~W3DFunctionLexicon();
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, W3DFunctionLexicon, "?registerDescriptors@Rva006C0600Registry@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, W3DFunctionLexicon, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot03, W3DFunctionLexicon, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot04, W3DFunctionLexicon, "?forwardSlot1@AddressThunk00105360@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot05, W3DFunctionLexicon, "?m@Gen_00105370@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot06, W3DFunctionLexicon, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( tableSlot07, W3DFunctionLexicon, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot08, W3DFunctionLexicon, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceW3DFunctionLexiconDeletingDestructor(const W3DFunctionLexicon &that)
{
	W3DFunctionLexicon value(that);
}

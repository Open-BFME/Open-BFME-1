// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: RayEffectSystem complete-object destructor at retail RVA 0x005D3650.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?b_005d36d0@@YAXXZ")() throw(...);
extern "C" void __identifier("?init@RayEffectSystem@@UAEXXZ")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?reset@FunctionLexicon@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);

// The BFME RayEffectData array has an explicit empty destructor in the retail
// class layout.  Keeping that destructor non-trivial is what makes MSVC 7.1
// retain the __eh_vector_destructor_iterator call for the inline array.
class SubsystemInterface
{
public:
	virtual ~SubsystemInterface();

private:
	char m_name[ 4 ];
public:
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	BFME_TABLE_SLOT( tableSlot02, SubsystemInterface, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot03, SubsystemInterface, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	virtual void tableSlot04() = 0;
	virtual void tableSlot05() = 0;
	BFME_TABLE_SLOT( tableSlot06, SubsystemInterface, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( tableSlot07, SubsystemInterface, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot08, SubsystemInterface, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
};

struct RayEffectData
{
	~RayEffectData() {}

	const void *draw;
	float startLoc[ 3 ];
	float endLoc[ 3 ];
};

class RayEffectSystem : public SubsystemInterface
{
public:
	virtual ~RayEffectSystem();

private:
	RayEffectData m_effectData[ 128 ];
public:
	BFME_TABLE_SLOT( tableSlot01, SubsystemInterface, "?init@RayEffectSystem@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot04, SubsystemInterface, "?reset@FunctionLexicon@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot05, SubsystemInterface, "?b_005d36d0@@YAXXZ" )
};

RayEffectSystem::~RayEffectSystem()
{
}

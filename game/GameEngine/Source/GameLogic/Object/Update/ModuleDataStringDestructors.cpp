// cl: /DNDEBUG /MD /EHsc
//
// Implicit destructors of two module data classes. Their friend_newModuleData
// constructors (0x00125AF0, 0x00125B10) install tables 0x0108E788 and
// 0x0108E7E0, whose slot 0 reaches these bodies. Neither resets its own table
// first, as MSVC leaves that out of an implicit destructor; the one store is
// Snapshot's, recorded under the name used below.
// Evidence: targets/game/reverse/identity_evidence/0008a430-subsystems-not-module-data.md

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Rva001139F0@@YA_NXZ")() throw(...);
extern "C" void __identifier("?Rva00113A00@@YA_NXZ")() throw(...);
extern "C" void __identifier("?Rva00113A10@@YA_NXZ")() throw(...);
extern "C" void __identifier("?Rva00113A50@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00113A60@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00113A70@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00113A80@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00113A90@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00113AA0@@YA_NXZ")() throw(...);
extern "C" void __identifier("?Rva00113AB0Noop@ModuleData@@UAEXXZ")() throw(...);
extern "C" void __identifier("?Rva00113AC0Name@ModuleData@@UBEPBDXZ")() throw(...);
extern "C" void __identifier("?Rva00113AD0@@YGXH@Z")() throw(...);
extern "C" void __identifier("?bfmeGoDNC@BfmeThingDNC@@QAEPAVBfmeOtherDNC@@PAV2@PAX@Z")() throw(...);
extern "C" void __identifier("?m@Gen_00113a20@@QAE_NXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00113a30@@QAEHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00113a40@@QAEHXZ")() throw(...);

class Inner01073744
{
public:
	virtual ~Inner01073744() {}
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	virtual void tableSlot02() = 0;
	virtual void tableSlot03() = 0;
};

template <typename T> class StringBase
{
	friend class ModuleDataString;

private:
	void releaseBuffer();
};

class ModuleDataString
{
public:
	__forceinline ~ModuleDataString() { reinterpret_cast<StringBase<char> *>(this)->releaseBuffer(); }

private:
	void *m_data;
};

// 0x00126CF0
class SpawnPointProductionExitUpdateModuleData : public Inner01073744
{
private:
	int m_tag;
	ModuleDataString m_spawnPointBoneNameData;
public:
	BFME_TABLE_SLOT( tableSlot01, Inner01073744, "?Rva00113AB0Noop@ModuleData@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, Inner01073744, "?Rva00113AC0Name@ModuleData@@UBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, Inner01073744, "?Rva00113AD0@@YGXH@Z" )
	BFME_TABLE_SLOT( tableSlot04, Inner01073744, "?Rva001139F0@@YA_NXZ" )
	BFME_TABLE_SLOT( tableSlot05, Inner01073744, "?Rva00113A00@@YA_NXZ" )
	BFME_TABLE_SLOT( tableSlot06, Inner01073744, "?Rva00113A10@@YA_NXZ" )
	BFME_TABLE_SLOT( tableSlot07, Inner01073744, "?m@Gen_00113a20@@QAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot08, Inner01073744, "?bfmeGoDNC@BfmeThingDNC@@QAEPAVBfmeOtherDNC@@PAV2@PAX@Z" )
	BFME_TABLE_SLOT( tableSlot09, Inner01073744, "?m@Gen_00113a30@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot10, Inner01073744, "?m@Gen_00113a40@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot11, Inner01073744, "?Rva00113A50@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot12, Inner01073744, "?Rva00113A60@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot13, Inner01073744, "?Rva00113A70@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot14, Inner01073744, "?Rva00113A80@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot15, Inner01073744, "?Rva00113A90@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot16, Inner01073744, "?Rva00113AA0@@YA_NXZ" )
};

// 0x00126DD0
class HijackerUpdateModuleData : public Inner01073744
{
private:
	int m_tag;
	ModuleDataString m_attachToBone;
	ModuleDataString m_parachuteName;
public:
	BFME_TABLE_SLOT( tableSlot01, Inner01073744, "?Rva00113AB0Noop@ModuleData@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, Inner01073744, "?Rva00113AC0Name@ModuleData@@UBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, Inner01073744, "?Rva00113AD0@@YGXH@Z" )
	BFME_TABLE_SLOT( tableSlot04, Inner01073744, "?Rva001139F0@@YA_NXZ" )
	BFME_TABLE_SLOT( tableSlot05, Inner01073744, "?Rva00113A00@@YA_NXZ" )
	BFME_TABLE_SLOT( tableSlot06, Inner01073744, "?Rva00113A10@@YA_NXZ" )
	BFME_TABLE_SLOT( tableSlot07, Inner01073744, "?m@Gen_00113a20@@QAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot08, Inner01073744, "?bfmeGoDNC@BfmeThingDNC@@QAEPAVBfmeOtherDNC@@PAV2@PAX@Z" )
	BFME_TABLE_SLOT( tableSlot09, Inner01073744, "?m@Gen_00113a30@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot10, Inner01073744, "?m@Gen_00113a40@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot11, Inner01073744, "?Rva00113A50@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot12, Inner01073744, "?Rva00113A60@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot13, Inner01073744, "?Rva00113A70@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot14, Inner01073744, "?Rva00113A80@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot15, Inner01073744, "?Rva00113A90@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot16, Inner01073744, "?Rva00113AA0@@YA_NXZ" )
};

void forceModuleDataStringDestructors(const SpawnPointProductionExitUpdateModuleData &spawn,
	const HijackerUpdateModuleData &hijacker)
{
	SpawnPointProductionExitUpdateModuleData spawnCopy(spawn);
	HijackerUpdateModuleData hijackerCopy(hijacker);
}

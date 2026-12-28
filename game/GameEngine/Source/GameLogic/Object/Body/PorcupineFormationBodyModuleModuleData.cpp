// cl: /DNDEBUG /MD /GX- /O2 /Ob2

// Open-BFME5: PorcupineFormationBodyModuleModuleData ctor - base then zero two dwords.

#include "../../../../Include/Common/bfme_module_data_slots.h"

class ModuleDataBase
{
public:
	ModuleDataBase();
	// Nothing defines this name; its pin is the five-byte ILT ?j_00036818@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:??0ModuleDataBase@@QAE@XZ=?j_00036818@@YAXXZ")
	virtual ~ModuleDataBase();
private:
	unsigned char m_base[0x58]; // fields at +0x5c after vptr+0x58? 

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( ModuleDataBase )
	BFME_MODULE_DATA_OWN_SLOTS( ModuleDataBase )
};

// Actually retail: after base, zeros +0x5c and +0x60, then sets vtable.
// Base size is 0x5c if vtable shared... After base call, [esi+0x5c] and [esi+0x60] zeroed.
// If base includes vptr, base occupies 0..0x5b, fields at 0x5c.

class PorcupineFormationBodyModuleModuleData : public ModuleDataBase
{
public:
	PorcupineFormationBodyModuleModuleData();
	// Nothing defines this name; its pin is the five-byte ILT ?j_00019d0d@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:??1PorcupineFormationBodyModuleModuleData@@UAE@XZ=?j_00019d0d@@YAXXZ")
	virtual ~PorcupineFormationBodyModuleModuleData();
private:
	unsigned int m_a; // +0x5c
	unsigned int m_b; // +0x60
};

// ??0PorcupineFormationBodyModuleModuleData@@QAE@XZ
PorcupineFormationBodyModuleModuleData::PorcupineFormationBodyModuleModuleData()
	: ModuleDataBase()
{
	m_a = 0;
	m_b = 0;
}

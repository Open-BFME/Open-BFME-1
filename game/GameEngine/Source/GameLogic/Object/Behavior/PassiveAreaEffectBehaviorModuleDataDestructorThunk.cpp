// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: PassiveAreaEffectBehaviorModuleData dtor.

class PassiveAreaEffectBehaviorModuleDataMemberA
{
public:
	~PassiveAreaEffectBehaviorModuleDataMemberA();
	// Nothing defines this name; its pin is the five-byte ILT ?j_00026ab2@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:??1PassiveAreaEffectBehaviorModuleDataMemberA@@QAE@XZ=??1?$vector@VAsciiString@@V?$allocator@VAsciiString@@@_STL@@@_STL@@QAE@XZ")
private:
	unsigned char m_pad[0xc];
};

class PassiveAreaEffectBehaviorModuleDataMemberB
{
public:
	~PassiveAreaEffectBehaviorModuleDataMemberB();
	// Nothing defines this name; its pin is the five-byte ILT ?j_0001a401@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:??1PassiveAreaEffectBehaviorModuleDataMemberB@@QAE@XZ=?j_0001a401@@YAXXZ")
private:
	unsigned char m_pad[4];
};

#include "../../../../Include/Common/bfme_module_data_slots.h"

class PassiveAreaEffectBehaviorModuleDataBase
{
public:
	virtual ~PassiveAreaEffectBehaviorModuleDataBase() {}
private:
	unsigned char m_pad[0x10];

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( PassiveAreaEffectBehaviorModuleDataBase )
	BFME_MODULE_DATA_OWN_SLOTS( PassiveAreaEffectBehaviorModuleDataBase )
};

class __declspec(novtable) PassiveAreaEffectBehaviorModuleData
	: public PassiveAreaEffectBehaviorModuleDataBase
{
public:
	virtual ~PassiveAreaEffectBehaviorModuleData();
private:
	PassiveAreaEffectBehaviorModuleDataMemberA m_a;
	PassiveAreaEffectBehaviorModuleDataMemberB m_b;
};

// ??1PassiveAreaEffectBehaviorModuleData@@UAE@XZ
PassiveAreaEffectBehaviorModuleData::~PassiveAreaEffectBehaviorModuleData()
{
}

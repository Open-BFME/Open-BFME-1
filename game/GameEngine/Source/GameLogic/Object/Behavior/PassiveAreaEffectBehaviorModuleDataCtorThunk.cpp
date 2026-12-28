// cl: /DNDEBUG /MD /EHsc
// This constructor also emits the exact scalar-deleting wrapper at 0x00202840
// (30 bytes), calling the complete destructor at 0x00202870 through
// ILT 0x0002F0C2. Keep that wrapper here; a separate default-construction
// forcing declaration would emit a competing, vptr-only constructor.
// Open-BFME5: PassiveAreaEffectBehavior module-data constructor.
//
// The named friend_newModuleData factory at retail 0x00117650 allocates 0x24
// bytes and calls this constructor. Its matched destructor at 0x00202870
// independently fixes the twelve-byte owned range at +0x14 and handle at +0x20.

class PassiveAreaEffectBehaviorModuleDataMemberAFirst
{
public:
	PassiveAreaEffectBehaviorModuleDataMemberAFirst()
		: m_begin( 0 ), m_end( 0 )
	{
	}

	void *m_begin;
	void *m_end;
};

class PassiveAreaEffectBehaviorModuleDataMemberAEnd
{
public:
	PassiveAreaEffectBehaviorModuleDataMemberAEnd()
		: m_capacity( 0 )
	{
	}

private:
	void *m_capacity;
};

extern "C" void __identifier("?erase@?$vector@UGen_t_00065960_p4cd@@V?$allocator@UGen_t_00065960_p4cd@@@_STL@@@_STL@@QAEPAUGen_t_00065960_p4cd@@PAU3@0@Z")() throw(...);
class PassiveAreaEffectBehaviorModuleDataMemberA
{
public:
	PassiveAreaEffectBehaviorModuleDataMemberA() {}
	~PassiveAreaEffectBehaviorModuleDataMemberA();
	// Nothing defines this name; its pin is the five-byte ILT ?j_00026ab2@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:??1PassiveAreaEffectBehaviorModuleDataMemberA@@QAE@XZ=??1?$vector@VAsciiString@@V?$allocator@VAsciiString@@@_STL@@@_STL@@QAE@XZ")

	void clear()
	{
		erase( m_first.m_begin, m_first.m_end );
		// Nothing defines this name; its pin is the five-byte ILT ?j_00024c17@@YAXXZ, a matched
		// gen-thunk that pin_consistency routes to the body the call was byte-matched
		// against, so bind it there.
	}

private:
	__forceinline void erase(void *first, void *last)
	{
		union { void (*symbol)(); void (PassiveAreaEffectBehaviorModuleDataMemberA::*member)(void *, void *); } call;
		call.symbol = &__identifier("?erase@?$vector@UGen_t_00065960_p4cd@@V?$allocator@UGen_t_00065960_p4cd@@@_STL@@@_STL@@QAEPAUGen_t_00065960_p4cd@@PAU3@0@Z");
		(this->*call.member)(first, last);
	}
	PassiveAreaEffectBehaviorModuleDataMemberAFirst m_first;
	PassiveAreaEffectBehaviorModuleDataMemberAEnd m_end;
};

extern "C" void __identifier("??0Gen003A0410@@QAE@XZ")() throw(...);
class PassiveAreaEffectBehaviorModuleDataMemberB
{
public:
	__declspec(dllimport) __forceinline PassiveAreaEffectBehaviorModuleDataMemberB()
	{
		union { void (*symbol)(); void (PassiveAreaEffectBehaviorModuleDataMemberB::*member)(); } call;
		call.symbol = &__identifier("??0Gen003A0410@@QAE@XZ");
		(this->*call.member)();
	}
	// Nothing defines this name; its pin is the five-byte ILT ?j_0003747a@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	~PassiveAreaEffectBehaviorModuleDataMemberB();
	// Nothing defines this name; its pin is the five-byte ILT ?j_0001a401@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:??1PassiveAreaEffectBehaviorModuleDataMemberB@@QAE@XZ=?j_0001a401@@YAXXZ")

private:
	unsigned int m_value;
};

#include "../../../../Include/Common/bfme_module_data_slots.h"

class __declspec(novtable) PassiveAreaEffectBehaviorModuleDataBase
{
public:
	virtual ~PassiveAreaEffectBehaviorModuleDataBase();

protected:
	unsigned int m_moduleData;
	float m_radius;
	unsigned int m_value0C;
	unsigned int m_updateDelay;

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( PassiveAreaEffectBehaviorModuleDataBase )
	BFME_MODULE_DATA_OWN_SLOTS( PassiveAreaEffectBehaviorModuleDataBase )
};

class PassiveAreaEffectBehaviorModuleData
	: public PassiveAreaEffectBehaviorModuleDataBase
{
public:
	PassiveAreaEffectBehaviorModuleData();
	virtual ~PassiveAreaEffectBehaviorModuleData();

private:
	PassiveAreaEffectBehaviorModuleDataMemberA m_ownedValues;
	PassiveAreaEffectBehaviorModuleDataMemberB m_handle;
};

// ??0PassiveAreaEffectBehaviorModuleData@@QAE@XZ
PassiveAreaEffectBehaviorModuleData::PassiveAreaEffectBehaviorModuleData()
{
	m_radius = 200.0f;
	m_updateDelay = 15;
	m_value0C = 0;
	m_ownedValues.clear();
}

// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS
// stlport
// Open-BFME5: near-twin of ??1BfmeA1137Term (0x00723F30, BfmeConv1137Term.cpp);
// module-chain destructor that resets three base-subobject vtables (own + two
// interfaces introduced at this level), destructs an int-keyed list member,
// then chains to the primary base's destructor (0x0002514E, already pinned as
// ??1Gen_dtor_001c0e70@@UAE@XZ).

#include <list>

#include "../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?getModuleNameKey@ObjectGuardingHelper@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?invoke@Rva002566D0Caller@@QAEXPAVFlagPairTarget@@@Z")() throw(...);
extern "C" void __identifier("?m@Gen_002567d0@@QAEIXZ")() throw(...);

class Rva00256890PrimaryBase
{
public:
	virtual ~Rva00256890PrimaryBase();

private:
	unsigned char m_pad[8];
public:
	BFME_MODULE_SLOTS
};

class Rva00256890Interface1 { public: 
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS
 };
typedef Rva00256890Interface1 BehaviorModuleInterface;
class Rva00256890Interface2 { public: virtual void slot(); };

class Rva00256890Module : public Rva00256890PrimaryBase,
	public Rva00256890Interface1,
	public Rva00256890Interface2
{
public:
	virtual ~Rva00256890Module();

private:
	unsigned char m_pad2[0x24 - 0x14];
	_STL::list<int> m_list;
public:
	BFME_BEHAVIOR_MODULE_SLOTS_01_07_09_40
	BFME_TABLE_SLOT( behaviorSlot00, BehaviorModuleInterface, "?Rva00119EC0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot08, BehaviorModuleInterface, "?getUpdate@UpdateModule@@UAEPAVUpdateModuleInterface@@XZ" )
	BFME_MODULE_PRIMARY_COMMON_SLOTS( Rva00256890PrimaryBase )
	BFME_TABLE_SLOT( moduleSlot02, Rva00256890PrimaryBase, "?m@Gen_002567d0@@QAEIXZ" )
	BFME_TABLE_SLOT( moduleSlot03, Rva00256890PrimaryBase, "?invoke@Rva002566D0Caller@@QAEXPAVFlagPairTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, Rva00256890PrimaryBase, "?getModuleNameKey@ObjectGuardingHelper@@UBE?AW4NameKeyType@@XZ" )
};

// ??1Rva00256890Module@@UAE@XZ
Rva00256890Module::~Rva00256890Module()
{
}

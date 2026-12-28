// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
//
// ??0GiantBirdAIUpdate@@QAE@PAVThing@@PBVModuleData@@@Z, retail 0x002C2430
// (418 B: ret 8 at +0x19F, int3 padding from +0x1A2).
//
// Identity. The matched ?friend_newModuleInstance@GiantBirdAIUpdate (0x00118910)
// constructs the module through this body, and the matched destructor
// ??1GiantBirdAIUpdate@@UAE@XZ (0x002C2720) restores the five vtables it stores:
// 0x010C7F40 (primary), 0x010C7E78, 0x010C7E6C, 0x010C7E68 and 0x010C7E4C.
// dir32_addresses.csv records them under the base names used below. BFME 1 has
// no Zero Hour twin for this class.
//
// Layout read from this body and its unwind map (tools/eh_info.py 0x002C2430,
// FuncInfo 0x00E03220, three states): the AIUpdateInterface base (constructor
// 0x0027F4B0 through ILT 0x000292A3, state 0 destroys it through 0x0027EF60),
// the 0xA0-byte member at +0x34C (constructor ILT 0x0001A9B0, state 1 destroys
// it through 0x0027AF40), the STLport list root at +0x3EC (12-byte node from the
// node allocator, state 2 destroys it through 0x000E6010) and the member at
// +0x400 (constructor 0x003A3370 through ILT 0x00012300). The scalar zero
// stores follow in retail's order.
//
// The five 32-bit words at VA 0x012F02D4..0x012F02E4 are the goal-data words
// the giant bird states pass to Rva002BC260GoalOwner::run (matched callers in
// Rva002BCB60GoalRouting.cpp, GiantBirdSwoopState_update.cpp,
// AIGiantBirdSwoopStateOnEnter.cpp and others). Their bits are set through
// STLport bitset operations: set(bit) and operator|= on a bitset<32> view of
// each word reproduce retail's chain exactly. Plain integer, array, struct,
// pointer-cast and hand-written class spellings of the same ORs all compile to
// 422 B with 136 differing bytes (wave 54 probes).

#include <bitset>

#include "../../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?get@Rva0027F1E0Owner@@QAEPAXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_0027f1f0@@QAEPADXZ")() throw(...);

class Thing;
class ModuleData;
class Object;

// Base chain; the names are the ones dir32_addresses.csv records for the five
// vtables, and the ones the matched destructor uses.
class GiantBirdRoot
{
public:
	virtual ~GiantBirdRoot();

	unsigned int m_04;
	Object *m_object;							///< retail this+0x08
};

class GiantBirdIface1 { public: 
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS
 };
typedef GiantBirdIface1 BehaviorModuleInterface;
class GiantBirdIface2 { public: virtual void slot() = 0; };
class GiantBirdIface3 { public: virtual void slot() = 0; };

class GiantBirdIface4
{
public:
	virtual void slot() = 0;

	unsigned char m_unreconstructed_28[0x318];	///< retail this+0x28 .. +0x340
};

class GiantBirdUpdateBase : public GiantBirdRoot,
	public GiantBirdIface1,
	public GiantBirdIface2
{
public:
	unsigned char m_state14[0x0c];				///< retail this+0x14 .. +0x20
	BFME_BEHAVIOR_MODULE_SLOTS
};

// The base the constructor calls: the ledger owns its constructor (0x0027F4B0)
// and its virtual destructor (0x0027EF60, retail's state 0 cleanup).
class AIUpdateInterface : public GiantBirdUpdateBase,
	public GiantBirdIface3,
	public GiantBirdIface4
{
public:
	AIUpdateInterface(Thing *thing, const ModuleData *moduleData);
	virtual ~AIUpdateInterface();
	BFME_TABLE_SLOT( behaviorSlot01, BehaviorModuleInterface, "?m@Gen_0027f1f0@@QAEPADXZ" )
	BFME_TABLE_SLOT( behaviorSlot08, BehaviorModuleInterface, "?getUpdate@UpdateModule@@UAEPAVUpdateModuleInterface@@XZ" )
	BFME_TABLE_SLOT( behaviorSlot18, BehaviorModuleInterface, "?get@Rva0027F1E0Owner@@QAEPAXXZ" )
};

// The +0x34C member; symbols.csv pins its constructor at ILT 0x0001A9B0.
class DeployStyleAIUpdateMember
{
public:
	DeployStyleAIUpdateMember();
	~DeployStyleAIUpdateMember();

	unsigned char m_unreconstructed_00[0xA0];	///< retail this+0x34C .. +0x3EC
};

// The node retail allocates for +0x3EC: two self-linked links and a word it
// never touches here.
class Rva002C2476ListNode
{
public:
	Rva002C2476ListNode *m_next;
	Rva002C2476ListNode *m_prev;
	unsigned int m_unreconstructed_08;
};

// Owns the allocated list root; its constructor is inlined into the ctor below.
class Rva002C2476ListRoot
{
public:
	Rva002C2476ListRoot()
	{
		m_root = 0;
		Rva002C2476ListNode *root =
			(Rva002C2476ListNode *)_STL::__node_alloc<true, 0>::allocate(0x0C);
		root->m_next = root;
		root->m_prev = root;
		m_root = root;
	}
	~Rva002C2476ListRoot();

	Rva002C2476ListNode *m_root;				///< retail this+0x3EC
};

// The +0x400 member; its constructor is the matched 0x003A3370 body.
class BfmeThingIC
{
public:
	BfmeThingIC();
	~BfmeThingIC();

	void *m_bfmeVftIC;
	unsigned char m_unreconstructed_04[0x5C];	///< retail this+0x404 .. +0x460
};

class GiantBirdAIUpdate : public AIUpdateInterface
{
public:
	GiantBirdAIUpdate(Thing *thing, const ModuleData *moduleData);
	virtual ~GiantBirdAIUpdate();

protected:
	unsigned int m_340;
	unsigned int m_344;
	unsigned int m_348;
	DeployStyleAIUpdateMember m_34c;			///< retail this+0x34C
	Rva002C2476ListRoot m_3ec;					///< retail this+0x3EC
	unsigned int m_3f0;
	unsigned int m_3f4;
	unsigned int m_3f8;
	unsigned int m_3fc;
	BfmeThingIC m_400;							///< retail this+0x400
	unsigned int m_460;
	unsigned int m_464;
	unsigned int m_468;
	bool m_46c;
	unsigned int m_470;
	unsigned int m_474;
	unsigned int m_478;
	unsigned int m_47c;
	unsigned int m_480;
	unsigned int m_484;
	bool m_488;
	unsigned int m_48c;
	bool m_490;
	unsigned int m_494;
	unsigned int m_498;
	unsigned int m_49c;
	unsigned int m_4a0;
	unsigned int m_4a4;
	unsigned int m_4a8;
	unsigned int m_4ac;
	bool m_4b0;
};

// The goal-data words, under the names their other users already declare.
// Nothing else reads 0x012F02E0, so it takes the address form the DIR32 check
// accepts for a datum without a data row.
extern int g_012F02D4;
extern int g_012F02D8;
extern int g_Rva012F02DC;
extern int g_Va012F02E0;
extern int g_Rva012F02E4;

typedef _STL::bitset<32> GoalWordBits;

static inline GoalWordBits &goalWordBits(int &word)
{
	return *(GoalWordBits *)&word;
}

GiantBirdAIUpdate::GiantBirdAIUpdate(Thing *thing, const ModuleData *moduleData)
	: AIUpdateInterface(thing, moduleData), m_3fc(0)
{
	m_3f0 = 0;
	m_460 = 0;
	m_464 = 0;
	m_468 = 0;
	m_3f4 = 0;
	m_46c = false;
	m_470 = 0;
	m_474 = 0;
	m_478 = 0;
	m_47c = 0;
	m_480 = 0;
	m_484 = 0;
	m_488 = false;

	goalWordBits(g_012F02D4).set(3);
	goalWordBits(g_012F02D4).set(5);
	goalWordBits(g_012F02D8) |= goalWordBits(g_012F02D4);
	goalWordBits(g_012F02D8).set(2);
	goalWordBits(g_Rva012F02DC) |= goalWordBits(g_012F02D4);
	goalWordBits(g_Rva012F02DC).set(1);
	goalWordBits(g_Va012F02E0) |= goalWordBits(g_012F02D4);
	goalWordBits(g_Va012F02E0).set(1);
	goalWordBits(g_Va012F02E0).set(2);
	goalWordBits(g_Rva012F02E4).set(3);
	goalWordBits(g_Rva012F02E4).set(7);

	m_48c = 0;
	m_490 = false;
	m_494 = 2;
	m_340 = 0;
	m_344 = 0;
	m_348 = 0;
	m_3f8 = 0;
	m_498 = 0;
	m_49c = 0;
	m_4a0 = 0;
	m_4a4 = 0;
	m_4a8 = 0;
	m_4ac = 0;
	m_4b0 = false;
}

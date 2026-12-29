// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /DBFME_STLP_NODE_ALLOC /Iinputs/reference/shims/subsystem_nine_slots /Iinputs/reference/shims/stlp_nodealloc /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib
// stlport

#define _STLP_NO_EXCEPTIONS 1

extern "C" void *__cdecl __identifier("?_M_allocate@?$__node_alloc@$00$0A@@_STL@@CAPAXI@Z")(unsigned int bytes) throw(...);
#define bfmeAlloc1134 __identifier("?_M_allocate@?$__node_alloc@$00$0A@@_STL@@CAPAXI@Z")

#include "subsystem_nine_slots.h"	// Ahead of the headers that would supply the six-slot base
#include "Common/STLTypedefs.h"
#include <map>

struct BfmeSplitValue
{
	~BfmeSplitValue();
	unsigned int m_bfmeFirst;
	unsigned int m_bfmeSecond;
	char m_bfmePadding[0x18];
	unsigned int m_bfmeState;
	char m_bfmeTail[0x1C];
};

struct BfmeSplitNode
{
	BfmeSplitNode *m_bfmeRoot;
	BfmeSplitNode *m_bfmeLeft;
	BfmeSplitNode *m_bfmeParent;
	BfmeSplitNode *m_bfmeRight;
	BfmeSplitValue m_bfmeValue;
};

void Open2SendNotice51B0C0(int value);

struct Gen_005878D0FirstValue
{
	unsigned int m_bfmeValue;
};

typedef _STL::map<int, Gen_005878D0FirstValue> Gen_00587D40FirstMap;
typedef _STL::map<int, BfmeSplitValue> Gen_00587D40SecondMap;

// Retail's base here is SubsystemInterface: the constructor calls
// 0x009A1A30 (??0SubsystemInterface@@QAE@XZ) and Gen_00587D40's vtable at
// 0x0110BA30 inherits slots 2, 3, 6, 7 and 8 of SubsystemInterface's own
// vtable at 0x01141640 unchanged. Use the real header, not a stand-in base.
#include "Common/SubsystemInterface.h"

class BfmeBuffer1134BodyView {};
extern "C" void __identifier( "??1?$_Rb_tree@HU?$pair@$$CBHUGen_t_005864a0_p4pod@@@_STL@@U?$_Select1st@U?$pair@$$CBHUGen_t_005864a0_p4pod@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHUGen_t_005864a0_p4pod@@@_STL@@@2@@_STL@@QAE@XZ" )() throw( ... );

struct BfmeBuffer1134
{
	BfmeBuffer1134(unsigned int bytes)
	{
		m_bfmeData = 0;
		m_bfmeData = (char *)bfmeAlloc1134(bytes);
		m_bfmeLength = 0;
		m_bfmeData[0] = 0;
		*(int *)(m_bfmeData + 4) = 0;
		*(char **)(m_bfmeData + 8) = m_bfmeData;
		*(char **)(m_bfmeData + 12) = m_bfmeData;
	}
	// The matched body this destructor reaches, still filed under another name.
	__forceinline ~BfmeBuffer1134()
	{
		union { void ( *symbol )(); void ( BfmeBuffer1134BodyView::*member )(); } call;
		call.symbol = &__identifier( "??1?$_Rb_tree@HU?$pair@$$CBHUGen_t_005864a0_p4pod@@@_STL@@U?$_Select1st@U?$pair@$$CBHUGen_t_005864a0_p4pod@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHUGen_t_005864a0_p4pod@@@_STL@@@2@@_STL@@QAE@XZ" );
		( ( ( BfmeBuffer1134BodyView * )( void * )this )->*call.member )();
	}

	char *m_bfmeData;
	int m_bfmeLength;
};

class Gen_00587D40 : public SubsystemInterface
{
public:
	Gen_00587D40(void);
	virtual ~Gen_00587D40(void);
	void rva005878d0(BfmeSplitNode *node);

private:
	int m_bfme08;
	char m_bfme0C;
	char m_bfme0D;
	char m_bfme0E[10];
	BfmeBuffer1134 m_bfmeFirst;
	int m_bfme20;
	BfmeBuffer1134 m_bfmeSecond;
};

// ??0Gen_00587D40@@QAE@XZ
Gen_00587D40::Gen_00587D40(void) :
	m_bfme08(0),
	m_bfme0C(0),
	m_bfme0D(0),
	m_bfmeFirst(0x18),
	m_bfmeSecond(0x50)
{
}

// ?rva005878d0@Gen_00587D40@@QAEXPAUBfmeSplitNode@@@Z
void Gen_00587D40::rva005878d0(BfmeSplitNode *node)
{
	Gen_00587D40SecondMap *second =
		reinterpret_cast<Gen_00587D40SecondMap *>(&m_bfmeSecond);
	if (node == reinterpret_cast<BfmeSplitNode *>(m_bfmeSecond.m_bfmeData))
		return;

	unsigned int firstValue = node->m_bfmeValue.m_bfmeFirst;
	if (node->m_bfmeValue.m_bfmeState == 3)
		return;

	Gen_00587D40FirstMap *first =
		reinterpret_cast<Gen_00587D40FirstMap *>(&m_bfmeFirst);
	Gen_00587D40FirstMap::iterator found = first->find(node->m_bfmeValue.m_bfmeSecond);

	if (found != first->end() && found->second.m_bfmeValue == firstValue)
		first->erase(found);
	if (node->m_bfmeValue.m_bfmeState != 0)
	{
		Open2SendNotice51B0C0(firstValue);
		node->m_bfmeValue.m_bfmeState = 3;
	}
	else
	{
		Gen_00587D40SecondMap::iterator secondIterator =
			*reinterpret_cast<Gen_00587D40SecondMap::iterator *>(&node);
		second->erase(secondIterator);
	}
}

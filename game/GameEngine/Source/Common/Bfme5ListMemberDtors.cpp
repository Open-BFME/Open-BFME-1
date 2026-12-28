// Two destructors whose only member is a list.
//
// Each is empty in source. The list member's destructor is inline: it calls
// the out-of-line clear and then frees the twelve-byte sentinel it keeps,
// guarded because an empty-constructed list has none. Then the base destructor
// runs on this with the state word back at -1.
//
// One of the two stores a vftable first and reaches its base through a virtual
// destructor; the other has no vptr at all, and those six bytes are the whole
// difference between them.

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?bfmeApplyVUY@BfmeOwnVUY@@QAEDVBfmeStrNVUY@@@Z")() throw(...);
extern "C" void __identifier("?bfmeGoBRA@BfmeThingBRA@@QAE_NXZ")() throw(...);
extern "C" void __identifier("?getAsciiString@UserPreferences@@QBE?AVAsciiString@@V2@0@Z")() throw(...);
extern "C" void __identifier("?load@UserPreferences@@UAE_NABVUnicodeString@@@Z")() throw(...);
extern "C" void __identifier("?load@UserPreferences@@UAE_NVAsciiString@@@Z")() throw(...);
extern "C" void __identifier("?method@Rva000AA030Owner@@QAE_NABV?$StringBase@G@@@Z")() throw(...);
extern "C" void __identifier("?setAsciiString@UserPreferences@@QAEXVAsciiString@@0@Z")() throw(...);

namespace _STL
{
// retail 0x0082E5F0 is STLport's private node-pool entry; reach it under its real name.
template <bool __threads, int __inst> class __node_alloc;
static void nodePoolDeallocate(void *block, unsigned int bytes);
template <bool __threads, int __inst>
class __node_alloc
{
	friend void nodePoolDeallocate(void *, unsigned int);
	static void __cdecl _M_deallocate(void *__p, unsigned int __n);
};
static inline void nodePoolDeallocate(void *block, unsigned int bytes) { __node_alloc<true, 0>::_M_deallocate(block, bytes); }
}
static inline void bfmeDeallocate(void *block, unsigned int bytes) { _STL::nodePoolDeallocate(block, bytes); }

struct BfmeListNode
{
	BfmeListNode *m_bfmeNext;				// +0x00
	BfmeListNode *m_bfmePrev;				// +0x04
	void *m_bfmeValue;					// +0x08
};

class BfmeListA
{
public:
	~BfmeListA(void)
	{
		bfmeClear();

		if (m_bfmeNode)
			bfmeDeallocate(m_bfmeNode, sizeof(BfmeListNode));
	}

	void bfmeClear(void);					// retail 0x00021CD3

private:
	BfmeListNode *m_bfmeNode;				// +0x00
};

class BfmeListB
{
public:
	~BfmeListB(void)
	{
		bfmeClear();

		if (m_bfmeNode)
			bfmeDeallocate(m_bfmeNode, sizeof(BfmeListNode));
	}

	void bfmeClear(void);					// retail 0x0001900B

private:
	BfmeListNode *m_bfmeNode;				// +0x00
};

class BfmeDtorBaseW
{
public:
	virtual ~BfmeDtorBaseW(void);				// retail 0x0003F25B

private:
	char m_bfmePad[0x10];					// +0x04
public:
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	virtual void tableSlot02() = 0;
	virtual void tableSlot03() = 0;
	virtual void tableSlot04() = 0;
	virtual void tableSlot05() = 0;
	virtual void tableSlot06() = 0;
	virtual void tableSlot07() = 0;
};

class BfmeDtorBaseV
{
public:
	~BfmeDtorBaseV(void);					// retail 0x00887940

private:
	int m_bfmeField;					// +0x00
};

// 0x0009F7A0 is SkirmishPreferences' complete destructor: the Skirmish start
// callback destroys its SkirmishPreferences through ILT 0x00046B82, which
// jumps here (symbols.csv); the vtable it stores, 0x010806B0, is the one the
// SkirmishPreferences constructor 0x0009F850 installs, and slot 0 of that table
// is the matched ??_GSkirmishPreferences 0x0009FA30. BfmeDtorBaseW is its
// UserPreferences base (destructor ILT 0x0003F25B); the list at +0x14 is BFME's
// UserNames list. See identity_evidence/0009f7a0-skirmishpreferences-dtor.md.
class SkirmishPreferences : public BfmeDtorBaseW
{
public:
	virtual ~SkirmishPreferences(void);

private:
	BfmeListA m_bfmeList;					// +0x14
public:
	BFME_TABLE_SLOT( tableSlot01, BfmeDtorBaseW, "?load@UserPreferences@@UAE_NABVUnicodeString@@@Z" )
	BFME_TABLE_SLOT( tableSlot02, BfmeDtorBaseW, "?load@UserPreferences@@UAE_NVAsciiString@@@Z" )
	BFME_TABLE_SLOT( tableSlot03, BfmeDtorBaseW, "?bfmeGoBRA@BfmeThingBRA@@QAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot04, BfmeDtorBaseW, "?method@Rva000AA030Owner@@QAE_NABV?$StringBase@G@@@Z" )
	BFME_TABLE_SLOT( tableSlot05, BfmeDtorBaseW, "?bfmeApplyVUY@BfmeOwnVUY@@QAEDVBfmeStrNVUY@@@Z" )
	BFME_TABLE_SLOT( tableSlot06, BfmeDtorBaseW, "?getAsciiString@UserPreferences@@QBE?AVAsciiString@@V2@0@Z" )
	BFME_TABLE_SLOT( tableSlot07, BfmeDtorBaseW, "?setAsciiString@UserPreferences@@QAEXVAsciiString@@0@Z" )
};

class Gen_00080950 : public BfmeDtorBaseV
{
public:
	~Gen_00080950(void);

private:
	BfmeListB m_bfmeList;					// +0x04
};

// ??1SkirmishPreferences@@UAE@XZ
SkirmishPreferences::~SkirmishPreferences(void)
{
}

// ??1Gen_00080950@@QAE@XZ
Gen_00080950::~Gen_00080950(void)
{
}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:?bfmeClear@BfmeListA@@QAEXXZ=?clear@?$_List_base@VUnicodeString@@V?$allocator@VUnicodeString@@@_STL@@@_STL@@QAEXXZ")
#pragma comment(linker, "/alternatename:?bfmeClear@BfmeListB@@QAEXXZ=?clear@?$_List_base@VAsciiString@@V?$allocator@VAsciiString@@@_STL@@@_STL@@QAEXXZ")
#pragma comment(linker, "/alternatename:??1BfmeDtorBaseW@@UAE@XZ=??1UserPreferencesBodyShim@@UAE@XZ")
#pragma comment(linker, "/alternatename:??1BfmeDtorBaseV@@QAE@XZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")

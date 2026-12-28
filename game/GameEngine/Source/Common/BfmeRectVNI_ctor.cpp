// cl: /DNDEBUG /MD /O2 /EHsc /G6
// Open-BFME5: VNE-family ctor with inlined 0x2c rb-header at +0xC.
// Retail 0x003BC360, 162 bytes. Base virtual dtor pulls the EH frame.
//
// /G6: retail calls _STL::__node_alloc<true, 0>::_M_allocate (0x0082E540)
// directly from this body. Every member body here is __thiscall, so the
// flag does not move their bytes.

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?bfmeGoFGF@BfmeThingFGF@@QAEXPAUBfmeSinkFGF@@@Z")() throw(...);
extern "C" void __identifier("?m@Gen_003bc430@@QAEIXZ")() throw(...);
extern "C" void __identifier("?m@Gen_003bc450@@QAEIXZ")() throw(...);
extern "C" void __identifier("?refresh@Rva003BBA00@@QAE_NXZ")() throw(...);
extern "C" void __identifier("?reject@Rva11A2A0FalseWithArgumentThunk@@QAE_NH@Z")() throw(...);
extern "C" void __identifier("?step@Rva003BBE50Owner@@QAEEE@Z")() throw(...);
extern "C" void __identifier("?xfer@Rva003BBA40@@QAEXPAVGenXferInterface@@@Z")() throw(...);

// (body owned by game/Libraries/Source/WWVegas/WWLib/STL_new_alloc_allocateThunk.cpp)
namespace _STL
{

// STLport's node allocator entry point is the private
// _STL::__node_alloc<true, 0>::_M_allocate (retail 0x0082E540); this
// TU-local helper reaches it under its real name.
static void *nodePoolAllocate(unsigned int bytes);
template <bool __threads, int __inst>
class __node_alloc
{
	friend void *nodePoolAllocate(unsigned int);
	static void *__cdecl _M_allocate(unsigned int __n);
};
static inline void *nodePoolAllocate(unsigned int bytes) { return __node_alloc<true, 0>::_M_allocate(bytes); }

}

class BfmeBaseVNI
{
public:
	BfmeBaseVNI(unsigned w, char f);
	virtual ~BfmeBaseVNI();
	// Retail's vtable for this class (0x010ED8D4) carries the purecall body
	// 0x0088C500 in this slot, so the slot is pure here too; BfmeRectVNI's
	// own table (0x010EDA08) overrides it through 0x0042C656.
	virtual int handle() = 0;

	unsigned m_bfme04;
	char m_bfme08;
	BFME_TABLE_BASE
	virtual void tableSlot02() = 0;
	BFME_TABLE_SLOT( tableSlot03, BfmeBaseVNI, "?bfmeGoFGF@BfmeThingFGF@@QAEXPAUBfmeSinkFGF@@@Z" )
	virtual void tableSlot04() = 0;
	BFME_TABLE_SLOT( tableSlot05, BfmeBaseVNI, "?reject@Rva11A2A0FalseWithArgumentThunk@@QAE_NH@Z" )
	virtual void tableSlot06() = 0;
};

// ?BfmeBaseVNI::BfmeBaseVNI present-unmatched
BfmeBaseVNI::BfmeBaseVNI(unsigned w, char f)
{
	m_bfme08 = f;
	m_bfme04 = (int)((float)w * 0.03f);
	if (m_bfme04 < 1)
		m_bfme04 = 1;
}

// ?BfmeBaseVNI::~BfmeBaseVNI present-unmatched
BfmeBaseVNI::~BfmeBaseVNI()
{
}

struct BfmeVNINode
{
	char color;
	int *parent;
	BfmeVNINode *left;
	BfmeVNINode *right;
};

struct BfmeVNITree
{
	BfmeVNINode *header;
	int count;
	BfmeVNITree();
};

// ?BfmeVNITree::BfmeVNITree present-unmatched
BfmeVNITree::BfmeVNITree()
{
	header = 0;
	header = (BfmeVNINode *)_STL::nodePoolAllocate(0x2c);
	count = 0;
	header->color = 0;
	header->parent = 0;
	header->left = header;
	header->right = header;
}

class BfmeRectVNI : public BfmeBaseVNI
{
public:
	BfmeRectVNI(unsigned w, char f);

	BfmeVNITree m_tree;
	int m_at14;
	int m_at18;
	BFME_TABLE_SLOT( tableSlot02, BfmeBaseVNI, "?m@Gen_003bc450@@QAEIXZ" )
	BFME_TABLE_SLOT( tableSlot03, BfmeBaseVNI, "?xfer@Rva003BBA40@@QAEXPAVGenXferInterface@@@Z" )
	BFME_TABLE_SLOT( tableSlot04, BfmeBaseVNI, "?refresh@Rva003BBA00@@QAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot05, BfmeBaseVNI, "?step@Rva003BBE50Owner@@QAEEE@Z" )
	BFME_TABLE_SLOT( tableSlot06, BfmeBaseVNI, "?m@Gen_003bc430@@QAEIXZ" )
};

// ??0BfmeRectVNI@@QAE@ID@Z
BfmeRectVNI::BfmeRectVNI(unsigned w, char f)
	: BfmeBaseVNI(w, f)
	, m_at18(0)
{
}

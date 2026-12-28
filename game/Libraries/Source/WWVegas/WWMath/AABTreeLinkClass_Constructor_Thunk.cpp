// cl: /DNDEBUG /MD /EHsc
// Open-BFME1: AABTreeLinkClass::AABTreeLinkClass(AABTreeCullSystemClass*), ported from
// Zero Hour's WWVegas/WWMath/aabtreecull.cpp. Retail zeroes a third pointer-sized field
// beyond {Node, NextObject} that the vendored Zero Hour class does not declare -- this
// build's AABTreeLinkClass carries one extra zero-initialized link member. Kept as an
// isolated translation unit (mirroring the other *_Thunk.cpp files in this directory) so
// the extra member doesn't touch the shared aabtreecull.h used by already-matched rows.

#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?bfmeGo1277@BfmeA1277@@QAEXPAVBfmeS1277@@@Z")() throw(...);
extern "C" void __identifier("?d_0010a7d0@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva0010A7E0Named@@QBEPBDXZ")() throw(...);

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath/cullsys.h
class CullSystemClass
{
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath/cullsys.h
class CullLinkClass
{
public:
	CullLinkClass(CullSystemClass * system) { System = system; }
	virtual ~CullLinkClass(void) { }

protected:
	CullSystemClass * System;
public:
	BFME_TABLE_BASE
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath/aabtreecull.h
class AABTreeCullSystemClass : public CullSystemClass
{
};

class AABTreeNodeClass;
class CullableClass;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath/aabtreecull.h
class AABTreeLinkClass : public CullLinkClass
{
public:
	AABTreeLinkClass(AABTreeCullSystemClass * system);

	AABTreeNodeClass * Node;
	CullableClass * NextObject;
	CullableClass * PrevObject;
	BFME_TABLE_SLOT( tableSlot01, CullLinkClass, "?d_0010a7d0@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot02, CullLinkClass, "?name@Rva0010A7E0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, CullLinkClass, "?bfmeGo1277@BfmeA1277@@QAEXPAVBfmeS1277@@@Z" )
};

// ??0AABTreeLinkClass@@QAE@PAVAABTreeCullSystemClass@@@Z
AABTreeLinkClass::AABTreeLinkClass(AABTreeCullSystemClass * system) :
	CullLinkClass(system),
	Node(0),
	NextObject(0),
	PrevObject(0)
{
}

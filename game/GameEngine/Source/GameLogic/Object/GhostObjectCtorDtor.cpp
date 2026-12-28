// cl: /DNDEBUG /MD /EHsc /O2 /vd2
//
// The body at 0x001B3E60 restores the 0x0109CE94, 0x0109CE80, and 0x0109CE68
// virtual tables, destroys the member at +0x20 through the pinned 0x000309F4
// destructor, and restores the base table at 0x01073744.  The secondary base
// owns a four-slot base and a five-slot virtual base.  Its final methods and
// the 0x7C-byte nonvirtual layout make MSVC emit the retail vtordisp update.
// Identity recovered from W3DGhostObject's constructor at 0x006BCEC0: its
// base call through 0x000405A2 reaches this constructor. The parent-object
// field and GeometryInfo layout agree with the ghost allocation and snapshot
// paths. Internal interface names remain opaque ABI placeholders.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?DoXfer@GhostObject@@MAEXAAVXfer@@@Z")() throw(...);
extern "C" void __identifier("?loadPostProcess@GhostObject@@MAEXXZ")() throw(...);
extern "C" void __identifier("?name@Rva001B3DE0Named@@QBEPBDXZ")() throw(...);

class BfmeBaseVUQ
{
public:
	virtual ~BfmeBaseVUQ() { }
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	virtual void tableSlot02() = 0;
	virtual void tableSlot03() = 0;
};

class Rva001B3E60VBase
{
public:
	virtual void vslot00() { }
	virtual void vslot04() { }
	virtual void vslot08() { }
	virtual void vslot0C() { }
	virtual void vslot10() { }
};

class Rva001B3E60SecondBaseCore
{
public:
	virtual void slot00() { }
	virtual void slot04() { }
	virtual void slot08() { }
	virtual void slot0C() { }
};

class Rva001B3E60SecondBase
	: public Rva001B3E60SecondBaseCore
	, virtual public Rva001B3E60VBase
{
};

class GeometryInfo
{
public:
	GeometryInfo();

private:
	unsigned char m_bytes[0x5C];
};

// Retail 0x000FFCA0 body (reached through ILT 0x000309F4).
class Rva000FFCA0
{
public:
	~Rva000FFCA0();
};

class ClearanceTestingSlowDeathBehaviorModuleDataMember
{
public:
	__forceinline ~ClearanceTestingSlowDeathBehaviorModuleDataMember()
	{
		reinterpret_cast<Rva000FFCA0 *>(this)->~Rva000FFCA0();
	}
};

class Rva001B3E60State
{
public:
	Rva001B3E60State()
		: m_0C(0)
		, m_1C(0)
	{
	}

	unsigned int m_0C;
	unsigned int m_10;
	unsigned int m_14;
	unsigned int m_18;
	unsigned int m_1C;
};

class GhostObject
	: public BfmeBaseVUQ
	, public Rva001B3E60SecondBase
{
public:
	GhostObject();
	~GhostObject();

	virtual void vslot00() { }
	virtual void vslot04() { }
	virtual void vslot08() { }
	virtual void vslot0C() { }
	virtual void vslot10() { }

private:
	Rva001B3E60State m_state;
	GeometryInfo m_member;
	unsigned int m_7C;
public:
	BFME_TABLE_SLOT( tableSlot01, BfmeBaseVUQ, "?loadPostProcess@GhostObject@@MAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, BfmeBaseVUQ, "?name@Rva001B3DE0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, BfmeBaseVUQ, "?DoXfer@GhostObject@@MAEXAAVXfer@@@Z" )
};

// @??0GhostObject@@QAE@XZ 0x001B3CF0
GhostObject::GhostObject()
	: m_state()
	, m_member()
	, m_7C(0)
{
	m_state.m_10 = 0;
	m_state.m_14 = 0;
	m_state.m_18 = 0;
}

// @??1GhostObject@@UAE@XZ 0x001B3E60
GhostObject::~GhostObject()
{
	reinterpret_cast<ClearanceTestingSlowDeathBehaviorModuleDataMember *>(
		&m_member)->~ClearanceTestingSlowDeathBehaviorModuleDataMember();
}

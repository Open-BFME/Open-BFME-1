// cl: /DNDEBUG /MD /EHsc
// Constructor installing vtable 0x0109FB54. Arg is an Object; if it has a
// module at +0x200, virtual slot +0x3C is called and the returned record's
// +8 pointer is stored at this+8.

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?eq@Rva001DCB90@@QBEHPBVObj001DCB90@@@Z" )() throw( ... );
extern "C" void __identifier( "?AllowPlayer@PartitionFilter@@UBEIXZ" )() throw( ... );

// __declspec(novtable) suppresses VptrZeroHead's vtable store; the derived
// constructor installs Rva001DCAF0Filter's own vtable directly.
class __declspec(novtable) VptrZeroHead
{
public:
	VptrZeroHead() : m_unmodelled_04(0) {}
	virtual ~VptrZeroHead();
	unsigned int m_unmodelled_04;
public:
	BFME_TABLE_BASE
	virtual void vptrZeroHeadSlot01() = 0;
	virtual void vptrZeroHeadSlot02() = 0;
};

struct Rva001DCAF0Rec
{
	unsigned char m_unreconstructed_00[8];
	void *m_value;
};

class Rva001DCAF0Module
{
public:
#define BFME_VIRTUAL_SLOT(n) virtual void _v##n(void) = 0
	BFME_VIRTUAL_SLOT(00); BFME_VIRTUAL_SLOT(01); BFME_VIRTUAL_SLOT(02); BFME_VIRTUAL_SLOT(03);
	BFME_VIRTUAL_SLOT(04); BFME_VIRTUAL_SLOT(05); BFME_VIRTUAL_SLOT(06); BFME_VIRTUAL_SLOT(07);
	BFME_VIRTUAL_SLOT(08); BFME_VIRTUAL_SLOT(09); BFME_VIRTUAL_SLOT(10); BFME_VIRTUAL_SLOT(11);
	BFME_VIRTUAL_SLOT(12); BFME_VIRTUAL_SLOT(13); BFME_VIRTUAL_SLOT(14);
#undef BFME_VIRTUAL_SLOT
	virtual Rva001DCAF0Rec *getRecord(void) = 0;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Object.h
class Object
{
public:
	unsigned char m_unreconstructed_00[0x200];
	Rva001DCAF0Module *m_module;
};

class Rva001DCAF0Filter : public VptrZeroHead
{
public:
	Rva001DCAF0Filter(Object *object);

	void *m_value;
public:
	BFME_TABLE_SLOT( vptrZeroHeadSlot01, VptrZeroHead, "?eq@Rva001DCB90@@QBEHPBVObj001DCB90@@@Z" )
	BFME_TABLE_SLOT( vptrZeroHeadSlot02, VptrZeroHead, "?AllowPlayer@PartitionFilter@@UBEIXZ" )
};

Rva001DCAF0Filter::Rva001DCAF0Filter(Object *object)
{
	if (object)
	{
		Rva001DCAF0Module *module = object->m_module;
		if (module)
		{
			Rva001DCAF0Rec *record = module->getRecord();
			m_value = record->m_value;
			return;
		}
	}
	m_value = 0;
}

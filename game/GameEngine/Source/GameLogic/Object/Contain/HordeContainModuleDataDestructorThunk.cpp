// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: HordeContain module-data destructor in C++.

void __cdecl freeHordeContainOwnedBuffer(void *memory, unsigned int element_size);

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Rva001139F0@@YA_NXZ")() throw(...);
extern "C" void __identifier("?Rva00113A00@@YA_NXZ")() throw(...);
extern "C" void __identifier("?Rva00113A50@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00113A60@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00113A70@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00113A80@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00113A90@@YAHXZ")() throw(...);
extern "C" void __identifier("?Rva00113AA0@@YA_NXZ")() throw(...);
extern "C" void __identifier("?Rva00113AB0Noop@ModuleData@@UAEXXZ")() throw(...);
extern "C" void __identifier("?Rva00113AC0Name@ModuleData@@UBEPBDXZ")() throw(...);
extern "C" void __identifier("?Rva00113AD0@@YGXH@Z")() throw(...);
extern "C" void __identifier("?bfmeGoDNC@BfmeThingDNC@@QAEPAVBfmeOtherDNC@@PAV2@PAX@Z")() throw(...);
extern "C" void __identifier("?m@Gen_00113a20@@QAE_NXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00113a30@@QAEHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00113a40@@QAEHXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00115f10@@QAE_NXZ")() throw(...);

// Both 0x70-byte members are released through the ILT at 0x00026F35, which
// jumps to the AudioEventRTS destructor at 0x000B31F0, so both carry that
// class's name and its BFME 0x70-byte footprint.  The destructor is declared
// non-virtual because that call site is the SCALAR AudioEventRTS destructor
// (the ledger's name for 0x000B31F0); the 77-byte virtual body is elsewhere.
class AudioEventRTS
{
public:
	~AudioEventRTS();
private:
	unsigned char m_storage[0x70];
};

class HordeContainMember4A
{
public:
	~HordeContainMember4A();
private:
	unsigned int m_value;
};

class HordeContainOwnedBuffer
{
public:
	~HordeContainOwnedBuffer()
	{
		cleanup();
		if (m_memory)
			freeHordeContainOwnedBuffer(m_memory, 0x24);
	}

private:
	void cleanup();
	void *m_memory;
};

class HordeContainMember38
{
public:
	~HordeContainMember38();
private:
	unsigned char m_storage[0x38];
};

class HordeContainMember14
{
public:
	~HordeContainMember14();
private:
	unsigned char m_storage[0x14];
};

class HordeContainModuleDataBase
{
public:
	virtual ~HordeContainModuleDataBase() {}
private:
	unsigned char m_prefix[0x30];
public:
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	virtual void tableSlot02() = 0;
	virtual void tableSlot03() = 0;
};

class __declspec(novtable) HordeContainModuleData : public HordeContainModuleDataBase
{
public:
	virtual ~HordeContainModuleData();
private:
	AudioEventRTS m_member34;
	AudioEventRTS m_membera4;
	HordeContainMember4A m_member114;
	HordeContainMember4A m_member118;
	HordeContainOwnedBuffer m_member11c;
	HordeContainMember38 m_member120;
	HordeContainMember14 m_member158;
public:
	BFME_TABLE_SLOT( tableSlot01, HordeContainModuleDataBase, "?Rva00113AB0Noop@ModuleData@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, HordeContainModuleDataBase, "?Rva00113AC0Name@ModuleData@@UBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, HordeContainModuleDataBase, "?Rva00113AD0@@YGXH@Z" )
	BFME_TABLE_SLOT( tableSlot04, HordeContainModuleDataBase, "?Rva001139F0@@YA_NXZ" )
	BFME_TABLE_SLOT( tableSlot05, HordeContainModuleDataBase, "?Rva00113A00@@YA_NXZ" )
	BFME_TABLE_SLOT( tableSlot06, HordeContainModuleDataBase, "?m@Gen_00115f10@@QAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot07, HordeContainModuleDataBase, "?m@Gen_00113a20@@QAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot08, HordeContainModuleDataBase, "?bfmeGoDNC@BfmeThingDNC@@QAEPAVBfmeOtherDNC@@PAV2@PAX@Z" )
	BFME_TABLE_SLOT( tableSlot09, HordeContainModuleDataBase, "?m@Gen_00113a30@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot10, HordeContainModuleDataBase, "?m@Gen_00113a40@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot11, HordeContainModuleDataBase, "?Rva00113A50@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot12, HordeContainModuleDataBase, "?Rva00113A60@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot13, HordeContainModuleDataBase, "?Rva00113A70@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot14, HordeContainModuleDataBase, "?Rva00113A80@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot15, HordeContainModuleDataBase, "?Rva00113A90@@YAHXZ" )
	BFME_TABLE_SLOT( tableSlot16, HordeContainModuleDataBase, "?Rva00113AA0@@YA_NXZ" )
};

HordeContainModuleData::~HordeContainModuleData()
{
}

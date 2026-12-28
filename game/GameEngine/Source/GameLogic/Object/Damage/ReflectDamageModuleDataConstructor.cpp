// cl: /DNDEBUG /MD /EHsc

// ReflectDamageModuleData's constructor, retail 0x002516D0. No base constructor call at
// all - the class writes its own vftable pointer at +0x00 and leaves the base's
// word at +0x04 alone, which is what an implicit base constructor looks like.
// Everything from +0x08 is this class's own.

#include "../../../../Include/Common/bfme_module_data_slots.h"
extern "C" void __identifier( "??_GReflectDamageModuleData@@UAEPAXI@Z" )() throw( ... );

class ReflectDamageModuleDataBase
{
public:
	virtual void moduleDataSlot00() = 0;

private:
	unsigned char m_unmodelled_04[4];

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( ReflectDamageModuleDataBase )
	BFME_MODULE_DATA_OWN_SLOTS( ReflectDamageModuleDataBase )
};

class ReflectDamageModuleData : public ReflectDamageModuleDataBase
{
public:
	ReflectDamageModuleData();

private:
	int m_unmodelled_08;					// +0x08
	int m_unmodelled_0C;					// +0x0C
	int m_unmodelled_10;					// +0x10

public:
	BFME_TABLE_SLOT( moduleDataSlot00, ReflectDamageModuleDataBase, "??_GReflectDamageModuleData@@UAEPAXI@Z" )
};

ReflectDamageModuleData::ReflectDamageModuleData()
	: m_unmodelled_08( 0 ),
	  m_unmodelled_0C( 0 ),
	  m_unmodelled_10( 0 )
{
}

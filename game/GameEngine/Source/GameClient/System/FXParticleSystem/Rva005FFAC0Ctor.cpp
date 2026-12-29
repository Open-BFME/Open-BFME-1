// cl: /DNDEBUG /MD /GX- /O2 /Ob2

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("??_GRva005EAB40@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?update@T4Host005FF710@@QAEXXZ")() throw(...);

#include "../../../../Include/Common/bfme_deleting_body.h"
BFME_DELETING_BODY( Rva005E9A70Deleting, "?m@Gen_005e9aa0@@QAEXXZ" )
extern "C" void __identifier("?destroy@?$Rva005E9A70Deleting@$0A@@@QAEPAXI@Z")() throw(...);
BFME_DELETING_BODY( Rva005EAB10Deleting, "??1Rva005EAB40@@UAE@XZ" )
extern "C" void __identifier("?destroy@?$Rva005EAB10Deleting@$0A@@@QAEPAXI@Z")() throw(...);
class V3HostRva005E76E0
{
public:
	char m_pad00[ 0x0c ];
	unsigned int m_values[ 7 ];
};

class Rva005FFAC0OwnerBase
{
public:
	BFME_TABLE_BASE
	Rva005FFAC0OwnerBase( void *owner ) : m_owner( owner ) {}
	BFME_TABLE_SLOT( ownerSlot, Rva005FFAC0OwnerBase, "??_GRva005EAB40@@UAEPAXI@Z" )

private:
	void *m_owner;
};

class Rva005FFAC0InterfaceBase
{
public:
	virtual void interfaceSlot() = 0;
};

class Rva005FFAC0ValuesVtableBase
{
public:
	virtual void valuesSlot() = 0;
};

class Rva005FFAC0ValuesBase : public Rva005FFAC0ValuesVtableBase
{
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( valuesSlot, Rva005FFAC0ValuesBase, "?destroy@?$Rva005E9A70Deleting@$0A@@@QAEPAXI@Z" )
	Rva005FFAC0ValuesBase()
		: m_trailingValue( 1 )
	{
		m_values[ 0 ] = 0;
		m_values[ 1 ] = 0;
		m_values[ 2 ] = 0;
		m_values[ 3 ] = 0;
		m_values[ 4 ] = 0;
		m_values[ 5 ] = 0;
	}
protected:
	unsigned int m_values[ 6 ];
	unsigned int m_trailingValue;
};

class Rva005FFAC0
	: public Rva005FFAC0OwnerBase,
	  public Rva005FFAC0InterfaceBase,
	  public Rva005FFAC0ValuesBase
{
public:
	BFME_TABLE_BASE
	Rva005FFAC0( void *owner, V3HostRva005E76E0 *source );
	BFME_TABLE_SLOT( stateSlot, Rva005FFAC0, "?update@T4Host005FF710@@QAEXXZ" )
	BFME_TABLE_SLOT( valuesSlot, Rva005FFAC0, "?destroy@?$Rva005EAB10Deleting@$0A@@@QAEPAXI@Z" )
};

Rva005FFAC0::Rva005FFAC0( void *owner, V3HostRva005E76E0 *source )
	: Rva005FFAC0OwnerBase( owner )
{
	m_values[ 0 ] = source->m_values[ 0 ];
	m_values[ 1 ] = source->m_values[ 1 ];
	m_values[ 2 ] = source->m_values[ 2 ];
	m_values[ 3 ] = source->m_values[ 3 ];
	m_values[ 4 ] = source->m_values[ 4 ];
	m_values[ 5 ] = source->m_values[ 5 ];
	m_trailingValue = source->m_values[ 6 ];
}

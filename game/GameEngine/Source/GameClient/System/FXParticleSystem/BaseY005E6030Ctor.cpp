// cl: /DNDEBUG /MD /EHsc /O2 /Ob2

#include "../../../Common/System/game_client_random_variable.h"

#include "../../../../Include/Common/bfme_table_slot.h"
#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?invoke@Rva005FDB60Caller@@QAEXPAVRva005FDB60Target@@@Z")() throw(...);
extern "C" void __identifier("?name@Rva005E60C0Named@@QBEPBDXZ")() throw(...);

#include "../../../../Include/Common/bfme_deleting_body.h"
BFME_DELETING_BODY( Rva005E7EA0Deleting, "??1Rva005E7ED0@@UAE@XZ" )
extern "C" void __identifier("?destroy@?$Rva005E7EA0Deleting@$0A@@@QAEPAXI@Z")() throw(...);


class OwnerY005E6030
{
public:
	char m_pad00[ 0x30 ];
	GameClientRandomVariable m_value;
};

BFME_DELETING_BODY( Rva005E9820Deleting, "?m@Gen_005e9850@@QAEXXZ" )
extern "C" void __identifier("?destroy@?$Rva005E9820Deleting@$0A@@@QAEPAXI@Z")() throw(...);
class BaseY005E6030Primary
{
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( primarySlot, BaseY005E6030Primary, "?destroy@?$Rva005E7EA0Deleting@$0A@@@QAEPAXI@Z" )
};

class BaseY005E6030Interface
{
public:
	virtual void interfaceSlot() = 0;
	virtual ~BaseY005E6030Interface();
};

class BaseY005E6030Value
{
public:
	BaseY005E6030Value() : m_sample( 0.0f ) {}
	BFME_TABLE_SLOT( valueSlot, BaseY005E6030Value, "?destroy@?$Rva005E9820Deleting@$0A@@@QAEPAXI@Z" )
	virtual ~BaseY005E6030Value();

protected:
	float m_sample;
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot02, BaseY005E6030Value, "?name@Rva005E60C0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, BaseY005E6030Value, "?invoke@Rva005FDB60Caller@@QAEXPAVRva005FDB60Target@@@Z" )
};

class BaseY005E6030
	: public BaseY005E6030Primary,
	  public BaseY005E6030Interface,
	  public BaseY005E6030Value
{
public:
	BaseY005E6030( OwnerY005E6030 *owner );
	virtual void baseSlot() = 0;
	BFME_TABLE_SLOT( valueSlot, BaseY005E6030Primary, "?destroy@?$Rva005E7EA0Deleting@$0A@@@QAEPAXI@Z" )
};

BaseY005E6030::BaseY005E6030( OwnerY005E6030 *owner )
{
	m_sample = owner->m_value.getValue();
}

// cl: /DNDEBUG /MD /EHsc

#include "../../Include/Common/ScalarTypes.h"

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?doFXObj@FXNugget@@UBEXPBVObject@@0@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeCheckETF@BfmeHostETF@@QAEDPAVBfmeAETF@@0@Z" )() throw( ... );

class AttributeHandleStandIn
{
public:
	~AttributeHandleStandIn();

private:
	UnsignedInt m_bfmeHandle;
};

class FXNugget
{
public:
	virtual ~FXNugget();

private:
	int m_flags;
	AttributeHandleStandIn m_sourceAttribute;
	AttributeHandleStandIn m_victimAttribute;
public:
	BFME_TABLE_BASE
	virtual void fXNuggetSlot01() = 0;
	BFME_TABLE_SLOT( fXNuggetSlot02, FXNugget, "?doFXObj@FXNugget@@UBEXPBVObject@@0@Z" )
	virtual void fXNuggetSlot03() = 0;
	BFME_TABLE_SLOT( fXNuggetSlot04, FXNugget, "?bfmeCheckETF@BfmeHostETF@@QAEDPAVBfmeAETF@@0@Z" )
};

FXNugget::~FXNugget()
{
}

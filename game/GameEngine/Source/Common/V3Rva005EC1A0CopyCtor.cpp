// cl: /EHs-c-

#include "../../Include/Common/bfme_table_slot.h"
#include "../../Include/Common/bfme_deleting_body.h"
BFME_DELETING_BODY( Rva005EC2C0Deleting, "??1Rva005E4D80@@UAE@XZ" )
extern "C" void __identifier("?destroy@?$Rva005EC2C0Deleting@$0A@@@QAEPAXI@Z")() throw(...);
BFME_DELETING_BODY( Rva005EC2F0Deleting, "?bfmeGoDJD@@YIXPAUBfmeThingDJD@@@Z" )
extern "C" void __identifier("?destroy@?$Rva005EC2F0Deleting@$0A@@@QAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_EDefaultAlphaModuleInfo@FXParticleSystem@@UAEPAXI@Z")() throw(...);
class V3HeadBase
{
public:
	BFME_TABLE_BASE
	virtual void headSlot();
	int m_04;
	int m_08;
	int m_0C;
	int m_10;
};

class V3Base14
{
public:
	virtual void slot0() = 0;
};

class V3Base18
{
public:
	virtual void slot0() = 0;
};

class Rva005EC230 : public V3HeadBase, public V3Base14, public V3Base18
{
public:
	Rva005EC230(const Rva005EC230 &other);
};

class V3InlineTail
{
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tailSlot, V3InlineTail, "??_EDefaultAlphaModuleInfo@FXParticleSystem@@UAEPAXI@Z" )
	unsigned char m_data[0x80];
};

class V3Mid : public Rva005EC230
{
public:
	V3Mid(const V3Mid &other) : Rva005EC230(other) {}
	BFME_TABLE_SLOT( headSlot, V3HeadBase, "?destroy@?$Rva005EC2C0Deleting@$0A@@@QAEPAXI@Z" )
};

class Rva005EC1A0 : public V3Mid, public V3InlineTail
{
public:
	Rva005EC1A0(const Rva005EC1A0 &other);
	BFME_TABLE_SLOT( headSlot, V3HeadBase, "?destroy@?$Rva005EC2F0Deleting@$0A@@@QAEPAXI@Z" )
	BFME_TABLE_SLOT( tailSlot, V3HeadBase, "?destroy@?$Rva005EC2F0Deleting@$0A@@@QAEPAXI@Z" )
};

Rva005EC1A0::Rva005EC1A0(const Rva005EC1A0 &other)
	: V3Mid(other)
	, V3InlineTail(other)
{
}

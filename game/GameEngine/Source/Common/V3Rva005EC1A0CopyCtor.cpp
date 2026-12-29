// cl: /EHs-c-

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("??_GGen_dtor_005ec2c0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GGen_dtor_005ec2f0@@UAEPAXI@Z")() throw(...);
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
	BFME_TABLE_SLOT( headSlot, V3HeadBase, "??_GGen_dtor_005ec2c0@@UAEPAXI@Z" )
};

class Rva005EC1A0 : public V3Mid, public V3InlineTail
{
public:
	Rva005EC1A0(const Rva005EC1A0 &other);
	BFME_TABLE_SLOT( headSlot, V3HeadBase, "??_GGen_dtor_005ec2f0@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( tailSlot, V3HeadBase, "??_GGen_dtor_005ec2f0@@UAEPAXI@Z" )
};

Rva005EC1A0::Rva005EC1A0(const Rva005EC1A0 &other)
	: V3Mid(other)
	, V3InlineTail(other)
{
}

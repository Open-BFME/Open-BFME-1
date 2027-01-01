// cl: /DNDEBUG /MD /EHsc
// Retail 0x005E23D0, 100 bytes. The matched RenderObjectDrawModule
// constructor and concrete module factories establish the class identity;
// its base layout comes from the three target vftable stores and the matched
// RenderObjectDrawModuleInfo field layout. The two pre-info base names remain
// opaque because their exact identities are not established here.

#include "../../../../Include/Common/bfme_table_slot.h"

#include "../../../../../Libraries/Source/templates/templates_trackingptr.h"

namespace FXParticleSystem
{
class ParticleSystem;
}

// Retail calls this function here instead of expanding it.
template <> TrackingPtr<FXParticleSystem::ParticleSystem>::~TrackingPtr() throw();

class V3NodeHead
{
public:
	virtual ~V3NodeHead() {}
	TrackingPtr<FXParticleSystem::ParticleSystem> m_node;
	int m_unreconstructed_10;
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
};

class V3Vt0110F97C
{
public:
	virtual void slot0();
	virtual ~V3Vt0110F97C() {}
};

class BfmeRMiddle : public V3NodeHead, public V3Vt0110F97C
{
};

namespace FXParticleSystem
{
class __declspec(novtable) RenderObjectDrawModuleInfo
{
public:
	virtual ~RenderObjectDrawModuleInfo();

private:
	unsigned char m_pad[0x3c];
};

class __declspec(novtable) RenderObjectDrawModule
	: public ::BfmeRMiddle,
	  public RenderObjectDrawModuleInfo
{
public:
	virtual ~RenderObjectDrawModule();

private:
	unsigned int m_field58;
};

RenderObjectDrawModule::~RenderObjectDrawModule()
{
}
}

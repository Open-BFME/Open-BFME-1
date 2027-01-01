// RVA 0x005E2C70, 139-byte implicit destructor.
// Evidence: targets/game/reverse/identity_evidence/rva005e2c70.md
// cl: /DNDEBUG /MD /Igame/Libraries/Source/WWVegas/WWLib
#include "ascii_string.h"

#include "../../../Libraries/Source/templates/templates_trackingptr.h"

namespace FXParticleSystem
{
class ParticleSystem;
}

// Retail calls these functions instead of expanding them.
template <> TrackingPtr<FXParticleSystem::ParticleSystem>::~TrackingPtr() throw();
template <> TrackingPtr<FXParticleSystem::ParticleSystem>::TrackingPtr( FXParticleSystem::ParticleSystem * ) throw();

class V3NodeHead
{
public:
	virtual ~V3NodeHead() { }
	TrackingPtr<FXParticleSystem::ParticleSystem> m_node;
	int m_unreconstructed_10;
};

class V3Vt1110830
{
public:
	virtual void slot0();
	virtual ~V3Vt1110830() { }
};

class V3Vt107375C
{
public:
	virtual void slot0();
	virtual ~V3Vt107375C() { }
};

class BfmeBaseVUQ
{
public:
	virtual ~BfmeBaseVUQ() {}
};

class Rva005E2C70StringView : public BfmeBaseVUQ
{
	public:
	AsciiString m_str;
};

class Rva005DDD60 : public V3NodeHead, public V3Vt1110830, public V3Vt107375C { public: int m_v; };
class Rva005E2C70 : public Rva005DDD60, public Rva005E2C70StringView {};
void useRva005E2C70() { Rva005E2C70 t; }

// RVA 0x005E2D20 has its own retail EH handler and deleting wrapper.
// Evidence: targets/game/reverse/identity_evidence/rva005e2d20.md
class Rva005E2D20 : public Rva005DDD60, public Rva005E2C70StringView {};
void useRva005E2D20() { Rva005E2D20 t; }

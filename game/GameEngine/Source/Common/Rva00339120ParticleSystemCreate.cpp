// Retail 0x00339120, 146 bytes.
//
// The body allocates a 0xd0-byte particle-system object from a template,
// registers it under a temporary retail AsciiString, and destroys that string
// before restoring the EH chain.  The owner is not identified by a named
// caller or vtable, so its class and method retain the retail address.

#include "../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

namespace FXParticleSystem
{
// As in BfmeConv2010.cpp, the allocation is 0xD0 bytes. The native
// copy constructor at 0x005D01F0 initializes the subobjects.
class ParticleSystemTemplate
{
public:
	ParticleSystemTemplate(const ParticleSystemTemplate &);
private:
	unsigned char m_bfmeBodyERD[0xd0];
};
}

class BfmeStrEAU;
class BfmeThingEAU;

class ParticleSystemManager
{
public:
	void bfmeRegisterEAU(BfmeStrEAU *text, BfmeThingEAU *thing);
};

extern ParticleSystemManager *TheParticleSystemManager;

class Rva00339120Owner
{
public:
	void rva00339120(const char *name, void *param);
};

// ?rva00339120@Rva00339120Owner@@QAEXPBDPAX@Z
void Rva00339120Owner::rva00339120(const char *name, void *param)
{
	FXParticleSystem::ParticleSystemTemplate *thing =
		new FXParticleSystem::ParticleSystemTemplate(
			*static_cast<const FXParticleSystem::ParticleSystemTemplate *>(param));

	{
		AsciiString text(name);

		TheParticleSystemManager->bfmeRegisterEAU(
			reinterpret_cast<BfmeStrEAU *>(&text), reinterpret_cast<BfmeThingEAU *>(thing));
	}
}

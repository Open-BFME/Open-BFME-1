// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: FXParticleSystem::ParticleSystemTemplate dtor.
// Early vtbl, AsciiString @+0x98, MemberA @+0xa0, base dtor.  Retail destroys the
// string with a direct call to StringBase<char>::releaseBuffer (0x00887940), which
// is what the canonical AsciiString's inline destructor gives.
#include "../../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

namespace FXParticleSystem
{

class ParticleSystemTemplateMemberA
{
public:
	~ParticleSystemTemplateMemberA();
private:
	unsigned char m_pad[4];
};

class ParticleSystemTemplateBase
{
public:
	virtual ~ParticleSystemTemplateBase();
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/ParticleSys.h
class ParticleSystemTemplate : public ParticleSystemTemplateBase
{
public:
	virtual ~ParticleSystemTemplate();
private:
	unsigned char m_gap[0x94];
	AsciiString m_a; // +0x98
	unsigned char m_gap2[4];
	ParticleSystemTemplateMemberA m_b; // +0xa0
};

// ??1ParticleSystemTemplate@FXParticleSystem@@UAE@XZ
ParticleSystemTemplate::~ParticleSystemTemplate()
{
}

}

// Nothing defines ??1ParticleSystemTemplateBase@FXParticleSystem@@UAE@XZ; its pin 0x00002F5E is the matched five-byte ILT ?j_00002f5e,
// so bind the declaration there instead of adding a second body.
#pragma comment(linker, "/alternatename:??1ParticleSystemTemplateBase@FXParticleSystem@@UAE@XZ=??1ParticleSystemInfo@FXParticleSystem@@UAE@XZ")
// Nothing defines ??1ParticleSystemTemplateMemberA@FXParticleSystem@@QAE@XZ; its pin 0x000244BF is the matched five-byte ILT ?j_000244bf,
// so bind the declaration there instead of adding a second body.
#pragma comment(linker, "/alternatename:??1ParticleSystemTemplateMemberA@FXParticleSystem@@QAE@XZ=??1Rva005CE3B0@@QAE@XZ")

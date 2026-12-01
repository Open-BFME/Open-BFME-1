// cl: /DNDEBUG /MD /EHsc
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@AAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@QAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
// Open-BFME5: FXParticleSystem::ParticleSystemTemplate dtor.
// Early vtbl, BFMERetailAsciiString @+0x98, MemberA @+0xa0, base dtor.

// Retail destroys this member with a direct call to
// StringBase<char>::releaseBuffer (0x00887940) -- the member is a retail
// AsciiString, not the WWLib Buffer whose own destructor is the 40-byte
// body at 0x009E1E30, so name it the way the other lifted ModuleData
// destructors already do.
class BFMERetailAsciiString
{
public:
	~BFMERetailAsciiString() { releaseBuffer(); }

private:
	void releaseBuffer();
	unsigned char m_pad[4];
};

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
	BFMERetailAsciiString m_a; // +0x98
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
#pragma comment(linker, "/alternatename:??1ParticleSystemTemplateBase@FXParticleSystem@@UAE@XZ=?j_00002f5e@@YAXXZ")
// Nothing defines ??1ParticleSystemTemplateMemberA@FXParticleSystem@@QAE@XZ; its pin 0x000244BF is the matched five-byte ILT ?j_000244bf,
// so bind the declaration there instead of adding a second body.
#pragma comment(linker, "/alternatename:??1ParticleSystemTemplateMemberA@FXParticleSystem@@QAE@XZ=?j_000244bf@@YAXXZ")

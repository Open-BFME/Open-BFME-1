#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?doParticles006FA9B0@W3DParticleSystemManager@@UAEXAAVRenderInfoClass@@@Z")() throw(...);
extern "C" void __identifier("?getOnScreenParticleCount@W3DParticleSystemManager@@UAEHXZ")() throw(...);
extern "C" void __identifier("?init@ParticleSystemManager@@UAEXXZ")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?queueParticleRender@W3DParticleSystemManager@@UAEXXZ")() throw(...);
extern "C" void __identifier("?render006FB0B0@W3DParticleSystemManager@@UAEXAAVRenderInfoClass@@@Z")() throw(...);
extern "C" void __identifier("?reset@ParticleSystemManager@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?rva005CB720@ParticleSystemManager@FXParticleSystem@@UAEXXZ")() throw(...);
extern "C" void __identifier("?setOnScreenParticleCount@ParticleSystemManager@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?update005C37E0@ParticleSystemManager@@UAEXXZ")() throw(...);

extern "C" void __identifier("?invoke@Rva006FA490ByteOutForwarder@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeDestroy@Gen_006FA4E0@@QAEXXZ")() throw(...);
// cl: /DNDEBUG /MD /EHsc

// W3DParticleSystemManager constructor/destructor, retail 0x006FA630 and
// 0x006FA6F0. The installed primary vtable at 0x0112039C contains the
// independently proven particle-manager accessors, and the adjacent retail
// source path names W3DFXParticleSystem.cpp. The base calls resolve to the
// exact ParticleSystemManager constructor/destructor.

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/SubsystemInterface.h
class SubsystemInterface
{
public:
	virtual ~SubsystemInterface();
	int m_name;
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	BFME_TABLE_SLOT( tableSlot02, SubsystemInterface, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot03, SubsystemInterface, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	virtual void tableSlot04() = 0;
	virtual void tableSlot05() = 0;
	BFME_TABLE_SLOT( tableSlot06, SubsystemInterface, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( tableSlot07, SubsystemInterface, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot08, SubsystemInterface, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
};

extern "C" void __identifier("?handle@Rva006FA6E0@@W7AEXXZ")() throw(...);
extern "C" void __identifier("?LoadPostProcess@ParticleSystemManager@@UAEXXZ")() throw(...);
extern "C" void __identifier("?GetSnapshotName@ParticleSystemManager@@UAEPBDXZ")() throw(...);
extern "C" void __identifier("?method@Rva005C9FC0@@QAEXAAVXfer@@@Z")() throw(...);
class DisplaySecond
{
public:
	virtual void slot0()
	{
		union { void (*symbol)(); void (DisplaySecond::*member)(); } call;
		call.symbol = &__identifier("?handle@Rva006FA6E0@@W7AEXXZ");
		(this->*call.member)();
	}
	virtual void slot1()
	{
		union { void (*symbol)(); void (DisplaySecond::*member)(); } call;
		call.symbol = &__identifier("?LoadPostProcess@ParticleSystemManager@@UAEXXZ");
		(this->*call.member)();
	}
	virtual void slot2()
	{
		union { void (*symbol)(); void (DisplaySecond::*member)(); } call;
		call.symbol = &__identifier("?GetSnapshotName@ParticleSystemManager@@UAEPBDXZ");
		(this->*call.member)();
	}
	virtual void slot3()
	{
		union { void (*symbol)(); void (DisplaySecond::*member)(); } call;
		call.symbol = &__identifier("?method@Rva005C9FC0@@QAEXAAVXfer@@@Z");
		(this->*call.member)();
	}
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/Display.h
class ParticleSystemManager : public SubsystemInterface, public DisplaySecond
{
public:
	ParticleSystemManager();
	virtual ~ParticleSystemManager();

private:
	unsigned char m_unmodelled[0x90 - 12];
};

class W3DDisplayElem
{
public:
	__forceinline W3DDisplayElem() { union { void (*raw)(); void (W3DDisplayElem::*call)(); } u; u.raw = __identifier("?invoke@Rva006FA490ByteOutForwarder@@QAEXXZ"); (this->*u.call)(); }
	__forceinline ~W3DDisplayElem() { union { void (*raw)(); void (W3DDisplayElem::*call)(); } u; u.raw = __identifier("?bfmeDestroy@Gen_006FA4E0@@QAEXXZ"); (this->*u.call)(); }

private:
	int m_a;
	int m_b;
	int m_c;
};

class W3DParticleSystemManager : public ParticleSystemManager
{
public:
	W3DParticleSystemManager();
	virtual ~W3DParticleSystemManager();

private:
	int m_90;
	unsigned char m_unmodelled_94[0x28];
	unsigned char m_bc;
	W3DDisplayElem m_arr[2];
public:
	BFME_TABLE_SLOT( tableSlot01, SubsystemInterface, "?init@ParticleSystemManager@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot04, SubsystemInterface, "?reset@ParticleSystemManager@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot05, SubsystemInterface, "?update005C37E0@ParticleSystemManager@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot09, SubsystemInterface, "?getOnScreenParticleCount@W3DParticleSystemManager@@UAEHXZ" )
	BFME_TABLE_SLOT( tableSlot10, SubsystemInterface, "?setOnScreenParticleCount@ParticleSystemManager@@UAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot11, SubsystemInterface, "?doParticles006FA9B0@W3DParticleSystemManager@@UAEXAAVRenderInfoClass@@@Z" )
	BFME_TABLE_SLOT( tableSlot12, SubsystemInterface, "?render006FB0B0@W3DParticleSystemManager@@UAEXAAVRenderInfoClass@@@Z" )
	BFME_TABLE_SLOT( tableSlot13, SubsystemInterface, "?queueParticleRender@W3DParticleSystemManager@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot14, SubsystemInterface, "?rva005CB720@ParticleSystemManager@FXParticleSystem@@UAEXXZ" )
};

// ??0W3DParticleSystemManager@@QAE@XZ
W3DParticleSystemManager::W3DParticleSystemManager()
{
	m_bc = 0;
	m_90 = 0;
}

// ??1W3DParticleSystemManager@@UAE@XZ
W3DParticleSystemManager::~W3DParticleSystemManager()
{
}

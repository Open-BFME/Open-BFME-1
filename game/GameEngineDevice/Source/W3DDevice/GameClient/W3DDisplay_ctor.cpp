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

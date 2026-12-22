// cl: /DNDEBUG /MD /EHsc

extern "C" void * const __identifier("??_7Snapshot@@6B@");
extern "C" void * const __identifier("??_7DamageInfoOutput@@6B@");
extern "C" void * const __identifier("??_7DamageInfo@@6B@");

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Snapshot.h
class Snapshot
{
public:
	void *m_vptr;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Damage.h
class DamageInfoInput : public Snapshot
{
public:
	DamageInfoInput();

private:
	unsigned char m_unreconstructed[0x44];
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Damage.h
class DamageInfoOutput : public Snapshot
{
public:
	DamageInfoOutput()
	{
		m_vptr = const_cast<void *>(static_cast<const void *>(&__identifier("??_7DamageInfoOutput@@6B@")));
		m_actualDamageDealt = 0;
		m_actualDamageClipped = 0;
		m_noEffect = false;
	}

private:
	float m_actualDamageDealt;
	float m_actualDamageClipped;
	bool m_noEffect;
};

class DamageInfoHeader
{
public:
	inline DamageInfoHeader()
	{
		m_vptr = const_cast<void *>(static_cast<const void *>(&__identifier("??_7DamageInfo@@6B@")));
	}
	void *m_vptr;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Damage.h
class DamageInfo : public DamageInfoHeader
{
public:
	DamageInfo();

private:
	DamageInfoInput in;
	DamageInfoOutput out;
};

DamageInfo::DamageInfo()
{
}

// cl: /DNDEBUG /MD /EHsc

extern "C" const int __identifier("??_7Snapshot@@6B@")[];
extern "C" const int __identifier("??_7DamageInfoOutput@@6B@")[];
extern "C" const int __identifier("??_7DamageInfo@@6B@")[];

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Snapshot.h
class Snapshot
{
public:
	void *m_vptr;
	inline Snapshot(void *vptr) { m_vptr = vptr; }
	inline Snapshot() { m_vptr = const_cast<int *>(__identifier("??_7Snapshot@@6B@")); }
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
		m_vptr = const_cast<int *>(__identifier("??_7DamageInfoOutput@@6B@"));
		m_actualDamageDealt = 0;
		m_actualDamageClipped = 0;
		m_noEffect = false;
	}

private:
	float m_actualDamageDealt;
	float m_actualDamageClipped;
	bool m_noEffect;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Damage.h
class DamageInfo : public Snapshot
{
public:
	DamageInfo();

private:
	DamageInfoInput in;
	DamageInfoOutput out;
};

DamageInfo::DamageInfo()
	: Snapshot(const_cast<int *>(__identifier("??_7DamageInfo@@6B@")))
{
}

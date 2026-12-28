// Three more: the PickAndPlayInfo constructor (position seeded from three globals), a two-level
// comparator, and an angle from an inline arctangent.

extern "C" int __identifier("?g_va012B87AC@@3VCoord3D@@A")[3];	// retail 0x012B87AC
#define g_bfmeFirstEG __identifier("?g_va012B87AC@@3VCoord3D@@A")[0]
#define g_bfmeSecondEG __identifier("?g_va012B87AC@@3VCoord3D@@A")[1]
#define g_bfmeThirdEG __identifier("?g_va012B87AC@@3VCoord3D@@A")[2]

// Retail ILT 0x0000F164 (pinned ??0PickAndPlayInfo) lands here; the layout is
// ZH CommandXlat.h PickAndPlayInfo (m_air, m_drawTarget, m_weaponSlot,
// m_specialPowerType, m_position) plus one BFME word at +0x1C.
class PickAndPlayInfo
{
public:
	PickAndPlayInfo(void);

private:
	bool m_bfmeFlag;					// +0x00
	char m_bfmePad[3];					// +0x01
	int m_bfmeA;						// +0x04
	int m_bfmeB;						// +0x08
	int m_bfmeC;						// +0x0C
	int m_bfmeFirst;					// +0x10
	int m_bfmeSecond;					// +0x14
	int m_bfmeThird;					// +0x18
	int m_bfmeD;						// +0x1C
};

// ??0PickAndPlayInfo@@QAE@XZ
PickAndPlayInfo::PickAndPlayInfo(void)
{
	m_bfmeFirst = g_bfmeFirstEG;
	m_bfmeSecond = g_bfmeSecondEG;
	m_bfmeThird = g_bfmeThirdEG;

	m_bfmeFlag = false;
	m_bfmeA = 0;
	m_bfmeB = 0;
	m_bfmeC = 0;
	m_bfmeD = 0;
}

class BfmeItemEG
{
public:
	int m_bfmeHead[5];					// +0x00
	int m_bfmeMinor;					// +0x14
	int m_bfmeMajor;					// +0x18
};

// ?bfmeLess@@YA_NPBVBfmeItemEG@@0@Z
bool __cdecl bfmeLess(const BfmeItemEG *first, const BfmeItemEG *second)
{
	if (first->m_bfmeMajor < second->m_bfmeMajor)
		return true;

	if (first->m_bfmeMajor > second->m_bfmeMajor)
		return false;

	return first->m_bfmeMinor < second->m_bfmeMinor;
}

extern "C" double __cdecl atan(double value);

#pragma intrinsic(atan)

extern const float g_rva01075350;					// retail 0x01075350
					// retail 0x010F693C
					// retail 0x01097114

// ?bfmeAngle@@YGMM@Z
float __stdcall bfmeAngle(float value)
{
	if (value > g_rva01075350)
		return (float)(atan(12.0f / value) * 2);

	return 1.57079637f;
}

// cl: /O2 /Ob0

class GenBase000426E0
{
public:
	GenBase000426E0();
	// Pure: nothing defines GenBase000426E0::handle, and retail's derived
	// tables (pinned by DIR32) carry five type-specific slots instead.
	virtual void handle() = 0;
};
// Nothing defines this name; its pin is the five-byte ILT ?j_000426e0@@YAXXZ
// (game/gen_small/thunks_032.cpp, matched gen-thunk, target 0x00828590), so bind it there.
#pragma comment(linker, "/alternatename:??0GenBase000426E0@@QAE@XZ=?j_000426e0@@YAXXZ")

class Rva00428E10 : public GenBase000426E0
{
	int m_04;
	char m_gap[0xAC];
	int m_B4;
	int m_B8;
	int m_BC;
	int m_C0;
	int m_C4;
	int m_C8;
	int m_CC;

public:
	Rva00428E10();
};

Rva00428E10::Rva00428E10()
{
	m_C0 = 0;
	m_C4 = 0;
	m_C8 = 0;
	m_CC = 0;
	m_BC = 0;
	m_B8 = 0;
	m_B4 = 0;
	m_04 = 4;
}

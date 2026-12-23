// cl: /O2 /Ob0

class BfmeAttackNuggetBase
{
public:
	BfmeAttackNuggetBase();
	virtual void handle() = 0;
};
// Nothing defines this name; its pin is the five-byte ILT ?j_0001b522@@YAXXZ
// (game/gen_small/thunks_012.cpp, matched gen-thunk, target 0x00889210), so bind it there.
#pragma comment(linker, "/alternatename:??0BfmeAttackNuggetBase@@QAE@XZ=?j_0001b522@@YAXXZ")

class Rva0059EDC0 : public BfmeAttackNuggetBase
{
	int m_04;
	char m_08;
	char m_09;
	int m_0C;

public:
	Rva0059EDC0();
};

Rva0059EDC0::Rva0059EDC0()
{
	m_04 = 2;
	m_0C = 0;
	m_09 = 1;
}

// cl: /O2 /Ob0

class Rva007B12F0Base
{
public:
	Rva007B12F0Base();
	virtual void handle() = 0;

private:
	char m_pad[0x54];
};
// Nothing defines this name; its pin is the five-byte ILT ?j_0000af38@@YAXXZ
// (game/gen_small/thunks_004.cpp, matched gen-thunk, target 0x00baf200), so bind it there.
#pragma comment(linker, "/alternatename:??0Rva007B12F0Base@@QAE@XZ=?bfmeBase1050@BfmeB1050@@QAEXXZ")

class Rva007B12F0 : public Rva007B12F0Base
{
	int m_58;
	int m_5C;
	float m_60;
	char m_64;

public:
	Rva007B12F0();
};

Rva007B12F0::Rva007B12F0()
{
	m_58 = 0;
	m_5C = 0;
	m_64 = 0;
	m_60 = 20.0f;
}

// cl: /O2 /Ob0

class Rva00467240
{
	int m_00;
	int m_04;
	int m_08;
	int m_0C;
	char m_10;

public:
	Rva00467240();
};

Rva00467240::Rva00467240()
{
	m_00 = 0;
	m_04 = 0;
	m_08 = 0;
	char t = (char)((m_10 & 0xF4) | 4);
	m_0C = -1;
	m_10 = t;
}

// Other files register or call this body under the names below. A member wrapper would
// call the body and return, so the jump is written on the symbol itself.
extern "C" void __cdecl __identifier( "??0Rva00467240@@QAE@XZ" )();
// ??0BfmeSlotVNH@@QAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??0BfmeSlotVNH@@QAE@XZ" )()
{
	__identifier( "??0Rva00467240@@QAE@XZ" )();
}

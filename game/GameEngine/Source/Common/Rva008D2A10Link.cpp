// cl: /O2 /Ob0

class Rva008D2A10
{
	char m_lead[8];
	Rva008D2A10 *m_next;

public:
	void apply();
};

extern "C" Rva008D2A10 *__identifier("?Rva008D29C0Head@@3PAURva008D29C0Node@@A");
#define g_rva008D2A10 __identifier("?Rva008D29C0Head@@3PAURva008D29C0Node@@A")

void Rva008D2A10::apply()
{
	m_next = g_rva008D2A10;
	g_rva008D2A10 = this;
}

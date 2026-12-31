// Open-BFME5 conversions.

class BfmeJ1017
{
public:
	void bfmeSendX1017(int a, int b);
	void bfmeSendY1017(int a, int b, int c);
	void rva008A1BB0(int a, int b, unsigned char c, int type);
};

// Retail 0x00892100 reserves 16 outgoing bytes and copies its four incoming
// dwords into them (sub esp,16 / mov [eax+N]), the shape MSVC gives a 16-byte
// aggregate forwarded by value; its fields are the four slots
// BfmeJ1017::rva008A1BB0 (0x008A1BB0, ret 16) reads.
struct Rva00892100Event
{
	int a;
	int b;
	unsigned char c;
	int type;
};

extern unsigned char g_bfmeDispatchEnabled1281;
// retail VA 0x01337800 (dir32 of the matched bfmeGo1017X/Y reads).
int bInitialized;
extern int g_bfme1017I;

// retail 0x013377D8; defining spelling (BfmePicker1284.cpp), declared
// incomplete here because this TU only needs the two calls below.
struct BfmePickWorld1284;
extern BfmePickWorld1284 *gpPool;

void bfmeGo1017X(int a, int b)
{
	if (g_bfmeDispatchEnabled1281 != 0 && bInitialized != 0 && g_bfme1017I == 0 && gpPool != 0)
		((BfmeJ1017 *)gpPool)->bfmeSendX1017(a, b);
}

void bfmeGo1017Y(int a, int b, int c)
{
	if (bInitialized != 0 && g_bfme1017I == 0 && gpPool != 0)
		((BfmeJ1017 *)gpPool)->bfmeSendY1017(a, b, c);
}

void bfmeGo1017Event00892100(Rva00892100Event event)
{
	typedef void (BfmeJ1017::*Send)(Rva00892100Event);
	union { void (BfmeJ1017::*scalar)(int, int, unsigned char, int); Send send; } u =
		{ &BfmeJ1017::rva008A1BB0 };
	if (bInitialized != 0 && g_bfme1017I == 0 && gpPool != 0)
		(((BfmeJ1017 *)gpPool)->*u.send)(event);
}

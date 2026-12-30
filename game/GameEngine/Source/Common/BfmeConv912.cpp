// Open-BFME5 conversions.

extern void *g_bfme912Glob;

extern "C" __declspec(dllimport) void __stdcall CloseHandle(void *p);

class Gen_007f0300
{
public:
	void m();
};

extern char g_bfme912Str[];
extern void *g_bfme912A;
extern Gen_007f0300 g_bfme912B;

void bfmeGo912B(void)
{
	void *p = g_bfme912A;
	*(char **)&g_bfme912B = g_bfme912Str;
	if (p)
		CloseHandle(p);
	g_bfme912B.m();
}

struct BfmeNode912C
{
	char m_bfmePad[0xc];
	BfmeNode912C *m_next;
};

class BfmeThing912C
{
public:
	void bfmeGo912C();
	void bfmeDo912C(BfmeNode912C *n);
	char m_bfmePad[0xe4];
	BfmeNode912C *m_head;
};

void BfmeThing912C::bfmeGo912C()
{
	BfmeNode912C *node = m_head;
	while (node) {
		bfmeDo912C(node);
		node = node->m_next;
	}
}


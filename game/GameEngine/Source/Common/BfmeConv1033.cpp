// cl: /DNDEBUG /MD /EHsc
// Open-BFME5 conversions.

extern "C" void __identifier("?Rva00579810ReallyDoStart@@YAXXZ")() throw(...);
#define reallyDoStart00579810 __identifier("?Rva00579810ReallyDoStart@@YAXXZ")
extern "C" void __identifier("?Rva00579140Noop@@YAXXZ")() throw(...);
#define noop00579140 __identifier("?Rva00579140Noop@@YAXXZ")
int g_012F3930;
int g_012F3934;

// Objects of the deleted code in bfmeReg1033 (see below); their real types are
// unknown.
class Rva004C6AA0Object
{
public:
	// ??1Rva004C6AA0Object@@QAE@XZ absent-from-retail (empty, never referenced)
	~Rva004C6AA0Object() {}

	char *m_text;
};

class Rva004C6AA0Local
{
public:
	// ??0Rva004C6AA0Local@@QAE@XZ absent-from-retail (dead code only)
	Rva004C6AA0Local() : m_text(0) {}
	// ??1Rva004C6AA0Local@@QAE@XZ absent-from-retail (dead code only)
	~Rva004C6AA0Local() { delete[] m_text; }

	char *m_text;
};

// Retail 0x004C6AA0, 51 bytes through RET: an EH registration (fs-first, no frame
// allocation, no state store), the two global clears, the call through the first
// argument and the restore. FuncInfo 0x00E19AA0 holds three NULL-action states,
// {0: -1}, {1: 0} and {2: -1}, and no try block. The second argument is unused.
// Each block below is the EH footprint of deleted code, as in 0x003C7D20 and
// 0x004C6A70 (the frame-only EH stub row of docs/shape_levers.md): an object
// whose destructor is empty takes a top-level NULL state and the dead locals add
// the nested one. The deleted code cannot be recovered from the bytes.
// noinline keeps the call in bfmeGo1033B below, which retail (0x00579960) makes
// through ILT 0x0002FCB1.
__declspec(noinline) void bfmeReg1033(void (*a)(void), void (*b)(void))
{
	{
		Rva004C6AA0Object object;
		for (int i = 0; i < 0; ++i)
		{
			Rva004C6AA0Local first;
			Rva004C6AA0Local second;
			Rva004C6AA0Local third;
		}
	}
	{
		Rva004C6AA0Object object;
		for (int i = 0; i < 0; ++i)
		{
			Rva004C6AA0Local first;
			Rva004C6AA0Local second;
		}
	}

	g_012F3930 = 0;
	g_012F3934 = 0;
	a();
}

class BfmeB1033
{
public:
	void bfmeGo1033B(int unused);

	char m_bfmePad[0x400];
	int m_bfmeKind;
};

void BfmeB1033::bfmeGo1033B(int unused)
{
	if (m_bfmeKind == 0xb)
		bfmeReg1033(reallyDoStart00579810, noop00579140);
}

extern "C" void *bfmeVft1033D[];
extern "C" __declspec(dllimport) void __stdcall CloseHandle(int h);

// 0x007F0300 is the shared 7-byte store-imm teardown step (ledger:
// ?m@Gen_007f0300@@QAEXXZ); it is called on this at the end of the body.
class Gen_007f0300
{
public:
	void m();
};

class BfmeD1033
{
public:
	void bfmeGo1033D(void);

	void *m_bfmeVfptr;
	int m_bfmeH;
};

void BfmeD1033::bfmeGo1033D(void)
{
	m_bfmeVfptr = bfmeVft1033D;

	if (m_bfmeH != 0)
		CloseHandle(m_bfmeH);

	reinterpret_cast<Gen_007f0300 *>(this)->m();
}

class BfmeF1033;

class BfmeSub1033
{
public:
	int bfmeTry1033(BfmeF1033 *o);
	void bfmeFail1033(void);
};

struct BfmeG1033
{
	char m_bfmePad[0x2c];
	BfmeSub1033 m_bfmeSub;
};

class BfmeF1033
{
public:
	void bfmeGo1033F(BfmeG1033 *g);
};

void BfmeF1033::bfmeGo1033F(BfmeG1033 *g)
{
	if (g->m_bfmeSub.bfmeTry1033(this) == 0)
		g->m_bfmeSub.bfmeFail1033();
}

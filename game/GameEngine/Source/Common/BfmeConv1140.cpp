// Open-BFME5 conversions.

extern "C" void * const g_bfmeV1140A[8];

class BfmeBase1140A
{
public:
	BfmeBase1140A(void) throw();
	char *volatile m_bfme00;
	volatile int m_bfme04;
};

class BfmeA1140 : public BfmeBase1140A
{
public:
	BfmeA1140(void);
	char m_bfme08;
	volatile char m_bfme09;
	char m_bfmePad[2];
	volatile int m_bfme0c;
	volatile int m_bfme10;
	volatile int m_bfme14;
	volatile int m_bfme18;
	volatile int m_bfme1c;
	volatile int m_bfme20;
	volatile int m_bfme24;
	volatile int m_bfme28;
	volatile int m_bfme2c;
	volatile int m_bfme30;
	volatile int m_bfme34;
};

BfmeA1140::BfmeA1140(void)
{
	m_bfme00 = (char *)g_bfmeV1140A;
	m_bfme10 = 0;
	m_bfme14 = 0;
	m_bfme18 = 0;
	m_bfme1c = 0;
	m_bfme20 = 0;
	m_bfme24 = 0;
	m_bfme28 = 0;
	m_bfme2c = 0;
	m_bfme34 = 0;
	m_bfme0c = 0;
	m_bfme30 = -1;
	m_bfme09 = 1;
	m_bfme04 = 0x16;
}

// The vtable address this constructor stamps is the one dir32_addresses.csv
// records for ??_7Rva0059D400MultiTailDtor@@6BRva0001AA9BMultiBase@@@; that
// vftable is compiler-emitted, so it is spelled here by its decorated name.
extern "C" int __identifier("??_7Rva0059D400MultiTailDtor@@6BRva0001AA9BMultiBase@@@");

class BfmeBase1140B
{
public:
	BfmeBase1140B(void) throw();
	char *volatile m_bfme00;
	volatile int m_bfme04;
};

class BfmeB1140 : public BfmeBase1140B
{
public:
	BfmeB1140(void);
	char m_bfme08;
	volatile char m_bfme09;
	char m_bfmePad[2];
	volatile int m_bfme0c;
	volatile int m_bfme10;
	volatile int m_bfme14;
	volatile int m_bfme18;
	volatile int m_bfme1c;
	volatile int m_bfme20;
	volatile int m_bfme24;
	volatile int m_bfme28;
	volatile int m_bfme2c;
};

BfmeB1140::BfmeB1140(void)
{
	m_bfme10 = 0;
	m_bfme14 = 0x1e;
	m_bfme00 = (char *)&__identifier("??_7Rva0059D400MultiTailDtor@@6BRva0001AA9BMultiBase@@@");
	m_bfme18 = 0;
	m_bfme1c = 0;
	m_bfme20 = 0;
	m_bfme24 = 0;

	int v = m_bfme14;

	m_bfme28 = 0;
	m_bfme0c = 0;
	m_bfme2c = -1;
	m_bfme04 = v;
	m_bfme09 = 1;
}

// The tables below were only declared until now. Each slot is the matched function
// that the retail table reaches, directly or through its incremental-link entry.
// retail 0x0110C64C, read from the retail image.
extern "C" void __identifier("??_GGen_dtor_0059b8c0@@UAEPAXI@Z")();
extern "C" void __identifier("?init@ControlBarArrowTransition@@UAEXPAVGameWindow@@@Z")();
extern "C" void __identifier("?update@ControlBarArrowTransition@@UAEXH@Z")();
extern "C" void __identifier("?reverse@ButtonFlashTransition@@UAEXXZ")();
extern "C" void __identifier("?draw@ControlBarArrowTransition@@UAEXXZ")();
extern "C" void __identifier("?Rva00489240Noop@@YAXXZ")();
extern "C" void __identifier("?skip@ControlBarArrowTransition@@UAEXXZ")();
extern "C" void __identifier("?body@Rva00489250Body@@QBEHXZ")();
extern "C" void * const g_bfmeV1140A[8] =
{
	(void *)&__identifier("??_GGen_dtor_0059b8c0@@UAEPAXI@Z"),
	(void *)&__identifier("?init@ControlBarArrowTransition@@UAEXPAVGameWindow@@@Z"),
	(void *)&__identifier("?update@ControlBarArrowTransition@@UAEXH@Z"),
	(void *)&__identifier("?reverse@ButtonFlashTransition@@UAEXXZ"),
	(void *)&__identifier("?draw@ControlBarArrowTransition@@UAEXXZ"),
	(void *)&__identifier("?Rva00489240Noop@@YAXXZ"),
	(void *)&__identifier("?skip@ControlBarArrowTransition@@UAEXXZ"),
	(void *)&__identifier("?body@Rva00489250Body@@QBEHXZ"),
};

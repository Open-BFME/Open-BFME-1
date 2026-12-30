extern "C" void * const bfmeVft0ZL[6];
extern "C" void * const bfmeVft1ZL[1];
extern "C" void * const bfmeVft2ZL[4];

class Rva005EA400
{
public:
	Rva005EA400(const Rva005EA400 &other);

	void *m_bfmeVft0ZL;
	unsigned char m_bfmePad0ZL[4];
	void *m_bfmeVft1ZL;
};

class Rva005E9390
{
public:
	Rva005E9390(const Rva005E9390 &other);

	void *m_bfmeVft2ZL;
	unsigned char m_bfmePad1ZL[0x40];
};

class BfmeDerivedZL : public Rva005EA400, public Rva005E9390
{
public:
	BfmeDerivedZL(BfmeDerivedZL *other);

	int m_bfmeAZL;
	int m_bfmeBZL;
	int m_bfmeCZL;
};

BfmeDerivedZL::BfmeDerivedZL(BfmeDerivedZL *other)
	: Rva005EA400(*static_cast<Rva005EA400 *>(other)), Rva005E9390(*static_cast<Rva005E9390 *>(other))
{
	m_bfmeVft0ZL = (void *)bfmeVft0ZL;
	m_bfmeVft1ZL = (void *)bfmeVft1ZL;
	m_bfmeVft2ZL = (void *)bfmeVft2ZL;

	m_bfmeAZL = other->m_bfmeAZL;
	m_bfmeBZL = other->m_bfmeBZL;
	m_bfmeCZL = other->m_bfmeCZL;
}

// The tables below were only declared until now. Each slot is the matched function
// that the retail table reaches, directly or through its incremental-link entry.
// retail 0x01112AE8, read from the retail image.
extern "C" void __identifier("??_GGen_dtor_005ea390@@UAEPAXI@Z")();
extern "C" void __identifier("?update@Rva005EE6D0Owner@@QAEXXZ")();
extern "C" int __cdecl _purecall(void);
extern "C" void __identifier("?bfmeSeed@Gen_005EE7B0@@QAEXPAVBfmeSeedTarget@@@Z")();
extern "C" void __identifier("?test@Rva005EE460Owner@@QBE_NH@Z")();
extern "C" void __identifier("?get@Rva005E74B0FloatField@@QBEMXZ")();
extern "C" void * const bfmeVft0ZL[6] =
{
	(void *)&__identifier("??_GGen_dtor_005ea390@@UAEPAXI@Z"),
	(void *)&__identifier("?update@Rva005EE6D0Owner@@QAEXXZ"),
	(void *)&_purecall,
	(void *)&__identifier("?bfmeSeed@Gen_005EE7B0@@QAEXPAVBfmeSeedTarget@@@Z"),
	(void *)&__identifier("?test@Rva005EE460Owner@@QBE_NH@Z"),
	(void *)&__identifier("?get@Rva005E74B0FloatField@@QBEMXZ"),
};

// retail 0x01112AE4, read from the retail image.
extern "C" int __cdecl _purecall(void);
extern "C" void * const bfmeVft1ZL[1] =
{
	(void *)&_purecall,
};

// retail 0x01112AD0, read from the retail image.
extern "C" void __identifier("?handle@Rva005EA380@@WM@AEXXZ")();
extern "C" void __identifier("?run@Rva005E74C0Noop@@QAEXXZ")();
extern "C" void __identifier("?name@Rva005E74D0Named@@QBEPBDXZ")();
extern "C" void __identifier("?handle@Rva005E74E0@@WM@AEXXZ")();
extern "C" void * const bfmeVft2ZL[4] =
{
	(void *)&__identifier("?handle@Rva005EA380@@WM@AEXXZ"),
	(void *)&__identifier("?run@Rva005E74C0Noop@@QAEXXZ"),
	(void *)&__identifier("?name@Rva005E74D0Named@@QBEPBDXZ"),
	(void *)&__identifier("?handle@Rva005E74E0@@WM@AEXXZ"),
};

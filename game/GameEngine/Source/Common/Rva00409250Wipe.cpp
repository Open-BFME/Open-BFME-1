// cl: /O2 /G6 /Ob0

extern char g_bfmeVft963[];

struct BfmeNode925
{
	char m_pad[0x14];
	BfmeNode925 *next;
	int extra;
};

extern "C" void __identifier("??1SubsystemInterface@@UAE@XZ")() throw(...);

class BfmeReg925
{
public:
	void bfmeWipe925();
	__forceinline void bfmeFinish925()
	{
		union { void (*symbol)(); void (BfmeReg925::*member)(); } call;
		call.symbol = &__identifier("??1SubsystemInterface@@UAE@XZ");
		(this->*call.member)();
	}
	char *m_vft;
	char m_pad[4];
	BfmeNode925 *m_08;
	int m_0c;
	BfmeNode925 *m_10;
};

void BfmeReg925::bfmeWipe925()
{
	int z = 0;
	m_vft = g_bfmeVft963;
	int i = z;
	while (i < 2)
	{
		BfmeNode925 *p = i ? m_08 : m_10;
		while (p)
		{
			BfmeNode925 *n = p->next;
			p->next = 0;
			p->extra = z;
			p = n;
		}
		++i;
	}
	bfmeFinish925();
}

// Globals this unit owns, read from the retail image.
extern "C" void __identifier("??_GGen_dtor_00409420@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva00409020Ret@@YAXXZ")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?Rva00409030Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?update@SpatialList004092A0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);
// retail 0x010F0398: complete code-pointer table; every slot holds a matched function, next dword is zero or another table
extern char g_bfmeVft963[36];
extern "C" void * __identifier("?g_bfmeVft963@@3PADA")[9] =
{
	(void *)__identifier("??_GGen_dtor_00409420@@UAEPAXI@Z"),
	(void *)__identifier("?Rva00409020Ret@@YAXXZ"),
	(void *)__identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ"),
	(void *)__identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ"),
	(void *)__identifier("?Rva00409030Noop@@YAXXZ"),
	(void *)__identifier("?update@SpatialList004092A0@@QAEXXZ"),
	(void *)__identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z"),
	(void *)__identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ"),
	(void *)__identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")
};

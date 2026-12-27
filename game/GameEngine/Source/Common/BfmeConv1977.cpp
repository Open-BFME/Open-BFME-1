extern "C" __declspec(dllimport) int __cdecl sprintf(char *buffer,
	const char *format, ...);

extern "C" const char __identifier("?g_Rva0107301CEmptyString@@3QBDB")[];
#define g_bfmeEmptyESP __identifier("?g_Rva0107301CEmptyString@@3QBDB")

void bfmeApplyESP(const char *first, const char *second);
extern "C" void __identifier("?bfmeGoSJA@@YAXPAX@Z")() throw(...);
static __forceinline void bfmeRemoveESP(unsigned int index)
{
    typedef void (__cdecl *Function)(unsigned int);
    reinterpret_cast<Function>(&__identifier("?bfmeGoSJA@@YAXPAX@Z"))(index);
}

struct BfmeSlotESP
{
	unsigned char m_bfmeHeadESP[0x10];
	char m_bfmeFlagsESP;
	unsigned char m_bfmeTailESP[3];
};

class BfmeHostESP
{
public:
	char bfmeClearESP(unsigned int index);

	unsigned char m_bfmeHeadESP[0xa8];
	BfmeSlotESP m_bfmeSlotsESP[12];
};

char BfmeHostESP::bfmeClearESP(unsigned int index)
{
	if (index >= 0xc)
		return 0;

	BfmeSlotESP *slot = &m_bfmeSlotsESP[index];

	if ((slot->m_bfmeFlagsESP & 2) == 0)
		return 0;

	char name[32];

	sprintf(name, "_level%d", index);

	bfmeApplyESP(g_bfmeEmptyESP, name);

	slot->m_bfmeFlagsESP &= 0xf5;

	bfmeRemoveESP(index);

	return 1;
}

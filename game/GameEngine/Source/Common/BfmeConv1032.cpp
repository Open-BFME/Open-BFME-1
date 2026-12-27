// Open-BFME5 conversions.

extern char g_bfmeDefault1032[];
extern "C" void __identifier("?findByField10@Rva00363360LivingWorldEntryStore@@QAEPAVRva00361960@@ABVBfmeSharedString@@@Z")() throw(...);
static __forceinline char * __stdcall bfmeFind1032(int a)
{
    typedef char * (__stdcall *Function)(int);
    return reinterpret_cast<Function>(&__identifier("?findByField10@Rva00363360LivingWorldEntryStore@@QAEPAVRva00361960@@ABVBfmeSharedString@@@Z"))(a);
}

char * __stdcall bfmeGo1032E(int a)
{
	char *y = bfmeFind1032(a);

	if (y == 0)
		return g_bfmeDefault1032;

	return y + 0x48;
}

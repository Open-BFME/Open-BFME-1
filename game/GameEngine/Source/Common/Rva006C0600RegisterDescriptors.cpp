int g_bfmeDescriptor3C0600 = 0;
int g_bfmeDescriptor8C0600 = 0;
int g_bfmeDescriptor5C0600 = 0;

class Rva006C0600Registry
{
public:
	void bfmeResetC0600();
	// Nothing defines this name; its pin is the five-byte ILT ?j_00036278@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeResetC0600@Rva006C0600Registry@@QAEXXZ=?j_00036278@@YAXXZ")
	void bfmeRegisterC0600(void *descriptor, int id);
	// Nothing defines this name; its pin is the five-byte ILT ?j_0003a37d@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeRegisterC0600@Rva006C0600Registry@@QAEXPAXH@Z=?j_0003a37d@@YAXXZ")
	void registerDescriptors();
};

void Rva006C0600Registry::registerDescriptors()
{
	bfmeResetC0600();
	bfmeRegisterC0600(&g_bfmeDescriptor3C0600, 3);
	bfmeRegisterC0600(&g_bfmeDescriptor8C0600, 8);
	bfmeRegisterC0600(&g_bfmeDescriptor5C0600, 5);
}

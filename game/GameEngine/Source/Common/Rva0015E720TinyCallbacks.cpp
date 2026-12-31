// cl: /O2 /MD
// Small callbacks no row claimed, each referenced only by the code that
// registers or installs it: constant returns, a store of 0 through the
// matched Rva00892340::store, the AssetManagerImpl worker-thread entry, an
// accessor of +0x14, a setter of +0x5C returning the old value, and a
// forward to virtual slot 2. All keep address-derived names.

class Rva00892340 { public: static void store(int); };
class AssetManagerImpl { public: void ThreadMain(); };

bool Rva0015E720False() { return false; }
int Rva007832A0Zero() { return 0; }
int Rva00783710One() { return 1; }
void Rva00783200Store() { Rva00892340::store(0); }
void Rva009EFBE0ThreadEntry(void *manager) { ((AssetManagerImpl *)manager)->ThreadMain(); }

// Other files register or call this body under the names below. A member wrapper would
// call the body and return, so the jump is written on the symbol itself.
extern "C" void __cdecl __identifier( "?Rva009EFBE0ThreadEntry@@YAXPAX@Z" )();
// ?Rva00DEFBE0ThreadProc@@YAXPAX@Z absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "?Rva00DEFBE0ThreadProc@@YAXPAX@Z" )()
{
	__identifier( "?Rva009EFBE0ThreadEntry@@YAXPAX@Z" )();
}

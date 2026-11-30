// cl: /O2

// The exact constructor at 0x0043CD10 identifies this 30-byte scalar-deleting destructor.

// ??1?$BlitTransRemapXlat@E@@UAE@XZ is pinned at ILT 0x0003F1A7, the 5-byte row ?j_0003f1a7@@YAXXZ whose target is an
// already-matched body; nothing defines the name, so bind it to the stub row
// the retail call uses rather than adding a second voice of that body.
#pragma comment(linker, "/alternatename:??1?$BlitTransRemapXlat@E@@UAE@XZ=?j_0003f1a7@@YAXXZ")
template<class T>
class BlitTransRemapXlat
{
public:
	virtual ~BlitTransRemapXlat();
};

void forceBlitTransRemapXlatDeletingDestructor()
{
	BlitTransRemapXlat<unsigned char> value;
}

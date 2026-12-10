// cl: /Od

struct BfmePadVMF
{
	int m[10];
};

class BfmeStrVMF
{
public:
	void bfmeFwdVMF(int a, int b, int c, int d);
	void bfmeImplVMF(int a, int b, int c, char *p);
};
// Nothing defines this name; its pin is the 747-byte retail body at 0x00830410,
// matched as ?bfmeInsertRangeV49@@YGXPAD000@Z (game/GameEngine/Source/Common/BfmeConv1492.cpp),
// so bind this stand-in there.
#pragma comment(linker, "/alternatename:?bfmeImplVMF@BfmeStrVMF@@QAEXHHHPAD@Z=?bfmeInsertRangeV49@@YGXPAD000@Z")

void BfmeStrVMF::bfmeFwdVMF(int a, int b, int c, int d)
{
	char n;
	BfmePadVMF z0, z1, z2;

	bfmeImplVMF(a, b, c, &n);
}

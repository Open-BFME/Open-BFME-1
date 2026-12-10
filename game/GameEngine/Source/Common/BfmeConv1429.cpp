// cl: /Od
// ?bfmeImplVMG@BfmeStrVMG@@QAEXHHHPAD@Z is pinned at 0x008300B0 (symbols.csv), which game/GameEngine/Source/Common/BfmeConv1493.cpp already defines as the matched 849-byte body ?bfmeInsertRangeV50@@YGXPAD000@Z (retail 0x008300B0, 849 B); nothing defines this spelling of the name. Bind the call to the body the pin names.
#pragma comment(linker, "/alternatename:?bfmeImplVMG@BfmeStrVMG@@QAEXHHHPAD@Z=?bfmeInsertRangeV50@@YGXPAD000@Z")


struct BfmePadVMG
{
	int m[12];
};

class BfmeStrVMG
{
public:
	void bfmeFwdVMG(int a, int b, int c, int d);
	void bfmeImplVMG(int a, int b, int c, char *p);
};

void BfmeStrVMG::bfmeFwdVMG(int a, int b, int c, int d)
{
	char n;
	BfmePadVMG z0, z1, z2;

	bfmeImplVMG(a, b, c, &n);
}

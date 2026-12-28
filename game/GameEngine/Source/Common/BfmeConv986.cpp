// Open-BFME5 conversions.

extern "C" int *__identifier("?m_oldRenderSurface@W3DShaderManager@@1PAUIDirect3DSurface8@@A");
#define g_bfmeA986B __identifier("?m_oldRenderSurface@W3DShaderManager@@1PAUIDirect3DSurface8@@A")
extern "C" int *__identifier("?m_newRenderSurface@W3DShaderManager@@1PAUIDirect3DSurface8@@A");
#define g_bfmeB986B __identifier("?m_newRenderSurface@W3DShaderManager@@1PAUIDirect3DSurface8@@A")
extern int ZoomCurrentFrame;
// W3DShaderManager.cpp owns the table at 0x012F9CCC.
extern "C" char * __identifier("?W3DFilterTable@@3PAPAVW3DFilterInterface@@A")[10];
#define g_bfmePtr986B __identifier("?W3DFilterTable@@3PAPAVW3DFilterInterface@@A")[6]
extern "C" char __identifier("?g_rva013071E4Object@@3VRva007D3580@@A")[];
#define g_bfmeTarget986B __identifier("?g_rva013071E4Object@@3VRva007D3580@@A")

int bfmeCheck986B(void);

int bfmeGo986B(void)
{
	ZoomCurrentFrame = 0;

	if (g_bfmeA986B && g_bfmeB986B && bfmeCheck986B()) {
		g_bfmePtr986B = g_bfmeTarget986B;
		return 1;
	}

	return 0;
}

extern "C" void __identifier("?bfmeRunGK@BfmeOwnerGK@@QAEXXZ")() throw(...);
extern "C" void __identifier("?isReady@AIGroup@@QAEDXZ")() throw(...);
extern "C" void __identifier("?rva00157BE0@AIGroup@@QAEXPBUCoord3D@@HHHH@Z")() throw(...);
class BfmeC986
{
public:
	void bfmeGo986C(int a, int b, int c, int d);
	__forceinline char bfmeReady986C()
	{
		union { void (*symbol)(); char (BfmeC986::*member)(); } call;
		call.symbol = &__identifier("?isReady@AIGroup@@QAEDXZ");
		return (this->*call.member)();
	}
	__forceinline void bfmePrep986C()
	{
		union { void (*symbol)(); void (BfmeC986::*member)(); } call;
		call.symbol = &__identifier("?bfmeRunGK@BfmeOwnerGK@@QAEXXZ");
		(this->*call.member)();
	}
	__forceinline void bfmeSend986C(int a, int b, int c, int d, int e)
	{
		union { void (*symbol)(); void (BfmeC986::*member)(int, int, int, int, int); } call;
		call.symbol = &__identifier("?rva00157BE0@AIGroup@@QAEXPBUCoord3D@@HHHH@Z");
		(this->*call.member)(a, b, c, d, e);
	}
};

void BfmeC986::bfmeGo986C(int a, int b, int c, int d)
{
	if (!bfmeReady986C())
		return;

	bfmePrep986C();
	bfmeSend986C(a, b, 0, c, d);
}

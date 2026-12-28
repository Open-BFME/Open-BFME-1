// One more: four pairs of globals reset together.

extern int g_bfmeDefaultFE[];					// retail 0x012BC0C8
// Slots of the two shader tables W3DShaderManager.cpp owns (0x012F9C88, 0x012F9C40).
extern "C" int __identifier("?W3DShadersPassCount@@3PAHA")[17];
extern "C" int *__identifier("?W3DShaders@@3PAPAVW3DShaderInterface@@A")[17];
#define g_bfmeFlagsFE ( __identifier("?W3DShadersPassCount@@3PAHA") + 7 )
#define g_bfmePointersFE ( __identifier("?W3DShaders@@3PAPAVW3DShaderInterface@@A") + 7 )

// ?bfmeResetFE@@YAXXZ
void __cdecl bfmeResetFE(void)
{
	g_bfmePointersFE[0] = g_bfmeDefaultFE;
	g_bfmeFlagsFE[0] = 1;

	g_bfmePointersFE[1] = g_bfmeDefaultFE;
	g_bfmeFlagsFE[1] = 1;

	g_bfmePointersFE[2] = g_bfmeDefaultFE;
	g_bfmeFlagsFE[2] = 1;

	g_bfmePointersFE[3] = g_bfmeDefaultFE;
	g_bfmeFlagsFE[3] = 1;
}

// Open-BFME: conditional global reads reconstructed from retail RVA 0x007D74B0.

// 0x012F9D04 and 0x012F9D0C are W3DShaderManager's render target surfaces, tested here for non-null.
extern "C" unsigned __identifier("?m_oldRenderSurface@W3DShaderManager@@1PAUIDirect3DSurface8@@A");
extern "C" unsigned __identifier("?m_newRenderSurface@W3DShaderManager@@1PAUIDirect3DSurface8@@A");

int Rva007D74B0ReadGlobals(void)
{
	if (*(volatile unsigned int *)&__identifier("?m_oldRenderSurface@W3DShaderManager@@1PAUIDirect3DSurface8@@A") != 0)
		(void)*(volatile unsigned int *)&__identifier("?m_newRenderSurface@W3DShaderManager@@1PAUIDirect3DSurface8@@A");
	return 0;
}

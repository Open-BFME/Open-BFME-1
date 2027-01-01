// cl: /O1 /MD /GX-
#include <string.h>

#pragma intrinsic(memset)

struct D3DXCOLOR
{
    D3DXCOLOR();
    float r;
    float g;
    float b;
    float a;
};

struct D3DX_BLT
{
    unsigned char pad00[0x50];
    unsigned char *pPalette;    // +0x50
};

namespace D3DXTex
{
    class CCodec
    {
    protected:
        long DecodePalette(D3DX_BLT *pBlt);

        unsigned char m_pad00[0x24];
        D3DXCOLOR m_ColorKey;       // +0x24
        unsigned char m_pad34[0x04];
        D3DXCOLOR *m_pPalette;      // +0x38
        unsigned char m_pad3c[0x20];
        D3DXCOLOR *m_pErrors;       // +0x5c
        unsigned char m_pad60[0x08];
        unsigned int m_uWidth;      // +0x68
    };

    long CCodec::DecodePalette(D3DX_BLT *pBlt)
    {
        m_pPalette = new D3DXCOLOR[256];
        if (!m_pPalette)
            return 0x8007000eL;
        if (pBlt->pPalette)
        {
            const float fScale = 1.0f / 255.0f;
            for (unsigned int i = 0; i < 256; i++)
            {
                m_pPalette[i].r = (float)pBlt->pPalette[i * 4 + 0] * fScale;
                m_pPalette[i].g = (float)pBlt->pPalette[i * 4 + 1] * fScale;
                m_pPalette[i].b = (float)pBlt->pPalette[i * 4 + 2] * fScale;
                m_pPalette[i].a = (float)pBlt->pPalette[i * 4 + 3] * fScale;
            }
        }
        else
        {
            for (unsigned int i = 0; i < 256; i++)
            {
                m_pPalette[i].a = 1.0f;
                m_pPalette[i].b = 1.0f;
                m_pPalette[i].g = 1.0f;
                m_pPalette[i].r = 1.0f;
            }
        }
        return 0;
    }
}

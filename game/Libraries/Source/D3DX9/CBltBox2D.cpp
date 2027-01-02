// cl: /O1 /MD /GX-
// Reconstructed from d3dx9.lib (Summer 2003) CBlt::BltBox2D_A8.

namespace D3DXTex
{
    struct D3DX_BLT
    {
        unsigned char m_pad00[0x20];
        unsigned char* m_pData;         // +0x20
        unsigned char m_pad24[0x3C];
        unsigned int m_uPitch;          // +0x60
        unsigned int m_uSlicePitch;     // +0x64
        unsigned int m_uWidth;          // +0x68
        unsigned int m_uHeight;         // +0x6C
        unsigned int m_uDepth;          // +0x70
    };

    class CBlt
    {
    protected:
        D3DX_BLT* m_pSrc;               // +0x00
        D3DX_BLT* m_pDst;               // +0x04

        long BltBox2D_A8();
    };

    long CBlt::BltBox2D_A8()
    {
        unsigned char* pDstRow = m_pDst->m_pData;
        unsigned char* pSrcRow = m_pSrc->m_pData;
        unsigned char* pSrcEnd = pSrcRow + m_pSrc->m_uHeight * m_pSrc->m_uPitch;

        while (pSrcRow < pSrcEnd)
        {
            unsigned char* pDst = pDstRow;
            unsigned char* pSrc0 = pSrcRow;
            unsigned char* pSrc1 = pSrcRow + m_pSrc->m_uPitch;
            unsigned char* pRowEnd = pSrcRow + m_pSrc->m_uWidth;

            while (pSrc0 < pRowEnd)
            {
                unsigned int u = pSrc0[0] + pSrc0[1] + pSrc1[0] + pSrc1[1] + 2;
                *pDst++ = (unsigned char)(u >> 2);
                pSrc0 += 2;
                pSrc1 += 2;
            }

            pDstRow += m_pDst->m_uPitch;
            pSrcRow += m_pSrc->m_uPitch * 2;
        }
        return 0;
    }
}

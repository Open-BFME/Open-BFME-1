// cl: /O1 /MD /GX-
// Reconstructed from d3dx9.lib (Summer 2003) CBlt::BltBox2D_A8.

class D3DXCOLOR
{
public:
    D3DXCOLOR();
    float r, g, b, a;
};

namespace D3DXTex
{
    struct D3DX_BLT
    {
        virtual ~D3DX_BLT();
        virtual void ReadRow(unsigned int y, unsigned int z, D3DXCOLOR* pOut);
        virtual void WriteRow(unsigned int y, unsigned int z, const D3DXCOLOR* pIn);
        unsigned char m_pad04[0x0C];    // +0x04
        unsigned int m_u10;             // +0x10
        unsigned char m_pad14[0x0C];    // +0x14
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
        long BltCopy();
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

    long CBlt::BltCopy()
    {
        unsigned int uWidth = m_pDst->m_uWidth;
        if (uWidth != m_pSrc->m_uWidth ||
            m_pDst->m_uHeight != m_pSrc->m_uHeight ||
            m_pDst->m_uDepth != m_pSrc->m_uDepth)
        {
            return (long)0x80004005;
        }
        D3DXCOLOR* pRow = new D3DXCOLOR[uWidth];
        if (!pRow)
        {
            return (long)0x80004005;
        }
        if (m_pDst->m_u10 && m_pSrc->m_u10)
        {
            m_pDst->m_u10 = 0;
            m_pSrc->m_u10 = 0;
        }
        for (unsigned int z = 0; z < m_pDst->m_uDepth; ++z)
        {
            for (unsigned int y = 0; y < m_pDst->m_uHeight; ++y)
            {
                m_pSrc->ReadRow(y, z, pRow);
                m_pDst->WriteRow(y, z, pRow);
            }
        }
        delete pRow;
        return 0;
    }
}

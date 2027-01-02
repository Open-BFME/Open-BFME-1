// cl: /O1 /MD /GX-
// Reconstructed from d3dx9.lib (Summer 2003) CCodec_R16F::Decode, CCodec_G16R16F::Decode, CCodecYUV::{Encode,Decode}.

#include <string.h>
#pragma intrinsic(memcpy)

struct D3DXCOLOR
{
    float r;
    float g;
    float b;
    float a;
};

struct D3DXFLOAT16
{
    unsigned short value;
};

extern "C" float *__stdcall D3DXFloat16To32Array(float *pOut, const D3DXFLOAT16 *pIn, unsigned int n);

namespace D3DXTex
{
    class CCodec
    {
    public:
        virtual ~CCodec();

    protected:
        void ColorKey(D3DXCOLOR *pColor);
        D3DXCOLOR *EncodeGamma22(D3DXCOLOR *pColor);
        void DecodeGamma22(D3DXCOLOR *pColor);
        D3DXCOLOR *Convert(D3DXCOLOR *pColor);

        unsigned char m_pad04[0x0c];
        int m_bGamma22;                 // +0x10
        unsigned char m_pad14[0x04];
        int m_bColorKey;                // +0x18
        unsigned char m_pad1c[0x04];
        unsigned char *m_pData;         // +0x20
        unsigned char m_pad24[0x18];
        unsigned int m_uLeft;           // +0x3c
        unsigned int m_uRowOffset;      // +0x40
        unsigned char m_pad44[0x08];
        unsigned int m_uSliceOffset;    // +0x4c
        unsigned char m_pad50[0x04];
        int m_bConvert;                 // +0x54
        unsigned char m_pad58[0x08];
        unsigned int m_uRowPitch;       // +0x60
        unsigned int m_uSlicePitch;     // +0x64
        unsigned int m_uWidth;          // +0x68
        unsigned char m_pad6c[0x14];
    };

    class CCodec_R16F : public CCodec
    {
    public:
        virtual void Decode(unsigned int uRow, unsigned int uSlice, D3DXCOLOR *pColor);
    };

    class CCodec_G16R16F : public CCodec
    {
    public:
        virtual void Decode(unsigned int uRow, unsigned int uSlice, D3DXCOLOR *pColor);
    };

    class CCodecYUV : public CCodec
    {
    public:
        long Fetch(unsigned int uRow, unsigned int uSlice, int bRead);
        virtual void Encode(unsigned int uRow, unsigned int uSlice, D3DXCOLOR *pColor);
        virtual void Decode(unsigned int uRow, unsigned int uSlice, D3DXCOLOR *pColor);

    protected:
        D3DXCOLOR *m_pCache;            // +0x80
        unsigned int m_uMinX;           // +0x84
        unsigned char m_pad88[0x14];
        unsigned int m_uCacheSize;      // +0x9c
        int m_bDirty;                   // +0xa0
    };

    void CCodec_R16F::Decode(unsigned int uRow, unsigned int uSlice, D3DXCOLOR *pColor)
    {
        D3DXFLOAT16 *pSrc = (D3DXFLOAT16 *)(m_pData + uRow * m_uRowPitch + uSlice * m_uSlicePitch);
        D3DXFLOAT16 *pEnd = pSrc + m_uWidth;
        while (pSrc < pEnd)
        {
            D3DXFloat16To32Array((float *)pColor, pSrc, 1);
            pColor->a = 1.0f;
            pColor->b = 1.0f;
            pColor->g = 1.0f;
            pSrc++;
            pColor++;
        }

        if (m_bColorKey)
            ColorKey(pColor - m_uWidth);
        if (m_bGamma22)
            DecodeGamma22(pColor - m_uWidth);
    }

    void CCodec_G16R16F::Decode(unsigned int uRow, unsigned int uSlice, D3DXCOLOR *pColor)
    {
        D3DXFLOAT16 *pSrc = (D3DXFLOAT16 *)(m_pData + uRow * m_uRowPitch + uSlice * m_uSlicePitch);
        D3DXFLOAT16 *pEnd = pSrc + m_uWidth * 2;
        while (pSrc < pEnd)
        {
            D3DXFloat16To32Array((float *)pColor, pSrc, 2);
            pColor->a = 1.0f;
            pColor->b = 1.0f;
            pSrc += 2;
            pColor++;
        }

        if (m_bColorKey)
            ColorKey(pColor - m_uWidth);
        if (m_bGamma22)
            DecodeGamma22(pColor - m_uWidth);
    }

    void CCodecYUV::Encode(unsigned int uRow, unsigned int uSlice, D3DXCOLOR *pColor)
    {
        D3DXCOLOR *pSrc = m_bConvert ? Convert(pColor) : pColor;
        if (m_bGamma22)
            pSrc = EncodeGamma22(pSrc);

        uRow += m_uRowOffset;
        uSlice += m_uSliceOffset;
        if (Fetch(uRow, uSlice, m_uCacheSize != m_uWidth) >= 0)
        {
            memcpy(m_pCache + (m_uLeft - m_uMinX), pSrc, m_uWidth * sizeof(D3DXCOLOR));
            m_bDirty = 1;
        }
    }

    void CCodecYUV::Decode(unsigned int uRow, unsigned int uSlice, D3DXCOLOR *pColor)
    {
        uRow += m_uRowOffset;
        uSlice += m_uSliceOffset;
        if (Fetch(uRow, uSlice, 1) >= 0)
        {
            memcpy(pColor, m_pCache + (m_uLeft - m_uMinX), m_uWidth * sizeof(D3DXCOLOR));
            if (m_bColorKey)
                ColorKey(pColor);
            if (m_bGamma22)
                DecodeGamma22(pColor);
        }
    }
}

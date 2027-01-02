// cl: /O1 /MD /GX-

struct D3DXFLOAT16;
struct D3DXCOLOR;

extern "C" void __stdcall D3DXFloat32To16Array(D3DXFLOAT16 *pOut, const float *pIn, unsigned int n);
extern "C" void __stdcall D3DXFloat16To32Array(float *pOut, const D3DXFLOAT16 *pIn, unsigned int n);

namespace D3DXTex
{
    class CCodec
    {
    public:
        virtual ~CCodec();
        virtual void Decode(unsigned int x, unsigned int y, D3DXCOLOR *pColor) = 0;
        virtual void Encode(unsigned int x, unsigned int y, D3DXCOLOR *pColor) = 0;

    protected:
        void ColorKey(D3DXCOLOR *pColor);
        D3DXCOLOR *EncodeGamma22(D3DXCOLOR *pColor);
        void DecodeGamma22(D3DXCOLOR *pColor);

        unsigned char m_pad04[0x0c];
        unsigned int m_u10;         // +0x10
        unsigned char m_pad14[0x04];
        unsigned int m_u18;         // +0x18 (bColorKey)
        unsigned char m_pad1c[0x04];
        unsigned char *m_pData;     // +0x20
        unsigned char m_pad24[0x3c];
        unsigned int m_uBpp;        // +0x60
        unsigned int m_uPitch;      // +0x64
        unsigned int m_uWidth;      // +0x68
    };

    class CCodec_A16B16G16R16F : public CCodec
    {
    public:
        virtual void Decode(unsigned int x, unsigned int y, D3DXCOLOR *pColor);
        virtual void Encode(unsigned int x, unsigned int y, D3DXCOLOR *pColor);
    };

    void CCodec_A16B16G16R16F::Encode(unsigned int x, unsigned int y, D3DXCOLOR *pColor)
    {
        if (m_u10)
            pColor = EncodeGamma22(pColor);
        D3DXFloat32To16Array(
            (D3DXFLOAT16 *)(m_pData + m_uBpp * x + m_uPitch * y),
            (const float *)pColor,
            m_uWidth * 4);
    }

    void CCodec_A16B16G16R16F::Decode(unsigned int x, unsigned int y, D3DXCOLOR *pColor)
    {
        D3DXFloat16To32Array(
            (float *)pColor,
            (const D3DXFLOAT16 *)(m_pData + m_uBpp * x + m_uPitch * y),
            m_uWidth * 4);
        if (m_u18)
            ColorKey(pColor);
        if (m_u10)
            DecodeGamma22(pColor);
    }
}

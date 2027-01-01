// cl: /O1 /MD /GX-

struct D3DX_BLT;

struct D3DXCOLOR
{
    D3DXCOLOR() {}
    float r;
    float g;
    float b;
    float a;
};

namespace D3DXTex
{
    class CCodec
    {
    protected:
        CCodec(D3DX_BLT *pBlt, unsigned int uBpp, unsigned long uType);

    public:
        virtual ~CCodec();

    protected:
        unsigned char m_pad04[0x68];
    };

    class CCodec_R8G8B8 : public CCodec
    {
    public:
        CCodec_R8G8B8(D3DX_BLT *pBlt);
    };

    class CCodec_A16B16G16R16 : public CCodec
    {
    public:
        CCodec_A16B16G16R16(D3DX_BLT *pBlt);
    };

    class CCodec_Q8W8V8U8 : public CCodec
    {
    public:
        CCodec_Q8W8V8U8(D3DX_BLT *pBlt);
    };

    class CCodec_Q16W16V16U16 : public CCodec
    {
    public:
        CCodec_Q16W16V16U16(D3DX_BLT *pBlt);
    };

    class CCodec_R16F : public CCodec
    {
    public:
        CCodec_R16F(D3DX_BLT *pBlt);
    };

    class CCodec_D3DX_R16G16B16 : public CCodec
    {
    public:
        CCodec_D3DX_R16G16B16(D3DX_BLT *pBlt);
    };

    class CCodecYUV : public CCodec
    {
    public:
        virtual ~CCodecYUV();

        long Commit();

    protected:
        unsigned char m_pad6c[0x14];
        D3DXCOLOR *m_pCache;        // +0x80
    };

    CCodec_R8G8B8::CCodec_R8G8B8(D3DX_BLT *pBlt)
        : CCodec(pBlt, 24, 1)
    {
    }

    CCodec_A16B16G16R16::CCodec_A16B16G16R16(D3DX_BLT *pBlt)
        : CCodec(pBlt, 64, 1)
    {
    }

    CCodec_Q8W8V8U8::CCodec_Q8W8V8U8(D3DX_BLT *pBlt)
        : CCodec(pBlt, 32, 3)
    {
    }

    CCodec_Q16W16V16U16::CCodec_Q16W16V16U16(D3DX_BLT *pBlt)
        : CCodec(pBlt, 64, 3)
    {
    }

    CCodec_R16F::CCodec_R16F(D3DX_BLT *pBlt)
        : CCodec(pBlt, 16, 4)
    {
    }

    CCodec_D3DX_R16G16B16::CCodec_D3DX_R16G16B16(D3DX_BLT *pBlt)
        : CCodec(pBlt, 48, 1)
    {
    }

    CCodecYUV::~CCodecYUV()
    {
        Commit();
        if (m_pCache)
            delete m_pCache;
    }
}

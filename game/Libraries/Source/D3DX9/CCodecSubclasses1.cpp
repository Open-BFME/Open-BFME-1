// cl: /O1 /MD /GX-

struct D3DX_BLT
{
    unsigned char m_pad00[0x04];
    unsigned long Format;
};

struct D3DXCOLOR
{
    D3DXCOLOR();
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
        unsigned char m_pad04[0x38];
        unsigned int m_uLeft;       // +0x3c
        unsigned char m_pad40[0x04];
        unsigned int m_uRight;      // +0x44
        unsigned char m_pad48[0x24];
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
        CCodecYUV(D3DX_BLT *pBlt);
        virtual ~CCodecYUV();

        long Commit();

    protected:
        unsigned char m_pad6c[0x14];
        D3DXCOLOR *m_pCache;           // +0x80
        unsigned int m_uMinX;          // +0x84
        unsigned int m_uCache88;       // +0x88
        unsigned int m_uMaxX;          // +0x8c
        unsigned int m_uCache90;       // +0x90
        unsigned int m_uCache94;       // +0x94
        unsigned int m_uCache98;       // +0x98
        unsigned int m_uCacheSize;     // +0x9c
        int m_bDirty;                  // +0xa0
        int m_bValid;                  // +0xa4
        unsigned int m_uOffsetY;       // +0xa8
        unsigned int m_uOffsetUV;      // +0xac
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

    CCodecYUV::CCodecYUV(D3DX_BLT *pBlt)
        : CCodec(pBlt, 0, 1)
    {
        m_uMinX = m_uLeft & ~1u;
        m_uMaxX = (m_uRight + 1) & ~1u;
        m_uCache88 = 0;
        m_uCache94 = 0;
        m_uCache90 = 0;
        m_uCache98 = 0;
        m_uCacheSize = m_uMaxX - m_uMinX;
        m_bDirty = 0;
        m_bValid = 1;

        m_pCache = new D3DXCOLOR[m_uCacheSize];
        if (!m_pCache)
            m_bValid = 0;

        switch (pBlt->Format)
        {
        case 0x32595559: // D3DFMT_YUY2
        case 0x47424752: // D3DFMT_R8G8_B8G8
            m_uOffsetY = 0;
            m_uOffsetUV = 8;
            break;
        case 0x59565955: // D3DFMT_UYVY
        case 0x42475247: // D3DFMT_G8R8_G8B8
            m_uOffsetY = 8;
            m_uOffsetUV = 0;
            break;
        }
    }

    CCodecYUV::~CCodecYUV()
    {
        Commit();
        if (m_pCache)
            delete m_pCache;
    }
}

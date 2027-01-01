// cl: /O1 /MD /GX-
#include <string.h>

#pragma intrinsic(memset)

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
    public:
        virtual ~CCodec();

        long ConvertFromFloat();
        long ConvertFrom(CCodec *pSrc);

    protected:
        unsigned char m_pad04[0x04];
        unsigned int m_uType;       // +0x08
        unsigned char m_pad0c[0x04];
        unsigned int m_u10;         // +0x10
        unsigned int m_u14;         // +0x14
        unsigned char m_pad18[0x0c];
        D3DXCOLOR m_ColorKey;       // +0x24
        unsigned char m_pad34[0x04];
        void *m_p38;                // +0x38
        unsigned char m_pad3c[0x18];
        unsigned int m_u54;         // +0x54
        D3DXCOLOR *m_pColors;       // +0x58
        D3DXCOLOR *m_pErrors;       // +0x5c
        unsigned char m_pad60[0x08];
        unsigned int m_uWidth;      // +0x68
    };

    CCodec::~CCodec()
    {
        delete m_p38;
        delete m_pColors;
        delete m_pErrors;
    }

    long CCodec::ConvertFromFloat()
    {
        if (m_uType != 4)
            m_u54 = 4;
        if (m_u54 != 0)
        {
            m_pColors = new D3DXCOLOR[m_uWidth];
            if (!m_pColors)
                return 0x8007000e;
        }
        return 0;
    }

    long CCodec::ConvertFrom(CCodec *pSrc)
    {
        if (m_uType != pSrc->m_uType && m_uType != 4)
            m_u54 = pSrc->m_uType;
        if (m_u54 != 0 || m_u10 != 0)
        {
            m_pColors = new D3DXCOLOR[m_uWidth];
            if (!m_pColors)
                return 0x8007000e;
        }
        if (m_u10 != 0 && pSrc->m_u10 != 0)
        {
            pSrc->m_u14 = 1;
            m_u14 = 1;
        }
        return 0;
    }
}

// cl: /O1 /MD /GX- /Ob0

namespace D3DXShader
{
    struct D3DXTOKEN
    {
        int m_Type;               // +0x00
        unsigned int m_pad04;     // +0x04
        const char *m_szName;     // +0x08
        unsigned int m_pad0c;     // +0x0c
        const char *m_szText;     // +0x10
        unsigned int m_uLen;      // +0x14
        unsigned int m_pad18[4];  // +0x18..+0x27
        unsigned int m_uOpcode;   // +0x28
        unsigned int m_pad2c[3];  // +0x2c..+0x37
    };

    class CTErrors
    {
    public:
        long __cdecl Error(D3DXTOKEN *pToken, unsigned int uCode, const char *szFormat, ...);
    };

    class CAssembler
    {
    protected:
        unsigned long DecodeMask(D3DXTOKEN *pToken);
        unsigned long DecodeSwizzle(D3DXTOKEN *pToken);

        CTErrors *m_pErrors;        // +0x00
        unsigned int m_pad04[0x12]; // +0x04..+0x4b
        int m_bError;               // +0x4c
    };

    unsigned long CAssembler::DecodeMask(D3DXTOKEN *pToken)
    {
        unsigned long dwMask = 0;
        const char *sz = pToken->m_szName;
        if (!sz || !*sz)
            return 0xf0000;

        unsigned int uPrev;
        for (const char *p = sz; *p; p++)
        {
            unsigned int uComp;
            switch (*p)
            {
            case 'r':
            case 'x':
                uComp = 0;
                dwMask |= 0x10000;
                break;
            case 'g':
            case 'y':
                uComp = 1;
                dwMask |= 0x20000;
                break;
            case 'b':
            case 'z':
                uComp = 2;
                dwMask |= 0x40000;
                break;
            case 'a':
            case 'w':
                uComp = 3;
                dwMask |= 0x80000;
                break;
            default:
                goto err;
            }
            if (p != sz && uComp <= uPrev)
                goto err;
            uPrev = uComp;
        }
        return dwMask;

    err:
        m_pErrors->Error(pToken, 0x7d3, "invalid mask '%s'", sz);
        m_bError = 1;
        return 0;
    }

    unsigned long CAssembler::DecodeSwizzle(D3DXTOKEN *pToken)
    {
        unsigned long dwSwiz = 0;
        unsigned int uComp = 0;
        const char *sz = pToken->m_szName;
        const char *p = sz;

        if (!sz || !*sz)
            return 0xe40000;

        for (unsigned int uShift = 16; uShift < 24; uShift += 2)
        {
            if (*p)
            {
                switch (*p)
                {
                case 'r':
                case 'x':
                    uComp = 0;
                    break;
                case 'g':
                case 'y':
                    uComp = 1;
                    break;
                case 'b':
                case 'z':
                    uComp = 2;
                    break;
                case 'a':
                case 'w':
                    uComp = 3;
                    break;
                default:
                    goto err;
                }
                p++;
            }
            dwSwiz |= uComp << uShift;
        }
        if (*p)
        {
        err:
            m_pErrors->Error(pToken, 0x7d4, "invalid swizzle '%s'", sz);
            m_bError = 1;
            return 0;
        }
        return dwSwiz;
    }
}

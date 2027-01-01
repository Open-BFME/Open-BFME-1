// cl: /O1 /MD /GX- /Ob0
#include <string.h>

#pragma intrinsic(memcpy)
#pragma intrinsic(strcmp)

struct ID3DXBuffer
{
    virtual long __stdcall QueryInterface(const void *, void **) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual void *__stdcall GetBufferPointer() = 0;
    virtual unsigned long __stdcall GetBufferSize() = 0;
};

namespace D3DXCore
{
    class CBuffer : public ID3DXBuffer
    {
    public:
        static long __stdcall Create(unsigned long dwSize, CBuffer **ppBuffer);
    };
}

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
        long __cdecl Warning(D3DXTOKEN *pToken, unsigned int uCode, const char *szFormat, ...);
        long SyntaxError(unsigned int uCode, D3DXTOKEN *pToken);
    };

    class IValidator
    {
    public:
        virtual long __stdcall QueryInterface(const void *, void **) = 0;
        virtual unsigned long __stdcall AddRef() = 0;
        virtual unsigned long __stdcall Release() = 0;
        virtual long __stdcall Reserved0() = 0;
        virtual long __stdcall Validate(const char *szText, unsigned int uLen, unsigned long *pCode, unsigned int uCount) = 0;
    };

    class CPreProcessor
    {
    public:
        virtual ~CPreProcessor();
        long GetToken(D3DXTOKEN *pToken);
    };

    class CAssembler
    {
    protected:
        static long __stdcall ValidationError(const char *szFile, unsigned int uLine, unsigned long uType, unsigned int uCode, const char *szMsg, void *pContext);
        long Validate(D3DXTOKEN *pToken);
        long GetShaderCode(ID3DXBuffer **ppBuf);
        long Assure(unsigned int uNeeded);
        int DecodeOpcode(D3DXTOKEN *pToken);
        int Token();

        CTErrors *m_pErrors;        // +0x00
        CPreProcessor *m_pPreProc04;// +0x04
        IValidator *m_pValidator;   // +0x08
        unsigned int m_pad0c;       // +0x0c
        union
        {
            struct
            {
                unsigned char m_pad10[0x20];
                D3DXTOKEN *m_pCurToken; // +0x30
            };
            D3DXTOKEN m_Token;          // +0x10..+0x47
        };
        unsigned int m_pad48;       // +0x48
        int m_bError;               // +0x4c
        int m_bFatal;               // +0x50
        unsigned int m_uSyntaxError;// +0x54
        unsigned long *m_pCode;     // +0x58
        unsigned int m_uCount;      // +0x5c
        unsigned int m_uMax;        // +0x60
        unsigned int m_uValidated;  // +0x64
        unsigned char m_pad68[0x10];
        CPreProcessor *m_pPreProc;  // +0x78
    };

    long CAssembler::Validate(D3DXTOKEN *pToken)
    {
        if (m_pValidator && m_uValidated < m_uCount)
        {
            m_pCurToken = pToken;
            long hr = m_pValidator->Validate(pToken->m_szText, pToken->m_uLen, m_pCode + m_uValidated, m_uCount - m_uValidated);
            if (hr < 0)
            {
                m_bError = 1;
                m_bFatal = 1;
            }
            m_uValidated = m_uCount;
            return hr;
        }
        return 0;
    }

    long CAssembler::GetShaderCode(ID3DXBuffer **ppBuf)
    {
        D3DXCore::CBuffer *pBuf;
        long hr = D3DXCore::CBuffer::Create(m_uCount * 4, &pBuf);
        if (hr < 0)
            return hr;
        memcpy(pBuf->GetBufferPointer(), m_pCode, pBuf->GetBufferSize());
        *ppBuf = pBuf;
        return 0;
    }

    long __stdcall CAssembler::ValidationError(const char *szFile, unsigned int uLine, unsigned long uType, unsigned int uCode, const char *szMsg, void *pContext)
    {
        CAssembler *pThis = reinterpret_cast<CAssembler *>(pContext);
        switch (uType & 0xffff)
        {
        case 1:
        case 5:
            pThis->m_pErrors->Warning(pThis->m_pCurToken, uCode + 5000, "%s", szMsg);
            break;
        case 2:
        case 6:
            pThis->m_pErrors->Error(pThis->m_pCurToken, uCode + 5000, "%s", szMsg);
            pThis->m_bError = 1;
            break;
        }
        return 0;
    }

    long CAssembler::Assure(unsigned int uNeeded)
    {
        if (m_uCount + uNeeded > m_uMax)
        {
            unsigned int uNewMax = m_uMax ? m_uMax : 0x100;
            while (m_uCount + uNeeded > uNewMax)
                uNewMax *= 2;
            unsigned long *pNew = new unsigned long[uNewMax];
            if (!pNew)
                return 0x8007000e;
            memcpy(pNew, m_pCode, m_uCount * 4);
            delete m_pCode;
            m_pCode = pNew;
            m_uMax = uNewMax;
        }
        return 0;
    }

    int CAssembler::Token()
    {
        for (;;)
        {
            if (m_pPreProc04->GetToken(&m_Token) < 0)
            {
                m_bError = 1;
                m_bFatal = 1;
                return -1;
            }
            switch (m_Token.m_Type)
            {
            case 12:
                continue;
            case 13:
                return -1;
            case 10:
            case 0:
                return 0x110;
            case 9:
                if (!strcmp(m_Token.m_szName, "entrypoint"))
                    return 0x101;
                if (!strcmp(m_Token.m_szName, "true"))
                    return 0x111;
                if (!strcmp(m_Token.m_szName, "false"))
                    return 0x112;
                if (m_Token.m_uOpcode != (unsigned int)-1)
                    return DecodeOpcode(&m_Token);
                return 0x10d;
            case 1:
                if (reinterpret_cast<const char *>(&m_Token.m_szName)[1] == 0)
                    return reinterpret_cast<const char *>(&m_Token.m_szName)[0];
                return 0x110;
            case 2:
            case 3:
            case 4:
                return 0x10e;
            case 5:
            case 6:
            case 7:
            case 8:
                return 0x10f;
            default:
                return 0x110;
            }
        }
    }
}

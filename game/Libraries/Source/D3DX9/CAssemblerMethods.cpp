// cl: /O1 /MD /GX- /Ob0
#include <string.h>

#pragma intrinsic(memcpy)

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
        unsigned int m_pad00[4];
        const char *m_szText; // +0x10
        unsigned int m_uLen;  // +0x14
    };

    class CTErrors
    {
    public:
        long __cdecl Error(D3DXTOKEN *pToken, unsigned int uCode, const char *szFormat, ...);
        long __cdecl Warning(D3DXTOKEN *pToken, unsigned int uCode, const char *szFormat, ...);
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
    };

    class CAssembler
    {
    protected:
        static long __stdcall ValidationError(const char *szFile, unsigned int uLine, unsigned long uType, unsigned int uCode, const char *szMsg, void *pContext);
        long Validate(D3DXTOKEN *pToken);
        long GetShaderCode(ID3DXBuffer **ppBuf);
        long Assure(unsigned int uNeeded);

        CTErrors *m_pErrors;        // +0x00
        unsigned int m_pad04;       // +0x04
        IValidator *m_pValidator;   // +0x08
        unsigned char m_pad0c[0x24];
        D3DXTOKEN *m_pCurToken;     // +0x30
        unsigned char m_pad34[0x18];
        int m_bError;               // +0x4c
        int m_bFatal;               // +0x50
        unsigned int m_pad54;       // +0x54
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
}

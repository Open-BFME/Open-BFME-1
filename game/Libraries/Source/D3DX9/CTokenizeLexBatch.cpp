// cl: /O1 /MD /GX-
// Reconstructed from d3dx9.lib (Summer 2003) D3DXShader::CTokenize::{Initialize,LexIntegerSuffix,LexOctal}.

#include <string.h>

#pragma intrinsic(strlen)

extern "C" {
    int __cdecl tolower(int);
}

namespace D3DXCore
{
    class CAlloc;
}

namespace D3DXShader
{
    struct D3DXTOKEN
    {
        unsigned int m_uType;
        unsigned int m_pad[7];
    };

    class CTErrors
    {
    public:
        long __cdecl Error(D3DXTOKEN *pTok, unsigned int uFlags, const char *pszFormat, ...);
    private:
        unsigned int m_pad[0x0B];
    };

    class CTokenize
    {
    public:
        long Initialize(const void *pData, unsigned int uSize, const char *pszSourceName, unsigned int uLine, D3DXCore::CAlloc *pAlloc, CTErrors *pErrors);

    protected:
        unsigned int LexIntegerSuffix(const char *pCur, D3DXTOKEN *pTok);
        unsigned int LexOctal(const char *pCur, unsigned int *pVal);

    private:
        const char *m_pCur;         // +0x00
        const char *m_pEnd;         // +0x04
        D3DXTOKEN m_token;          // +0x08..0x27
        unsigned int m_pad28;       // +0x28
        D3DXCore::CAlloc *m_pAlloc; // +0x2C
        CTErrors *m_pErrors;        // +0x30
    };

    long CTokenize::Initialize(const void *pData, unsigned int uSize, const char *pszSourceName, unsigned int uLine, D3DXCore::CAlloc *pAlloc, CTErrors *pErrors)
    {
        if (!pAlloc || !pErrors)
            return (long)0x80004005L;

        if (uSize == (unsigned int)-1)
            uSize = pData ? (unsigned int)strlen((const char *)pData) : 0;

        if (!pData && uSize != 0)
            return (long)0x80004005L;

        m_pCur = (const char *)pData;
        m_pEnd = (const char *)pData + uSize;
        m_token.m_pad[3] = (unsigned int)pszSourceName;
        m_token.m_pad[4] = uLine;
        m_pAlloc = pAlloc;
        m_pErrors = pErrors;
        return 0;
    }

    unsigned int CTokenize::LexIntegerSuffix(const char *pCur, D3DXTOKEN *pTok)
    {
        int bLong = 0;
        const char *pNext = pCur;
        int bUnsigned = 0;

        while (pNext < m_pEnd)
        {
            if (!bUnsigned && tolower(*pNext) == 'u')
            {
                bUnsigned = 1;
            }
            else if (!bLong && tolower(*pNext) == 'l')
            {
                bLong = 1;
            }
            else
                break;
            pNext++;
        }

        if (pTok)
        {
            if (bUnsigned)
                pTok->m_uType = 4;
            else if (bLong)
                pTok->m_uType = 3;
        }
        return (unsigned int)(pNext - pCur);
    }

    unsigned int CTokenize::LexOctal(const char *pCur, unsigned int *pVal)
    {
        if (pCur < m_pEnd && *pCur == '0')
        {
            unsigned int uVal = 0;
            int bOverflow = 0;
            const char *pNext = pCur + 1;

            while (pNext < m_pEnd)
            {
                char ch = *pNext;
                if (ch < '0' || ch > '7')
                    break;
                if (uVal & 0xe0000000)
                    bOverflow = 1;
                uVal = (uVal << 3) + (unsigned int)(ch - '0');
                pNext++;
            }

            if (pVal)
                *pVal = uVal;

            if (bOverflow)
                m_pErrors->Error(&m_token, 0x3eb, "octal value truncated to 32bits");
            return (unsigned int)(pNext - pCur);
        }
        return 0;
    }
}

// cl: /O1 /MD
// Reconstructed from d3dx9.lib (Summer 2003) CProgram methods.
#include <stdarg.h>

extern "C" int _vsnprintf(char *buffer, size_t count, const char *format, va_list argptr);

namespace D3DXShader
{
    struct D3DXTOKEN
    {
        unsigned int m_pad00[4];
    };

    class CTErrors
    {
    public:
        long __cdecl Error(D3DXTOKEN* pToken, unsigned int uCode, const char* szFormat, ...);
    };

    class CNode
    {
    public:
        unsigned char m_pad00[0x04];
        unsigned int m_type;            // +0x04
        unsigned char m_pad08[0x0c];
        CNode* m_p14;                   // +0x14
        unsigned char m_pad18[0x18];
        D3DXTOKEN m_token;              // +0x30
    };

    class CBaseProgram
    {
    public:
    };

    class CInstruction
    {
    public:
        unsigned int m_uOp;             // +0x00
        unsigned int m_uNumDst;         // +0x04
        unsigned int* m_pDst;           // +0x08
        unsigned int m_uNumSrc;         // +0x0c
        unsigned int* m_pSrc;           // +0x10
    };

    class CArgument
    {
    public:
        unsigned char m_pad00[0x04];
        unsigned int m_uSym;            // +0x04
        unsigned int m_uNext;           // +0x08
        unsigned int m_u0c;             // +0x0c
        unsigned int m_u10;             // +0x10
        unsigned int m_uNext2;          // +0x14
        unsigned char m_pad18[0x18];
        unsigned int m_uRemap;          // +0x30
        unsigned char m_pad34[0x04];
        unsigned int m_uOrigin;         // +0x38
        unsigned char m_pad3c[0x08];
        unsigned int m_uWritePos;       // +0x44
        unsigned int m_u48;             // +0x48
        unsigned int m_u4c;             // +0x4c
        unsigned int m_uFirst;          // +0x50
        unsigned int m_uLast;           // +0x54
        unsigned int m_uCount;          // +0x58
    };

    class CProgram : public CBaseProgram
    {
    public:
        virtual ~CProgram();
        virtual long Vfn04();
        virtual long Vfn08();
        virtual long Vfn0C();
        virtual long Vfn10();
        virtual long Vfn14();
        virtual long Vfn18();

        unsigned char m_pad04[0x04];
        unsigned int m_uNumArgs;        // +0x08
        unsigned int m_uNumInsts;       // +0x0c
        unsigned char m_pad10[0x04];
        CArgument** m_ppArgs;           // +0x14
        CInstruction** m_ppInsts;       // +0x18
        unsigned char m_pad1c[0xa0];
        CTErrors* m_pErrors;            // +0xbc
        unsigned char m_padc0[0x0c];
        int m_bError;                   // +0xcc

    protected:
        long __cdecl Error(CNode* pNode, unsigned int uCode, const char* szFormat, ...);
        long RemapArguments();

    private:
        long ReadWriteInfo_CommitOrigin();
    };

    long __cdecl CProgram::Error(CNode* pNode, unsigned int uCode, const char* szFormat, ...)
    {
        char szBuf[256];
        va_list ap;
        va_start(ap, szFormat);
        _vsnprintf(szBuf, sizeof(szBuf), szFormat, ap);
        va_end(ap);
        szBuf[sizeof(szBuf) - 1] = 0;
        D3DXTOKEN* pTok = 0;
        if (pNode)
        {
            switch (pNode->m_type)
            {
            case 3:
                pTok = (D3DXTOKEN*)((unsigned char*)pNode + 0x10);
                break;
            case 6:
                pTok = (D3DXTOKEN*)((unsigned char*)pNode->m_p14 + 0x10);
                break;
            case 13:
                pTok = &pNode->m_token;
                break;
            }
        }
        m_pErrors->Error(pTok, uCode, "%s", szBuf);
        m_bError = 1;
        return 0;
    }

    long CProgram::ReadWriteInfo_CommitOrigin()
    {
        int bChanged = 0;
        for (unsigned int i = 0; i < m_uNumArgs; ++i)
        {
            CArgument* pArg = m_ppArgs[i];
            if (pArg->m_uOrigin != (unsigned int)-1)
            {
                CArgument* pOrigin = m_ppArgs[pArg->m_uOrigin];
                pArg->m_uSym = pOrigin->m_uSym;
                pArg->m_uNext = pOrigin->m_uNext;
                pArg->m_u0c = pOrigin->m_u0c;
                pArg->m_u10 = pOrigin->m_u10;
                pArg->m_uWritePos = pOrigin->m_uWritePos;
                pArg->m_u48 = pOrigin->m_u48;
                pArg->m_u4c = pOrigin->m_u4c;
                if (pOrigin->m_uFirst == (unsigned int)-1)
                {
                    pOrigin->m_uFirst = pArg->m_uFirst;
                    pOrigin->m_uLast = pArg->m_uLast;
                    pOrigin->m_uCount = pArg->m_uCount;
                }
                else
                {
                    pOrigin->m_uFirst = pArg->m_uFirst = (pOrigin->m_uFirst < pArg->m_uFirst) ? pOrigin->m_uFirst : pArg->m_uFirst;
                    pOrigin->m_uLast = pArg->m_uLast = (pOrigin->m_uLast > pArg->m_uLast) ? pOrigin->m_uLast : pArg->m_uLast;
                    pOrigin->m_uCount += pArg->m_uCount;
                }
                bChanged = 1;
            }
        }
        if (bChanged)
        {
            for (unsigned int i = 0; i < m_uNumArgs; ++i)
            {
                CArgument* pArg = m_ppArgs[i];
                if (pArg->m_uOrigin != (unsigned int)-1)
                {
                    pArg->m_uFirst = m_ppArgs[pArg->m_uOrigin]->m_uFirst;
                }
            }
        }
        return 0;
    }

    long CProgram::RemapArguments()
    {
        for (unsigned int i = 0; i < m_uNumArgs; ++i)
        {
            CArgument* pArg = m_ppArgs[i];
            pArg->m_uNext = (pArg->m_uNext != (unsigned int)-1) ? m_ppArgs[pArg->m_uNext]->m_uRemap : (unsigned int)-1;
            pArg->m_uNext2 = (pArg->m_uNext2 != (unsigned int)-1) ? m_ppArgs[pArg->m_uNext2]->m_uRemap : (unsigned int)-1;
            pArg->m_uOrigin = (pArg->m_uOrigin != (unsigned int)-1) ? m_ppArgs[pArg->m_uOrigin]->m_uRemap : (unsigned int)-1;
        }
        for (unsigned int i = 0; i < m_uNumInsts; ++i)
        {
            CInstruction* pInst = m_ppInsts[i];
            if (pInst->m_uOp != 0)
            {
                for (unsigned int j = 0; j < pInst->m_uNumDst; ++j)
                {
                    pInst->m_pDst[j] = (pInst->m_pDst[j] != (unsigned int)-1) ? m_ppArgs[pInst->m_pDst[j]]->m_uRemap : (unsigned int)-1;
                }
                for (unsigned int j = 0; j < pInst->m_uNumSrc; ++j)
                {
                    pInst->m_pSrc[j] = (pInst->m_pSrc[j] != (unsigned int)-1) ? m_ppArgs[pInst->m_pSrc[j]]->m_uRemap : (unsigned int)-1;
                }
            }
        }
        return 0;
    }
}

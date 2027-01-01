// cl: /O1 /MD
// Reconstructed from d3dx9.lib (Summer 2003) CPSLegacyProgram methods.

#include <string.h>

#pragma intrinsic(memset)

struct ID3DXBuffer;

namespace D3DXShader
{
    class CArgument
    {
    public:
        unsigned char m_pad00[0x68];
        unsigned int m_dwFlags;  // +0x68
    };

    class CInstruction
    {
    public:
        unsigned char m_pad00[0x0c];
        unsigned int m_f0c;          // +0x0c
        unsigned int m_f10;          // +0x10
        unsigned int m_uNumParents;  // +0x14
        unsigned int *m_pParents;    // +0x18
        unsigned char m_pad1c[0x0c];
        unsigned int m_uPhase;       // +0x28
        unsigned char m_pad2c[0x0c];
        unsigned int m_nOrigin;      // +0x38
    };

    class CProgram
    {
    };

    class CShaderProgram : public CProgram
    {
    public:
        CShaderProgram();
        virtual long GenerateCode(ID3DXBuffer **ppBuf, CProgram *pProg);

        unsigned char m_pad04[0x04];
        unsigned int m_uCount;       // +0x08
        unsigned char m_pad0c[0x08];
        CInstruction **m_ppInsts14;  // +0x14
        CInstruction **m_ppInsts18;  // +0x18
        unsigned char m_pad1c[0x0c];
        unsigned int m_uNumInputs;   // +0x28
        unsigned char m_pad2c[0x10];
        unsigned int m_uNumTex;      // +0x3c
        unsigned char m_pad40[0x170];
        unsigned int m_arr1b0[8];    // +0x1b0
        unsigned int m_u1d0;         // +0x1d0
        unsigned int m_u1d4;         // +0x1d4
        unsigned int m_u1d8;         // +0x1d8
        unsigned int m_u1dc;         // +0x1dc
        unsigned int m_pad1e0;       // +0x1e0
        void *m_p1e4;                // +0x1e4
        void *m_p1e8;                // +0x1e8
        unsigned char m_pad1ec[0x80];
    };

    class CPSLegacyProgram : public CShaderProgram
    {
    public:
        CPSLegacyProgram();
        virtual long GenerateCode(ID3DXBuffer **ppBuf, CProgram *pProg);

    protected:
        virtual long FindInput(CArgument *pArg, unsigned long &uReg, unsigned long &uType);
        virtual long EmitDCL(CArgument *pArg, unsigned long *pReg);
        virtual long FindOutput(CArgument *pArg, unsigned long &uReg, unsigned long &uType, int *pDepth);

        unsigned int m_u26c;         // +0x26c
        unsigned int m_u270;         // +0x270
        unsigned int m_u274;         // +0x274
        unsigned int m_u278;         // +0x278
        unsigned int m_arr27c[16];   // +0x27c
        unsigned char m_pad2bc[0x100];
        unsigned int m_u3bc;         // +0x3bc
        unsigned char m_pad3c0[0x34];
        int m_n3f4;                  // +0x3f4
        unsigned char m_pad3f8[0x08];
        unsigned int m_u400;         // +0x400
    };

    CPSLegacyProgram::CPSLegacyProgram()
    {
        m_n3f4 = -1;
        m_p1e4 = 0;
        m_p1e8 = 0;
        m_u400 = 0;
        m_u26c = 0;
        m_u270 = 0;
        m_u278 = 0;
        m_u274 = 0;
        memset(m_arr27c, 0, sizeof(m_arr27c));
        m_u3bc = 0;
    }

    long CPSLegacyProgram::GenerateCode(ID3DXBuffer **ppBuf, CProgram *pProg)
    {
        memset(m_arr1b0, 0, sizeof(m_arr1b0));
        memset(&m_u1d0, 0, 8);
        m_u1d8 = 0;
        m_u1dc = 0;
        delete m_p1e4;
        delete m_p1e8;
        m_p1e4 = 0;
        m_p1e8 = 0;
        return CShaderProgram::GenerateCode(ppBuf, pProg);
    }

    long CPSLegacyProgram::FindInput(CArgument *pArg, unsigned long &uReg, unsigned long &uType)
    {
        unsigned int dwType = pArg->m_dwFlags & 0xff;
        unsigned int uIndex = (pArg->m_dwFlags >> 8) & 0xff;
        uReg = uIndex;
        if (dwType == 1)
        {
            if (uIndex < m_uNumInputs)
            {
                uType = 1;
                return 0;
            }
        }
        else if (dwType == 3)
        {
            if (uIndex < m_uNumTex)
            {
                uType = 3;
                return 0;
            }
        }
        return 0x80004005;
    }

    long CPSLegacyProgram::EmitDCL(CArgument *pArg, unsigned long *pReg)
    {
        unsigned int dwType = pArg->m_dwFlags & 0xff;
        unsigned int uIndex = (pArg->m_dwFlags >> 8) & 0xff;
        if (dwType == 1)
        {
            if (uIndex >= m_uNumInputs)
                return 0x80004005;
            *pReg = uIndex;
            return 0;
        }
        if (dwType == 3)
        {
            if (uIndex >= m_uNumTex)
                return 0x80004005;
            *pReg = uIndex + 2;
            return 0;
        }
        if (dwType == 5)
        {
            *pReg = 12;
            return 0;
        }
        return 0x80004005;
    }

    long CPSLegacyProgram::FindOutput(CArgument *pArg, unsigned long &uReg, unsigned long &uType, int *pDepth)
    {
        unsigned int dwType = pArg->m_dwFlags & 0xff;
        unsigned int uIndex = (pArg->m_dwFlags >> 8) & 0xff;
        uReg = uIndex;
        if (dwType == 1)
        {
            if (uIndex >= 1)
                return 0x80004005;
            uType = 0;
            if (pDepth)
                *pDepth = 0;
            return 0;
        }
        if (dwType == 2)
        {
            if (uIndex != 0)
                return 0x80004005;
            uType = 9;
            if (pDepth)
                *pDepth = 1;
            return 0;
        }
        return 0x80004005;
    }
}

// cl: /O1 /MD /GX- /Ob0
// Reconstructed from d3dx9.lib (Summer 2003) CPSProgram::FindObjectDims.

namespace D3DXShader
{
    class CNode;

    class CArgument
    {
    public:
        unsigned char m_pad00[0x10];    // +0x00
        unsigned int m_uComponent;      // +0x10
        unsigned char m_pad14[0x28];    // +0x14
        unsigned int m_uDim;            // +0x3C
    };

    class CInstruction
    {
    public:
        unsigned int m_uOp;             // +0x00
        unsigned int m_uNumDst;         // +0x04
        unsigned int* m_pDst;           // +0x08
        unsigned int m_uNumSrc;         // +0x0C
        unsigned int* m_pSrc;           // +0x10
        unsigned char m_pad14[0x60];    // +0x14..+0x73
    };

    class CBaseProgram
    {
    public:
        virtual ~CBaseProgram();

    protected:
        unsigned char m_pad04[0x08];    // +0x04
        unsigned int m_uNumInsts;       // +0x0C
        unsigned char m_pad10[0x04];    // +0x10
        CArgument** m_ppArgs;           // +0x14
        CInstruction** m_ppInsts;       // +0x18
        unsigned char m_pad1C[0xC0];    // +0x1C
    };

    class CProgram : public CBaseProgram
    {
    public:
        virtual ~CProgram();

    protected:
        long Error(CNode* pNode, unsigned int uCode, const char* szFormat, ...);

        unsigned int m_uCurInstIdx;     // +0xDC
        CInstruction* m_pCurInst;       // +0xE0
        unsigned char m_padE4[0xF4];    // +0xE4
    };

    class CShaderProgram : public CProgram
    {
    public:
        virtual ~CShaderProgram();
    };

    class CPSProgram : public CShaderProgram
    {
    public:
        virtual ~CPSProgram();

    protected:
        virtual long FindObjectDims();
    };

    long CPSProgram::FindObjectDims()
    {
        int bMismatch = 0;

        for (unsigned int i = 0; i < m_uNumInsts; ++i)
        {
            m_uCurInstIdx = i;
            m_pCurInst = m_ppInsts[i];
            CArgument* pArg = m_ppArgs[m_pCurInst->m_pDst[0]];
            unsigned int uOp = m_pCurInst->m_uOp & 0xFFF00000;

            if (uOp == 0x60400000 || uOp == 0x60600000 || uOp == 0x60700000 ||
                uOp == 0x60000000 || uOp == 0x60200000 || uOp == 0x60300000)
            {
                if (pArg->m_uDim & 0x600000)
                    bMismatch = 1;
                pArg->m_uDim = 0x100000;
            }
            else if (uOp == 0x60800000 || uOp == 0x60A00000 || uOp == 0x60B00000)
            {
                if (pArg->m_uDim & 0x500000)
                    bMismatch = 1;
                pArg->m_uDim = 0x200000;
            }
            else if (uOp == 0x60C00000 || uOp == 0x60E00000 || uOp == 0x60F00000)
            {
                if (pArg->m_uDim & 0x300000)
                    bMismatch = 1;
                pArg->m_uDim = 0x400000;
            }
        }

        if (bMismatch)
        {
            Error(0, 0x11BB, "sampler mismatch: sampler used inconsistently");
            return 0x80004005;
        }
        return 0;
    }
}

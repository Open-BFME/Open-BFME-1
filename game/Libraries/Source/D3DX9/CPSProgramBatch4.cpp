// cl: /O1 /MD /GX- /Ob0
// Reconstructed from d3dx9.lib (Summer 2003) CPSProgram PSEmitMax/PSEmitMin.

namespace D3DXShader
{
    struct SArgInfo
    {
        unsigned long m_dwFlags;        // +0x00
        unsigned int m_uPool;           // +0x04
        unsigned int m_uParent;         // +0x08
        unsigned int m_uReg;            // +0x0C
        unsigned int m_uComp;           // +0x10
    };

    struct SInstruction
    {
        unsigned long m_dwOp;           // +0x00
        unsigned int m_uSrcCount;       // +0x04
        unsigned int* m_pSrc;           // +0x08
        unsigned int m_uCount;          // +0x0C
        unsigned int* m_pDst;           // +0x10
    };

    class CBaseProgram
    {
    public:
        virtual ~CBaseProgram();

    protected:
        unsigned char m_pad04[0x10];    // +0x04
        SArgInfo** m_ppArgs;            // +0x14
        unsigned char m_pad18[0xC4];    // +0x18
        unsigned int m_uTempArg;        // +0xDC
        SInstruction* m_pInst;          // +0xE0
        unsigned char m_padE4[0x08];    // +0xE4
    };

    class CProgram : public CBaseProgram
    {
    public:
        virtual ~CProgram();
    };

    class CShaderProgram : public CProgram
    {
    public:
        virtual ~CShaderProgram();

    protected:
        virtual long Vfn04();
        virtual long Vfn08();
        virtual long Vfn0C();
        virtual long Vfn10();
        virtual long Vfn14();
        virtual long Vfn18();
        virtual long Vfn1C();
        virtual long Vfn20();
        virtual long Vfn24();
        virtual long Vfn28();
        virtual long Vfn2C();
        virtual long Vfn30();
        virtual long Vfn34();
        virtual long Vfn38();
        virtual long Vfn3C();
        virtual long Vfn40();
        virtual long Vfn44();
        virtual long Vfn48();
        virtual long Vfn4C();
        virtual long Vfn50();
        virtual long Vfn54();
        virtual long Vfn58();
        virtual long Vfn5C();
        virtual long Vfn60();
        virtual long Vfn64();
        virtual long Vfn68();
        virtual long Vfn6C(unsigned int uPool, unsigned int* pDst, unsigned int uCount, unsigned int a, unsigned int b);

        long EmitInstComplex(unsigned long dwOp, unsigned int* pDst, unsigned int uDstCount,
                             unsigned int* pSrc0, unsigned int* pSrc1, unsigned int* pSrc2,
                             unsigned int uSrcCount, unsigned long a, unsigned long b, unsigned long c);
    };

    class CPSProgram : public CShaderProgram
    {
    public:
        virtual ~CPSProgram();

    protected:
        long PSEmitMax();
        long PSEmitMin();
    };

    long CPSProgram::PSEmitMax()
    {
        unsigned int uCount = m_pInst->m_dwOp & 0xFFFFF;
        unsigned int uDstCount = m_pInst->m_uCount;
        unsigned int* pDst = m_pInst->m_pDst;
        unsigned int* pSrc0 = m_pInst->m_pSrc;
        unsigned int* pSrc1 = pSrc0 + uCount;

        SArgInfo* pDstArg = m_ppArgs[pDst[0]];
        SArgInfo* pSrc0Arg = m_ppArgs[pSrc0[0]];
        SArgInfo* pSrc1Arg = m_ppArgs[pSrc1[0]];

        if ((pDstArg->m_uPool == pSrc0Arg->m_uPool && pDstArg->m_uReg == pSrc0Arg->m_uReg) ||
            (pDstArg->m_uPool == pSrc1Arg->m_uPool && pDstArg->m_uReg == pSrc1Arg->m_uReg))
        {
            unsigned int uTmp[4];
            unsigned int uTmpDst[4];

            long hr = Vfn6C(m_uTempArg, uTmp, 4, 0, 0);
            if (hr < 0)
                return hr;

            for (unsigned int i = 0; i < uDstCount; ++i)
                uTmpDst[i] = uTmp[m_ppArgs[pDst[i]]->m_uComp];

            EmitInstComplex(2, uTmpDst, uDstCount, pSrc0, pSrc1, 0, uCount, 0, 0x01000000, 0);
            return EmitInstComplex(0x58, pDst, uDstCount, uTmpDst, pSrc0, pSrc1, uCount, 0, 0, 0);
        }

        return EmitInstComplex(0x0B, pDst, uDstCount, pSrc0, pSrc1, 0, uCount, 0, 0, 0);
    }

    long CPSProgram::PSEmitMin()
    {
        unsigned int uCount = m_pInst->m_dwOp & 0xFFFFF;
        unsigned int uDstCount = m_pInst->m_uCount;
        unsigned int* pDst = m_pInst->m_pDst;
        unsigned int* pSrc0 = m_pInst->m_pSrc;
        unsigned int* pSrc1 = pSrc0 + uCount;

        SArgInfo* pDstArg = m_ppArgs[pDst[0]];
        SArgInfo* pSrc0Arg = m_ppArgs[pSrc0[0]];
        SArgInfo* pSrc1Arg = m_ppArgs[pSrc1[0]];

        if ((pDstArg->m_uPool == pSrc0Arg->m_uPool && pDstArg->m_uReg == pSrc0Arg->m_uReg) ||
            (pDstArg->m_uPool == pSrc1Arg->m_uPool && pDstArg->m_uReg == pSrc1Arg->m_uReg))
        {
            unsigned int uTmp[4];
            unsigned int uTmpDst[4];

            long hr = Vfn6C(m_uTempArg, uTmp, 4, 0, 0);
            if (hr < 0)
                return hr;

            for (unsigned int i = 0; i < uDstCount; ++i)
                uTmpDst[i] = uTmp[m_ppArgs[pDst[i]]->m_uComp];

            EmitInstComplex(2, uTmpDst, uDstCount, pSrc0, pSrc1, 0, uCount, 0, 0x01000000, 0);
            return EmitInstComplex(0x58, pDst, uDstCount, uTmpDst, pSrc1, pSrc0, uCount, 0, 0, 0);
        }

        return EmitInstComplex(0x0A, pDst, uDstCount, pSrc0, pSrc1, 0, uCount, 0, 0, 0);
    }
}

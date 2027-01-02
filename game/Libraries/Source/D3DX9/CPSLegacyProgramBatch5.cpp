// cl: /O1 /MD /GX-
// Reconstructed from d3dx9.lib (Summer 2003) CPSLegacyProgram::{EmitTEXLDPT,EmitTEXLDPR}.

namespace D3DXShader
{
    class CArgument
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

    class CProgram
    {
    public:
        virtual ~CProgram();

    protected:
        unsigned char m_pad04[0x08];    // +0x04
        unsigned int m_uNumInsts;       // +0x0c
        unsigned char m_pad10[0x04];    // +0x10
        CArgument** m_ppArgs;           // +0x14
        CInstruction** m_ppInsts;       // +0x18
        unsigned char m_pad1c[0xc4];    // +0x1c
        CInstruction* m_pCurInst;       // +0xe0
        unsigned char m_pade4[0xf4];    // +0xe4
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
        virtual long Vfn50(unsigned int a, unsigned int b, unsigned int c);
        virtual long Vfn54(unsigned int a, unsigned int b, unsigned int c);
        virtual long Vfn58(CArgument* pArg, unsigned int* pOut, unsigned int a, unsigned int b);
        virtual long Vfn5C();
        virtual long Vfn60(CArgument* pArg, unsigned int* pIn, unsigned int* pOut);
        virtual long Vfn64(unsigned int* pArgs, unsigned int uCount, unsigned int uMask, unsigned int* pOut);

        long EmitInst(unsigned long dwOp);
        long ValidateInst();
    };

    class CPSLegacyProgram : public CShaderProgram
    {
    public:
        virtual ~CPSLegacyProgram();

    protected:
        long EmitTEXLDPT();
        long EmitTEXLDPR();
    };

    long CPSLegacyProgram::EmitTEXLDPT()
    {
        long hr;
        unsigned int uNumDst = m_pCurInst->m_uOp & 0xfffff;
        if ((hr = EmitInst(0x42)) < 0)
            return hr;
        unsigned int uDst;
        if ((hr = Vfn58(m_ppArgs[m_pCurInst->m_pSrc[0]], &uDst, 0, 0)) < 0)
            return hr;
        if ((hr = Vfn50(uDst, 0xf0000, 0)) < 0)
            return hr;
        unsigned int* pArgs = &m_pCurInst->m_pDst[uNumDst];
        unsigned int uSrc;
        if ((hr = Vfn60(m_ppArgs[pArgs[0]], &uDst, &uSrc)) < 0)
            return hr;
        unsigned int uMod;
        if ((hr = Vfn64(pArgs, uNumDst, 0xf0000, &uMod)) < 0)
            return hr;
        if ((hr = Vfn54(uDst, 0xaf40000, uSrc)) < 0)
            return hr;
        if ((hr = Vfn4C()) < 0)
            return hr;
        if ((hr = ValidateInst()) < 0)
            return hr;
        return 0;
    }

    long CPSLegacyProgram::EmitTEXLDPR()
    {
        long hr;
        unsigned int uNumDst = m_pCurInst->m_uOp & 0xfffff;
        if ((hr = EmitInst(0x42)) < 0)
            return hr;
        unsigned int uDst;
        if ((hr = Vfn58(m_ppArgs[m_pCurInst->m_pSrc[0]], &uDst, 0, 0)) < 0)
            return hr;
        if ((hr = Vfn50(uDst, 0xf0000, 0)) < 0)
            return hr;
        unsigned int* pArgs = &m_pCurInst->m_pDst[uNumDst];
        unsigned int uSrc;
        if ((hr = Vfn60(m_ppArgs[pArgs[0]], &uDst, &uSrc)) < 0)
            return hr;
        unsigned int uMod;
        if ((hr = Vfn64(pArgs, uNumDst, 0xf0000, &uMod)) < 0)
            return hr;
        if ((hr = Vfn54(uDst, uMod | 0x9000000, uSrc)) < 0)
            return hr;
        if ((hr = Vfn4C()) < 0)
            return hr;
        if ((hr = ValidateInst()) < 0)
            return hr;
        return 0;
    }
}

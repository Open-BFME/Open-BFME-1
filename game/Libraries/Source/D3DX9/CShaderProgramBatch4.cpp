// cl: /O1 /MD /GX-
// Reconstructed from d3dx9.lib (Summer 2003) CShaderProgram::EmitNEG.

namespace D3DXShader
{
    struct SArgInfo
    {
        unsigned char m_pad00[0x10];
    };

    struct SInstruction
    {
        unsigned long m_dwOp;           // +0x00
        unsigned char m_pad04[0x04];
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
        unsigned char m_pad18[0xC8];    // +0x18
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
        virtual long Vfn50(unsigned int uToken, unsigned int uMask, unsigned int uFlags);
        virtual long Vfn54(unsigned int uToken, unsigned int uSwiz, unsigned int uFlags);
        virtual long Vfn58(SArgInfo* pArg, unsigned int* pToken, unsigned int* pMask, unsigned int* pFlags);
        virtual long Vfn5C(unsigned int* pDst, unsigned int uCount, unsigned int* pWriteMask, unsigned int uMask);
        virtual long Vfn60(SArgInfo* pArg, unsigned int* pToken, unsigned int* pFlags);
        virtual long Vfn64(unsigned int* pSrc, unsigned int uCount, unsigned int uMask, unsigned int* pSwiz);

        long EmitInst(unsigned long dwOp);
        long ValidateInst();
        long EmitNEG();
    };

    long CShaderProgram::EmitNEG()
    {
        long hr;
        if ((hr = EmitInst(1)) < 0)
            return hr;

        unsigned int uToken, uMask, uFlags;
        if ((hr = Vfn58(m_ppArgs[m_pInst->m_pDst[0]], &uToken, &uFlags, &uMask)) < 0)
            return hr;

        unsigned int uWriteMask;
        if ((hr = Vfn5C(m_pInst->m_pDst, m_pInst->m_uCount, &uWriteMask, uMask)) < 0)
            return hr;

        if ((hr = Vfn50(uToken, uWriteMask, uFlags)) < 0)
            return hr;

        unsigned int uSrcFlags;
        if ((hr = Vfn60(m_ppArgs[m_pInst->m_pSrc[0]], &uToken, &uSrcFlags)) < 0)
            return hr;

        unsigned int uSwiz;
        if ((hr = Vfn64(m_pInst->m_pSrc, m_pInst->m_uCount, uWriteMask, &uSwiz)) < 0)
            return hr;

        if ((hr = Vfn54(uToken, uSwiz | 0x01000000, uSrcFlags)) < 0)
            return hr;

        if ((hr = Vfn4C()) < 0)
            return hr;

        if ((hr = ValidateInst()) < 0)
            return hr;

        return 0;
    }
}

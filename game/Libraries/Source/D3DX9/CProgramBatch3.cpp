// cl: /O1 /MD
// Reconstructed from d3dx9.lib (Summer 2003) CProgram methods.

namespace D3DXShader
{
    class CBaseProgram
    {
    public:
    };

    class CSymbol
    {
    public:
        unsigned char m_pad00[0x04];
        unsigned int m_uFlags;          // +0x04
    };

    class CInstruction
    {
    public:
        unsigned char m_pad00[0x14];
        unsigned int m_uNumParents;     // +0x14
        unsigned int *m_pParents;       // +0x18
        unsigned int m_uNumChildren;    // +0x1c
        unsigned int *m_pChildren;      // +0x20
        unsigned char m_pad24[0x08];
        unsigned int m_uPhase;          // +0x2c
    };

    class CArgument
    {
    public:
        unsigned char m_pad00[0x04];
        unsigned int m_uSym;            // +0x04
        unsigned int m_uNext;           // +0x08
        unsigned char m_pad0c[0x08];
        unsigned int m_uNext2;          // +0x14
        unsigned int m_uComp;           // +0x18
        unsigned char m_pad1c[0x04];
        double m_dValue;                // +0x20
        unsigned char m_pad28[0x10];
        unsigned int m_uOrigin;         // +0x38
        unsigned char m_pad3c[0x08];
        unsigned int m_uWritePos;       // +0x44
        unsigned char m_pad48[0x08];
        unsigned int m_uRef;            // +0x50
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

        unsigned char m_pad04[0x10];
        CArgument **m_ppArgs;           // +0x14
        unsigned char m_pad18[0xbc];
        unsigned int m_ud4;             // +0xd4

    protected:
        long Vectorize();
        long VectorizeLeft();
        long VectorizeRight();
        long PropagateSwizzles();
        long CombineInstructions();
        long VectorizeLiterals();
        long ReorderInstructions();
        long SeparatePhases();
        long PropagateMovs();
        long CompactInstructions();
        long CompactArguments();
        long CompactRegisters();
        long SwizzleRegisters();

    private:
        int MutuallyExclusive(unsigned int uArg1, int b1, unsigned int uArg2, int b2);
    };

    int CProgram::MutuallyExclusive(unsigned int uArg1, int b1, unsigned int uArg2, int b2)
    {
        unsigned int uDepth1 = 0;
        unsigned int uDepth2 = 0;
        unsigned int u;
        for (u = uArg1; u != (unsigned int)-1; u = m_ppArgs[u]->m_uNext2)
            uDepth1++;
        for (u = uArg2; u != (unsigned int)-1; u = m_ppArgs[u]->m_uNext2)
            uDepth2++;
        while (uDepth1 > uDepth2)
        {
            b1 = m_ppArgs[uArg1]->m_uComp;
            uArg1 = m_ppArgs[uArg1]->m_uNext2;
            uDepth1--;
        }
        while (uDepth2 > uDepth1)
        {
            b2 = m_ppArgs[uArg2]->m_uComp;
            uArg2 = m_ppArgs[uArg2]->m_uNext2;
            uDepth2--;
        }
        while (uArg1 != uArg2)
        {
            b1 = m_ppArgs[uArg1]->m_uComp;
            b2 = m_ppArgs[uArg2]->m_uComp;
            uArg1 = m_ppArgs[uArg1]->m_uNext2;
            uArg2 = m_ppArgs[uArg2]->m_uNext2;
        }
        return b1 != b2;
    }

    long CProgram::Vectorize()
    {
        long hr;
        if ((hr = VectorizeLeft()) < 0)
            return hr;
        if ((hr = VectorizeRight()) < 0)
            return hr;
        if ((hr = PropagateSwizzles()) < 0)
            return hr;
        if ((hr = CombineInstructions()) < 0)
            return hr;
        if ((hr = Vfn10()) < 0)
            return hr;
        if ((hr = VectorizeLiterals()) < 0)
            return hr;
        m_ud4 = 1;
        if ((hr = ReorderInstructions()) < 0)
            return hr;
        if ((hr = SeparatePhases()) < 0)
            return hr;
        if ((hr = PropagateMovs()) < 0)
            return hr;
        if ((hr = Vfn14()) < 0)
            return hr;
        if ((hr = Vfn18()) < 0)
            return hr;
        if ((hr = CompactInstructions()) < 0)
            return hr;
        if ((hr = CompactArguments()) < 0)
            return hr;
        if ((hr = CompactRegisters()) < 0)
            return hr;
        if ((hr = SwizzleRegisters()) < 0)
            return hr;
        return 0;
    }
}

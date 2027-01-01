// cl: /O1 /MD /GX-
// Reconstructed from d3dx9.lib (Summer 2003) CPSLegacyProgram::{InitZs,InitCaps,Translate}.

namespace D3DXShader
{
    class CArgument
    {
    public:
        unsigned int m_uField00;        // +0x00
        unsigned int m_uField04;        // +0x04
        unsigned int m_uField08;        // +0x08
        unsigned int m_uField0C;        // +0x0c
    };

    class CInstruction
    {
    public:
        unsigned int m_uOp;             // +0x00
        unsigned int m_uNumArgs;        // +0x04
        unsigned int* m_pArgs;          // +0x08
    };

    class CProgram
    {
    public:
        virtual ~CProgram();

    protected:
        long RemoveDeadCode();
        long RemoveDuplicateArguments();
        long CompactInstructions();
        long CompactArguments();

        unsigned char m_pad04[0x08];    // +0x04
        unsigned int m_uNumInsts;       // +0x0c
        unsigned char m_pad10[0x04];    // +0x10
        CArgument** m_ppArgs;           // +0x14
        CInstruction** m_ppInsts;       // +0x18
        unsigned char m_pad1c[0x0c];    // +0x1c
        unsigned int m_uField28;        // +0x28
        unsigned int m_uField2c;        // +0x2c
        unsigned int m_uField30;        // +0x30
        unsigned int m_uField34;        // +0x34
        unsigned int m_uField38;        // +0x38
        unsigned int m_uField3c;        // +0x3c
        unsigned int m_uField40;        // +0x40
        unsigned int m_uField44;        // +0x44
        unsigned int m_uField48;        // +0x48
        unsigned int m_uField4c;        // +0x4c
        unsigned int m_uField50;        // +0x50
        unsigned char m_pad54[0x10];    // +0x54
        unsigned int m_uField64;        // +0x64
        unsigned int m_uField68;        // +0x68
        unsigned int m_uField6c;        // +0x6c
        unsigned int m_uField70;        // +0x70
        unsigned char m_pad74[0x14];    // +0x74
        unsigned int m_uField88;        // +0x88
        unsigned char m_pad8c[0x34];    // +0x8c
        unsigned int m_uVersion;        // +0xc0
        unsigned char m_padc4[0x18];    // +0xc4
        unsigned int m_uCurInstIdx;     // +0xdc
        CInstruction* m_pCurInst;       // +0xe0
        unsigned int m_uFieldE4;        // +0xe4
        unsigned int m_uFieldE8;        // +0xe8
        unsigned char m_padEC[0xec];    // +0xec
    };

    class CShaderProgram : public CProgram
    {
    public:
        virtual ~CShaderProgram();

    protected:
        long Reset();
    };

    class CPSLegacyProgram : public CShaderProgram
    {
    public:
        virtual ~CPSLegacyProgram();

    protected:
        virtual long InitCaps();
        virtual long Translate();

        long InitZs();
        long UpPropZ(CInstruction** ppInsts, unsigned int uCount, unsigned int uArg);
        long CleanUpClip();
        long MatchClip();

        unsigned int m_uUpPropCount;            // +0x1d8
        unsigned char m_pad1dc[0x08];           // +0x1dc
        CInstruction** m_ppUpPropInsts;         // +0x1e4
        CInstruction** m_ppZInsts;              // +0x1e8
    };

    long CPSLegacyProgram::InitZs()
    {
        for (unsigned int i = 0; i < m_uField4c; i++)
        {
            CInstruction* pInst = m_ppZInsts[i];
            if (pInst)
            {
                unsigned int uOp = pInst->m_uOp;
                unsigned int uArgIdx = uOp & 0xfffff;
                if ((uOp & 0xfff00000) == 0x60400000 || (uOp & 0xfff00000) == 0x60000000)
                {
                    CArgument* pArg = m_ppArgs[pInst->m_pArgs[uArgIdx]];
                    if (pArg->m_uField04 == m_uField88)
                    {
                        long hr = UpPropZ(m_ppUpPropInsts, m_uUpPropCount, pArg->m_uField0C);
                        if (hr < 0)
                            return hr;
                    }
                }
            }
        }
        return 0;
    }

    long CPSLegacyProgram::InitCaps()
    {
        unsigned int uVersion = m_uVersion;
        m_uFieldE8 = uVersion;
        m_uField28 = 2;
        m_uField2c = 0x18;
        m_uField30 = 0;
        m_uField38 = 8;
        m_uField48 = 1;
        m_uField64 = 0x40;
        m_uField70 |= 4;
        m_uField6c = (m_uField6c & 0xffffffde) | 0x0b38968a;

        if ((uVersion & 0xffff) == 0x104)
        {
            m_uField3c = 6;
            m_uField44 = 8;
            m_uField4c = 6;
            m_uField50 = 0;
            m_uField6c = (m_uField6c & 0xffb8ffdb) | 0x6810;
        }
        else
        {
            unsigned int b101 = ((uVersion & 0xffff) == 0x101) ? 1 : 0;
            m_uField3c = 4;
            m_uField44 = 6;
            m_uField4c = 4;
            m_uField50 = 2;
            m_uField6c = (m_uField6c & 0xfffe97ff) | ((b101 & 1) << 16) | 0x10460014;
        }
        return 0;
    }

    long CPSLegacyProgram::Translate()
    {
        long hr;
        for (unsigned int i = 0; i < m_uNumInsts; i++)
        {
            m_uCurInstIdx = i;
            m_pCurInst = m_ppInsts[i];
            if ((m_pCurInst->m_uOp & 0xfff00000) == 0x11000000)
            {
                hr = CleanUpClip();
                if (hr < 0)
                    return hr;
            }
        }
        Reset();
        for (unsigned int i = 0; i < m_uNumInsts; i++)
        {
            m_uCurInstIdx = i;
            m_pCurInst = m_ppInsts[i];
            if ((m_pCurInst->m_uOp & 0xfff00000) == 0x11000000)
            {
                hr = MatchClip();
                if (hr < 0)
                    return hr;
            }
        }
        Reset();
        if ((hr = RemoveDeadCode()) < 0)
            return hr;
        if ((hr = RemoveDuplicateArguments()) < 0)
            return hr;
        if ((hr = CompactInstructions()) < 0)
            return hr;
        if ((hr = CompactArguments()) < 0)
            return hr;
        Reset();
        return 0;
    }
}

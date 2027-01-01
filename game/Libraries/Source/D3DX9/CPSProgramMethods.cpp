// cl: /O1 /MD
// Reconstructed from d3dx9.lib (Summer 2003) CPSProgram methods.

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
        unsigned int m_uOp;      // +0x00
    };

    class CProgram
    {
    protected:
        long RemoveDeadCode();
        long CompactArguments();
        long CompactInstructions();
    };

    class CShaderProgram : public CProgram
    {
    protected:
        long Emit(unsigned long dwToken);
        long ValidateInst();
        long ConstrainPorts();
        long Reset();

        unsigned char m_pad04[0x08];
        unsigned int m_uCount0c;     // +0x0c
        unsigned char m_pad10[0x08];
        CInstruction **m_ppInsts18;  // +0x18
        unsigned char m_pad1c[0x0c];
        unsigned int m_uNumInputs;   // +0x28
        unsigned char m_pad2c[0x94];
        unsigned long m_dwVersion;   // +0xc0
        unsigned char m_padc4[0x18];
        unsigned int m_uCurInst;     // +0xdc
        CInstruction *m_pCurInst;    // +0xe0
        unsigned char m_pade4[0x54];
        int m_bNoValidate;           // +0x138
    };

    class CPSProgram : public CShaderProgram
    {
    protected:
        virtual long FindInput(CArgument *pArg, unsigned long &uReg, unsigned long &uType);
    };

    long CPSProgram::FindInput(CArgument *pArg, unsigned long &uReg, unsigned long &uType)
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
            if (uIndex < 8)
            {
                uType = 3;
                return 0;
            }
        }
        else if (dwType == 5)
        {
            uType = 0;
            return 0;
        }
        return 0x80004005;
    }
}

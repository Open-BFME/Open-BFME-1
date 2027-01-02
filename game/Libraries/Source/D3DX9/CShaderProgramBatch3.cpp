// cl: /O1 /MD /GX- /Ob0
// Reconstructed from d3dx9.lib (Summer 2003) CShaderProgram::EmitDEFi.

extern "C" {
    void* __cdecl memcpy(void* dst, const void* src, unsigned int count);
    int __cdecl sprintf(char* buf, const char* fmt, ...);
}
#pragma intrinsic(memcpy)

namespace D3DXShader
{
    class CRegisterEntryNode
    {
    public:
        unsigned char m_pad00[0x0C];
        unsigned int m_uCount;          // +0x0C
        unsigned int m_rgData[4];       // +0x10
    };

    class CFragmentRegisterAllocator
    {
    public:
        long AddElement(const char* szName, unsigned int uReg, unsigned int uCount);
        CRegisterEntryNode* GetElement(const char* szName);
        unsigned char m_pad00[0x1C];
    };

    class CBaseProgram
    {
    public:
        virtual ~CBaseProgram();

    protected:
        unsigned char m_pad04[0xE8];    // +0x04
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

        long Emit(unsigned long dwToken);
        long EmitInst(unsigned long dwOp);
        long ValidateInst();
        virtual long EmitDEF(unsigned int uIndex, float* pVal);
        virtual long EmitDEFi(unsigned int uIndex, unsigned int* pVal);

        unsigned char m_padEC[0x4C];    // +0xEC
        unsigned int m_uIsFragment;     // +0x138
        unsigned char m_pad13C[0x30];   // +0x13C
        CFragmentRegisterAllocator m_regAlloc; // +0x16C
        unsigned char m_pad188[0x24];   // +0x188
        unsigned int m_uNumDefI;        // +0x1AC
    };

    long CShaderProgram::EmitDEFi(unsigned int uIndex, unsigned int* pVal)
    {
        if (!m_uIsFragment)
        {
            long hr;
            if ((hr = EmitInst(0x30)) < 0)
                return hr;
            if ((hr = Vfn50((uIndex & 0x7FF) | 0xF0000000, 0xF0000, 0)) < 0)
                return hr;
            if ((hr = Emit(pVal[0])) < 0)
                return hr;
            if ((hr = Emit(pVal[1])) < 0)
                return hr;
            if ((hr = Emit(pVal[2])) < 0)
                return hr;
            if ((hr = Emit(pVal[3])) < 0)
                return hr;
            if ((hr = Vfn4C()) < 0)
                return hr;
            if ((hr = ValidateInst()) < 0)
                return hr;
            return 0;
        }

        char szName[32];
        sprintf(szName, "i_$zz%d", uIndex);
        long hr = m_regAlloc.AddElement(szName, uIndex, 1);
        if (hr < 0)
            return hr;

        CRegisterEntryNode* pNode = m_regAlloc.GetElement(szName);
        pNode->m_uCount = 1;
        memcpy(pNode->m_rgData, pVal, sizeof(pNode->m_rgData));
        ++m_uNumDefI;
        return 0;
    }

    long CShaderProgram::EmitDEF(unsigned int uIndex, float* pVal)
    {
        if (!m_uIsFragment)
        {
            unsigned int uReg;
            if (uIndex < 0x800)
                uReg = (uIndex & 0x7FF) | 0xA0000000;
            else if (uIndex < 0x1000)
                uReg = (uIndex & 0x7FF) | 0xB0000800;
            else if (uIndex < 0x1800)
                uReg = (uIndex & 0x7FF) | 0xC0000800;
            else
                uReg = (uIndex & 0x7FF) | 0xD0000800;

            long hr;
            if ((hr = EmitInst(0x51)) < 0)
                return hr;
            if ((hr = Vfn50(uReg, 0xF0000, 0)) < 0)
                return hr;
            unsigned long* pBits = (unsigned long*)pVal;
            if ((hr = Emit(pBits[0])) < 0)
                return hr;
            if ((hr = Emit(pBits[1])) < 0)
                return hr;
            if ((hr = Emit(pBits[2])) < 0)
                return hr;
            if ((hr = Emit(pBits[3])) < 0)
                return hr;
            if ((hr = Vfn4C()) < 0)
                return hr;
            if ((hr = ValidateInst()) < 0)
                return hr;
            return 0;
        }

        char szName[32];
        sprintf(szName, "c_$zz%d", uIndex);
        long hr = m_regAlloc.AddElement(szName, uIndex, 1);
        if (hr < 0)
            return hr;

        CRegisterEntryNode* pNode = m_regAlloc.GetElement(szName);
        pNode->m_uCount = 1;
        memcpy(pNode->m_rgData, pVal, sizeof(pNode->m_rgData));
        ++m_uNumDefI;
        return 0;
    }
}

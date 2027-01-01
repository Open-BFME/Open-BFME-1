// cl: /O1 /MD
// Reconstructed from d3dx9.lib (Summer 2003) CPSLegacyProgram::Restore.

#include <string.h>

#pragma intrinsic(memcpy)

namespace D3DXShader
{
    class CArgument
    {
    public:
        unsigned char m_pad00[0x38];
        unsigned int m_uOrigin;         // +0x38
    };

    class CInstruction
    {
    public:
        unsigned int m_uOp;             // +0x00
        unsigned int m_uNumArgs;        // +0x04
        unsigned int* m_pArgs;          // +0x08
        unsigned int m_uNumDest;        // +0x0c
        unsigned int* m_pDest;          // +0x10
    };

    class CProgram
    {
    public:
        virtual ~CProgram();
    };

    class CShaderProgram : public CProgram
    {
    public:
        unsigned char m_pad04[0x10];    // +0x04
        CArgument** m_ppArgs;           // +0x14
        CInstruction** m_ppInsts;       // +0x18
        unsigned char m_pad1c[0x1bc];   // +0x1c
    };

    class CPSLegacyProgram : public CShaderProgram
    {
    public:
        unsigned char m_pad1d8[0x94];           // +0x1d8
        CInstruction** m_ppSavedInsts;          // +0x26c
        CArgument** m_ppSavedArgs;              // +0x270
        unsigned int m_uSavedArgCount;          // +0x274
        unsigned int m_uSavedInstCount;         // +0x278

    protected:
        long Restore();
    };

    long CPSLegacyProgram::Restore()
    {
        for (unsigned int i = 0; i < m_uSavedInstCount; i++)
        {
            memcpy(m_ppInsts[i]->m_pArgs, m_ppSavedInsts[i]->m_pArgs, m_ppSavedInsts[i]->m_uNumArgs * sizeof(unsigned int));
            memcpy(m_ppInsts[i]->m_pDest, m_ppSavedInsts[i]->m_pDest, m_ppSavedInsts[i]->m_uNumDest * sizeof(unsigned int));
        }
        for (unsigned int i = 0; i < m_uSavedArgCount; i++)
        {
            m_ppArgs[i]->m_uOrigin = m_ppSavedArgs[i]->m_uOrigin;
        }
        return 0;
    }
}

// cl: /O1 /MD /GX-
// Reconstructed from d3dx9.lib (Summer 2003) CInstruction leaf methods.

#include <string.h>

#pragma intrinsic(memcpy)

namespace D3DXShader
{
    class CInstruction
    {
    public:
        static unsigned int *__stdcall Alloc(unsigned int uCount);

        int IsMacro();
        unsigned int GetOutputs(unsigned int uIndex, unsigned int **ppOutputs);
        long Initialize(CInstruction *pInst);

    protected:
        unsigned int m_uOpcode;         // +0x00
        unsigned int m_uNumInputs;      // +0x04
        unsigned int *m_pInputs;        // +0x08
        unsigned int m_uNumOutputs;     // +0x0c
        unsigned int *m_pOutputs;       // +0x10
        unsigned int m_pad14[4];        // +0x14
        unsigned int m_u24;             // +0x24
        unsigned int m_pad28[2];        // +0x28
        unsigned int m_u30;             // +0x30
        unsigned int m_pad34[2];        // +0x34
        unsigned int m_u3c;             // +0x3c
        unsigned int m_aInputs[8];      // +0x40
        unsigned int m_aOutputs[4];     // +0x60
    };

    int CInstruction::IsMacro()
    {
        switch (m_uOpcode & 0xfff00000)
        {
        case 0xf0100000:
        case 0xf0200000:
        case 0xf0700000:
        case 0xf0800000:
        case 0xf0900000:
        case 0xf0d00000:
        case 0xf0e00000:
        case 0xf0f00000:
            return 1;
        }
        return 0;
    }

    unsigned int CInstruction::GetOutputs(unsigned int uIndex, unsigned int **ppOutputs)
    {
        unsigned int uCount;
        switch (m_uOpcode & 0xfff00000)
        {
        case 0:
            uCount = 0;
            break;
        case 0x50000000:
        case 0x50200000:
        case 0xf0a00000:
            uCount = 1;
            break;
        default:
            if ((m_uOpcode & 0xf0000000) == 0x60000000)
                uCount = 4;
            else
                uCount = m_uOpcode & 0xfffff;
            break;
        }

        unsigned int uOffset = uCount * uIndex;
        if (uOffset + uCount > m_uNumOutputs)
        {
            if (ppOutputs)
                *ppOutputs = 0;
            return 0;
        }
        if (ppOutputs)
            *ppOutputs = m_pOutputs + uOffset;
        return uCount;
    }

    long CInstruction::Initialize(CInstruction *pInst)
    {
        if (!pInst)
            return 0x80004005L;

        m_uOpcode = pInst->m_uOpcode;
        if (pInst->m_uNumInputs > m_uNumInputs)
        {
            if (pInst->m_uNumInputs <= 8)
                m_pInputs = m_aInputs;
            else
            {
                m_pInputs = Alloc(pInst->m_uNumInputs);
                if (!m_pInputs)
                    return 0x8007000EL;
            }
        }
        m_uNumInputs = pInst->m_uNumInputs;
        memcpy(m_pInputs, pInst->m_pInputs, m_uNumInputs * sizeof(unsigned int));

        if (pInst->m_uNumOutputs > m_uNumOutputs)
        {
            if (pInst->m_uNumOutputs <= 4)
                m_pOutputs = m_aOutputs;
            else
            {
                m_pOutputs = Alloc(pInst->m_uNumOutputs);
                if (!m_pOutputs)
                    return 0x8007000EL;
            }
        }
        m_uNumOutputs = pInst->m_uNumOutputs;
        memcpy(m_pOutputs, pInst->m_pOutputs, m_uNumOutputs * sizeof(unsigned int));

        m_u24 = pInst->m_u24;
        m_u30 = pInst->m_u30;
        m_u3c = pInst->m_u3c;
        return 0;
    }
}

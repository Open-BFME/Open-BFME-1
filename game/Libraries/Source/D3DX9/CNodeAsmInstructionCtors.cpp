// cl: /O1 /MD /GX-
// Reconstructed from d3dx9.lib (Summer 2003) CNodeAsmInstruction constructors.

#include <string.h>

#pragma intrinsic(memset, memcpy)

namespace D3DXShader
{
    enum _D3DXNODE_TYPE
    {
        D3DXNT_ASMINSTRUCTION = 18
    };

    struct D3DXTOKEN
    {
        unsigned int dw[8];
    };

    class CNode
    {
    public:
        CNode(_D3DXNODE_TYPE type);
        virtual ~CNode();

    protected:
        _D3DXNODE_TYPE m_Type;
        unsigned int m_field08;
        unsigned int m_field0C;
    };

    class CNodeAsmInstruction : public CNode
    {
    public:
        CNodeAsmInstruction();
        CNodeAsmInstruction(const D3DXTOKEN* pToken, unsigned long u30, unsigned long u34, unsigned long u38);

    protected:
        D3DXTOKEN m_Token;      // +0x10..+0x2f
        unsigned long m_u30;    // +0x30
        unsigned long m_u34;    // +0x34
        unsigned long m_u38;    // +0x38
        unsigned long m_u3c;    // +0x3c
        unsigned long m_u40;    // +0x40
        unsigned long m_u44[4]; // +0x44..+0x53
        unsigned long m_u54;    // +0x54
        unsigned long m_u58;    // +0x58
    };

    CNodeAsmInstruction::CNodeAsmInstruction()
        : CNode(D3DXNT_ASMINSTRUCTION),
          m_u30(0), m_u34(0), m_u38(0), m_u3c(0), m_u40(0), m_u54(0), m_u58(0)
    {
        memset(&m_Token, 0, sizeof(m_Token));
        memset(m_u44, 0, sizeof(m_u44));
    }

    CNodeAsmInstruction::CNodeAsmInstruction(const D3DXTOKEN* pToken, unsigned long u30, unsigned long u34, unsigned long u38)
        : CNode(D3DXNT_ASMINSTRUCTION),
          m_Token(*pToken),
          m_u30(u30), m_u34(u34), m_u38(u38),
          m_u3c(0), m_u40(0), m_u54(0), m_u58(0)
    {
        memset(m_u44, 0, sizeof(m_u44));
    }
}

// cl: /O1 /MD
// Reconstructed from d3dx9.lib (Summer 2003) CNodeArray, CNodeBuffer, CNodeRegister, CNodeVariable.

#include <string.h>
#pragma intrinsic(memcmp)

namespace D3DXCore
{
    class CAlloc
    {
    public:
        unsigned char *Alloc(unsigned int size, unsigned int alignment);
    };
}

namespace D3DXShader
{
    enum _D3DXNODE_TYPE
    {
        D3DXNT_NONE = 0,
        D3DXNT_ARRAY = 8,
        D3DXNT_VARIABLE = 11,
        D3DXNT_BUFFER = 15,
        D3DXNT_REGISTER = 17,
    };

    enum _D3DXSCOPE_TYPE
    {
        D3DXST_NONE = 0,
    };

    struct D3DXTOKEN
    {
        unsigned int dw[8];
    };

    int __stdcall TokenEqual(const D3DXTOKEN *pTok1, const D3DXTOKEN *pTok2);

    class CNode
    {
    public:
        CNode()
            : m_Type(D3DXNT_NONE), m_field08(0), m_field0C(0)
        {
        }

        CNode(_D3DXNODE_TYPE type)
            : m_field08(0), m_field0C(0)
        {
            m_Type = type;
        }

        CNode(_D3DXNODE_TYPE type, int)
            : m_Type(type), m_field08(0), m_field0C(0)
        {
        }

        virtual int IsEqual(CNode *pNode);
        virtual CNode *Copy() { return 0; }

        static int __stdcall IsEqual(CNode *pNode1, CNode *pNode2);

        static void *__stdcall operator new(unsigned int size)
        {
            return s_pAlloc->Alloc(size, 16);
        }

    protected:
        _D3DXNODE_TYPE m_Type;
        unsigned int m_field08;
        unsigned int m_field0C;

        static D3DXCore::CAlloc *s_pAlloc;
    };

    // --- CNodeArray ---
    class CNodeArray : public CNode
    {
    public:
        CNodeArray();
        CNodeArray(CNode *pNode, unsigned int uSize);

        virtual int IsEqual(CNode *pNode);
        virtual CNodeArray *Copy();

    protected:
        CNode *m_pNode;
        unsigned int m_uSize;
    };

    CNodeArray::CNodeArray()
        : CNode(D3DXNT_ARRAY, 0), m_pNode(0), m_uSize(0)
    {
    }

    CNodeArray::CNodeArray(CNode *pNode, unsigned int uSize)
        : CNode(D3DXNT_ARRAY), m_pNode(pNode), m_uSize(uSize)
    {
    }

    // CNodeArray::IsEqual and CNodeArray::Copy skipped (size diff 6B / 2B)

    // --- CNodeBuffer ---
    class CNodeBuffer : public CNode
    {
    public:
        CNodeBuffer();
        CNodeBuffer(const D3DXTOKEN *pTok, unsigned char *pData, unsigned int uSize);

        virtual int IsEqual(CNode *pNode);
        virtual CNodeBuffer *Copy();

    protected:
        D3DXTOKEN m_Token;
        unsigned char *m_pData;
        unsigned int m_uSize;
    };

    CNodeBuffer::CNodeBuffer()
        : CNode(D3DXNT_BUFFER, 0), m_pData(0), m_uSize(0)
    {
    }

    CNodeBuffer::CNodeBuffer(const D3DXTOKEN *pTok, unsigned char *pData, unsigned int uSize)
        : CNode(D3DXNT_BUFFER), m_Token(*pTok), m_pData(pData), m_uSize(uSize)
    {
    }

    // CNodeBuffer::IsEqual skipped (TokenEqual calling convention / 2B diff)

    CNodeBuffer *CNodeBuffer::Copy()
    {
        CNodeBuffer *pCopy = new CNodeBuffer();
        if (!pCopy)
            return 0;
        pCopy->m_Token = m_Token;
        pCopy->m_pData = m_pData;
        pCopy->m_uSize = m_uSize;
        return pCopy;
    }

    // --- CNodeRegister ---
    class CNodeRegister : public CNode
    {
    public:
        CNodeRegister();
        CNodeRegister(CNode *pNode1, CNode *pNode2);

        virtual int IsEqual(CNode *pNode);
        virtual CNodeRegister *Copy();

    protected:
        CNode *m_pNode1;
        CNode *m_pNode2;
    };

    CNodeRegister::CNodeRegister()
        : CNode(D3DXNT_REGISTER, 0), m_pNode1(0), m_pNode2(0)
    {
    }

    CNodeRegister::CNodeRegister(CNode *pNode1, CNode *pNode2)
        : CNode(D3DXNT_REGISTER), m_pNode1(pNode1), m_pNode2(pNode2)
    {
    }

    int CNodeRegister::IsEqual(CNode *pNode)
    {
        if (!CNode::IsEqual(pNode))
            return 0;
        CNodeRegister *pOther = (CNodeRegister *)pNode;
        return CNode::IsEqual(m_pNode1, pOther->m_pNode1)
            && CNode::IsEqual(m_pNode2, pOther->m_pNode2);
    }

    // CNodeRegister::Copy skipped (size diff 4B)

    // --- CNodeVariable ---
    class CNodeVariable : public CNode
    {
    public:
        CNodeVariable();
        CNodeVariable(unsigned int u10, unsigned int u14, _D3DXSCOPE_TYPE scope, unsigned long uFlags,
            CNode *p20, CNode *p24, CNode *p28, CNode *p2c, CNode *p30);

        virtual int IsEqual(CNode *pNode);

    protected:
        unsigned int m_u10;
        unsigned int m_u14;
        _D3DXSCOPE_TYPE m_Scope;
        unsigned long m_uFlags;
        CNode *m_p20;
        CNode *m_p24;
        CNode *m_p28;
        CNode *m_p2c;
        CNode *m_p30;
        unsigned int m_u34;
        void *m_p38;
        unsigned int m_u3c;
    };

    CNodeVariable::CNodeVariable()
        : CNode(D3DXNT_VARIABLE, 0),
          m_u10(0), m_u14(0), m_Scope(D3DXST_NONE), m_uFlags(0),
          m_p20(0), m_p24(0), m_p28(0), m_p2c(0), m_p30(0),
          m_u34(0), m_p38(0), m_u3c(0)
    {
    }

    CNodeVariable::CNodeVariable(unsigned int u10, unsigned int u14, _D3DXSCOPE_TYPE scope, unsigned long uFlags,
        CNode *p20, CNode *p24, CNode *p28, CNode *p2c, CNode *p30)
        : CNode(D3DXNT_VARIABLE, 0)
    {
        m_u10 = u10;
        m_u14 = u14;
        m_Scope = scope;
        m_uFlags = uFlags;
        m_p20 = p20;
        m_p24 = p24;
        m_p28 = p28;
        m_p2c = p2c;
        m_p30 = p30;
        m_u34 = 0;
        m_p38 = 0;
        m_u3c = 0;
    }

    int CNodeVariable::IsEqual(CNode *pNode)
    {
        if (!CNode::IsEqual(pNode))
            return 0;
        CNodeVariable *pOther = (CNodeVariable *)pNode;
        if (m_u10 != pOther->m_u10 ||
            m_u14 != pOther->m_u14 ||
            m_Scope != pOther->m_Scope ||
            m_uFlags != pOther->m_uFlags ||
            m_u34 != pOther->m_u34)
            return 0;
        if (!CNode::IsEqual(m_p20, pOther->m_p20) ||
            !CNode::IsEqual(m_p24, pOther->m_p24) ||
            !CNode::IsEqual(m_p28, pOther->m_p28) ||
            !CNode::IsEqual(m_p2c, pOther->m_p2c) ||
            !CNode::IsEqual(m_p30, pOther->m_p30))
            return 0;
        if (m_u34 && memcmp(m_p38, pOther->m_p38, m_u34 * 4) != 0)
            return 0;
        return 1;
    }
}

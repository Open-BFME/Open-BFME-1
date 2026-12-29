// cl: /O1 /MD
// Reconstructed from d3dx9.lib (Summer 2003) CNode leaf methods.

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
    };

    class CNode
    {
    public:
        CNode();
        CNode(_D3DXNODE_TYPE type);

        virtual int IsEqual(CNode *pNode);
        virtual CNode *Copy();

        static CNode *__stdcall Copy(CNode *pNode);
        static int __stdcall IsEqual(CNode *pNode1, CNode *pNode2);
        static D3DXCore::CAlloc *__stdcall SetAlloc(D3DXCore::CAlloc *pAlloc);
        static void *__stdcall operator new(unsigned int size);

    protected:
        _D3DXNODE_TYPE m_Type;
        unsigned int m_field08;
        unsigned int m_field0C;

        static D3DXCore::CAlloc *s_pAlloc;
    };

    D3DXCore::CAlloc *__stdcall CNode::SetAlloc(D3DXCore::CAlloc *pAlloc)
    {
        D3DXCore::CAlloc *pOld = s_pAlloc;
        s_pAlloc = pAlloc;
        return pOld;
    }

    void *__stdcall CNode::operator new(unsigned int size)
    {
        return s_pAlloc->Alloc(size, 16);
    }

    CNode::CNode()
        : m_Type(D3DXNT_NONE), m_field08(0), m_field0C(0)
    {
    }

    CNode::CNode(_D3DXNODE_TYPE type)
        : m_field08(0), m_field0C(0)
    {
        m_Type = type;
    }

    int CNode::IsEqual(CNode *pNode)
    {
        if (!pNode)
            return 0;
        return pNode->m_Type == m_Type;
    }

    int __stdcall CNode::IsEqual(CNode *pNode1, CNode *pNode2)
    {
        return pNode1 ? pNode1->IsEqual(pNode2) : (pNode2 == 0);
    }

    CNode *__stdcall CNode::Copy(CNode *pNode)
    {
        if (!pNode)
            return 0;
        return pNode->Copy();
    }
}

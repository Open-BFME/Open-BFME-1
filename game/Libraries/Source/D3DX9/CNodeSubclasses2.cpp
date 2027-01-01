// cl: /O1 /MD
// Reconstructed from d3dx9.lib (Summer 2003) CNodeType, CNodeProgram, CNodeUsage.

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
        D3DXNT_PROGRAM = 4,
        D3DXNT_USAGE = 7,
        D3DXNT_TYPE = 9,
    };

    enum _D3DXTYPE_TEMPLATE
    {
        D3DXTT_NONE = 0,
    };

    enum _D3DXCOMPONENT_TYPE
    {
        D3DXCT_NONE = 9,
    };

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

    // --- CNodeType ---
    class CNodeType : public CNode
    {
    public:
        CNodeType();
        CNodeType(_D3DXTYPE_TEMPLATE eTemplate, _D3DXCOMPONENT_TYPE eComponent, unsigned int uRows, unsigned int uCols, unsigned long dwFlags);

        virtual int IsEqual(CNode *pNode);
        virtual CNodeType *Copy();

    protected:
        _D3DXTYPE_TEMPLATE m_Template;
        _D3DXCOMPONENT_TYPE m_Component;
        unsigned int m_uRows;
        unsigned int m_uCols;
        unsigned long m_dwFlags;
    };

    CNodeType::CNodeType()
        : CNode(D3DXNT_TYPE, 0), m_Template(D3DXTT_NONE), m_Component(D3DXCT_NONE), m_uRows(0), m_uCols(0), m_dwFlags(0)
    {
    }

    CNodeType::CNodeType(_D3DXTYPE_TEMPLATE eTemplate, _D3DXCOMPONENT_TYPE eComponent, unsigned int uRows, unsigned int uCols, unsigned long dwFlags)
        : CNode(D3DXNT_TYPE), m_Template(eTemplate), m_Component(eComponent), m_uRows(uRows), m_uCols(uCols), m_dwFlags(dwFlags)
    {
    }

    // CNodeType::IsEqual skipped (size diff 6B)

    CNodeType *CNodeType::Copy()
    {
        CNodeType *pCopy = new CNodeType();
        if (!pCopy)
            return 0;
        pCopy->m_Template = m_Template;
        pCopy->m_Component = m_Component;
        pCopy->m_uRows = m_uRows;
        pCopy->m_uCols = m_uCols;
        pCopy->m_dwFlags = m_dwFlags;
        return pCopy;
    }

    // --- CNodeProgram ---
    class CNodeProgram : public CNode
    {
    public:
        CNodeProgram();
        CNodeProgram(unsigned int u1, unsigned int u2, unsigned int u3, CNode *pNode);

        virtual int IsEqual(CNode *pNode);
        virtual CNodeProgram *Copy();

    protected:
        unsigned int m_u1;
        unsigned int m_u2;
        unsigned int m_u3;
        CNode *m_pNode;
    };

    CNodeProgram::CNodeProgram()
        : CNode(D3DXNT_PROGRAM, 0), m_u1(0), m_u2(0), m_u3(0), m_pNode(0)
    {
    }

    CNodeProgram::CNodeProgram(unsigned int u1, unsigned int u2, unsigned int u3, CNode *pNode)
        : CNode(D3DXNT_PROGRAM), m_u1(u1), m_u2(u2), m_u3(u3), m_pNode(pNode)
    {
    }

    // CNodeProgram::IsEqual and CNodeProgram::Copy skipped (size diff 6B / 2B)

    // --- CNodeUsage ---
    class CNodeUsage : public CNode
    {
    public:
        CNodeUsage();
        CNodeUsage(unsigned long dwUsage, CNode *pNode1, CNode *pNode2);

        virtual int IsEqual(CNode *pNode);
        virtual CNodeUsage *Copy();

    protected:
        unsigned long m_dwUsage;
        CNode *m_pNode1;
        CNode *m_pNode2;
    };

    CNodeUsage::CNodeUsage()
        : CNode(D3DXNT_USAGE, 0), m_dwUsage(0), m_pNode1(0), m_pNode2(0)
    {
    }

    CNodeUsage::CNodeUsage(unsigned long dwUsage, CNode *pNode1, CNode *pNode2)
        : CNode(D3DXNT_USAGE), m_dwUsage(dwUsage), m_pNode1(pNode1), m_pNode2(pNode2)
    {
    }

    int CNodeUsage::IsEqual(CNode *pNode)
    {
        if (!CNode::IsEqual(pNode))
            return 0;
        CNodeUsage *pOther = (CNodeUsage *)pNode;
        return m_dwUsage == pOther->m_dwUsage
            && CNode::IsEqual(m_pNode1, pOther->m_pNode1)
            && CNode::IsEqual(m_pNode2, pOther->m_pNode2);
    }

    // CNodeUsage::Copy skipped (size diff 4B)
}

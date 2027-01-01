// cl: /O1 /MD /GX-
// Reconstructed from d3dx9.lib (Summer 2003) CNode subclass methods.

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
        D3DXNODE_DECL = 6,
        D3DXNODE_STATEMENT = 12,
        D3DXNODE_ASMREGISTER = 19
    };

    enum _D3DXDECL_TYPE
    {
        D3DXDECL_DUMMY = 0
    };

    enum _D3DXSTMT_TYPE
    {
        D3DXSTMT_DUMMY = 0
    };

    class CNode
    {
    public:
        _D3DXNODE_TYPE m_type; // +0x04
        CNode *m_p08;          // +0x08
        CNode *m_p0c;          // +0x0c

    protected:
        static D3DXCore::CAlloc *s_pAlloc;

    public:
        CNode(_D3DXNODE_TYPE eType, int) : m_type(eType), m_p08(0), m_p0c(0) {}
        CNode(_D3DXNODE_TYPE eType);

        virtual int IsEqual(CNode *pNode);
        virtual CNode *Copy();
        virtual void Print();

        static int __stdcall IsEqual(CNode *pNode1, CNode *pNode2);

        static void *operator new(unsigned int size)
        {
            return s_pAlloc->Alloc(size, 16);
        }
    };

    class CNodeStatement : public CNode
    {
    public:
        _D3DXSTMT_TYPE m_eType; // +0x10
        CNode *m_p14;           // +0x14
        CNode *m_p18;           // +0x18
        CNode *m_p1c;           // +0x1c
        CNode *m_p20;           // +0x20

        CNodeStatement();
        CNodeStatement(_D3DXSTMT_TYPE eType, CNode *p1, CNode *p2, CNode *p3, CNode *p4);
        virtual int IsEqual(CNode *pNode);
    };

    class CNodeDecl : public CNode
    {
    public:
        _D3DXDECL_TYPE m_eType; // +0x10
        CNode *m_p14;           // +0x14
        CNode *m_p18;           // +0x18
        CNode *m_p1c;           // +0x1c
        unsigned int m_u20;     // +0x20
        int m_i24;              // +0x24
        unsigned int m_u28;     // +0x28
        unsigned int m_u2c;     // +0x2c

        CNodeDecl();
        CNodeDecl(_D3DXDECL_TYPE eType, CNode *p1, CNode *p2, CNode *p3);
        virtual int IsEqual(CNode *pNode);
    };

    class CNodeAsmRegister : public CNode
    {
    public:
        unsigned long m_u10; // +0x10
        unsigned long m_u14; // +0x14
        unsigned long m_u18; // +0x18
        int m_i1c;           // +0x1c
        unsigned long m_u20; // +0x20
        unsigned long m_u24; // +0x24
        CNode *m_p28;        // +0x28

        CNodeAsmRegister();
        CNodeAsmRegister(unsigned long a, unsigned long b, unsigned long c, int d, CNode *e);
        virtual CNodeAsmRegister *Copy();
    };

    CNodeStatement::CNodeStatement()
        : CNode(D3DXNODE_STATEMENT, 0),
          m_eType((_D3DXSTMT_TYPE)0), m_p14(0), m_p18(0), m_p1c(0), m_p20(0)
    {
    }

    CNodeStatement::CNodeStatement(_D3DXSTMT_TYPE eType, CNode *p1, CNode *p2, CNode *p3, CNode *p4)
        : CNode(D3DXNODE_STATEMENT, 0),
          m_eType(eType), m_p14(p1), m_p18(p2), m_p1c(p3), m_p20(p4)
    {
    }

    int CNodeStatement::IsEqual(CNode *pNode)
    {
        if (!CNode::IsEqual(pNode))
            return 0;
        CNodeStatement *pOther = (CNodeStatement *)pNode;
        return m_eType == pOther->m_eType &&
               CNode::IsEqual(m_p14, pOther->m_p14) &&
               CNode::IsEqual(m_p18, pOther->m_p18) &&
               CNode::IsEqual(m_p1c, pOther->m_p1c) &&
               CNode::IsEqual(m_p20, pOther->m_p20);
    }

    CNodeDecl::CNodeDecl()
        : CNode(D3DXNODE_DECL, 0),
          m_eType((_D3DXDECL_TYPE)0), m_p14(0), m_p18(0), m_p1c(0),
          m_u20(0), m_i24(-1), m_u28(0), m_u2c(0)
    {
    }

    CNodeDecl::CNodeDecl(_D3DXDECL_TYPE eType, CNode *p1, CNode *p2, CNode *p3)
        : CNode(D3DXNODE_DECL, 0),
          m_eType(eType), m_p14(p1), m_p18(p2), m_p1c(p3),
          m_u20(0), m_i24(-1), m_u28(0), m_u2c(0)
    {
    }

    int CNodeDecl::IsEqual(CNode *pNode)
    {
        if (!CNode::IsEqual(pNode))
            return 0;
        CNodeDecl *pOther = (CNodeDecl *)pNode;
        return m_eType == pOther->m_eType &&
               m_u20 == pOther->m_u20 &&
               m_i24 == pOther->m_i24 &&
               m_u28 == pOther->m_u28 &&
               m_u2c == pOther->m_u2c &&
               CNode::IsEqual(m_p14, pOther->m_p14) &&
               CNode::IsEqual(m_p18, pOther->m_p18) &&
               CNode::IsEqual(m_p1c, pOther->m_p1c);
    }

    CNodeAsmRegister::CNodeAsmRegister()
        : CNode(D3DXNODE_ASMREGISTER),
          m_u10(0), m_u14(0), m_u18(0), m_i1c(0),
          m_u20(0xf0000), m_u24(0xe40000), m_p28(0)
    {
    }

    CNodeAsmRegister::CNodeAsmRegister(unsigned long a, unsigned long b, unsigned long c, int d, CNode *e)
        : CNode(D3DXNODE_ASMREGISTER),
          m_u10(a), m_u14(b), m_u18(c), m_i1c(d),
          m_u20(0xf0000), m_u24(0xe40000), m_p28(e)
    {
    }

    CNodeAsmRegister *CNodeAsmRegister::Copy()
    {
        CNodeAsmRegister *pNode = new CNodeAsmRegister();
        if (!pNode)
            return 0;
        pNode->m_u10 = m_u10;
        pNode->m_u14 = m_u14;
        pNode->m_u18 = m_u18;
        pNode->m_i1c = m_i1c;
        pNode->m_u20 = m_u20;
        pNode->m_u24 = m_u24;
        CNode *pChild = m_p28;
        if (pChild && !(pNode->m_p28 = pChild->Copy()))
            return 0;
        return pNode;
    }
}

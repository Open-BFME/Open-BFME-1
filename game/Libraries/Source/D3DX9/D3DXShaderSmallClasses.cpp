// cl: /O1 /MD /GX-
// Reconstructed from d3dx9.lib (Summer 2003): CRegisterEntryNode,
// CFragmentRegisterAllocator, CArgument, and CNode leaf methods.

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
    extern int D3DXData01351408;
    extern D3DXCore::CAlloc *D3DXData0135140C;

    class CRegisterEntryNode
    {
    public:
        CRegisterEntryNode(char *pszName, unsigned int uReg, unsigned int uCount, CRegisterEntryNode *pNext);
        ~CRegisterEntryNode();

        char *m_pszName;            // +0x00
        unsigned int m_uReg;        // +0x04
        unsigned int m_uCount;      // +0x08
        unsigned int m_field0C;     // +0x0C
        unsigned int m_pad[4];      // +0x10..+0x1F
        CRegisterEntryNode *m_pNext;// +0x20
    };

    CRegisterEntryNode::CRegisterEntryNode(char *pszName, unsigned int uReg, unsigned int uCount, CRegisterEntryNode *pNext)
        : m_pszName(pszName), m_uReg(uReg), m_uCount(uCount), m_field0C(0), m_pNext(pNext)
    {
    }

    class CFragmentRegisterAllocator
    {
    public:
        void GetElements(CRegisterEntryNode **ppElements);

    protected:
        CRegisterEntryNode *m_pBuckets[7];
    };

    void CFragmentRegisterAllocator::GetElements(CRegisterEntryNode **ppElements)
    {
        unsigned int count = 0;
        for (unsigned int i = 0; i < 7; i++)
        {
            for (CRegisterEntryNode *pNode = m_pBuckets[i]; pNode; pNode = pNode->m_pNext)
            {
                ppElements[count++] = pNode;
            }
        }
    }

    class CArgument
    {
    public:
        long Instance(CArgument *pArg);

        static void *__stdcall operator new(unsigned int size);
        static void __stdcall operator delete(void *pMem);

    protected:
        unsigned int m_pad[23];     // +0x00..+0x5B
        unsigned int m_field5C[6];  // +0x5C..+0x73
        CArgument *m_pNextFree;     // +0x74
    };

    long CArgument::Instance(CArgument *pArg)
    {
        if (!pArg)
            return (long)0x80004005;
        m_field5C[0] = pArg->m_field5C[0];
        m_field5C[1] = pArg->m_field5C[1];
        m_field5C[2] = pArg->m_field5C[2];
        m_field5C[3] = pArg->m_field5C[3];
        m_field5C[4] = pArg->m_field5C[4];
        m_field5C[5] = pArg->m_field5C[5];
        return 0;
    }

    void *__stdcall CArgument::operator new(unsigned int size)
    {
        CArgument *pArg = (CArgument *)D3DXData01351408;
        if (pArg)
        {
            D3DXData01351408 = (int)pArg->m_pNextFree;
            return pArg;
        }
        return D3DXData0135140C->Alloc(size, 16);
    }

    void __stdcall CArgument::operator delete(void *pMem)
    {
        if (pMem)
        {
            CArgument *pArg = (CArgument *)pMem;
            pArg->m_pNextFree = (CArgument *)D3DXData01351408;
            D3DXData01351408 = (int)pArg;
        }
    }

    enum _D3DXNODE_TYPE
    {
        D3DXNT_NONE = 0,
    };

    class CNode
    {
    public:
        CNode(_D3DXNODE_TYPE type);

        virtual int IsEqual(CNode *pNode);
        virtual CNode *Copy();

        static CNode *__stdcall Append(CNode *pHead, CNode *pTail);

        static void *__stdcall operator new(unsigned int size)
        {
            return s_pAlloc->Alloc(size, 16);
        }

    protected:
        _D3DXNODE_TYPE m_Type;
        unsigned int m_field08;
        CNode *m_pNext;

        static D3DXCore::CAlloc *s_pAlloc;
    };

    CNode *CNode::Copy()
    {
        return new CNode(m_Type);
    }

    #pragma optimize("y", off)
    CNode *__stdcall CNode::Append(CNode *pHead, CNode *pTail)
    {
        if (!pHead)
            return pTail;
        CNode **ppNode = &pHead;
        while (*ppNode)
            ppNode = &(*ppNode)->m_pNext;
        *ppNode = pTail;
        return pHead;
    }
    #pragma optimize("", on)
}

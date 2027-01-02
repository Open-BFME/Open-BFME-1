// cl: /O1 /MD /GX-

namespace D3DXCore
{
    class CAlloc
    {
    public:
        unsigned char *Alloc(unsigned int size, unsigned int alignment);
    };

    class CFile
    {
    public:
        unsigned char m_pad00[0x10];
        CFile();
        ~CFile();
    };

    class CResource
    {
    public:
        unsigned int m_u00;
        const void *m_pData;
        unsigned int m_uSize;

        CResource();
        ~CResource();
    };
}

struct Rva00A3CA3CSizeOptDeleting
{
    void *operator new(unsigned int size);
    void operator delete(void *p);
    ~Rva00A3CA3CSizeOptDeleting();
};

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
        virtual int IsEqual(CNode *pNode);
        virtual CNode *Copy();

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

    class CNodeArray : public CNode
    {
    public:
        CNodeArray();

        virtual int IsEqual(CNode *pNode);
        virtual CNodeArray *Copy();

    protected:
        CNode *m_pNode;
        unsigned int m_uSize;
    };

    CNodeArray *CNodeArray::Copy()
    {
        CNodeArray *pCopy = new CNodeArray();
        if (!pCopy)
            return 0;
        pCopy->m_uSize = m_uSize;
        CNode *pNode = m_pNode;
        if (pNode)
        {
            pCopy->m_pNode = pNode->Copy();
            if (!pCopy->m_pNode)
                return 0;
        }
        return pCopy;
    }

    class CNodeProgram : public CNode
    {
    public:
        CNodeProgram();

        virtual int IsEqual(CNode *pNode);
        virtual CNodeProgram *Copy();

    protected:
        unsigned int m_u1;
        unsigned int m_u2;
        unsigned int m_u3;
        CNode *m_pNode;
    };

    CNodeProgram *CNodeProgram::Copy()
    {
        CNodeProgram *pCopy = new CNodeProgram();
        if (!pCopy)
            return 0;
        pCopy->m_u1 = m_u1;
        pCopy->m_u2 = m_u2;
        pCopy->m_u3 = m_u3;
        CNode *pNode = m_pNode;
        if (pNode)
        {
            pCopy->m_pNode = pNode->Copy();
            if (!pCopy->m_pNode)
                return 0;
        }
        return pCopy;
    }

    struct IIncludeCallback
    {
        virtual long __stdcall Open();
        virtual long __stdcall Close(const void *pData);
    };

    class CTokenize
    {
    public:
        unsigned char m_pad00[0x38];
        CTokenize();
        ~CTokenize();
    };

    class CPPInclude : public CTokenize
    {
    public:
        Rva00A3CA3CSizeOptDeleting *m_pStream; // +0x38
        D3DXCore::CFile m_file;                 // +0x3c
        D3DXCore::CResource m_res;              // +0x4c
        IIncludeCallback *m_pInclude;           // +0x58
        unsigned int m_u5c;                     // +0x5c
        unsigned int m_u60;                     // +0x60
        const void *m_pData;                    // +0x64
        unsigned int m_uSize;                   // +0x68
        CPPInclude *m_pNext;                    // +0x6c

        CPPInclude();
        ~CPPInclude();
    };

    CPPInclude::CPPInclude()
    {
        m_pStream = 0;
        m_pInclude = 0;
        m_pData = 0;
        m_uSize = 0;
        m_u5c = 0;
        m_u60 = 0;
        m_pNext = 0;
    }
}

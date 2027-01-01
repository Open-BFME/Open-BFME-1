// cl: /O1 /MD
// Reconstructed from d3dx9.lib (Summer 2003) CNodeTree, CNodeValue, CNodeList.

#include <string.h>
#pragma intrinsic(memset)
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
        D3DXNT_LIST = 1,
        D3DXNT_TREE = 2,
        D3DXNT_VALUE = 14,
    };

    enum _D3DXVALUE_TYPE
    {
        D3DXVT_INT = 3,
        D3DXVT_NODE = 4,
    };

    struct _D3DXVALUE
    {
        _D3DXVALUE_TYPE m_Type;
        unsigned int m_pad04;
        union
        {
            double m_dValue;
            class CNode *m_pNode;
        };
    };

    struct D3DXTOKEN
    {
        unsigned int m_data[8];
    };

    class CNode
    {
    public:
        CNode()
            : m_Type(D3DXNT_NONE), m_pLeft(0), m_pRight(0)
        {
        }

        CNode(_D3DXNODE_TYPE type)
            : m_pLeft(0), m_pRight(0)
        {
            m_Type = type;
        }

        CNode(_D3DXNODE_TYPE type, int)
            : m_Type(type), m_pLeft(0), m_pRight(0)
        {
        }

        CNode(_D3DXNODE_TYPE type, CNode *pLeft, CNode *pRight)
            : m_pLeft(pLeft), m_pRight(pRight)
        {
            m_Type = type;
        }

        virtual int IsEqual(CNode *pNode);
        virtual CNode *Copy() { return 0; }

        static int __stdcall IsEqual(CNode *pNode1, CNode *pNode2);
        static CNode *__stdcall Copy(CNode *pNode);

        static void *__stdcall operator new(unsigned int size)
        {
            return s_pAlloc->Alloc(size, 16);
        }

    public:
        _D3DXNODE_TYPE m_Type;
        CNode *m_pLeft;
        CNode *m_pRight;

    protected:
        static D3DXCore::CAlloc *s_pAlloc;
    };

    // --- CNodeTree ---
    class CNodeTree : public CNode
    {
    public:
        CNodeTree();
        CNodeTree(const char *szName, CNode *pLeft, CNode *pRight, CNode *pNext);

        virtual int IsEqual(CNode *pNode);
        virtual CNodeTree *Copy();

    protected:
        const char *m_szName;
        CNode *m_pNext;
    };

    CNodeTree::CNodeTree()
        : CNode(D3DXNT_TREE, 0), m_szName(0), m_pNext(0)
    {
    }

    CNodeTree::CNodeTree(const char *szName, CNode *pLeft, CNode *pRight, CNode *pNext)
        : CNode(D3DXNT_TREE)
    {
        m_szName = szName;
        m_pLeft = pLeft;
        m_pRight = pRight;
        m_pNext = pNext;
    }

    // CNodeTree::IsEqual skipped (size diff 1B)

    // CNodeTree::Copy skipped (size diff 4B)

    // --- CNodeValue ---
    class CNodeValue : public CNode
    {
    public:
        CNodeValue();
        CNodeValue(const _D3DXVALUE *pValue, const D3DXTOKEN *pToken);
        CNodeValue(_D3DXVALUE_TYPE eType, double dValue, const D3DXTOKEN *pToken);

        virtual int IsEqual(CNode *pNode);

    protected:
        _D3DXVALUE m_Value;
        D3DXTOKEN m_Token;
    };

    CNodeValue::CNodeValue()
        : CNode(D3DXNT_VALUE)
    {
        memset(&m_Value, 0, sizeof(m_Value));
        memset(&m_Token, 0, sizeof(m_Token));
        m_Value.m_Type = D3DXVT_INT;
    }

    CNodeValue::CNodeValue(const _D3DXVALUE *pValue, const D3DXTOKEN *pToken)
        : CNode(D3DXNT_VALUE)
    {
        m_Value = *pValue;
        m_Token = *pToken;
        if (m_Value.m_Type == D3DXVT_NODE && m_Value.m_pNode)
            m_Value.m_pNode = CNode::Copy(m_Value.m_pNode);
    }

    CNodeValue::CNodeValue(_D3DXVALUE_TYPE eType, double dValue, const D3DXTOKEN *pToken)
        : CNode(D3DXNT_VALUE)
    {
        m_Value.m_Type = eType;
        m_Value.m_dValue = dValue;
        m_Token = *pToken;
    }

    // CNodeValue::IsEqual skipped (regalloc diff)

    // --- CNodeList ---
    class CNodeList : public CNode
    {
    public:
        CNodeList();
        CNodeList(CNode *pLeft, CNode *pRight, const char *szName);

        virtual int IsEqual(CNode *pNode);

    protected:
        const char *m_szName;
    };

    CNodeList::CNodeList()
        : CNode(D3DXNT_LIST, 0), m_szName(0)
    {
    }

    CNodeList::CNodeList(CNode *pLeft, CNode *pRight, const char *szName)
        : CNode(D3DXNT_LIST, pLeft, pRight), m_szName(szName)
    {
    }

    // CNodeList::IsEqual skipped (size diff 4B)
}

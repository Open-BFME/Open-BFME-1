// cl: /O1 /MD
// Reconstructed from d3dx9.lib (Summer 2003) CNodeState, CNodeScope, CPSProgram.

#include <string.h>
#pragma intrinsic(memset)

struct ID3DXBuffer;

namespace D3DXShader
{
    enum _D3DXNODE_TYPE
    {
        D3DXNT_NONE = 0,
        D3DXNT_SCOPE = 5,
        D3DXNT_STATE = 16,
    };

    enum _D3DXSCOPE_TYPE
    {
        D3DXST_NONE = 0,
    };

    class CNodeTree;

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

        static int __stdcall IsEqual(CNode *pNode1, CNode *pNode2);

    protected:
        _D3DXNODE_TYPE m_Type;
        unsigned int m_field08;
        unsigned int m_field0C;
    };

    // --- CNodeState ---
    class CNodeState : public CNode
    {
    public:
        CNodeState();
        CNodeState(CNode *p1, CNode *p2, CNode *p3);

        virtual int IsEqual(CNode *pNode);

    protected:
        CNode *m_p1;
        CNode *m_p2;
        CNode *m_p3;
    };

    CNodeState::CNodeState()
        : CNode(D3DXNT_STATE, 0), m_p1(0), m_p2(0), m_p3(0)
    {
    }

    CNodeState::CNodeState(CNode *p1, CNode *p2, CNode *p3)
        : CNode(D3DXNT_STATE), m_p1(p1), m_p2(p2), m_p3(p3)
    {
    }

    int CNodeState::IsEqual(CNode *pNode)
    {
        if (!CNode::IsEqual(pNode))
            return 0;
        CNodeState *pOther = (CNodeState *)pNode;
        if (CNode::IsEqual(m_p1, pOther->m_p1)
            && CNode::IsEqual(m_p2, pOther->m_p2)
            && CNode::IsEqual(m_p3, pOther->m_p3))
            return 1;
        return 0;
    }

    // --- CNodeScope ---
    class CNodeScope : public CNode
    {
    public:
        CNodeScope();
        CNodeScope(_D3DXSCOPE_TYPE eType, const char *szName, CNode *p1, CNodeTree *pTree, CNodeScope *pParent);

        virtual int IsEqual(CNode *pNode);

    protected:
        _D3DXSCOPE_TYPE m_eScopeType;
        const char *m_szName;
        CNode *m_p1;
        CNodeTree *m_pTree;
        CNodeScope *m_pParent;
    };

    CNodeScope::CNodeScope()
        : CNode(D3DXNT_SCOPE, 0), m_eScopeType(D3DXST_NONE), m_szName(0), m_p1(0), m_pTree(0), m_pParent(0)
    {
    }

    CNodeScope::CNodeScope(_D3DXSCOPE_TYPE eType, const char *szName, CNode *p1, CNodeTree *pTree, CNodeScope *pParent)
        : CNode(D3DXNT_SCOPE), m_eScopeType(eType), m_szName(szName), m_p1(p1), m_pTree(pTree), m_pParent(pParent)
    {
    }

    int CNodeScope::IsEqual(CNode *pNode)
    {
        if (!CNode::IsEqual(pNode))
            return 0;
        CNodeScope *pOther = (CNodeScope *)pNode;
        if (m_eScopeType == pOther->m_eScopeType
            && m_szName == pOther->m_szName
            && CNode::IsEqual(m_p1, pOther->m_p1)
            && CNode::IsEqual((CNode *)m_pTree, (CNode *)pOther->m_pTree)
            && CNode::IsEqual(m_pParent, pOther->m_pParent))
            return 1;
        return 0;
    }

    // --- CPSProgram ---
    class CProgram;

    class CArgument
    {
    public:
        unsigned char m_pad00[0x68];
        unsigned long m_dwReg;
    };

    class CShaderProgram
    {
    public:
        CShaderProgram();
        virtual long GenerateCode(ID3DXBuffer **ppCode, CProgram *pProgram);

    protected:
        long Emit(unsigned long dwToken);
        long ValidateInst();

        unsigned char m_pad04[0x24];
        unsigned long m_uInputCount;    // 0x28
        unsigned char m_pad2C[0x94];
        unsigned long m_dwVersion;      // 0xC0
        unsigned char m_padC4[0x74];
        int m_bFlag138;                 // 0x138
        unsigned char m_pad13C[0x74];
    };

    class CPSProgram : public CShaderProgram
    {
    public:
        CPSProgram(int bFlag);
        virtual long GenerateCode(ID3DXBuffer **ppCode, CProgram *pProgram);

    protected:
        virtual long EmitVersion();
        virtual long FindInput(CArgument *pArg, unsigned long &rReg, unsigned long &rType);

        unsigned long m_dwRegs[8];      // 0x1B0
        unsigned long m_dwField1D0;     // 0x1D0
        unsigned long m_dwField1D4;     // 0x1D4
        unsigned char m_pad1D8[0x08];
        unsigned long m_dwField1E0;     // 0x1E0
    };

    CPSProgram::CPSProgram(int bFlag)
        : m_dwField1E0(0)
    {
        m_bFlag138 = bFlag;
    }

    long CPSProgram::GenerateCode(ID3DXBuffer **ppCode, CProgram *pProgram)
    {
        memset(m_dwRegs, 0, sizeof(m_dwRegs));
        memset(&m_dwField1D0, 0, 8);
        return CShaderProgram::GenerateCode(ppCode, pProgram);
    }

    // CPSProgram::EmitVersion skipped (size diff 6B)

    // CPSProgram::FindInput skipped (size diff 4B)
}

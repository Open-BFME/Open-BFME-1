// cl: /O1 /MD /GX-
// Reconstructed from d3dx9.lib (Summer 2003) CParse methods.

#include <string.h>

#pragma intrinsic(strcmp)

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
    struct D3DXTOKEN
    {
        unsigned int m_pad00[2];
        const char *m_szName; // +0x08
    };

    struct _D3DXVALUE
    {
        int m_type; // +0x00
        int m_pad04;
        union
        {
            int m_bValue;
            int m_iValue;
            unsigned int m_uValue;
            double m_fValue;
        }; // +0x08
    };

    class CNodeValue
    {
    public:
        unsigned char m_pad00[0x10];
        _D3DXVALUE m_value; // +0x10
    };

    class CNodeExprVal
    {
    public:
        unsigned char m_pad00[0x08];
        CNodeValue *m_pValue; // +0x08
    };

    class CNodeDecl
    {
    public:
        unsigned char m_pad00[0x08];
        CNodeDecl *m_pLeft;  // +0x08
        CNodeDecl *m_pRight; // +0x0c
        const char *m_szName; // +0x10
        class CNode *m_pDecl; // +0x14
    };

    class CNodeScope
    {
    public:
        unsigned char m_pad00[0x10];
        unsigned int m_uKind;  // +0x10
        unsigned char m_pad14[0x08];
        CNodeDecl *m_pDecls;   // +0x1c
        CNodeScope *m_pParent; // +0x20
    };

    class CNode
    {
    public:
        unsigned int m_pad00;
        unsigned int m_type;   // +0x04
        CNode *m_p08;          // +0x08
        CNode *m_p0c;          // +0x0c
        CNode *m_p10;          // +0x10
        unsigned int m_u14;    // +0x14
        unsigned int m_u18;    // +0x18
        unsigned int m_u1c;    // +0x1c
        CNodeExprVal *m_p20;   // +0x20
        unsigned char m_pad24[0x0c];
        D3DXTOKEN m_token;     // +0x30

        static D3DXCore::CAlloc *s_pAlloc;

        static void *__stdcall operator new(unsigned int size);
    };

    class CNodeList : public CNode
    {
    public:
        CNodeList(CNode *pNode1, CNode *pNode2, const char *szName);
    };

    class CTErrors
    {
    public:
        long __cdecl Error(D3DXTOKEN *pToken, unsigned int uCode, const char *szFormat, ...);
        long __cdecl Warning(D3DXTOKEN *pToken, unsigned int uCode, const char *szFormat, ...);
    };

    class CCompiler
    {
    public:
        unsigned char m_pad00[0x18];
        CTErrors m_errors; // +0x18
    };

    class CParse
    {
    protected:
        unsigned int m_pad00;
        CCompiler *m_pCompiler; // +0x04
        unsigned char m_pad08[0x08];
        CNodeScope *m_pScope;   // +0x10
        unsigned char m_pad14[0x0c];
        D3DXTOKEN m_token;      // +0x20
        unsigned char m_pad2c[0x14];
        int m_bError;           // +0x40
        int m_bFatal;           // +0x44

        CNode *NonNull(CNode *pNode);
        CNode *ObjectExpr(CNode *pNode);
        void ComputeExprSize(CNode *pNode);
        unsigned int TypeSize(CNode *pType);
        void __cdecl Error(D3DXTOKEN *pToken, unsigned int uCode, const char *szFormat, ...);
        void __cdecl FatalError(D3DXTOKEN *pToken, unsigned int uCode, const char *szFormat, ...);
        long CastToFloat(double *pOut, _D3DXVALUE *pValue, D3DXTOKEN *pToken);
        CNode *FindDecls(D3DXTOKEN *pToken, CNodeScope *pScope);
    };

    CNode *CParse::NonNull(CNode *pNode)
    {
        if (!pNode)
        {
            if (!m_bError)
                FatalError(0, 0, "internal error: production failed!");
            m_bError = 1;
            m_bFatal = 1;
        }
        return pNode;
    }

    CNode *CParse::ObjectExpr(CNode *pNode)
    {
        for (CNodeScope *pScope = m_pScope; pScope != 0; pScope = pScope->m_pParent)
        {
            if (pScope->m_uKind == 2 || pScope->m_uKind == 3 || pScope->m_uKind == 4)
            {
                Error(&m_token, 0xbf8, "object literals are not allowed inside functions");
                return 0;
            }
        }
        return pNode;
    }

    void CParse::ComputeExprSize(CNode *pNode)
    {
        if (pNode && pNode->m_type == 13)
        {
            CNode *pType = pNode->m_p10;
            if (!pType)
            {
                pNode->m_u14 = 0;
                pNode->m_u18 = 0;
            }
            else if (pType->m_type == 9)
            {
                pNode->m_u14 = pType->m_u18;
                pNode->m_u18 = pType->m_u1c;
            }
            else
            {
                pNode->m_u14 = 1;
                pNode->m_u18 = TypeSize(pType);
            }
        }
    }

    long CParse::CastToFloat(double *pOut, _D3DXVALUE *pValue, D3DXTOKEN *pToken)
    {
        switch (pValue->m_type)
        {
        case 0:
            *pOut = pValue->m_bValue ? 1.0 : 0.0;
            return 0;
        case 1:
            *pOut = (double)pValue->m_iValue;
            return 0;
        case 2:
            *pOut = (double)pValue->m_uValue;
            return 0;
        case 3:
            *pOut = pValue->m_fValue;
            return 0;
        default:
            return 0x80004005;
        }
    }

    CNode *CParse::FindDecls(D3DXTOKEN *pToken, CNodeScope *pScope)
    {
        CNodeDecl *pDecl = pScope->m_pDecls;
        while (pDecl != 0)
        {
            int cmp = strcmp(pToken->m_szName, pDecl->m_szName);
            if (cmp == 0)
                return pDecl->m_pDecl;
            if (cmp < 0)
                pDecl = pDecl->m_pLeft;
            else
                pDecl = pDecl->m_pRight;
        }
        return 0;
    }
}

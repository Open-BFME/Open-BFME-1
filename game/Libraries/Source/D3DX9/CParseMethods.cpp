// cl: /O1 /MD /GX-
// Reconstructed from d3dx9.lib (Summer 2003) CParse methods.

#include <stdarg.h>
#include <string.h>

#pragma intrinsic(strcmp)

extern "C" int _vsnprintf(char *buffer, size_t count, const char *format, va_list argptr);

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
    enum _D3DXSCOPE_TYPE
    {
        D3DXSCOPE_DUMMY = 0
    };

    enum _D3DXTYPE_TEMPLATE
    {
        D3DXTT_DUMMY = 0
    };

    enum _D3DXCOMPONENT_TYPE
    {
        D3DXCT_DUMMY = 0
    };

    enum _D3DXEXPR_OP
    {
        D3DXEO_DUMMY = 0
    };

    struct D3DXTOKEN
    {
        unsigned int m_type;   // +0x00
        unsigned int m_pad04;  // +0x04
        union
        {
            const char *m_szName;
            unsigned int m_uValue;
        }; // +0x08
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
        unsigned int m_uKind;   // +0x10
        const char *m_szName;   // +0x14
        unsigned char m_pad18[0x04];
        CNodeDecl *m_pDecls;    // +0x1c
        CNodeScope *m_pParent;  // +0x20

        static void *operator new(unsigned int size);
        CNodeScope(_D3DXSCOPE_TYPE eType, const char *szName, class CNode *pNode, class CNodeTree *pTree, CNodeScope *pParent);
    };

    class CNode
    {
    public:
        unsigned int m_type;   // +0x04
        CNode *m_p08;          // +0x08
        CNode *m_p0c;          // +0x0c
        union
        {
            CNode *m_p10;
            int m_i10;
            unsigned int m_u10;
        }; // +0x10
        union
        {
            unsigned int m_u14;
            CNode *m_p14;
        }; // +0x14
        union
        {
            unsigned int m_u18;
            CNode *m_p18;
        }; // +0x18
        unsigned int m_u1c;    // +0x1c
        union
        {
            CNodeExprVal *m_p20;
            CNode *m_pNode20;
            unsigned int m_u20;
        }; // +0x20
        unsigned char m_pad24[0x08];
        unsigned int m_u2c;    // +0x2c
        D3DXTOKEN m_token;     // +0x30

    protected:
        static D3DXCore::CAlloc *s_pAlloc;

    public:
        virtual void Dummy0();
        virtual CNode *Clone();

        static CNode * __stdcall Copy(CNode *pNode);

        static void *operator new(unsigned int size)
        {
            return s_pAlloc->Alloc(size, 16);
        }
        friend class CNodeScope;
        friend class CNodeList;
        friend class CNodeStatement;
        friend class CNodeArray;
        friend class CNodeType;
        friend class CNodeExpression;
    };

    inline void *CNodeScope::operator new(unsigned int size)
    {
        return CNode::s_pAlloc->Alloc(size, 16);
    }

    class CNodeList
    {
    public:
        void *m_vptr;
        unsigned int m_type;
        CNode *m_p08;
        CNode *m_p0c;
        unsigned int m_u10;

        static void *operator new(unsigned int size)
        {
            return CNode::s_pAlloc->Alloc(size, 16);
        }
        CNodeList(CNode *pNode1, CNode *pNode2, const char *szName);
        operator CNode *() { return reinterpret_cast<CNode *>(this); }
    };

    class CNodeStatement
    {
    public:
        void *m_vptr;
        unsigned int m_type;
        CNode *m_p08;
        CNode *m_p0c;
        CNode *m_p10;
        CNode *m_p14;
        unsigned int m_pad18[3];

        static void *operator new(unsigned int size)
        {
            return CNode::s_pAlloc->Alloc(size, 16);
        }
        CNodeStatement();
        operator CNode *() { return reinterpret_cast<CNode *>(this); }
    };

    class CNodeArray
    {
    public:
        void *m_vptr;
        unsigned int m_type;
        CNode *m_p08;
        CNode *m_p0c;
        CNode *m_p10;
        unsigned int m_u14;

        static void *operator new(unsigned int size)
        {
            return CNode::s_pAlloc->Alloc(size, 16);
        }
        CNodeArray(CNode *pNode, unsigned int uSize);
        operator CNode *() { return reinterpret_cast<CNode *>(this); }
    };

    class CNodeType
    {
    public:
        unsigned char m_pad00[0x24];

        static void *operator new(unsigned int size)
        {
            return CNode::s_pAlloc->Alloc(size, 16);
        }
        CNodeType(_D3DXTYPE_TEMPLATE eTemplate, _D3DXCOMPONENT_TYPE eType, unsigned int uRows, unsigned int uCols, unsigned long uFlags);
        operator CNode *() { return reinterpret_cast<CNode *>(this); }
    };

    class CNodeExpression
    {
    public:
        unsigned char m_pad00[0x50];

        static void *operator new(unsigned int size)
        {
            return CNode::s_pAlloc->Alloc(size, 16);
        }
        CNodeExpression(CNode *pType, _D3DXEXPR_OP eOp, CNode *pArg0, CNode *pArg1, int bLValue, const D3DXTOKEN *pToken);
        operator CNode *() { return reinterpret_cast<CNode *>(this); }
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

    struct D3DXTOKEN_FULL
    {
        unsigned int m_d[8];
    };

    class CNodeUsage
    {
    public:
        unsigned char m_pad00[0x10];
        D3DXTOKEN_FULL m_token; // +0x10
    };

    class CNodeScopeFull
    {
    public:
        unsigned char m_pad00[0x10];
        unsigned int m_uKind;   // +0x10
        const char *m_szName;   // +0x14
        CNode *m_pDeclsList;    // +0x18
        CNodeDecl *m_pDecls;    // +0x1c
        CNodeScopeFull *m_pParent; // +0x20
    };

    class CParse
    {
    protected:
        unsigned int m_pad00;
        CCompiler *m_pCompiler; // +0x04
        unsigned char m_pad08[0x08];
        CNodeScope *m_pScope;   // +0x10
        CNode *m_pUsageStack;   // +0x14
        unsigned int m_bInFunc; // +0x18
        unsigned int m_pad1c;
        D3DXTOKEN m_token;      // +0x20
        unsigned char m_pad2c[0x14];
        int m_bError;           // +0x40
        int m_bFatal;           // +0x44

        CNode *NonNull(CNode *pNode);
        CNode *ObjectExpr(CNode *pNode);
        void ComputeExprSize(CNode *pNode);
        unsigned int TypeSize(CNode *pType);
        CNode *TypeDecl(CNode *pType, CNode *pIds);
        CNode *TypeDim(CNode *pType, CNode *pDim);
        CNode *StructDecl(CNode *pType, CNode *pId);
        CNode *Stmt(CNode *pNode);
        CNode *DiscardStmt();
        CNode *Eval(CNode *pNode);
        long EvalUint(CNode *pNode, unsigned int *pOut);
        CNode *ScalarExpr(CNode *pNode);
        CNode *ScalarExpr(_D3DXCOMPONENT_TYPE eType, unsigned int uType, double dVal, D3DXTOKEN *pToken);
        int IsScalar(CNode *pNode);
        int IsConst(CNode *pNode);
        int IsNumeric(CNode *pNode);
        int IsPartiallyLiteral(CNode *pNode);
        long PushScope(_D3DXSCOPE_TYPE eType, const char *szName);
        long PopScope();
        long AddDeclTree(CNodeScope *pScope, CNode *pNode);
        long PushUsageType(CNode *pNode);
        long ApplyUsage(CNode *pDst, CNode *pSrc);
        long CombineUsages(CNode *pDst, CNode *pSrc);
        long MakeTypeConst(CNode *pNode, int bConst);
        CNode *VectorType(CNode *pType, CNode *pDim);
        void __cdecl Error(const char *szFormat, ...);
        void __cdecl Error(D3DXTOKEN *pToken, unsigned int uCode, const char *szFormat, ...);
        void __cdecl Warning(D3DXTOKEN *pToken, unsigned int uCode, const char *szFormat, ...);
        void __cdecl FatalError(D3DXTOKEN *pToken, unsigned int uCode, const char *szFormat, ...);
        long CastToFloat(double *pOut, _D3DXVALUE *pValue, D3DXTOKEN *pToken);
        long CastToUint(unsigned int *pOut, _D3DXVALUE *pValue, D3DXTOKEN *pToken);
        long CastToValue(_D3DXVALUE *pOut, double dValue, D3DXTOKEN *pToken);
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

    CNode *CParse::StructDecl(CNode *pType, CNode *pId)
    {
        CNode *pIds = reinterpret_cast<CNode *>(new CNodeList(pId, 0, "Ids"));
        if (!pIds)
            return 0;
        CNode *pRet = TypeDecl(pType, pIds);
        pIds->m_p08 = 0;
        return pRet;
    }

    long CParse::PushScope(_D3DXSCOPE_TYPE eType, const char *szName)
    {
        if (m_pScope && !szName)
            szName = m_pScope->m_szName;
        CNodeScope *pScope = new CNodeScope(eType, szName, 0, 0, m_pScope);
        if (!pScope)
        {
            FatalError(0, 0, "internal error: out of memory");
            return 0x8007000e;
        }
        m_pScope = pScope;
        return 0;
    }

    CNode *CParse::ScalarExpr(CNode *pNode)
    {
        double dVal = 0.0;
        unsigned int uType = 0;
        D3DXTOKEN *pTok = &m_token;
        unsigned int uKind = 5;
        if (pNode && pNode->m_type == 3)
        {
            pTok = reinterpret_cast<D3DXTOKEN *>(&pNode->m_u10);
            switch (pTok->m_type)
            {
            case 2:
                uType = pTok->m_uValue;
                uKind = ((uType & 0xBFFFFFFF) | 0x20000000) >> 29;
                break;
            case 3:
                uKind = 4;
                uType = pTok->m_uValue;
                break;
            case 4:
                uKind = 8;
                uType = pTok->m_uValue;
                break;
            case 5:
                uKind = 9;
                dVal = *reinterpret_cast<double *>(&pTok->m_uValue);
                break;
            case 6:
                uKind = 10;
                dVal = *reinterpret_cast<double *>(&pTok->m_uValue);
                break;
            case 7:
                uKind = 11;
                dVal = *reinterpret_cast<double *>(&pTok->m_uValue);
                break;
            case 8:
                uKind = 12;
                dVal = *reinterpret_cast<double *>(&pTok->m_uValue);
                break;
            }
        }
        return ScalarExpr((_D3DXCOMPONENT_TYPE)uKind, uType, dVal, pTok);
    }

    long CParse::EvalUint(CNode *pNode, unsigned int *pOut)
    {
        CNode *pEval = Eval(pNode);
        if (pEval && pEval->m_p10 && pEval->m_p10->m_type == 9 && IsScalar(pEval->m_p10))
        {
            long hr = CastToUint(pOut, &pEval->m_p20->m_pValue->m_value, &pEval->m_token);
            if (hr < 0)
                return hr;
            return 0;
        }
        return 0x80004005;
    }

    CNode *CParse::TypeDim(CNode *pType, CNode *pDim)
    {
        if (EvalUint(pDim, reinterpret_cast<unsigned int *>(&pDim)) < 0)
        {
            Error(0, 0xbf2, "array dimensions must be literal scalar expressions");
            return 0;
        }
        CNodeArray *pArray = new CNodeArray(0, reinterpret_cast<unsigned int>(pDim));
        if (!pArray)
            return 0;
        CNode **ppNode = &pType;
        while (*ppNode && (*ppNode)->m_type == 8)
            ppNode = &(*ppNode)->m_p10;
        pArray->m_p10 = *ppNode;
        *ppNode = *pArray;
        return pType;
    }

    // ?CParse::IsScalar present-unmatched (enables intra-TU edx-preservation in EvalUint)
    int CParse::IsScalar(CNode *pNode)
    {
        if (!pNode || pNode->m_type != 9)
            return 0;
        return pNode->m_u10 == 0;
    }

    unsigned int CParse::TypeSize(CNode *pType)
    {
        unsigned int uSize = 0;
        while (pType && pType->m_type == 1)
        {
            uSize += TypeSize(pType->m_p08);
            pType = pType->m_p0c;
        }
        if (!pType)
            return uSize;
        switch (pType->m_type)
        {
        case 6:
            return uSize + TypeSize(pType->m_p18);
        case 8:
            return uSize + TypeSize(pType->m_p10) * pType->m_u14;
        case 9:
            return uSize + pType->m_u18 * pType->m_u1c;
        case 11:
            return uSize + TypeSize(pType->m_pNode20);
        default:
            FatalError(0, 0, "internal error: unknown node");
            return 0;
        }
    }

    long CParse::PushUsageType(CNode *pNode)
    {
        CNodeList *pList = new CNodeList(0, m_pUsageStack, "UsageType");
        if (!pList)
        {
            NonNull(0);
            return 0x8007000e;
        }
        m_pUsageStack = *pList;
        if (!pNode)
            return 0;
        CNode *pCopy = CNode::Copy(pNode);
        pList->m_p08 = pCopy;
        if (!pCopy)
        {
            NonNull(0);
            return 0x8007000e;
        }
        long hr = ApplyUsage(pCopy, pCopy->m_p18);
        if (hr < 0)
            return hr;
        reinterpret_cast<unsigned char *>(pCopy)[0x11] &= 0xf1;
        return 0;
    }

    long CParse::CombineUsages(CNode *pDst, CNode *pSrc)
    {
        if (pDst->m_u10 & pSrc->m_u10)
            Error(&m_token, 0xbe8, "duplicate usages specified");
        if (pDst->m_p14 && pSrc->m_p14)
        {
            *reinterpret_cast<D3DXTOKEN_FULL *>(&m_token) = reinterpret_cast<CNodeUsage *>(pSrc->m_p14)->m_token;
            Error("syntax error");
        }
        pDst->m_u10 |= pSrc->m_u10;
        if (!pDst->m_p14 && pSrc->m_p14)
        {
            pDst->m_p14 = CNode::Copy(pSrc->m_p14);
            if (!pDst->m_p14)
                return 0x8007000e;
        }
        return 0;
    }

    long CParse::MakeTypeConst(CNode *pNode, int bConst)
    {
        if (!pNode)
            return 0;
        switch (pNode->m_type)
        {
        case 1:
            while (pNode && pNode->m_type == 1)
            {
                MakeTypeConst(pNode->m_p08, bConst);
                pNode = pNode->m_p0c;
            }
            if (pNode)
                MakeTypeConst(pNode, bConst);
            break;
        case 6:
            MakeTypeConst(pNode->m_p18, bConst);
            break;
        case 8:
            MakeTypeConst(pNode->m_p10, bConst);
            break;
        case 9:
            if (bConst)
                reinterpret_cast<unsigned char *>(pNode)[0x21] |= 2;
            else
                reinterpret_cast<unsigned char *>(pNode)[0x21] &= ~2;
            break;
        case 11:
            MakeTypeConst(pNode->m_pNode20, bConst);
            break;
        default:
            FatalError(0, 0, "internal error: unknown node");
            break;
        }
        return 0;
    }
}

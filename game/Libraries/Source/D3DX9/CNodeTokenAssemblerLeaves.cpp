// cl: /O1 /MD
// Reconstructed from d3dx9.lib (Summer 2003) CNodeToken and CAssembler leaf methods.

class Rva00A43B0FSizeOptDeleting;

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
        unsigned int m_dw[8];
    };

    int __stdcall TokenEqual(const D3DXTOKEN *pTok1, const D3DXTOKEN *pTok2);

    enum _D3DXNODE_TYPE
    {
        D3DXNT_NONE = 0,
        D3DXNT_TOKEN = 3,
    };

    class CNode
    {
    public:
        CNode(_D3DXNODE_TYPE type)
            : m_field08(0), m_field0C(0)
        {
            m_Type = type;
        }

        virtual int IsEqual(CNode *pNode);
        virtual CNode *Copy();
        virtual void Emit();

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

    class CNodeToken : public CNode
    {
    public:
        CNodeToken();
        CNodeToken(const D3DXTOKEN *pToken);

        virtual int IsEqual(CNode *pNode);
        virtual CNodeToken *Copy();

    protected:
        D3DXTOKEN m_Token;
    };

    CNodeToken::CNodeToken()
        : CNode(D3DXNT_TOKEN)
    {
    }

    CNodeToken::CNodeToken(const D3DXTOKEN *pToken)
        : CNode(D3DXNT_TOKEN)
    {
        m_Token = *pToken;
    }

    CNodeToken *CNodeToken::Copy()
    {
        CNodeToken *pNode = new CNodeToken();
        if (!pNode)
            return 0;
        pNode->m_Token = m_Token;
        return pNode;
    }

    struct IUnknownLike
    {
        virtual long __stdcall QueryInterface(const void *riid, void **ppvObj) = 0;
        virtual unsigned long __stdcall AddRef() = 0;
        virtual unsigned long __stdcall Release() = 0;
    };

    class CTErrors
    {
    public:
        long __cdecl Error(D3DXTOKEN *pToken, unsigned int dwFlags, const char *szFormat, ...);
    };

    class CAssembler
    {
    public:
        CAssembler();
        ~CAssembler();

    protected:
        long Assure(unsigned int cTokens);
        long Emit(unsigned long dwToken);
        CNode *NonNull(CNode *pNode);

    private:
        CTErrors *m_pErrors;
        unsigned int m_field04;
        IUnknownLike *m_pUnknown;
        unsigned int m_field0C;
        D3DXTOKEN m_Token;
        unsigned int m_pad30;
        unsigned int m_field34;
        unsigned int m_pad38[5];
        unsigned int m_bError;
        unsigned int m_bFailed;
        unsigned int m_pad54;
        unsigned long *m_pBuffer;
        unsigned int m_cTokens;
        unsigned int m_cAlloc;
        unsigned int m_pad64[5];
        Rva00A43B0FSizeOptDeleting *m_pObj78;
    };

    CAssembler::CAssembler()
        : m_pErrors(0)
        , m_field04(0)
        , m_pUnknown(0)
        , m_field34(0)
        , m_pBuffer(0)
        , m_cTokens(0)
        , m_cAlloc(0)
        , m_pObj78(0)
    {
    }

    long CAssembler::Emit(unsigned long dwToken)
    {
        long hr = Assure(1);
        if (hr < 0)
            return hr;
        m_pBuffer[m_cTokens++] = dwToken;
        return 0;
    }

    CNode *CAssembler::NonNull(CNode *pNode)
    {
        if (!pNode)
        {
            if (!m_bError)
            {
                m_pErrors->Error(&m_Token, 0, "internal error: production failed");
                m_bError = 1;
            }
            m_bFailed = 1;
            return 0;
        }
        return pNode;
    }
}

// cl: /O1 /MD /GX-
// Reconstructed from d3dx9.lib (Summer 2003) CFXLProgram and CPPInclude methods.

struct HINSTANCE__;

struct D3DXTARGET_DESC
{
    unsigned int m_u00;
    unsigned int m_u04;
    unsigned int m_u08;
};

extern "C" void __stdcall D3DXGetTargetDescByName(const char *szName, unsigned int uFlags, D3DXTARGET_DESC *pDesc);

namespace D3DXCore
{
    class CAlloc;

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
        unsigned int m_u00;  // +0x00
        const void *m_pData; // +0x04
        unsigned int m_uSize;// +0x08

        CResource();
        ~CResource();
        long Open(HINSTANCE__ *hModule, const void *pName, int uFlags, int bUnicode);
    };
}

namespace D3DXShader
{
    struct D3DXTOKEN;

    class CTErrors
    {
    public:
        long __cdecl Error(D3DXTOKEN *pToken, unsigned int uCode, const char *szFormat, ...);
    };

    class CShaderProgram
    {
    public:
        unsigned char m_pad04[0x10];
        struct SAddress
        {
            unsigned int m_u00;
            unsigned long m_u04;
            unsigned int m_uParent;
            unsigned int m_u0c;
            unsigned int m_u10;
        };
        SAddress **m_ppAddrs;        // +0x14
        unsigned char m_pad18[0x10];
        unsigned int m_u28;          // +0x28
        unsigned int m_u2c;          // +0x2c
        unsigned int m_u30;          // +0x30
        unsigned int m_u34;          // +0x34
        unsigned int m_u38;          // +0x38
        unsigned char m_pad3c[0x30];
        unsigned int m_u6c;          // +0x6c
        unsigned int m_u70;          // +0x70
        unsigned char m_pad74[0x74];
        unsigned int m_ue8;          // +0xe8
        unsigned int *m_pCode;       // +0xec
        unsigned int m_uCodeCount;   // +0xf0
        unsigned char m_padf4[0xbc];

        CShaderProgram();
        virtual long InitCaps();

    protected:
        long Assure(unsigned int uWords);
        long Emit(unsigned long uWord);
    };

    class CFXLProgram : public CShaderProgram
    {
    public:
        unsigned int m_u1b0; // +0x1b0

        CFXLProgram();
        long EmitDouble(double dValue);
        long EmitAddress(unsigned int uIndex, unsigned long uReg);
    protected:
        virtual long InitCaps();
    };

    CFXLProgram::CFXLProgram() : m_u1b0(0)
    {
    }

    long CFXLProgram::InitCaps()
    {
        D3DXTARGET_DESC desc;
        D3DXGetTargetDescByName("tx", 0, &desc);
        m_u30 = 0;
        m_u70 |= 8;
        m_ue8 = desc.m_u04;
        m_u28 = 0x40;
        m_u2c = 0x40;
        m_u6c = (m_u6c & ~3u) | 0x40000100u;
        m_u38 = 0x2000;
        return 0;
    }

    long CFXLProgram::EmitAddress(unsigned int uIndex, unsigned long uReg)
    {
        SAddress *pAddr = m_ppAddrs[uIndex];
        if (pAddr->m_uParent != (unsigned int)-1)
        {
            if (EmitAddress(pAddr->m_uParent, uReg) < 0)
                return 0x8007000e;
        }
        if (Emit(pAddr->m_u04) < 0)
            return 0x8007000e;
        if (Emit(pAddr->m_u10 + pAddr->m_u0c * 4) < 0)
            return 0x8007000e;
        m_pCode[uReg]++;
        return 0;
    }

    struct IIncludeCallback
    {
        virtual long __stdcall Open();
        virtual long __stdcall Close(const void *pData);
    };

    class CPPStream
    {
    public:
        virtual ~CPPStream();
    };

    class CTokenize
    {
    public:
        unsigned char m_pad00[0x38];
        CTokenize();
        ~CTokenize();
        long Initialize(const void *pData, unsigned int uSize, const char *szFile, unsigned int uLine, D3DXCore::CAlloc *pAlloc, CTErrors *pErrors);
    };

    class CPPInclude : public CTokenize
    {
    public:
        CPPStream *m_pStream;         // +0x38
        D3DXCore::CFile m_file;       // +0x3c
        D3DXCore::CResource m_res;    // +0x4c
        IIncludeCallback *m_pInclude; // +0x58
        unsigned int m_u5c;           // +0x5c
        unsigned int m_u60;           // +0x60
        const void *m_pData;          // +0x64
        unsigned int m_uSize;         // +0x68
        CPPInclude *m_pNext;          // +0x6c

        CPPInclude();
        ~CPPInclude();
        long InitializeFromMemory(const void *pData, unsigned int uSize, D3DXCore::CAlloc *pAlloc, CTErrors *pErrors);
        long InitializeFromResource(HINSTANCE__ *hModule, const void *pName, int bUnicode, D3DXCore::CAlloc *pAlloc, CTErrors *pErrors);
    };

    long CPPInclude::InitializeFromMemory(const void *pData, unsigned int uSize, D3DXCore::CAlloc *pAlloc, CTErrors *pErrors)
    {
        if (uSize && !pData)
            return 0x8876086c;
        m_pData = pData;
        m_uSize = uSize;
        long hr = Initialize(pData, uSize, 0, 1, pAlloc, pErrors);
        if (hr < 0)
            return hr;
        return 0;
    }

    long CPPInclude::InitializeFromResource(HINSTANCE__ *hModule, const void *pName, int bUnicode, D3DXCore::CAlloc *pAlloc, CTErrors *pErrors)
    {
        long hr = m_res.Open(hModule, pName, 0, bUnicode);
        if (hr < 0)
        {
            pErrors->Error(0, 0x5e8, "failed to open resource");
            return hr;
        }
        m_pData = m_res.m_pData;
        m_uSize = m_res.m_uSize;
        hr = Initialize(m_pData, m_uSize, 0, 1, pAlloc, pErrors);
        if (hr < 0)
            return hr;
        return 0;
    }
}

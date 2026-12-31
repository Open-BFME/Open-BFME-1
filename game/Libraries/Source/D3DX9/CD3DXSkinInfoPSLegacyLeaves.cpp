// cl: /O1 /MD
// Reconstructed leaf methods of CD3DXSkinInfo and CPSLegacyProgram
// from d3dx9.lib (Summer 2003 SDK).

struct D3DXMATRIX
{
    float m[4][4];
};

struct _D3DVERTEXELEMENT9
{
    unsigned short Stream;
    unsigned short Offset;
    unsigned char Type;
    unsigned char Method;
    unsigned char Usage;
    unsigned char UsageIndex;
};

extern "C" long __stdcall D3DXDeclaratorFromFVF(unsigned long FVF, _D3DVERTEXELEMENT9 pDeclarator[65]);

class CBone
{
public:
    unsigned long m_cInfluences;
    unsigned char m_pad0[0x0C];
    D3DXMATRIX m_matOffset;
};

class CD3DXSkinInfo
{
public:
    CD3DXSkinInfo();
    virtual unsigned long __stdcall Release();
    virtual void __stdcall VSlot1();
    virtual void __stdcall VSlot2();
    virtual void __stdcall VSlot3();
    virtual void __stdcall VSlot4();
    virtual void __stdcall VSlot5();
    virtual void __stdcall VSlot6();
    virtual void __stdcall VSlot7();
    virtual void __stdcall VSlot8();
    virtual void __stdcall VSlot9();
    virtual void __stdcall VSlot10();
    virtual void __stdcall VSlot11();
    virtual void __stdcall VSlot12();
    virtual void __stdcall VSlot13();
    virtual void __stdcall VSlot14();
    virtual void __stdcall VSlot15();
    virtual long __stdcall SetFVF(unsigned long FVF);
    virtual void __stdcall VSlot17();
    virtual long __stdcall SetDeclaration(const _D3DVERTEXELEMENT9* const pDeclaration);
    virtual long __stdcall SetBoneOffsetMatrix(unsigned long iBone, const D3DXMATRIX* pBoneTransform);
    virtual long __stdcall SetMinBoneInfluence(float MinBoneInfluence);
    virtual ~CD3DXSkinInfo();

    long Init(unsigned long cBones);
    long Init(unsigned long cVertices, const _D3DVERTEXELEMENT9* const pDeclaration, unsigned long cBones);

protected:
    CBone* m_rgBones;
    unsigned char m_pad0[0x08];
    unsigned long m_p10;
    unsigned long m_p14;
    unsigned long m_p18;
    unsigned long m_cVertices;
    unsigned long m_dwFVF;
    _D3DVERTEXELEMENT9 m_pDeclaration[65];
    unsigned long m_dwPad22C;
    unsigned long m_dwFlags;
    unsigned long m_cRef;
    float m_fMinBoneInfluence;
    unsigned long m_dwPad23C;
    unsigned long m_dwPad240;
};

CD3DXSkinInfo::CD3DXSkinInfo()
{
    m_fMinBoneInfluence = 0.0f;
    m_rgBones = 0;
    m_dwPad23C = 0;
    m_p10 = 0;
    m_p14 = 0;
    m_p18 = 0;
    m_dwFlags = 0;
    m_dwPad240 = 0;
    m_cVertices = 0;
}

long CD3DXSkinInfo::Init(unsigned long cVertices, const _D3DVERTEXELEMENT9* const pDeclaration, unsigned long cBones)
{
    m_cVertices = cVertices;
    SetDeclaration(pDeclaration);
    return Init(cBones);
}

long __stdcall CD3DXSkinInfo::SetFVF(unsigned long FVF)
{
    m_dwFVF = FVF;
    m_dwFlags &= ~4;
    long hr = D3DXDeclaratorFromFVF(FVF, m_pDeclaration);
    if (hr < 0)
    {
        return hr;
    }
    return 0;
}

long __stdcall CD3DXSkinInfo::SetBoneOffsetMatrix(unsigned long iBone, const D3DXMATRIX* pBoneTransform)
{
    m_rgBones[iBone].m_matOffset = *pBoneTransform;
    return 0;
}

namespace D3DXShader
{
    class CInstruction
    {
    public:
        unsigned char m_pad0[0x0C];
        unsigned int m_dw0C;
        unsigned int m_dw10;
        unsigned char m_pad1[0x24];
        unsigned int m_uOrigin;
    };

    class CShaderProgram
    {
    public:
        virtual ~CShaderProgram();

    protected:
        long Emit(unsigned long dwToken);
        long ValidateInst();

        unsigned char m_pad0[0x04];
        unsigned int m_cInstructions;
        unsigned char m_pad1[0x08];
        CInstruction** m_ppInstructions;
        unsigned char m_pad2[0xA8];
        unsigned long m_dwVersion;
        unsigned char m_pad3[0x1C];
    };

    class CPSLegacyDesc
    {
    public:
        unsigned char m_pad0[0x24];
        unsigned int m_dwFlags;
    };

    class CPSLegacyProgram : public CShaderProgram
    {
    protected:
        virtual unsigned long CoIssue(unsigned long dwToken);
        virtual long EmitVersion();

        CPSLegacyDesc* m_pDesc;
    };

    unsigned long CPSLegacyProgram::CoIssue(unsigned long dwToken)
    {
        return (m_pDesc->m_dwFlags == 1) ? (dwToken | 0x40000000) : dwToken;
    }

    long CPSLegacyProgram::EmitVersion()
    {
        long hr = Emit(m_dwVersion);
        if (hr < 0)
        {
            return hr;
        }
        hr = ValidateInst();
        if (hr < 0)
        {
            return hr;
        }
        return 0;
    }

}

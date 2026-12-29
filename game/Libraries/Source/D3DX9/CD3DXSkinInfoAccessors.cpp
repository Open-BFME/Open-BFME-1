// cl: /O1 /MD

struct D3DXMATRIX {
    float m[4][4];
};

struct _D3DVERTEXELEMENT9 {
    unsigned short Stream;
    unsigned short Offset;
    unsigned char Type;
    unsigned char Method;
    unsigned char Usage;
    unsigned char UsageIndex;
};

void __stdcall CopyDecls(_D3DVERTEXELEMENT9* pDest, const _D3DVERTEXELEMENT9* pSrc);

class CBone {
public:
    unsigned long m_cInfluences;
    unsigned char m_pad0[8];
    const char* m_szName;
    D3DXMATRIX m_matOffset;
};

class CD3DXSkinInfo {
public:
    CBone* m_rgBones;
    unsigned long m_cBones;
    unsigned char m_pad0[0x14];
    unsigned long m_dwFVF;
    _D3DVERTEXELEMENT9 m_pDeclaration[65];
    unsigned long m_pad1;
    unsigned long m_dwFlags;
    unsigned long m_cRef;
    float m_fMinBoneInfluence;

    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall GetFVF();
    virtual long __stdcall GetDeclaration(_D3DVERTEXELEMENT9* const pDeclaration);
    virtual const char* __stdcall GetBoneName(unsigned long iBone);
    virtual D3DXMATRIX* __stdcall GetBoneOffsetMatrix(unsigned long iBone);
    virtual unsigned long __stdcall GetNumBoneInfluences(unsigned long iBone);
    virtual float __stdcall GetMinBoneInfluence();

    long Init(unsigned long cVertices, const _D3DVERTEXELEMENT9* const pDeclaration, unsigned long cBones);
    long Init(unsigned long cVertices, const _D3DVERTEXELEMENT9* const pDeclaration, CBone* rgBones, unsigned long cBones);
};

unsigned long __stdcall CD3DXSkinInfo::AddRef() {
    return ++m_cRef;
}

unsigned long __stdcall CD3DXSkinInfo::GetFVF() {
    return m_dwFVF;
}

long __stdcall CD3DXSkinInfo::GetDeclaration(_D3DVERTEXELEMENT9* const pDeclaration) {
    CopyDecls(pDeclaration, m_pDeclaration);
    return 0;
}

const char* __stdcall CD3DXSkinInfo::GetBoneName(unsigned long iBone) {
    return m_rgBones[iBone].m_szName;
}

D3DXMATRIX* __stdcall CD3DXSkinInfo::GetBoneOffsetMatrix(unsigned long iBone) {
    return &m_rgBones[iBone].m_matOffset;
}

unsigned long __stdcall CD3DXSkinInfo::GetNumBoneInfluences(unsigned long iBone) {
    return (iBone < m_cBones) ? m_rgBones[iBone].m_cInfluences : 0;
}

float __stdcall CD3DXSkinInfo::GetMinBoneInfluence() {
    return m_fMinBoneInfluence;
}

long CD3DXSkinInfo::Init(unsigned long cVertices, const _D3DVERTEXELEMENT9* const pDeclaration, CBone* rgBones, unsigned long cBones) {
    m_rgBones = rgBones;
    return Init(cVertices, pDeclaration, cBones);
}

// cl: /O1 /Op /MD
#include <string.h>
#pragma intrinsic(memcpy, memset, strlen)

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

struct ID3DXBuffer;
struct ID3DXMesh {
    virtual long __stdcall QueryInterface(const void* riid, void** ppvObj) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall DrawSubset(unsigned long AttribId) = 0;
    virtual unsigned long __stdcall GetNumFaces() = 0;
    virtual unsigned long __stdcall GetNumVertices() = 0;
    virtual unsigned long __stdcall GetFVF() = 0;
    virtual long __stdcall GetDeclaration(_D3DVERTEXELEMENT9* Declaration) = 0;
    virtual unsigned long __stdcall GetNumBytesPerVertex() = 0;
    virtual unsigned long __stdcall GetOptions() = 0;
};

struct D3DINDEXBUFFER_DESC {
    int Format;
    int Type;
    unsigned long Usage;
    int Pool;
    unsigned int Size;
};

struct IDirect3DIndexBuffer9 {
    virtual long __stdcall QueryInterface(const void* riid, void** ppvObj) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall GetDevice(void** ppDevice) = 0;
    virtual long __stdcall SetPrivateData(const void* refguid, const void* pData, unsigned long SizeOfData, unsigned long Flags) = 0;
    virtual long __stdcall GetPrivateData(const void* refguid, void* pData, unsigned long* pSizeOfData) = 0;
    virtual long __stdcall FreePrivateData(const void* refguid) = 0;
    virtual unsigned long __stdcall SetPriority(unsigned long PriorityNew) = 0;
    virtual unsigned long __stdcall GetPriority() = 0;
    virtual void __stdcall PreLoad() = 0;
    virtual int __stdcall GetType() = 0;
    virtual long __stdcall Lock(unsigned int OffsetToLock, unsigned int SizeToLock, void** ppbData, unsigned long Flags) = 0;
    virtual long __stdcall Unlock() = 0;
    virtual long __stdcall GetDesc(D3DINDEXBUFFER_DESC* pDesc) = 0;
};

template <class UINT_IDX, int b16BitIndex, int UNUSED>
class GXTri3Mesh;

int __stdcall BValidMeshDecl(const _D3DVERTEXELEMENT9* const pDecl, char* pszError);
long __stdcall D3DXFVFFromDeclaratorEx(const _D3DVERTEXELEMENT9* pDeclarator, unsigned long* pFVF, int bAllowMultiStream);
void __stdcall CopyDecls(_D3DVERTEXELEMENT9* pDest, const _D3DVERTEXELEMENT9* pSrc);

struct ID3DXSkinInfo {
    virtual long __stdcall QueryInterface(const void* riid, void** ppvObj) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall SetBoneInfluence(unsigned long bone, unsigned long numInfluences, const unsigned long* vertices, const float* weights) = 0;
    virtual long __stdcall SetBoneVertexInfluence(unsigned long boneNum, unsigned long influenceNum, float weight) = 0;
    virtual unsigned long __stdcall GetNumBoneInfluences(unsigned long bone) = 0;
    virtual long __stdcall GetBoneInfluence(unsigned long bone, unsigned long* vertices, float* weights) = 0;
    virtual long __stdcall GetBoneVertexInfluence(unsigned long boneNum, unsigned long influenceNum, float* pWeight, unsigned long* pVertexNum) = 0;
    virtual long __stdcall GetMaxVertexInfluences(unsigned long* maxVertexInfluences) = 0;
    virtual unsigned long __stdcall GetNumBones() = 0;
    virtual long __stdcall FindBoneVertexInfluenceIndex(unsigned long boneNum, unsigned long vertexNum, unsigned long* pInfluenceIndex) = 0;
    virtual long __stdcall SetBoneName(unsigned long Bone, const char* pName) = 0;
    virtual const char* __stdcall GetBoneName(unsigned long Bone) = 0;
    virtual long __stdcall SetBoneOffsetMatrix(unsigned long Bone, const D3DXMATRIX* pBoneTransform) = 0;
};

extern "C" long __stdcall D3DXCreateSkinInfo(unsigned long NumVertices, const _D3DVERTEXELEMENT9* pDeclaration, unsigned long NumBones, ID3DXSkinInfo** ppSkinInfo);

class CBone {
public:
    CBone();
    ~CBone();
    unsigned long m_cInfluences;
    unsigned long* m_pVertices;
    float* m_pWeights;
    char* m_szName;
    D3DXMATRIX m_matOffset;
};

class CD3DXSkinInfo {
public:
    CBone* m_rgBones;             // +0x04
    unsigned long m_cBones;       // +0x08
    unsigned long m_cVertices;    // +0x0c
    void* m_pVertexWeights;       // +0x10
    void* m_pVertexIndices;       // +0x14
    void* m_pBoneRemap;           // +0x18
    unsigned long m_pad0;         // +0x1c
    unsigned long m_dwFVF;        // +0x20
    _D3DVERTEXELEMENT9 m_pDeclaration[65]; // +0x24
    unsigned long m_pad1;         // +0x22c
    unsigned long m_dwFlags;      // +0x230
    unsigned long m_cRef;         // +0x234
    float m_fMinBoneInfluence;    // +0x238
    void* m_pScratch;             // +0x23c

    virtual long __stdcall QueryInterface(const void* riid, void** ppvObj);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
    virtual long __stdcall SetBoneInfluence(unsigned long bone, unsigned long numInfluences, const unsigned long* vertices, const float* weights);
    virtual long __stdcall SetBoneVertexInfluence(unsigned long boneNum, unsigned long influenceNum, float weight);
    virtual unsigned long __stdcall GetNumBoneInfluences(unsigned long bone);
    virtual long __stdcall GetBoneInfluence(unsigned long bone, unsigned long* vertices, float* weights);
    virtual long __stdcall GetBoneVertexInfluence(unsigned long boneNum, unsigned long influenceNum, float* pWeight, unsigned long* pVertexNum);
    virtual long __stdcall GetMaxVertexInfluences(unsigned long* maxVertexInfluences);
    virtual unsigned long __stdcall GetNumBones();
    virtual long __stdcall FindBoneVertexInfluenceIndex(unsigned long boneNum, unsigned long vertexNum, unsigned long* pInfluenceIndex);
    virtual long __stdcall GetMaxFaceInfluences(IDirect3DIndexBuffer9* pIB, unsigned long NumFaces, unsigned long* maxFaceInfluences);
    virtual long __stdcall SetMinBoneInfluence(float MinInfl);
    virtual float __stdcall GetMinBoneInfluence();
    virtual long __stdcall SetBoneName(unsigned long Bone, const char* pName);
    virtual const char* __stdcall GetBoneName(unsigned long Bone);
    virtual long __stdcall SetBoneOffsetMatrix(unsigned long Bone, const D3DXMATRIX* pBoneTransform);
    virtual D3DXMATRIX* __stdcall GetBoneOffsetMatrix(unsigned long Bone);
    virtual long __stdcall Clone(ID3DXSkinInfo** ppSkinInfo);
    virtual long __stdcall Remap(unsigned long NumVertices, unsigned long* pVertexRemap);
    virtual long __stdcall SetFVF(unsigned long FVF);
    virtual long __stdcall SetDeclaration(const _D3DVERTEXELEMENT9* pDeclaration);
    virtual unsigned long __stdcall GetFVF();
    virtual long __stdcall GetDeclaration(_D3DVERTEXELEMENT9* const pDeclaration);
    virtual long __stdcall UpdateSkinnedMesh(const D3DXMATRIX* pBoneTransforms, const D3DXMATRIX* pBoneInvTransforms, const void* pVerticesSrc, void* pVerticesDst);
    virtual long __stdcall GetMaxFaceInfluences16(const void* pIndices, unsigned long NumFaces, unsigned long* maxFaceInfluences);
    virtual long __stdcall GetMaxFaceInfluences32(const void* pIndices, unsigned long NumFaces, unsigned long* maxFaceInfluences);
    virtual long __stdcall ConvertToBlendedMesh(
        ID3DXMesh* pMesh,
        unsigned long Options,
        const unsigned long* pAdjacencyIn,
        unsigned long* pAdjacencyOut,
        unsigned long* pFaceRemap,
        ID3DXBuffer** ppVertexRemap,
        unsigned long* pMaxVertexInfl,
        unsigned long* pNumBoneCombinations,
        ID3DXBuffer** ppBoneCombinationTable,
        ID3DXMesh** ppMesh);
    virtual long __stdcall ConvertToIndexedBlendedMesh(
        ID3DXMesh* pMesh,
        unsigned long Options,
        unsigned long paletteSize,
        const unsigned long* pAdjacencyIn,
        unsigned long* pAdjacencyOut,
        unsigned long* pFaceRemap,
        ID3DXBuffer** ppVertexRemap,
        unsigned long* pMaxVertexInfl,
        unsigned long* pNumBoneCombinations,
        ID3DXBuffer** ppBoneCombinationTable,
        ID3DXMesh** ppMesh);

    ~CD3DXSkinInfo();

    long __stdcall ConvertToBlendedMesh16(
        GXTri3Mesh<unsigned short, 1, 0xffff>* pMesh,
        unsigned long Options,
        const unsigned long* pAdjacencyIn,
        unsigned long* pAdjacencyOut,
        unsigned long* pFaceRemap,
        ID3DXBuffer** ppVertexRemap,
        unsigned long* pMaxVertexInfl,
        unsigned long* pNumBoneCombinations,
        ID3DXBuffer** ppBoneCombinationTable,
        ID3DXMesh** ppMesh);
    long __stdcall ConvertToBlendedMesh32(
        GXTri3Mesh<unsigned int, 0, -1>* pMesh,
        unsigned long Options,
        const unsigned long* pAdjacencyIn,
        unsigned long* pAdjacencyOut,
        unsigned long* pFaceRemap,
        ID3DXBuffer** ppVertexRemap,
        unsigned long* pMaxVertexInfl,
        unsigned long* pNumBoneCombinations,
        ID3DXBuffer** ppBoneCombinationTable,
        ID3DXMesh** ppMesh);
    long __stdcall ConvertToIndexedBlendedMesh16(
        GXTri3Mesh<unsigned short, 1, 0xffff>* pMesh,
        unsigned long Options,
        unsigned long paletteSize,
        const unsigned long* pAdjacencyIn,
        unsigned long* pAdjacencyOut,
        unsigned long* pFaceRemap,
        ID3DXBuffer** ppVertexRemap,
        unsigned long* pMaxVertexInfl,
        unsigned long* pNumBoneCombinations,
        ID3DXBuffer** ppBoneCombinationTable,
        ID3DXMesh** ppMesh);
    long __stdcall ConvertToIndexedBlendedMesh32(
        GXTri3Mesh<unsigned int, 0, -1>* pMesh,
        unsigned long Options,
        unsigned long paletteSize,
        const unsigned long* pAdjacencyIn,
        unsigned long* pAdjacencyOut,
        unsigned long* pFaceRemap,
        ID3DXBuffer** ppVertexRemap,
        unsigned long* pMaxVertexInfl,
        unsigned long* pNumBoneCombinations,
        ID3DXBuffer** ppBoneCombinationTable,
        ID3DXMesh** ppMesh);
};

long __stdcall CD3DXSkinInfo::GetBoneInfluence(unsigned long bone, unsigned long* vertices, float* weights) {
    if (bone < m_cBones) {
        memcpy(vertices, m_rgBones[bone].m_pVertices, m_rgBones[bone].m_cInfluences * sizeof(unsigned long));
        memcpy(weights, m_rgBones[bone].m_pWeights, m_rgBones[bone].m_cInfluences * sizeof(float));
        return 0;
    }
    return (long)0x8876086c;
}

long __stdcall CD3DXSkinInfo::Clone(ID3DXSkinInfo** ppSkinInfo) {
    long hr = D3DXCreateSkinInfo(m_pad0, m_pDeclaration, m_cBones, ppSkinInfo);
    if (hr < 0) {
        return hr;
    }
    for (unsigned long i = 0; i < m_cBones; i++) {
        (*ppSkinInfo)->SetBoneInfluence(i, m_rgBones[i].m_cInfluences, m_rgBones[i].m_pVertices, m_rgBones[i].m_pWeights);
        (*ppSkinInfo)->SetBoneName(i, m_rgBones[i].m_szName);
        (*ppSkinInfo)->SetBoneOffsetMatrix(i, &m_rgBones[i].m_matOffset);
    }
    return 0;
}

CD3DXSkinInfo::~CD3DXSkinInfo() {
    if (m_rgBones) {
        delete[] m_rgBones;
    }
    m_rgBones = 0;
    delete m_pVertexWeights;
    m_pVertexWeights = 0;
    delete m_pVertexIndices;
    m_pVertexIndices = 0;
    delete m_pBoneRemap;
    m_pBoneRemap = 0;
    if (m_pScratch) {
        delete m_pScratch;
    }
}

long __stdcall CD3DXSkinInfo::SetMinBoneInfluence(float MinInfl) {
    m_dwFlags &= ~4UL;
    m_fMinBoneInfluence = MinInfl;
    return 0;
}

long __stdcall CD3DXSkinInfo::SetDeclaration(const _D3DVERTEXELEMENT9* pDeclaration) {
    if (!BValidMeshDecl(pDeclaration, 0)) {
        return (long)0x8876086c;
    }
    if (D3DXFVFFromDeclaratorEx(pDeclaration, &m_dwFVF, 1) < 0) {
        m_dwFVF = 0;
    }
    CopyDecls(m_pDeclaration, pDeclaration);
    m_dwFlags &= ~4UL;
    return 0;
}

long __stdcall CD3DXSkinInfo::GetMaxFaceInfluences(IDirect3DIndexBuffer9* pIB, unsigned long NumFaces, unsigned long* maxFaceInfluences) {
    D3DINDEXBUFFER_DESC desc;
    void* pbIndices;
    pIB->GetDesc(&desc);
    long hr = pIB->Lock(0, 0, &pbIndices, 0x10);
    if (hr < 0) {
        return hr;
    }
    if (desc.Format == 101) {
        GetMaxFaceInfluences16(pbIndices, NumFaces, maxFaceInfluences);
    } else {
        GetMaxFaceInfluences32(pbIndices, NumFaces, maxFaceInfluences);
    }
    pIB->Unlock();
    return 0;
}

long __stdcall CD3DXSkinInfo::ConvertToBlendedMesh(
    ID3DXMesh* pMesh,
    unsigned long Options,
    const unsigned long* pAdjacencyIn,
    unsigned long* pAdjacencyOut,
    unsigned long* pFaceRemap,
    ID3DXBuffer** ppVertexRemap,
    unsigned long* pMaxVertexInfl,
    unsigned long* pNumBoneCombinations,
    ID3DXBuffer** ppBoneCombinationTable,
    ID3DXMesh** ppMesh) {
    if (pMesh->GetOptions() & 1) {
        return ConvertToBlendedMesh32(
            (GXTri3Mesh<unsigned int, 0, -1>*)pMesh,
            Options,
            pAdjacencyIn,
            pAdjacencyOut,
            pFaceRemap,
            ppVertexRemap,
            pMaxVertexInfl,
            pNumBoneCombinations,
            ppBoneCombinationTable,
            ppMesh);
    }
    return ConvertToBlendedMesh16(
        (GXTri3Mesh<unsigned short, 1, 0xffff>*)pMesh,
        Options,
        pAdjacencyIn,
        pAdjacencyOut,
        pFaceRemap,
        ppVertexRemap,
        pMaxVertexInfl,
        pNumBoneCombinations,
        ppBoneCombinationTable,
        ppMesh);
}

long __stdcall CD3DXSkinInfo::ConvertToIndexedBlendedMesh(
    ID3DXMesh* pMesh,
    unsigned long Options,
    unsigned long paletteSize,
    const unsigned long* pAdjacencyIn,
    unsigned long* pAdjacencyOut,
    unsigned long* pFaceRemap,
    ID3DXBuffer** ppVertexRemap,
    unsigned long* pMaxVertexInfl,
    unsigned long* pNumBoneCombinations,
    ID3DXBuffer** ppBoneCombinationTable,
    ID3DXMesh** ppMesh) {
    if (pMesh->GetOptions() & 1) {
        return ConvertToIndexedBlendedMesh32(
            (GXTri3Mesh<unsigned int, 0, -1>*)pMesh,
            Options,
            paletteSize,
            pAdjacencyIn,
            pAdjacencyOut,
            pFaceRemap,
            ppVertexRemap,
            pMaxVertexInfl,
            pNumBoneCombinations,
            ppBoneCombinationTable,
            ppMesh);
    }
    return ConvertToIndexedBlendedMesh16(
        (GXTri3Mesh<unsigned short, 1, 0xffff>*)pMesh,
        Options,
        paletteSize,
        pAdjacencyIn,
        pAdjacencyOut,
        pFaceRemap,
        ppVertexRemap,
        pMaxVertexInfl,
        pNumBoneCombinations,
        ppBoneCombinationTable,
        ppMesh);
}

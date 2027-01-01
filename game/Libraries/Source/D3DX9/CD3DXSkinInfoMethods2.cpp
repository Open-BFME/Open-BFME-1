// cl: /O1 /GX- /Ob0 /MD
// Reconstructed remaining methods of CD3DXSkinInfo (d3dx9.lib, Summer 2003 SDK).

#include <string.h>
#pragma intrinsic(memcpy, memset, strlen)

struct D3DXMATRIX {
    float m[4][4];
};

class CBone {
public:
    CBone();
    ~CBone();
    unsigned long m_cInfluences;   // +0x00
    unsigned long* m_pVertices;    // +0x04
    float* m_pWeights;             // +0x08
    char* m_szName;                // +0x0c
    D3DXMATRIX m_matOffset;        // +0x10 (0x40 bytes)
};

class CD3DXSkinInfo {
public:
    virtual void VSlot0();
    virtual void VSlot1();
    virtual unsigned long __stdcall Release();
    virtual long __stdcall SetBoneInfluence(unsigned long bone, unsigned long numInfluences, const unsigned long* vertices, const float* weights);
    virtual long __stdcall SetBoneVertexInfluence(unsigned long boneNum, unsigned long influenceNum, float weight);
    virtual unsigned long __stdcall GetNumBoneInfluences(unsigned long bone);
    virtual long __stdcall GetBoneInfluence(unsigned long bone, unsigned long* vertices, float* weights);
    virtual long __stdcall GetBoneVertexInfluence(unsigned long boneNum, unsigned long influenceNum, float* pWeight, unsigned long* pVertexNum);
    virtual long __stdcall GetMaxVertexInfluences(unsigned long* maxVertexInfluences);
    virtual unsigned long __stdcall GetNumBones();
    virtual long __stdcall FindBoneVertexInfluenceIndex(unsigned long boneNum, unsigned long vertexNum, unsigned long* pInfluenceIndex);
    virtual long __stdcall GetMaxFaceInfluences(void* pIB, unsigned long NumFaces, unsigned long* maxFaceInfluences);
    virtual long __stdcall SetMinBoneInfluence(float MinInfl);
    virtual float __stdcall GetMinBoneInfluence();
    virtual long __stdcall SetBoneName(unsigned long Bone, const char* pName);

    virtual ~CD3DXSkinInfo();

    long Init(unsigned long NumBones);

    CBone* m_rgBones;                 // +0x04
    unsigned long m_cBones;           // +0x08
    unsigned long m_cMaxVertexInfl;   // +0x0c
    unsigned long* m_pVertexCounts;   // +0x10
    void* m_pBoneCombinations;        // +0x14
    void* m_pBoneRemap;               // +0x18
    unsigned long m_cVertices;        // +0x1c
    unsigned char m_pad20[0x210];     // +0x20..0x22f
    unsigned long m_dwFlags;          // +0x230
    unsigned long m_cRef;             // +0x234
};

long __stdcall CD3DXSkinInfo::SetBoneName(unsigned long Bone, const char* pName)
{
    if (m_rgBones[Bone].m_szName != 0)
        delete[] m_rgBones[Bone].m_szName;

    if (pName != 0)
    {
        unsigned int cLen = (unsigned int)strlen(pName) + 1;
        m_rgBones[Bone].m_szName = new char[cLen];
        char* pszDest = m_rgBones[Bone].m_szName;
        if (pszDest == 0)
            return (long)0x8007000EL;
        memcpy(pszDest, pName, cLen);
    }
    else
    {
        m_rgBones[Bone].m_szName = 0;
    }
    return 0;
}

long CD3DXSkinInfo::Init(unsigned long NumBones)
{
    m_cRef = 1;
    if (NumBones != 0 && m_rgBones == 0)
    {
        m_rgBones = new CBone[NumBones];
        if (m_rgBones == 0)
            return (long)0x8007000EL;
    }
    m_cBones = NumBones;

    m_pVertexCounts = new unsigned long[m_cVertices];
    if (m_pVertexCounts == 0)
        return (long)0x8007000EL;

    memset(m_pVertexCounts, 0, m_cVertices * sizeof(unsigned long));
    return 0;
}

long __stdcall CD3DXSkinInfo::GetMaxVertexInfluences(unsigned long* maxVertexInfluences)
{
    if ((m_dwFlags & 1) == 0)
    {
        m_cMaxVertexInfl = 0;
        memset(m_pVertexCounts, 0, m_cVertices * sizeof(unsigned long));

        for (unsigned long iBone = 0; iBone < m_cBones; iBone++)
        {
            CBone* pBone = &m_rgBones[iBone];
            for (unsigned long iInfl = 0; iInfl < pBone->m_cInfluences; iInfl++)
            {
                m_pVertexCounts[pBone->m_pVertices[iInfl]]++;
                unsigned long c = m_pVertexCounts[pBone->m_pVertices[iInfl]];
                if (c > m_cMaxVertexInfl)
                {
                    m_cMaxVertexInfl = c;
                }
            }
        }
        m_dwFlags |= 1;
    }

    if (maxVertexInfluences != 0)
    {
        *maxVertexInfluences = m_cMaxVertexInfl;
    }
    return 0;
}

long __stdcall CD3DXSkinInfo::SetBoneInfluence(
    unsigned long bone,
    unsigned long numInfluences,
    const unsigned long* vertices,
    const float* weights)
{
    CBone* pBone = &m_rgBones[bone];
    if (pBone->m_cInfluences != 0)
    {
        delete[] pBone->m_pVertices;
        delete[] pBone->m_pWeights;
        pBone->m_cInfluences = 0;
    }

    pBone->m_pVertices = new unsigned long[numInfluences];
    if (pBone->m_pVertices == 0)
        return (long)0x8007000EL;

    pBone->m_pWeights = new float[numInfluences];
    if (pBone->m_pWeights == 0)
    {
        delete[] pBone->m_pVertices;
        return (long)0x8007000EL;
    }

    pBone->m_cInfluences = numInfluences;
    memcpy(pBone->m_pVertices, vertices, numInfluences * sizeof(unsigned long));
    memcpy(pBone->m_pWeights, weights, numInfluences * sizeof(float));

    m_dwFlags = 0;
    delete m_pBoneCombinations;
    m_pBoneCombinations = 0;
    delete m_pBoneRemap;
    m_pBoneRemap = 0;
    return 0;
}

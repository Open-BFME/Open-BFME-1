// cl: /O1 /MD
extern "C" void* __cdecl memset(void*, int, unsigned int);
#pragma intrinsic(memset)

struct _D3DVERTEXELEMENT9 {
    unsigned short Stream;
    unsigned short Offset;
    unsigned char Type;
    unsigned char Method;
    unsigned char Usage;
    unsigned char UsageIndex;
};

class CD3DXCrackDecl {
public:
    unsigned char m_pad0[0x08];
    unsigned char* m_pStreams[16];
    unsigned int m_dwStrides[16];
    unsigned char m_pad88[0x38];
    unsigned int m_cBytesPerVertex;

    long SetStreamSource(unsigned int iStream, void* pData, unsigned int Stride);
    const _D3DVERTEXELEMENT9* GetSemanticElement(unsigned int Usage, unsigned int UsageIndex);
    void Decode(const _D3DVERTEXELEMENT9* pDecl, unsigned int iIndex, float* pOut, unsigned int cOut);
    void Encode(const _D3DVERTEXELEMENT9* pDecl, unsigned int iIndex, const float* pIn, unsigned int cIn);
};

class CD3DXCrackDecl1 : public CD3DXCrackDecl {
public:
    CD3DXCrackDecl1(const _D3DVERTEXELEMENT9* pDecl);
};

struct SVertexCopyContext {
    CD3DXCrackDecl1 m_src;
    CD3DXCrackDecl1 m_dst;
    unsigned int m_cElems;
    const _D3DVERTEXELEMENT9* m_pSrcElems[65];
    const _D3DVERTEXELEMENT9* m_pDstElems[65];

    SVertexCopyContext(const _D3DVERTEXELEMENT9* pSrcDecl, const _D3DVERTEXELEMENT9* pDstDecl);
    void SetStreamSource(unsigned char* pSrc, unsigned char* pDst);
    void CopyVertex(unsigned int iSrc, unsigned int iDst, int bClear);
};

SVertexCopyContext::SVertexCopyContext(const _D3DVERTEXELEMENT9* pSrcDecl, const _D3DVERTEXELEMENT9* pDstDecl)
    : m_src(pSrcDecl), m_dst(pDstDecl), m_cElems(0) {
    const _D3DVERTEXELEMENT9* pSrcElem = pSrcDecl;
    while (pSrcElem->Stream != 0xFF) {
        const _D3DVERTEXELEMENT9* pDstElem = m_dst.GetSemanticElement(pSrcElem->Usage, pSrcElem->UsageIndex);
        if (pDstElem != 0 && pSrcElem->Method != 4 && pDstElem->Method != 4) {
            m_pSrcElems[m_cElems] = pSrcElem;
            m_pDstElems[m_cElems] = pDstElem;
            m_cElems++;
        }
        pSrcElem++;
    }
}

void SVertexCopyContext::SetStreamSource(unsigned char* pSrc, unsigned char* pDst) {
    m_src.SetStreamSource(0, pSrc, 0);
    m_dst.SetStreamSource(0, pDst, 0);
}

void SVertexCopyContext::CopyVertex(unsigned int iSrc, unsigned int iDst, int bClear) {
    if (bClear) {
        memset(m_dst.m_pStreams[0] + iDst * m_dst.m_dwStrides[0], 0, m_dst.m_cBytesPerVertex);
    }
    for (unsigned int i = 0; i < m_cElems; i++) {
        float f[4];
        m_src.Decode(m_pSrcElems[i], iSrc, f, 4);
        const _D3DVERTEXELEMENT9* pSrc = m_pSrcElems[i];
        if (pSrc->Usage == 1 && pSrc->Type <= 2) {
            float sum = 0.0f;
            unsigned int c = pSrc->Type + 1;
            for (unsigned int j = 0; j < c; j++) {
                sum += f[j];
            }
            f[c] = 1.0f - sum;
        }
        m_dst.Encode(m_pDstElems[i], iDst, f, 4);
    }
}

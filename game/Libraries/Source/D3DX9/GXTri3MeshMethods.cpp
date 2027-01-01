// cl: /O1 /MD

struct IDirect3DVertexBuffer9;
struct IDirect3DIndexBuffer9;
struct _D3DXATTRIBUTERANGE;

struct _D3DVERTEXELEMENT9 {
    unsigned short Stream;
    unsigned short Offset;
    unsigned char Type;
    unsigned char Method;
    unsigned char Usage;
    unsigned char UsageIndex;
};

template <class UINT_IDX, int b16BitIndex, int UNUSED>
class GXTri3Mesh {
public:
    unsigned char m_pad0[0x0c];            // +0x00
    _D3DVERTEXELEMENT9 m_pDeclaration[65]; // +0x0c (size 0x208)
    unsigned long m_dwFVF;                 // +0x214
    unsigned long m_dwFlags;               // +0x218
    unsigned char m_pad1[0x18];            // +0x21c
    IDirect3DVertexBuffer9* m_pVB;         // +0x234
    unsigned int m_dwOptions;              // +0x238
    unsigned int m_cFaces;                 // +0x23c
    unsigned int m_pad2;                   // +0x240
    UINT_IDX* m_pPointReps;                // +0x244
    IDirect3DIndexBuffer9* m_pIB;          // +0x248
    UINT_IDX* m_pFaces;                    // +0x24c
    UINT_IDX* m_pAdjacency;                // +0x250
    unsigned char m_pad3[0x08];            // +0x254
    _D3DXATTRIBUTERANGE* m_pAttribTable;   // +0x25c
    unsigned int m_cAttribTable;           // +0x260
    unsigned int m_cVertices;              // +0x264

private:
    void RemapFace(unsigned int iFace, unsigned int* rgiVertRemap, unsigned int* rgiFaceRemap);
    long VertexOptimize(unsigned int* pFaceOrder, unsigned int* pVertexRemap);
};

template <class UINT_IDX, int b16BitIndex, int UNUSED>
void GXTri3Mesh<UINT_IDX, b16BitIndex, UNUSED>::RemapFace(unsigned int iFace, unsigned int* rgiVertRemap, unsigned int* rgiFaceRemap) {
    UINT_IDX* pwFace = &m_pFaces[iFace * 3];
    UINT_IDX* rgiAdj = &m_pAdjacency[iFace * 3];
    if (pwFace[0] != (UINT_IDX)UNUSED) {
        for (int iEdge = 0; iEdge < 3; iEdge++) {
            pwFace[iEdge] = (UINT_IDX)rgiVertRemap[pwFace[iEdge]];
            if (m_dwFlags & 1) {
                if (rgiAdj[iEdge] != (UINT_IDX)UNUSED) {
                    rgiAdj[iEdge] = (UINT_IDX)rgiFaceRemap[rgiAdj[iEdge]];
                } else {
                    rgiAdj[iEdge] = (UINT_IDX)UNUSED;
                }
            }
        }
    }
}

template <class UINT_IDX, int b16BitIndex, int UNUSED>
long GXTri3Mesh<UINT_IDX, b16BitIndex, UNUSED>::VertexOptimize(unsigned int* pFaceOrder, unsigned int* pVertexRemap) {
    for (unsigned int i = 0; i < m_cFaces; i++)
        pVertexRemap[i] = (unsigned int)-1;

    unsigned int uNext = 0;
    for (unsigned int i = 0; i < m_cVertices; i++) {
        unsigned int iFace = pFaceOrder[i];
        if (iFace != (unsigned int)-1) {
            UINT_IDX* pwFace = &m_pFaces[iFace * 3];
            for (unsigned int j = 0; j < 3; j++) {
                unsigned int* pSlot = &pVertexRemap[pwFace[j]];
                if (*pSlot == (unsigned int)-1) {
                    *pSlot = uNext++;
                }
            }
        }
    }
    return 0;
}

template void GXTri3Mesh<unsigned short, 1, 0xffff>::RemapFace(unsigned int iFace, unsigned int* rgiVertRemap, unsigned int* rgiFaceRemap);
template void GXTri3Mesh<unsigned int, 0, -1>::RemapFace(unsigned int iFace, unsigned int* rgiVertRemap, unsigned int* rgiFaceRemap);
template long GXTri3Mesh<unsigned int, 0, -1>::VertexOptimize(unsigned int*, unsigned int*);

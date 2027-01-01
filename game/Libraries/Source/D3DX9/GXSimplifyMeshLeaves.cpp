// cl: /O1 /MD
// Reconstructed from d3dx9.lib (Summer 2003) GXSimplifyMesh leaf methods.
#include <cstring>

#pragma intrinsic(memcpy)

struct GXAttrRange {
    unsigned int AttribId;
    unsigned int FaceStart;
    unsigned int FaceCount;
    unsigned int VertexStart;
    unsigned int VertexCount;
};

template <class UINT_IDX, int b16BitIndex, int UNUSED>
class GXSimplifyMesh {
public:
    unsigned char m_pad000[0xc8];
    unsigned int m_cBytesPerVertex; // +0x0c8
    unsigned char m_pad0cc[0x354 - 0x0cc];
    UINT_IDX* m_rgiWedgeList;       // +0x354
    unsigned char m_pad358[0x370 - 0x358];
    unsigned int m_cWedges;         // +0x370
    unsigned char m_pad374[0x3a8 - 0x374];
    unsigned char* m_pHEVerts;      // +0x3a8
    unsigned int* m_rgiVertOrig;    // +0x3ac
    unsigned int m_pad3b0;          // +0x3b0
    unsigned int* m_rgiAttrFree;    // +0x3b4
    unsigned int m_pad3b8;          // +0x3b8
    GXAttrRange* m_pAttrRanges;     // +0x3bc
    unsigned char m_pad3c0[0x3cc - 0x3c0];
    unsigned char* m_rgbRemoved;    // +0x3cc

private:
    void AddHEPoint(unsigned char* pSrc, UINT_IDX iVert, unsigned short iAttr);
    void RemoveWedgeElement(UINT_IDX iWedgeHead, UINT_IDX iWedgeRemove, unsigned short iAttr);
};

template <class UINT_IDX, int b16BitIndex, int UNUSED>
void GXSimplifyMesh<UINT_IDX, b16BitIndex, UNUSED>::AddHEPoint(
    unsigned char* pSrc,
    UINT_IDX iVert,
    unsigned short iAttr)
{
    unsigned int iNew = m_rgiAttrFree[iAttr];
    unsigned char* pDest = m_pHEVerts + iNew * m_cBytesPerVertex;
    m_rgiVertOrig[iNew] = iVert;
    memcpy(pDest, pSrc + iVert * m_cBytesPerVertex, m_cBytesPerVertex);
    m_rgiAttrFree[iAttr]--;
}

template <class UINT_IDX, int b16BitIndex, int UNUSED>
void GXSimplifyMesh<UINT_IDX, b16BitIndex, UNUSED>::RemoveWedgeElement(
    UINT_IDX iWedgeHead,
    UINT_IDX iWedgeRemove,
    unsigned short iAttr)
{
    if (iWedgeRemove != UNUSED) {
        UINT_IDX iCur = iWedgeHead;
        UINT_IDX iNext;
        do {
            iNext = m_rgiWedgeList[iCur];
            if (iNext == iWedgeRemove) {
                m_rgiWedgeList[iCur] = m_rgiWedgeList[iNext];
                m_rgiWedgeList[iNext] = iNext;
                break;
            }
            iCur = iNext;
        } while (iNext != iWedgeHead);
        m_rgbRemoved[iWedgeRemove] = 1;
        m_pAttrRanges[iAttr].VertexCount--;
        m_cWedges--;
    }
}

template void GXSimplifyMesh<unsigned short, 1, 0xFFFF>::AddHEPoint(unsigned char*, unsigned short, unsigned short);
template void GXSimplifyMesh<unsigned int, 0, -1>::AddHEPoint(unsigned char*, unsigned int, unsigned short);
template void GXSimplifyMesh<unsigned short, 1, 0xFFFF>::RemoveWedgeElement(unsigned short, unsigned short, unsigned short);
template void GXSimplifyMesh<unsigned int, 0, -1>::RemoveWedgeElement(unsigned int, unsigned int, unsigned short);

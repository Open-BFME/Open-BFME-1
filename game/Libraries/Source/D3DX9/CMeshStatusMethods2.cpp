// cl: /O1 /MD

template <class UINT_IDX, int b16BitIndex, int UNUSED>
class GXTri3Mesh;

template <class UINT_IDX>
class NeighborInfo;

template <class UINT_IDX, int b16BitIndex, int UNUSED>
class CMeshStatus {
public:
    struct SFaceStatus {
        unsigned char m_bProcessed;
        unsigned char m_cUnprocessedNeighbors;
        UINT_IDX m_iPrev;
        UINT_IDX m_iNext;
    };

    GXTri3Mesh<UINT_IDX, b16BitIndex, UNUSED>* m_pMesh;
    NeighborInfo<UINT_IDX>* m_pNeighborInfo;
    UINT_IDX m_rgiListHeads[4];
    SFaceStatus* m_rgFaceStatus;
    UINT_IDX m_iFaceOffset;
    UINT_IDX m_cFaces;
    UINT_IDX m_cArg;
    unsigned long m_padB;
    unsigned long* m_p2;

    CMeshStatus(
        GXTri3Mesh<UINT_IDX, b16BitIndex, UNUSED>* pMesh,
        NeighborInfo<UINT_IDX>* pNeighborInfo,
        UINT_IDX cArg);
    UINT_IDX IFindInitialFace();
    UINT_IDX IFindNextFace(UINT_IDX iFace);
    void MarkAsProcessed(UINT_IDX iFace);

private:
    void RemoveElement(UINT_IDX iFace);
    void PrependElement(UINT_IDX iFace);
    void DecrementCount(UINT_IDX iFace);
};

template <class UINT_IDX, int b16BitIndex, int UNUSED>
CMeshStatus<UINT_IDX, b16BitIndex, UNUSED>::CMeshStatus(
    GXTri3Mesh<UINT_IDX, b16BitIndex, UNUSED>* pMesh,
    NeighborInfo<UINT_IDX>* pNeighborInfo,
    UINT_IDX cArg)
    : m_rgFaceStatus(0), m_p2(0) {
    m_pMesh = pMesh;
    m_pNeighborInfo = pNeighborInfo;
    m_cArg = cArg;
}

template <class UINT_IDX, int b16BitIndex, int UNUSED>
UINT_IDX CMeshStatus<UINT_IDX, b16BitIndex, UNUSED>::IFindInitialFace() {
    for (unsigned short i = 0; i < 4; i++) {
        if (m_rgiListHeads[i] != (UINT_IDX)UNUSED) {
            return m_rgiListHeads[i] + m_iFaceOffset;
        }
    }
    return (UINT_IDX)UNUSED;
}

template <class UINT_IDX, int b16BitIndex, int UNUSED>
void CMeshStatus<UINT_IDX, b16BitIndex, UNUSED>::PrependElement(UINT_IDX iFace) {
    unsigned char cNeighbors = m_rgFaceStatus[iFace].m_cUnprocessedNeighbors;
    UINT_IDX iHead = m_rgiListHeads[cNeighbors];
    m_rgFaceStatus[iFace].m_iNext = iHead;
    if (iHead != (UINT_IDX)UNUSED) {
        m_rgFaceStatus[iHead].m_iPrev = iFace;
    }
    m_rgiListHeads[cNeighbors] = iFace;
    m_rgFaceStatus[iFace].m_iPrev = (UINT_IDX)UNUSED;
}

template <class UINT_IDX, int b16BitIndex, int UNUSED>
void CMeshStatus<UINT_IDX, b16BitIndex, UNUSED>::MarkAsProcessed(UINT_IDX iFace) {
    UINT_IDX iIdx = iFace - m_iFaceOffset;
    m_rgFaceStatus[iIdx].m_bProcessed = 1;
    RemoveElement(iIdx);
    UINT_IDX* pNeighbors = &((UINT_IDX*)m_pNeighborInfo)[iFace * 3];
    for (unsigned int i = 0; i < 3; i++) {
        UINT_IDX iNeighbor = pNeighbors[i];
        if (iNeighbor != (UINT_IDX)UNUSED) {
            if (!m_rgFaceStatus[iNeighbor - m_iFaceOffset].m_bProcessed) {
                DecrementCount(iNeighbor);
            }
        }
    }
    if (m_p2) {
        m_p2[iIdx] = (unsigned long)-1;
    }
}

template <class UINT_IDX, int b16BitIndex, int UNUSED>
UINT_IDX CMeshStatus<UINT_IDX, b16BitIndex, UNUSED>::IFindNextFace(UINT_IDX iFace) {
    UINT_IDX iBestNeighbor = 3;
    UINT_IDX cBestCount = (UINT_IDX)UNUSED;
    UINT_IDX cBestSubCount;
    UINT_IDX* pNeighbors = &((UINT_IDX*)m_pNeighborInfo)[iFace * 3];
    for (UINT_IDX i = 0; i < 3; i++) {
        UINT_IDX iNeighbor = pNeighbors[i];
        if (iNeighbor != (UINT_IDX)UNUSED && !m_rgFaceStatus[iNeighbor - m_iFaceOffset].m_bProcessed) {
            UINT_IDX cCount = m_rgFaceStatus[iNeighbor - m_iFaceOffset].m_cUnprocessedNeighbors;
            UINT_IDX cMinSub = (UINT_IDX)UNUSED;
            UINT_IDX* pSubNeighbors = &((UINT_IDX*)m_pNeighborInfo)[iNeighbor * 3];
            for (UINT_IDX j = 0; j < 3; j++) {
                UINT_IDX iSub = pSubNeighbors[j];
                if (iSub != (UINT_IDX)UNUSED && !m_rgFaceStatus[iSub - m_iFaceOffset].m_bProcessed) {
                    UINT_IDX cSub = m_rgFaceStatus[iSub - m_iFaceOffset].m_cUnprocessedNeighbors;
                    if (cSub < cMinSub) {
                        cMinSub = cSub;
                    }
                }
            }
            if (cMinSub == (UINT_IDX)UNUSED) {
                cMinSub = 0;
            }
            if (cCount < cBestCount) {
                iBestNeighbor = i;
                cBestCount = cCount;
                cBestSubCount = cMinSub;
            } else if (cCount == cBestCount && cMinSub < cBestSubCount) {
                iBestNeighbor = i;
                cBestSubCount = cMinSub;
            }
        }
    }
    return iBestNeighbor;
}

template <class UINT_IDX, int b16BitIndex, int UNUSED>
void CMeshStatus<UINT_IDX, b16BitIndex, UNUSED>::DecrementCount(UINT_IDX iFace) {
    UINT_IDX iIdx = iFace - m_iFaceOffset;
    RemoveElement(iIdx);
    m_rgFaceStatus[iIdx].m_cUnprocessedNeighbors--;
    PrependElement(iIdx);
}

template CMeshStatus<unsigned int, 0, -1>::CMeshStatus(
    GXTri3Mesh<unsigned int, 0, -1>*,
    NeighborInfo<unsigned int>*,
    unsigned int);
template CMeshStatus<unsigned short, 1, 0xFFFF>::CMeshStatus(
    GXTri3Mesh<unsigned short, 1, 0xFFFF>*,
    NeighborInfo<unsigned short>*,
    unsigned short);
template unsigned short CMeshStatus<unsigned short, 1, 0xFFFF>::IFindInitialFace();
template void CMeshStatus<unsigned int, 0, -1>::DecrementCount(unsigned int);
template void CMeshStatus<unsigned short, 1, 0xFFFF>::DecrementCount(unsigned short);
template void CMeshStatus<unsigned int, 0, -1>::PrependElement(unsigned int);
template void CMeshStatus<unsigned short, 1, 0xFFFF>::PrependElement(unsigned short);
template void CMeshStatus<unsigned int, 0, -1>::MarkAsProcessed(unsigned int);
template <>
void CMeshStatus<unsigned short, 1, 0xFFFF>::MarkAsProcessed(unsigned short iFace) {
    unsigned short iIdx = iFace - m_iFaceOffset;
    m_rgFaceStatus[iIdx].m_bProcessed = 1;
    RemoveElement(iIdx);
    unsigned short* pNeighbors = &((unsigned short*)m_pNeighborInfo)[iFace * 3];
    for (int i = 0; i < 3; i++, pNeighbors++) {
        unsigned short iNeighbor = *pNeighbors;
        if (iNeighbor != 0xFFFF) {
            if (!m_rgFaceStatus[iNeighbor - m_iFaceOffset].m_bProcessed) {
                DecrementCount(iNeighbor);
            }
        }
    }
    if (m_p2) {
        m_p2[iIdx] = (unsigned long)-1;
    }
}
template unsigned int CMeshStatus<unsigned int, 0, -1>::IFindNextFace(unsigned int);
template unsigned short CMeshStatus<unsigned short, 1, 0xFFFF>::IFindNextFace(unsigned short);

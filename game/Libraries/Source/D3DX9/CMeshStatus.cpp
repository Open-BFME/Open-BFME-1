// cl: /O1 /MD

template <class UINT_IDX, int b16BitIndex, int UNUSED>
class CMeshStatus {
public:
    struct SFaceStatus {
        unsigned char m_bProcessed;
        unsigned char m_cUnprocessedNeighbors;
        UINT_IDX m_iPrev;
        UINT_IDX m_iNext;
    };

    void* m_p0;
    UINT_IDX* m_rgwNeighbors;
    UINT_IDX m_rgiListHeads[4];
    SFaceStatus* m_rgFaceStatus;
    UINT_IDX m_iFaceOffset;
    UINT_IDX m_cFaces;
    unsigned long m_padA;
    unsigned long m_padB;
    unsigned char* m_p2;

    CMeshStatus();
    ~CMeshStatus();
    UINT_IDX* PwGetNeighbors(UINT_IDX iFace);
    unsigned char BProcessed(UINT_IDX iFace) const;
    UINT_IDX CUnprocessedNeighbors(UINT_IDX iFace) const;
    UINT_IDX IFindInitialFace();
};

template <class UINT_IDX, int b16BitIndex, int UNUSED>
CMeshStatus<UINT_IDX, b16BitIndex, UNUSED>::CMeshStatus() {
    m_p0 = 0;
    m_rgFaceStatus = 0;
    m_p2 = 0;
}

template <class UINT_IDX, int b16BitIndex, int UNUSED>
CMeshStatus<UINT_IDX, b16BitIndex, UNUSED>::~CMeshStatus() {
    delete[] m_rgFaceStatus;
    delete[] m_p2;
}

template <class UINT_IDX, int b16BitIndex, int UNUSED>
UINT_IDX* CMeshStatus<UINT_IDX, b16BitIndex, UNUSED>::PwGetNeighbors(UINT_IDX iFace) {
    return m_rgwNeighbors + iFace * 3;
}

template <class UINT_IDX, int b16BitIndex, int UNUSED>
unsigned char CMeshStatus<UINT_IDX, b16BitIndex, UNUSED>::BProcessed(UINT_IDX iFace) const {
    return m_rgFaceStatus[iFace - m_iFaceOffset].m_bProcessed;
}

template <class UINT_IDX, int b16BitIndex, int UNUSED>
UINT_IDX CMeshStatus<UINT_IDX, b16BitIndex, UNUSED>::CUnprocessedNeighbors(UINT_IDX iFace) const {
    return m_rgFaceStatus[iFace - m_iFaceOffset].m_cUnprocessedNeighbors;
}

template <class UINT_IDX, int b16BitIndex, int UNUSED>
UINT_IDX CMeshStatus<UINT_IDX, b16BitIndex, UNUSED>::IFindInitialFace() {
    for (unsigned int i = 0; i < 4; i++) {
        if (m_rgiListHeads[i] != (UINT_IDX)UNUSED) {
            return m_rgiListHeads[i] + m_iFaceOffset;
        }
    }
    return (UINT_IDX)UNUSED;
}

template CMeshStatus<unsigned short, 1, 0xFFFF>::CMeshStatus();
template CMeshStatus<unsigned short, 1, 0xFFFF>::~CMeshStatus();
template unsigned short* CMeshStatus<unsigned short, 1, 0xFFFF>::PwGetNeighbors(unsigned short);
template unsigned char CMeshStatus<unsigned short, 1, 0xFFFF>::BProcessed(unsigned short) const;
template unsigned short CMeshStatus<unsigned short, 1, 0xFFFF>::CUnprocessedNeighbors(unsigned short) const;

template CMeshStatus<unsigned int, 0, -1>::CMeshStatus();
template CMeshStatus<unsigned int, 0, -1>::~CMeshStatus();
template unsigned char CMeshStatus<unsigned int, 0, -1>::BProcessed(unsigned int) const;
template unsigned int CMeshStatus<unsigned int, 0, -1>::CUnprocessedNeighbors(unsigned int) const;
template unsigned int CMeshStatus<unsigned int, 0, -1>::IFindInitialFace();

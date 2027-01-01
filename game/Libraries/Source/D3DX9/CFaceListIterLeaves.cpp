// cl: /O1 /MD
// Leaf methods of CFaceListIter<T, b16, UNUSED> from D3DX9 (Summer 2003).

template <class T, int b16, int UNUSED>
class CFaceListIter;

template <class T, int b16, int UNUSED>
class GXTri3Mesh {
public:
    unsigned char m_pad00[0x24c];
    T* m_pFaces;

private:
    unsigned int FindWedge(T* pIndices, unsigned int iPoint) const;
    friend class CFaceListIter<T, b16, UNUSED>;
};

template <class T, int b16, int UNUSED>
class CFaceListIter {
public:
    T m_f0;
    T m_f4;
    T m_f8;
    T m_iPointIndex;
    T m_f10;
    GXTri3Mesh<T, b16, UNUSED>* m_pMesh;
    unsigned char m_b18;
    unsigned char m_b19;

    CFaceListIter(T iFace, T iPoint, GXTri3Mesh<T, b16, UNUSED>* pMesh, unsigned char iDir);
    void Init(T iFace, T iPoint, unsigned char iDir);
    bool BEndOfList();
    T IGetPointIndex() const;
};

template <class T, int b16, int UNUSED>
CFaceListIter<T, b16, UNUSED>::CFaceListIter(T iFace, T iPoint, GXTri3Mesh<T, b16, UNUSED>* pMesh, unsigned char iDir) {
    bool bCCW = (iDir != 2);
    bool bWrap = (iDir != 0);
    m_f0 = iFace;
    m_f8 = iFace;
    m_f4 = iPoint;
    m_pMesh = pMesh;
    m_b18 = bCCW;
    m_b19 = bWrap;
    m_f10 = static_cast<T>(pMesh->FindWedge(pMesh->m_pFaces + iFace * 3, iPoint));
    if (!bCCW) {
        m_f10 = static_cast<T>((m_f10 + 2) % 3);
    }
    m_iPointIndex = m_f10;
}

template <class T, int b16, int UNUSED>
void CFaceListIter<T, b16, UNUSED>::Init(T iFace, T iPoint, unsigned char iDir) {
    bool bCCW = (iDir != 2);
    bool bWrap = (iDir != 0);
    m_f0 = iFace;
    m_f8 = iFace;
    m_f4 = iPoint;
    m_b18 = bCCW;
    m_b19 = bWrap;
    m_f10 = static_cast<T>(m_pMesh->FindWedge(m_pMesh->m_pFaces + iFace * 3, iPoint));
    if (!bCCW) {
        m_f10 = static_cast<T>((m_f10 + 2) % 3);
    }
    m_iPointIndex = m_f10;
}

template <class T, int b16, int UNUSED>
bool CFaceListIter<T, b16, UNUSED>::BEndOfList() {
    return m_f8 == static_cast<T>(UNUSED);
}

template <class T, int b16, int UNUSED>
T CFaceListIter<T, b16, UNUSED>::IGetPointIndex() const {
    return m_b18 ? m_iPointIndex : (m_iPointIndex + 1) % 3;
}

template bool CFaceListIter<unsigned short, 1, 0xffff>::BEndOfList();
template unsigned short CFaceListIter<unsigned short, 1, 0xffff>::IGetPointIndex() const;
template unsigned int CFaceListIter<unsigned int, 0, -1>::IGetPointIndex() const;
template CFaceListIter<unsigned short, 1, 0xffff>::CFaceListIter(unsigned short iFace, unsigned short iPoint, GXTri3Mesh<unsigned short, 1, 0xffff>* pMesh, unsigned char iDir);
template CFaceListIter<unsigned int, 0, -1>::CFaceListIter(unsigned int iFace, unsigned int iPoint, GXTri3Mesh<unsigned int, 0, -1>* pMesh, unsigned char iDir);
template void CFaceListIter<unsigned short, 1, 0xffff>::Init(unsigned short iFace, unsigned short iPoint, unsigned char iDir);
template void CFaceListIter<unsigned int, 0, -1>::Init(unsigned int iFace, unsigned int iPoint, unsigned char iDir);

// cl: /O1 /MD
// Leaf methods of CFaceListIter<T, b16, UNUSED> from D3DX9 (Summer 2003).

template <class T, int b16, int UNUSED>
class GXTri3Mesh;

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

    bool BEndOfList();
    T IGetPointIndex() const;
};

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

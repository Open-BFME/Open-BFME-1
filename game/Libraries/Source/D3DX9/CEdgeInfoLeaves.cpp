// cl: /O1 /MD
// Leaf methods of CEdgeInfo<T> from D3DX9 (Summer 2003).

struct D3DXVECTOR3;

template <class T>
class CEdgeInfo {
public:
    T m_w2;
    T m_w1;
    float m_fCost;
    unsigned int m_iHeap;

    CEdgeInfo(T w1, T w2, float fCost, D3DXVECTOR3& v);
    void SetHeapIndex(unsigned int iHeap);
};

template <class T>
CEdgeInfo<T>::CEdgeInfo(T w1, T w2, float fCost, D3DXVECTOR3& v)
    : m_w2(w2), m_w1(w1), m_fCost(fCost) {
}

template <class T>
void CEdgeInfo<T>::SetHeapIndex(unsigned int iHeap) {
    m_iHeap = iHeap;
}

template CEdgeInfo<unsigned int>::CEdgeInfo(unsigned int, unsigned int, float, D3DXVECTOR3&);
template void CEdgeInfo<unsigned int>::SetHeapIndex(unsigned int);
template CEdgeInfo<unsigned short>::CEdgeInfo(unsigned short, unsigned short, float, D3DXVECTOR3&);
template void CEdgeInfo<unsigned short>::SetHeapIndex(unsigned int);

// cl: /O1 /MD
// Reconstructed leaf methods of d3dx9.lib CSimplificationHeap<T>.
// vendored=d3dx9-summer2003;reconstructed in C++

template <class UINT_IDX>
class CEdgeInfo
{
public:
    UINT_IDX m_iVertex0;
    UINT_IDX m_iVertex1;
    unsigned int m_pad;
    unsigned int m_iHeap;
};

template <class UINT_IDX>
class CSimplificationHeap
{
public:
    long Add(CEdgeInfo<UINT_IDX>* pei);
    long Update(CEdgeInfo<UINT_IDX>* pei);
    long Delete(CEdgeInfo<UINT_IDX>* pei);
    CEdgeInfo<UINT_IDX>* PeiExtractMin();

private:
    void Adjust(unsigned int i, bool bUp, bool bDown);
    void Switch(unsigned int i, unsigned int j);

    CEdgeInfo<UINT_IDX>** m_rgpei;
    unsigned int m_cei;
};

template <class UINT_IDX>
void CSimplificationHeap<UINT_IDX>::Switch(unsigned int i, unsigned int j)
{
    CEdgeInfo<UINT_IDX>* peiTemp = m_rgpei[i];
    m_rgpei[i] = m_rgpei[j];
    m_rgpei[j] = peiTemp;
    m_rgpei[j]->m_iHeap = j;
    m_rgpei[i]->m_iHeap = i;
}

template <class UINT_IDX>
long CSimplificationHeap<UINT_IDX>::Add(CEdgeInfo<UINT_IDX>* pei)
{
    m_rgpei[m_cei] = pei;
    pei->m_iHeap = m_cei;
    m_cei++;
    Adjust(m_cei - 1, true, false);
    return 0;
}

template <class UINT_IDX>
long CSimplificationHeap<UINT_IDX>::Update(CEdgeInfo<UINT_IDX>* pei)
{
    if (pei->m_iHeap == (unsigned int)-1)
    {
        return Add(pei);
    }
    else
    {
        Adjust(pei->m_iHeap, true, true);
    }
    return 0;
}

template <class UINT_IDX>
long CSimplificationHeap<UINT_IDX>::Delete(CEdgeInfo<UINT_IDX>* pei)
{
    unsigned int i = pei->m_iHeap;
    if (i != (unsigned int)-1)
    {
        if (i < m_cei - 1)
        {
            Switch(i, m_cei - 1);
        }
        m_cei--;
        Adjust(i, true, true);
        pei->m_iHeap = (unsigned int)-1;
    }
    return 0;
}

template <class UINT_IDX>
CEdgeInfo<UINT_IDX>* CSimplificationHeap<UINT_IDX>::PeiExtractMin()
{
    if (m_cei == 0)
    {
        return 0;
    }

    CEdgeInfo<UINT_IDX>* pei = m_rgpei[0];
    if (m_cei > 1)
    {
        Switch(0, m_cei - 1);
    }
    m_cei--;
    if (m_cei > 1)
    {
        Adjust(0, false, true);
    }
    pei->m_iHeap = (unsigned int)-1;
    return pei;
}

template long CSimplificationHeap<unsigned int>::Update(CEdgeInfo<unsigned int>*);
template long CSimplificationHeap<unsigned short>::Update(CEdgeInfo<unsigned short>*);
template long CSimplificationHeap<unsigned int>::Add(CEdgeInfo<unsigned int>*);
template long CSimplificationHeap<unsigned short>::Add(CEdgeInfo<unsigned short>*);
template void CSimplificationHeap<unsigned int>::Switch(unsigned int, unsigned int);
template void CSimplificationHeap<unsigned short>::Switch(unsigned int, unsigned int);
template long CSimplificationHeap<unsigned int>::Delete(CEdgeInfo<unsigned int>*);
template long CSimplificationHeap<unsigned short>::Delete(CEdgeInfo<unsigned short>*);
template CEdgeInfo<unsigned int>* CSimplificationHeap<unsigned int>::PeiExtractMin();
template CEdgeInfo<unsigned short>* CSimplificationHeap<unsigned short>::PeiExtractMin();

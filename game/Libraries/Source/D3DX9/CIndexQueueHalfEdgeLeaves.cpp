// cl: /O1 /MD
// Reconstructed from d3dx9.lib (Summer 2003) CIndexQueue and GXHalfEdgePMesh leaf methods.

template <typename UINT_IDX, int UNUSED>
class CIndexQueue
{
public:
    long Init();
    void InsertElement(UINT_IDX elem);
    bool BElementPresent(UINT_IDX elem);

private:
    unsigned int m_field00;
    unsigned int m_iTail;
    unsigned int m_cElements;
    unsigned int m_cMax;
    UINT_IDX *m_rgElements;
};

template <typename UINT_IDX, int UNUSED>
long CIndexQueue<UINT_IDX, UNUSED>::Init()
{
    if (m_rgElements == 0)
    {
        m_rgElements = new UINT_IDX[m_cMax];
        if (m_rgElements == 0)
            return 0x8007000EL;
    }

    for (unsigned int i = 0; i < m_cMax; i++)
    {
        m_rgElements[i] = static_cast<UINT_IDX>(UNUSED);
    }
    m_cElements = 0;
    m_iTail = 0;
    m_field00 = 0;
    return 0;
}

template <typename UINT_IDX, int UNUSED>
void CIndexQueue<UINT_IDX, UNUSED>::InsertElement(UINT_IDX elem)
{
    m_rgElements[m_iTail] = elem;
    m_cElements++;
    m_iTail++;
    if (m_iTail == m_cMax)
        m_iTail = 0;
}

template <typename UINT_IDX, int UNUSED>
bool CIndexQueue<UINT_IDX, UNUSED>::BElementPresent(UINT_IDX elem)
{
    for (unsigned int i = 0; i < m_cMax; i++)
    {
        if (m_rgElements[i] == elem)
            return true;
    }
    return false;
}

template long CIndexQueue<unsigned int, -1>::Init();
template long CIndexQueue<unsigned short, 0xFFFF>::Init();
template void CIndexQueue<unsigned int, -1>::InsertElement(unsigned int);
template void CIndexQueue<unsigned short, 0xFFFF>::InsertElement(unsigned short);
template bool CIndexQueue<unsigned int, -1>::BElementPresent(unsigned int);
template bool CIndexQueue<unsigned short, 0xFFFF>::BElementPresent(unsigned short);

template <typename UINT_IDX, int b16BitIndex, int UNUSED>
class GXHalfEdgePMesh
{
public:
    ~GXHalfEdgePMesh();
    virtual unsigned long __stdcall Release();

private:
    struct SVertInfo
    {
        unsigned int m_pad00[3];
        unsigned int m_iFirstWedge;
        unsigned int m_cWedges;
    };

    UINT_IDX GetNextWedge(unsigned int iVert);

    unsigned long m_cRef;
    unsigned char m_pad08[0x25C];
    SVertInfo *m_pVertInfo;
    unsigned char m_pad268[0x58];
    unsigned int m_cWedges;
};

template <typename UINT_IDX, int b16BitIndex, int UNUSED>
UINT_IDX GXHalfEdgePMesh<UINT_IDX, b16BitIndex, UNUSED>::GetNextWedge(unsigned int iVert)
{
    m_cWedges++;
    return static_cast<UINT_IDX>(m_pVertInfo[iVert].m_iFirstWedge + m_pVertInfo[iVert].m_cWedges++);
}

template <typename UINT_IDX, int b16BitIndex, int UNUSED>
unsigned long __stdcall GXHalfEdgePMesh<UINT_IDX, b16BitIndex, UNUSED>::Release()
{
    unsigned long cRef = m_cRef;
    m_cRef = cRef - 1;
    if (cRef == 1)
    {
        delete this;
    }
    return cRef - 1;
}

template unsigned short GXHalfEdgePMesh<unsigned short, 1, 0xFFFF>::GetNextWedge(unsigned int);
template unsigned int GXHalfEdgePMesh<unsigned int, 0, -1>::GetNextWedge(unsigned int);
template unsigned long __stdcall GXHalfEdgePMesh<unsigned short, 1, 0xFFFF>::Release();
template unsigned long __stdcall GXHalfEdgePMesh<unsigned int, 0, -1>::Release();

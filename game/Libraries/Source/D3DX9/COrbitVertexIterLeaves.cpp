// cl: /O1 /MD
// Reconstructed COrbitVertexIter methods from d3dx9.lib (Summer 2003 SDK).

class COrbitVertexIter
{
public:
    COrbitVertexIter(const unsigned long *pAdj, void *pIndices, unsigned int iIndexSize);
    void Init(unsigned long iFace, unsigned long iPoint, unsigned char bWalkDir);
    unsigned long FindWedge(unsigned long iFace, unsigned long iPoint);
    unsigned long IGetPointIndex() const;

private:
    unsigned long m_iFaceStart;       // +0x00
    unsigned long m_iPoint;           // +0x04
    unsigned long m_iFace;            // +0x08
    unsigned long m_iCurPointIndex;   // +0x0c
    unsigned long m_iStartPointIndex; // +0x10
    const unsigned long *m_pAdj;      // +0x14
    void *m_pIndices;                 // +0x18
    unsigned int m_iIndexSize;        // +0x1c
    int m_bWalkCCW;                   // +0x20
    int m_bStopAtStart;               // +0x24
};

COrbitVertexIter::COrbitVertexIter(const unsigned long *pAdj, void *pIndices, unsigned int iIndexSize)
    : m_iFaceStart(0xFFFFFFFF),
      m_iPoint(0xFFFFFFFF),
      m_iFace(0xFFFFFFFF),
      m_pAdj(pAdj),
      m_pIndices(pIndices),
      m_iIndexSize(iIndexSize),
      m_bWalkCCW(0),
      m_bStopAtStart(0)
{
}

unsigned long COrbitVertexIter::IGetPointIndex() const
{
    if (m_bWalkCCW)
        return m_iCurPointIndex;
    return (m_iCurPointIndex + 1) % 3;
}

unsigned long COrbitVertexIter::FindWedge(unsigned long iFace, unsigned long iPoint)
{
    if (m_iIndexSize == 2)
    {
        unsigned short *pFace = reinterpret_cast<unsigned short *>(m_pIndices) + iFace * 3;
        if (pFace[0] == iPoint)
            return 0;
        if (pFace[1] == iPoint)
            return 1;
        return 2;
    }
    else
    {
        unsigned long *pFace = reinterpret_cast<unsigned long *>(m_pIndices) + iFace * 3;
        if (pFace[0] == iPoint)
            return 0;
        if (pFace[1] == iPoint)
            return 1;
        return 2;
    }
}

void COrbitVertexIter::Init(unsigned long iFace, unsigned long iPoint, unsigned char bWalkDir)
{
    m_iFaceStart = iFace;
    m_iFace = iFace;
    m_iPoint = iPoint;
    m_bWalkCCW = (bWalkDir != 2);
    m_bStopAtStart = (bWalkDir != 0);
    m_iStartPointIndex = FindWedge(iFace, iPoint);
    if (!m_bWalkCCW)
        m_iStartPointIndex = (m_iStartPointIndex + 2) % 3;
    m_iCurPointIndex = m_iStartPointIndex;
}

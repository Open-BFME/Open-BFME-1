// cl: /O1 /MD
// Reconstructed leaf methods of d3dx9.lib GXTri3Mesh<UINT_IDX, b16BitIndex, UNUSED>.
// vendored=d3dx9-summer2003;reconstructed in C++

template <class UINT_IDX, int b16BitIndex, int UNUSED>
class GXTri3Mesh
{
private:
    unsigned int FindWedge(UINT_IDX* pwFace, unsigned int iWedge) const;
    unsigned int FindPoint(UINT_IDX* pwFace, unsigned int iWedge) const;
    void RemapVertex(unsigned int iWedge, unsigned int* rgiOldToNew);
    void MarkAsUnused(UINT_IDX iFace);

private:
    unsigned char m_pad0[0x218];
    unsigned int m_dwOptions;
    unsigned char m_pad21c[0x244 - 0x21c];
    UINT_IDX* m_rgiPointReps;
    unsigned int m_pad248;
    UINT_IDX* m_rgwNeighbors;
    UINT_IDX* m_rgwFaces;
};

template <class UINT_IDX, int b16BitIndex, int UNUSED>
void GXTri3Mesh<UINT_IDX, b16BitIndex, UNUSED>::RemapVertex(unsigned int iWedge, unsigned int* rgiOldToNew)
{
    if (m_dwOptions & 2)
    {
        m_rgiPointReps[iWedge] = (UINT_IDX)rgiOldToNew[m_rgiPointReps[iWedge]];
    }
}

template <class UINT_IDX, int b16BitIndex, int UNUSED>
unsigned int GXTri3Mesh<UINT_IDX, b16BitIndex, UNUSED>::FindWedge(UINT_IDX* pwFace, unsigned int iWedge) const
{
    if (pwFace[0] == iWedge)
        return 0;
    else if (pwFace[1] == iWedge)
        return 1;
    else if (pwFace[2] == iWedge)
        return 2;
    else
        return 3;
}

template <class UINT_IDX, int b16BitIndex, int UNUSED>
void GXTri3Mesh<UINT_IDX, b16BitIndex, UNUSED>::MarkAsUnused(UINT_IDX iFace)
{
    for (unsigned int iPoint = 0; iPoint < 3; iPoint++)
    {
        m_rgwNeighbors[iFace * 3 + iPoint] = (UINT_IDX)UNUSED;
        m_rgwFaces[iFace * 3 + iPoint] = (UINT_IDX)UNUSED;
    }
}

template <class UINT_IDX, int b16BitIndex, int UNUSED>
unsigned int GXTri3Mesh<UINT_IDX, b16BitIndex, UNUSED>::FindPoint(UINT_IDX* pwFace, unsigned int iWedge) const
{
    UINT_IDX* pwPointReps = m_rgiPointReps;
    unsigned int iPoint = pwPointReps[iWedge];
    if (pwPointReps[pwFace[0]] == iPoint)
        return 0;
    else if (pwPointReps[pwFace[1]] == iPoint)
        return 1;
    else if (pwPointReps[pwFace[2]] == iPoint)
        return 2;
    else
        return 3;
}

template void GXTri3Mesh<unsigned int, 0, -1>::RemapVertex(unsigned int, unsigned int*);
template void GXTri3Mesh<unsigned short, 1, 0xFFFF>::RemapVertex(unsigned int, unsigned int*);
template unsigned int GXTri3Mesh<unsigned int, 0, -1>::FindWedge(unsigned int*, unsigned int) const;
template unsigned int GXTri3Mesh<unsigned short, 1, 0xFFFF>::FindWedge(unsigned short*, unsigned int) const;
template void GXTri3Mesh<unsigned int, 0, -1>::MarkAsUnused(unsigned int);
template void GXTri3Mesh<unsigned short, 1, 0xFFFF>::MarkAsUnused(unsigned short);
template unsigned int GXTri3Mesh<unsigned int, 0, -1>::FindPoint(unsigned int*, unsigned int) const;

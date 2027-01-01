// cl: /O1 /MD /GX-
// GXHalfEdgePMesh ctors, dtors, and GetAdjacency (G) from Summer 2003 d3dx9.lib.

typedef unsigned short WORD;
typedef unsigned int UINT;
typedef unsigned long DWORD;
typedef unsigned char BYTE;
typedef long HRESULT;

struct IDirect3DDevice9;
struct _D3DVERTEXELEMENT9;

#define D3DXERR_INVALIDDATA ((HRESULT)0x8876086CL)
#define S_OK ((HRESULT)0L)

struct IReleaseOnly
{
	virtual HRESULT __stdcall AddRef() = 0;
	virtual unsigned long __stdcall Release() = 0;
};

template <class UINT_IDX, int b16BitIndex, int UNUSED>
class GXTri3Mesh
{
public:
	GXTri3Mesh(IDirect3DDevice9 *pDevice, const _D3DVERTEXELEMENT9 *pDecl, DWORD dwOptions);
	~GXTri3Mesh();

	BYTE m_pad00[0x218];
	DWORD m_dwFlags;        // +0x218 (0x220 in GXHalfEdgePMesh)
	BYTE m_pad21C[0x34];
	UINT_IDX *m_pAdjacency; // +0x250 (0x258 in GXHalfEdgePMesh)
	BYTE m_pad254[0x10];
	DWORD m_cFaces;         // +0x264 (0x26C in GXHalfEdgePMesh)
	BYTE m_pad268[0x08];
};

template <class UINT_IDX, int b16BitIndex, int UNUSED>
class GXHalfEdgePMesh
{
public:
	virtual HRESULT __stdcall GetAdjacency(DWORD *pAdjacency);

	GXHalfEdgePMesh();
	~GXHalfEdgePMesh();

private:
	DWORD m_cRef;                                     // +0x04
	GXTri3Mesh<UINT_IDX, b16BitIndex, UNUSED> m_mesh; // +0x08 .. +0x277
	void *m_pSelf;                                    // +0x278
	BYTE m_pad27C[0x08];
	DWORD m_284;                                      // +0x284
	DWORD m_288;                                      // +0x288
	DWORD m_28C;                                      // +0x28C
	DWORD m_290;                                      // +0x290
	DWORD m_294;                                      // +0x294
	IReleaseOnly *m_p298;                             // +0x298
	void *m_p29C;                                     // +0x29C
	DWORD m_2A0;                                      // +0x2A0
	DWORD m_2A4;                                      // +0x2A4
	DWORD m_2A8;                                      // +0x2A8
	DWORD m_2AC;                                      // +0x2AC
	DWORD m_2B0;                                      // +0x2B0
	DWORD m_2B4;                                      // +0x2B4
	DWORD m_2B8;                                      // +0x2B8
	BYTE m_pad2BC[b16BitIndex ? 0x30 : 0x54];
	void *m_pLast;                                    // +0x2EC (G) / +0x310 (I)
	UINT_IDX m_padLast;                               // +0x2F0 (G) / +0x314 (I)
	UINT_IDX m_wLast;                                 // +0x2F2 (G) / +0x318 (I)
};

template <class UINT_IDX, int b16BitIndex, int UNUSED>
GXHalfEdgePMesh<UINT_IDX, b16BitIndex, UNUSED>::~GXHalfEdgePMesh()
{
	if (m_p298)
	{
		m_p298->Release();
		m_p298 = 0;
	}
	delete m_pLast;
	delete m_p29C;
}

template <class UINT_IDX, int b16BitIndex, int UNUSED>
HRESULT __stdcall GXHalfEdgePMesh<UINT_IDX, b16BitIndex, UNUSED>::GetAdjacency(DWORD *pAdjacency)
{
	if (pAdjacency == 0)
		return D3DXERR_INVALIDDATA;
	UINT_IDX *pSrc = m_mesh.m_pAdjacency;
	DWORD *pDst = pAdjacency;
	DWORD cEntries = m_mesh.m_cFaces * 3;
	for (DWORD i = 0; i < cEntries; ++i, ++pDst, ++pSrc)
	{
		if (*pSrc != (UINT_IDX)UNUSED)
			*pDst = *pSrc;
		else
			*pDst = (DWORD)-1;
	}
	return S_OK;
}

template GXHalfEdgePMesh<WORD, 1, 0xFFFF>::~GXHalfEdgePMesh();
template GXHalfEdgePMesh<UINT, 0, -1>::~GXHalfEdgePMesh();
template HRESULT __stdcall GXHalfEdgePMesh<WORD, 1, 0xFFFF>::GetAdjacency(DWORD *);

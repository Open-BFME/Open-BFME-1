// cl: /O1 /MD /GX-
// Leaf methods for GXHalfEdgePMesh and GXSimplifyMesh from Summer 2003 d3dx9.lib.

#include <string.h>
#pragma intrinsic(memcpy)

typedef unsigned short WORD;
typedef unsigned int UINT;
typedef unsigned long DWORD;
typedef unsigned char BYTE;
typedef long HRESULT;

#define D3DXERR_INVALIDDATA ((HRESULT)0x8876086CL)
#define S_OK ((HRESULT)0L)

struct IUnknownMini
{
	virtual HRESULT __stdcall QueryInterface(const void *riid, void **ppvObj) = 0;
	virtual unsigned long __stdcall AddRef() = 0;
	virtual unsigned long __stdcall Release() = 0;
};

template <class UINT_IDX, int b16BitIndex, int UNUSED>
class GXHalfEdgeBase
{
public:
	~GXHalfEdgeBase();
private:
	BYTE m_basePad[0x290];
};

template <class UINT_IDX, int b16BitIndex, int UNUSED>
class GXHalfEdgePMesh
{
public:
	BYTE m_pad00[0x254];
	UINT_IDX *m_pAdjacency; // +0x258
	BYTE m_pad25C[0x10];
	DWORD m_cFaces;         // +0x26C

	virtual HRESULT __stdcall GetAdjacency(DWORD *pAdjacency);
};

template <class UINT_IDX, int b16BitIndex, int UNUSED>
HRESULT __stdcall GXHalfEdgePMesh<UINT_IDX, b16BitIndex, UNUSED>::GetAdjacency(DWORD *pAdjacency)
{
	if (!pAdjacency)
		return D3DXERR_INVALIDDATA;
	UINT_IDX *pSrc = m_pAdjacency;
	DWORD cEntries = m_cFaces * 3;
	for (DWORD i = 0; i < cEntries; ++i, ++pAdjacency, ++pSrc)
	{
		if (*pSrc != (UINT_IDX)UNUSED)
			*pAdjacency = *pSrc;
		else
			*pAdjacency = (DWORD)-1;
	}
	return S_OK;
}

template HRESULT __stdcall GXHalfEdgePMesh<UINT, 0, -1>::GetAdjacency(DWORD *);

template <class UINT_IDX, int b16BitIndex, int UNUSED>
class GXSimplifyMesh
{
private:
	BYTE m_pad00[0xC8];
	UINT m_cbVertex;        // +0xC8
	BYTE m_padCC[0x244];
	UINT_IDX *m_pWedgeHead; // +0x310
	BYTE m_pad314[0x40];
	UINT_IDX *m_pWedgeNext; // +0x354
	BYTE m_pad358[0x50];
	BYTE *m_pHEPoints;      // +0x3A8
	UINT *m_pHEPointMap;    // +0x3AC
	BYTE m_pad3B0[0x04];
	UINT *m_pHEPointCount;  // +0x3B4

	void RemoveWedgeElement(UINT_IDX iWedge, UINT_IDX iVert, WORD wFace);
	void RemoveWedge(UINT_IDX iVert, WORD wFace);
};

template <class UINT_IDX, int b16BitIndex, int UNUSED>
void GXSimplifyMesh<UINT_IDX, b16BitIndex, UNUSED>::RemoveWedge(UINT_IDX iVert, WORD wFace)
{
	UINT_IDX iNext = m_pWedgeHead[iVert];
	if (iNext == iVert)
	{
		iNext = m_pWedgeNext[iVert];
		UINT_IDX iCur = iVert;
		do
		{
			m_pWedgeHead[iCur] = iNext;
			iCur = m_pWedgeNext[iCur];
		} while (iCur != iVert);
	}
	RemoveWedgeElement(iNext, iVert, wFace);
}

template void GXSimplifyMesh<WORD, 1, 0xFFFF>::RemoveWedge(WORD, WORD);
template void GXSimplifyMesh<UINT, 0, -1>::RemoveWedge(UINT, WORD);

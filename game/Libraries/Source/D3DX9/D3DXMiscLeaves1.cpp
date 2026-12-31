// cl: /O1 /MD
// Miscellaneous leaf methods for D3DXTex, D3DXCore, SStringList, and GXTri3Mesh
// from Summer 2003 d3dx9.lib.

extern void (__stdcall *g_release)(void *);

class Rva00A57BFDSizeOptDeleting
{
public:
	virtual ~Rva00A57BFDSizeOptDeleting();
};

namespace D3DXTex
{
	class CBltComponent
	{
	public:
		virtual ~CBltComponent();
	};

	class CBlt
	{
	public:
		CBlt();
		~CBlt();

	private:
		CBltComponent *m_pSrc;
		CBltComponent *m_pDst;
	};

	CBlt::CBlt()
	{
		m_pDst = 0;
		m_pSrc = 0;
	}

	CBlt::~CBlt()
	{
		delete m_pDst;
		delete m_pSrc;
	}
}

namespace D3DXCore
{
	class CResource
	{
	public:
		~CResource();
		long Close();

	private:
		void *m_pData;
		unsigned int m_uSize;
		unsigned int m_uFlags;
	};

	CResource::~CResource()
	{
		if (m_pData)
			g_release(m_pData);
	}

	long CResource::Close()
	{
		if (m_pData)
			g_release(m_pData);
		m_pData = 0;
		m_uSize = 0;
		m_uFlags = 0;
		return 0;
	}
}

struct SStringList
{
	char *m_szString;
	SStringList *m_pNext;

	SStringList(char *szString, SStringList *pPrev);
};

SStringList::SStringList(char *szString, SStringList *pPrev)
{
	m_pNext = 0;
	m_szString = szString;
	if (pPrev)
	{
		m_pNext = pPrev->m_pNext;
		pPrev->m_pNext = this;
	}
}

template <class UINT_IDX, int b16BitIndex, int UNUSED>
class GXTri3Mesh
{
private:
	UINT_IDX WGetPointRep(UINT_IDX iVertex) const;

	unsigned char m_pad[0x244];
	UINT_IDX *m_pwPointReps;
};

template <class UINT_IDX, int b16BitIndex, int UNUSED>
UINT_IDX GXTri3Mesh<UINT_IDX, b16BitIndex, UNUSED>::WGetPointRep(UINT_IDX iVertex) const
{
	return m_pwPointReps[iVertex];
}

template unsigned int GXTri3Mesh<unsigned int, 0, -1>::WGetPointRep(unsigned int) const;
template unsigned short GXTri3Mesh<unsigned short, 1, 0xFFFF>::WGetPointRep(unsigned short) const;

// cl: /O1 /MD /GX-
// Reconstructed from d3dx9.lib (Summer 2003) D3DXCOLOR, SDefaultList, and CSimVertexCache leaf methods.
#include <string.h>

#pragma intrinsic(memset)

struct D3DXCOLOR
{
	float r;
	float g;
	float b;
	float a;

	D3DXCOLOR(unsigned long argb);
};

D3DXCOLOR::D3DXCOLOR(unsigned long dw)
{
	const float f = 1.0f / 255.0f;
	r = f * (float)(unsigned char)(dw >> 16);
	g = f * (float)(unsigned char)(dw >> 8);
	b = f * (float)(unsigned char)(dw >> 0);
	a = f * (float)(unsigned char)(dw >> 24);
}

struct SDefaultList
{
	void* m_p00;
	void* m_p04;
	void* m_p08;
	void* m_p0c;
	SDefaultList* m_pNext;

	SDefaultList();
	~SDefaultList();
};

SDefaultList::SDefaultList()
{
	memset(this, 0, 0x10);
	m_pNext = 0;
}

SDefaultList::~SDefaultList()
{
	operator delete(m_p00);
	operator delete(m_p0c);
	if (m_pNext)
	{
		delete m_pNext;
	}
}

template <class UINT_IDX, int UNUSED>
class CIndexQueue
{
public:
	bool BElementPresent(UINT_IDX idx);
	void InsertElement(UINT_IDX idx);
};

template <class UINT_IDX, int UNUSED>
class CSimVertexCache : public CIndexQueue<UINT_IDX, UNUSED>
{
public:
	void AccessVertex(UINT_IDX idx, bool& bHit)
	{
		bHit = this->BElementPresent(idx);
		if (!bHit)
		{
			this->InsertElement(idx);
		}
	}
};

template void CSimVertexCache<unsigned short, 0xffff>::AccessVertex(unsigned short, bool&);
template void CSimVertexCache<unsigned int, -1>::AccessVertex(unsigned int, bool&);

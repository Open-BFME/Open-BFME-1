// cl: /O1 /MD
// Leaf COMDATs of createmesh.obj (and one cleanmesh.obj sibling) in the Summer
// 2003 D3DX. Archive symbols, sections and boundaries:
// identity_evidence/d3dx9-unclaimed-comdats.md. The archive's owner is quoted
// above each body; address-qualified names keep these definitions apart from
// d3dx9.lib's own. Unwitnessed members are lead arrays.
void operator delete(void *memory);

// Constructors that store nothing and return this.
#define D3DX_EMPTY_CONSTRUCTOR( NAME ) \
	struct NAME \
	{ \
		NAME(); \
	}; \
	NAME::NAME() \
	{ \
	}

D3DX_EMPTY_CONSTRUCTOR( Rva00A04EA4IUnknown )
D3DX_EMPTY_CONSTRUCTOR( Rva00A07F91SPMesh )
D3DX_EMPTY_CONSTRUCTOR( Rva00A07F94BaseMesh )
D3DX_EMPTY_CONSTRUCTOR( Rva00A0808FNeighborInfo16 )
D3DX_EMPTY_CONSTRUCTOR( Rva00A080D7NeighborInfo32 )
D3DX_EMPTY_CONSTRUCTOR( Rva00A09346EdgeInfo32 )
D3DX_EMPTY_CONSTRUCTOR( Rva00A0936CEdgeInfo16 )
D3DX_EMPTY_CONSTRUCTOR( Rva00A0B492SkinInfo )
D3DX_EMPTY_CONSTRUCTOR( Rva00A0E4DEMesh )
D3DX_EMPTY_CONSTRUCTOR( Rva00A0E4E1PMesh )
D3DX_EMPTY_CONSTRUCTOR( Rva00A18A4CVertexHashEntry )

// CQuadric::CQuadric and CQuadric::~CQuadric
struct Rva00A06028Quadric
{
	Rva00A06028Quadric();
	~Rva00A06028Quadric();
};

Rva00A06028Quadric::Rva00A06028Quadric()
{
}

Rva00A06028Quadric::~Rva00A06028Quadric()
{
}

// DXCrackFVF::CWeights and DXCrackFVF::CTexCoords
class DXCrackFVF
{
public:
	unsigned long rva00A057A3CWeights();
	unsigned long rva00A057A7CTexCoords();

private:
	char m_at00[0x38];
	unsigned long m_weights;			// +0x38
	unsigned long m_texCoords;			// +0x3C
};

unsigned long DXCrackFVF::rva00A057A3CWeights()
{
	return m_weights;
}

unsigned long DXCrackFVF::rva00A057A7CTexCoords()
{
	return m_texCoords;
}

// CD3DXSkinInfo::ValidateBlendedMesh
struct ID3DXMesh;
struct _D3DXBONECOMBINATION;

class CD3DXSkinInfo
{
public:
	long rva00A05D85ValidateBlendedMesh(ID3DXMesh *mesh, unsigned long bones,
		_D3DXBONECOMBINATION *combinations, unsigned long *first,
		unsigned long *second);
};

long CD3DXSkinInfo::rva00A05D85ValidateBlendedMesh(ID3DXMesh *, unsigned long,
	_D3DXBONECOMBINATION *, unsigned long *, unsigned long *)
{
	return 0;
}

// GXTri3Mesh<unsigned short, ...>::UnlockIB and GXTri3Mesh<unsigned int, ...>
// ::UnlockIB: IDirect3DIndexBuffer9::Unlock is slot 12.
struct IDirect3DIndexBuffer9;
struct IDirect3DIndexBuffer9Table
{
	void *at00[12];
	long (__stdcall *Unlock)(IDirect3DIndexBuffer9 *);	// +0x30
};
struct IDirect3DIndexBuffer9
{
	IDirect3DIndexBuffer9Table *table;
};

class Rva00A06C11Tri3Mesh16
{
public:
	long unlockIB();

private:
	char m_at000[0x248];
	IDirect3DIndexBuffer9 *m_indexBuffer;		// +0x248
};

class Rva00A06C40Tri3Mesh32
{
public:
	long unlockIB();

private:
	char m_at000[0x248];
	IDirect3DIndexBuffer9 *m_indexBuffer;		// +0x248
};

long Rva00A06C11Tri3Mesh16::unlockIB()
{
	return m_indexBuffer->table->Unlock(m_indexBuffer);
}

long Rva00A06C40Tri3Mesh32::unlockIB()
{
	return m_indexBuffer->table->Unlock(m_indexBuffer);
}

// CFaceListIter<unsigned int, 0, -1>::BEndOfList
class Rva00A080F9FaceListIter32
{
public:
	bool endOfList();

private:
	unsigned int m_at00[2];
	unsigned int m_face;				// +0x08
};

bool Rva00A080F9FaceListIter32::endOfList()
{
	return m_face == 0xFFFFFFFF;
}

// COrbitVertexIter::BEndOfList (cleanmesh.obj); returns int, same bytes.
class COrbitVertexIter
{
public:
	int rva00A5D480EndOfList();

private:
	unsigned long m_at00[2];
	unsigned long m_face;				// +0x08
};

int COrbitVertexIter::rva00A5D480EndOfList()
{
	return m_face == 0xFFFFFFFF;
}

// CIndexQueue and CSimVertexCache destructors, 16- and 32-bit index forms.
#define D3DX_BUFFER_OWNER( NAME ) \
	class NAME \
	{ \
	public: \
		~NAME(); \
\
	private: \
		unsigned int m_at00[4]; \
		unsigned int *m_buffer; \
	}; \
	NAME::~NAME() \
	{ \
		delete m_buffer; \
	}

D3DX_BUFFER_OWNER( Rva00A08124IndexQueue16 )
D3DX_BUFFER_OWNER( Rva00A0813BIndexQueue32 )
D3DX_BUFFER_OWNER( Rva00A0E4E4SimVertexCache16 )
D3DX_BUFFER_OWNER( Rva00A0E4EESimVertexCache32 )

// CSimplificationHeap<unsigned int> and <unsigned short> constructors.
#define D3DX_SIMPLIFICATION_HEAP( NAME ) \
	class NAME \
	{ \
	public: \
		NAME(); \
\
	private: \
		unsigned int m_at00; \
		unsigned int m_at04; \
	}; \
	NAME::NAME() : m_at00(0), m_at04(0) \
	{ \
	}

D3DX_SIMPLIFICATION_HEAP( Rva00A0929FSimplificationHeap32 )
D3DX_SIMPLIFICATION_HEAP( Rva00A092A9SimplificationHeap16 )

// CEdgeInfo<unsigned int>::DGetCost and CEdgeInfo<unsigned short>::DGetCost:
// the cost follows two vertex indices of the template's index type.
class Rva00A0A6F9EdgeInfo32
{
public:
	float cost();

private:
	unsigned int m_vertices[2];
	float m_cost;					// +0x08
};

class Rva00A0A6FDEdgeInfo16
{
public:
	float cost();

private:
	unsigned short m_vertices[2];
	float m_cost;					// +0x04
};

float Rva00A0A6F9EdgeInfo32::cost()
{
	return m_cost;
}

float Rva00A0A6FDEdgeInfo16::cost()
{
	return m_cost;
}

// TryStartingEarlier(SFaceCorner &, CMeshStatus<...> *), both index forms.
struct SFaceCorner;

void __stdcall Rva00A113ACTryStartingEarlier16(SFaceCorner &, void *)
{
}

void __stdcall Rva00A11500TryStartingEarlier32(SFaceCorner &, void *)
{
}

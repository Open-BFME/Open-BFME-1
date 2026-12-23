// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS
// stlport
// ?GetEdges@MeshGeometryClass@@QAEPAUBfmeShadowEdge@@PAH@Z
//
// Retail RVA 0x00928820, 1727 bytes, ret 4 at +0x6BC.
//
// Builds the shadow edge list of a mesh. Vertices are welded on positions
// quantized to 1/100, each directed edge is paired with its reverse through a
// hash table, and the list is cached on the geometry. Three reports flag meshes
// that cannot cast a correct shadow.
//
// Identity: the matched BfmeVolumetricShadowSilhouette::buildEdges caller and
// the EA label MeshGeometryClass::GetEdges for this address.
// Structure from Open-BFME-2 MeshGeometryGetEdges.cpp (retail 0x0016E450 there).
// Two choices matter: the welded key is built from the quantized position by a
// converting constructor, and the unit compiles with _STLP_NO_EXCEPTIONS.

#include <map>
#include <vector>
#include <hash_map>

typedef unsigned int UnsignedInt;

struct BfmeShadowVertex
{
	float x;
	float y;
	float z;
};

struct Gen_p12pod
{
	Gen_p12pod() {}
	Gen_p12pod(const BfmeShadowVertex &v)
	{
		a[0] = int(v.x);
		a[1] = int(v.y);
		a[2] = int(v.z);
	}
	int a[3];
};

inline bool compare_tail(const Gen_p12pod &a, const Gen_p12pod &b)
{
	const int a1 = a.a[1];
	return b.a[1] > a1 || (!(b.a[1] < a1) && a.a[2] < b.a[2]);
}

inline bool operator<(const Gen_p12pod &a, const Gen_p12pod &b)
{
	const int a0 = a.a[0];
	return b.a[0] > a0 || (!(b.a[0] < a0) && compare_tail(a, b));
}

typedef _STL::pair<int, int> Rva00928590Key;

struct Rva00928590Hash
{
	UnsignedInt operator()(const Rva00928590Key &k) const
	{
		return (static_cast<UnsignedInt>(k.second) << 16) + static_cast<UnsignedInt>(k.first);
	}
};

struct Rva00928590Eq
{
	bool operator()(const Rva00928590Key &a, const Rva00928590Key &b) const
	{
		return a.first == b.first && a.second == b.second;
	}
};

class BfmeAwakenLog
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0C();
	virtual void slot10();
	virtual void slot14();
	virtual void slot18();
	virtual void slot1C();
	virtual void slot20();
	virtual void slot24();
	virtual void slot28();
	virtual void slot2C();
	virtual void slot30();
	virtual void slot34();
	virtual BfmeAwakenLog *slot38(const char *text);
	virtual void slot3C();
	virtual void slot40();
	virtual void slot44();
	virtual void slot48();
	virtual BfmeAwakenLog *slot4C(int value);
};

class BfmeAwakenDebug
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0C();
	virtual void slot10();
	virtual void slot14();
	virtual void slot18();
	virtual void slot1C();
	virtual void slot20();
	virtual void slot24();
	virtual void slot28();
	virtual void slot2C();
	virtual void slot30();
	virtual void slot34();
	virtual void slot38();
	virtual void slot3C();
	virtual void slot40();
	virtual void slot44();
	virtual void slot48();
	virtual void slot4C();
	virtual void slot50();
	virtual void slot54();
	virtual void slot58();
	virtual void slot5C();
	virtual void slot60();
	virtual void slot64();
	virtual void slot68();
	virtual BfmeAwakenLog *slot6C(int first, int second);
};

extern BfmeAwakenDebug *TheBfmeAwakenDebug;
extern void _bfme_debugRecordCallsite(int kind);
extern bool _bfme_debugReportingEnabled();

template <class T> class ShareBufferClass
{
public:
	void Resize(int newsize);

	unsigned char m_head[0x0c];
	T *m_array;
	int m_count;
};

struct MeshGeometrySlot64Element_00923F70
{
	unsigned char Data[16];
};

struct BfmeShadowEdge
{
	unsigned int vertex0;
	unsigned int vertex1;
	unsigned int face0;
	unsigned int face1;
};

struct BfmeShadowTri
{
	unsigned short v[3];
};

struct BfmeShadowName
{
	unsigned char m_head[0x0c];
	const char *m_text;
};

class MeshGeometryClass
{
public:
	BfmeShadowEdge *GetEdges(int *count);

	const char *getName() const { return MeshName ? MeshName->m_text : 0; }

private:
	unsigned char m_pad00[0x10];
	BfmeShadowName *MeshName;
	unsigned char m_pad14[0x24 - 0x14];
	int PolyCount;
	int VertexCount;
	ShareBufferClass<BfmeShadowTri> *Poly;
	ShareBufferClass<BfmeShadowVertex> *Vertex;
	unsigned char m_unreconstructed030[0x64 - 0x34];
	ShareBufferClass<MeshGeometrySlot64Element_00923F70> *Edges;
};

typedef _STL::hash_map<Rva00928590Key, int, Rva00928590Hash, Rva00928590Eq> BfmeShadowEdgeMap;

BfmeShadowEdge *MeshGeometryClass::GetEdges(int *count)
{
	if (!Edges || !PolyCount || !VertexCount)
	{
		*count = 0;
		return 0;
	}
	if (Edges->m_count)
	{
		*count = Edges->m_count;
		return (BfmeShadowEdge *)Edges->m_array;
	}
	Edges->Resize(PolyCount * 3 / 2);
	BfmeShadowEdge *edge = (BfmeShadowEdge *)Edges->m_array;
	_STL::vector<int> remap;
	{
		_STL::map<Gen_p12pod, int> welded;
		const BfmeShadowVertex *vert = Vertex->m_array;
		for (int i = 0; i < VertexCount; i++, vert++)
		{
			BfmeShadowVertex q;
			q.x = int(vert->x * 100.0f);
			q.y = int(vert->y * 100.0f);
			q.z = int(vert->z * 100.0f);
			_STL::map<Gen_p12pod, int>::iterator found = welded.find(Gen_p12pod(q));
			if (found == welded.end())
			{
				remap.push_back(welded.size());
				welded[Gen_p12pod(q)] = welded.size();
			}
			else
				remap.push_back(found->second);
		}
	}
	BfmeShadowEdgeMap edges;
	const BfmeShadowTri *tri = Poly->m_array;
	bool shared = false;
	for (int i = 0; i < PolyCount; i++, tri++)
	{
		for (int j = 0; j < 3; j++)
		{
			if (remap[tri->v[j]] > remap[tri->v[(j + 1) % 3]])
			{
				Rva00928590Key key(remap[tri->v[j]], remap[tri->v[(j + 1) % 3]]);
				if (!shared && edges.find(key) != edges.end())
				{
					if (_bfme_debugReportingEnabled())
					{
						_bfme_debugRecordCallsite(1);
						TheBfmeAwakenDebug->slot60();
						TheBfmeAwakenDebug->slot6C(0, 0)
						    ->slot38("Geometry for model ")
						    ->slot38(getName())
						    ->slot38(
						        " shares an edge with more than two triangles, this will cause shadow bugs.")
						    ->slot4C(2);
					}
					shared = true;
				}
				edges[key] = i;
			}
		}
	}
	int numEdges = 0;
	bool unpaired = false;
	tri = Poly->m_array;
	for (int i = 0; i < PolyCount; i++, tri++)
	{
		for (int j = 0; j < 3; j++)
		{
			if (remap[tri->v[j]] < remap[tri->v[(j + 1) % 3]])
			{
				Rva00928590Key key(remap[tri->v[(j + 1) % 3]], remap[tri->v[j]]);
				BfmeShadowEdgeMap::iterator found = edges.find(key);
				if (found == edges.end())
				{
					if (!unpaired)
					{
						if (_bfme_debugReportingEnabled())
						{
							_bfme_debugRecordCallsite(1);
							TheBfmeAwakenDebug->slot60();
							TheBfmeAwakenDebug->slot6C(0, 0)
							    ->slot38("Geometry for model ")
							    ->slot38(getName())
							    ->slot38(
							        " contains at least one triangle that doesn't share an edge with another triangle.\nShadow bugs will occur.")
							    ->slot4C(2);
						}
						unpaired = true;
					}
				}
				else if (numEdges >= Edges->m_count)
					unpaired = true;
				else
				{
					edge->vertex0 = tri->v[j];
					edge->vertex1 = tri->v[(j + 1) % 3];
					edge->face0 = i;
					edge->face1 = found->second;
					edge++;
					numEdges++;
				}
			}
		}
	}
	if (numEdges != PolyCount * 3 / 2 || unpaired)
	{
		if (_bfme_debugReportingEnabled())
		{
			_bfme_debugRecordCallsite(1);
			TheBfmeAwakenDebug->slot60();
			TheBfmeAwakenDebug->slot6C(0, 0)
			    ->slot38("Geometry for model ")
			    ->slot38(getName())
			    ->slot38(
			        " is not a valid shadow caster, it may contain T-junctions or not be closed. Shadow bugs are more than likely.")
			    ->slot4C(2);
		}
		if (numEdges == 0)
		{
			edge->face1 = 0;
			edge->face0 = 0;
			edge->vertex1 = 0;
			edge->vertex0 = 0;
			numEdges++;
		}
		Edges->Resize(numEdges);
	}
	*count = Edges->m_count;
	return (BfmeShadowEdge *)Edges->m_array;
}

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

// Retail operand 0x01336E5C, defined by debug/Rva00F36E5C.cpp.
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

// Retail 0x009282C0, the body of RvaTreeInsertUniqueGenP12pod009282C0.cpp; the call
// below only matches with it in sight.
typedef _STL::pair<const Gen_p12pod, int> GenP12Pair;
typedef _STL::_Rb_tree<Gen_p12pod, GenP12Pair,
	_STL::_Select1st<GenP12Pair>, _STL::less<Gen_p12pod>,
	_STL::allocator<GenP12Pair> > GenP12Tree;
template <> inline __declspec(noinline)
GenP12Tree::iterator GenP12Tree::insert_unique(
	GenP12Tree::iterator __position, const GenP12Pair &__v)
{
	if (__position._M_node == this->_M_header._M_data->_M_left) {
		if (size() <= 0)
			return insert_unique(__v).first;

		if (_M_key_compare(_STL::_Select1st<GenP12Pair>()(__v),
			_S_key(__position._M_node)))
			return _M_insert(__position._M_node, __position._M_node, __v);
		else {
			bool __comp_pos_v = _M_key_compare(
				_S_key(__position._M_node), _STL::_Select1st<GenP12Pair>()(__v));
			if (__comp_pos_v == false)
				return __position;
			iterator __after = __position;
			++__after;
			if (__after._M_node == this->_M_header._M_data)
				return _M_insert(0, __position._M_node, __v, __position._M_node);
			if (_M_key_compare(_STL::_Select1st<GenP12Pair>()(__v),
				_S_key(__after._M_node))) {
				if (_S_right(__position._M_node) == 0)
					return _M_insert(0, __position._M_node, __v, __position._M_node);
				else
					return _M_insert(__after._M_node, __after._M_node, __v);
			} else
				return insert_unique(__v).first;
		}
	} else if (__position._M_node == this->_M_header._M_data) {
		if (_M_key_compare(_S_key(_M_rightmost()),
			_STL::_Select1st<GenP12Pair>()(__v)))
			return _M_insert(0, _M_rightmost(), __v, __position._M_node);
		else
			return insert_unique(__v).first;
	} else {
		iterator __before = __position;
		--__before;
		bool __comp_pos_v = false;
		bool __comp_v_pos = _M_key_compare(
			_STL::_Select1st<GenP12Pair>()(__v), _S_key(__position._M_node));
		if (__comp_v_pos
			&& _M_key_compare(_S_key(__before._M_node),
				_STL::_Select1st<GenP12Pair>()(__v))) {
			if (_S_right(__before._M_node) == 0)
				return _M_insert(0, __before._M_node, __v, __before._M_node);
			else
				return _M_insert(__position._M_node, __position._M_node, __v);
		} else {
			iterator __after = __position;
			++__after;
			__comp_pos_v = __comp_v_pos;
			__comp_pos_v = !__comp_pos_v;
			if (!__comp_v_pos)
				__comp_pos_v = _M_key_compare(
					_S_key(__position._M_node),
					_STL::_Select1st<GenP12Pair>()(__v));
			if (!__comp_v_pos && __comp_pos_v
				&& (__after._M_node == this->_M_header._M_data
					|| _M_key_compare(_STL::_Select1st<GenP12Pair>()(__v),
						_S_key(__after._M_node)))) {
				if (_S_right(__position._M_node) == 0)
					return _M_insert(0, __position._M_node, __v, __position._M_node);
				else
					return _M_insert(__after._M_node, __after._M_node, __v);
			} else {
				if (__comp_v_pos == __comp_pos_v)
					return __position;
				else
					return insert_unique(__v).first;
			}
		}
	}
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

extern "C" BfmeAwakenDebug *__identifier("?g_Rva00F36E5C@@3PAXA");
#define TheBfmeAwakenDebug __identifier("?g_Rva00F36E5C@@3PAXA")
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

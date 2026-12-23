// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// W3DModelDraw::~W3DModelDraw, retail 0x0077B090 (682 bytes).
//
// Zero Hour's body (unbind the tread tracks, drop the render object) plus what
// BFME added: particle, bone-follower and barrel cleanup, two shadows, the
// footprint the template keeps clear on the terrain, and a radius decal.
// Members and callees whose names are not proven carry their address.

typedef bool Bool;
typedef float Real;
typedef int Int;

struct Coord3D;
struct ICoord2D;
struct Rva0072EB40Obj;

#include "ascii_string.h"

namespace _STL
{
template <class T> class allocator;
template <class T> struct less;
template <class T> struct _Identity;

template <class T, class A> class vector
{
public:
	~vector();
	T *erase( T *first, T *last );
	T *begin() { return m_start; }
	T *end() { return m_finish; }
	void clear() { erase( begin(), end() ); }

private:
	T *m_start;
	T *m_finish;
	T *m_endOfStorage;
};

template <class K, class V, class KoV, class C, class A> class _Rb_tree
{
public:
	~_Rb_tree();

private:
	void *m_header;
	unsigned m_count;
	unsigned m_compare;
};

template <bool threads, int inst> class __node_alloc
{
public:
	static void deallocate( void *p, unsigned bytes )
	{
		if (p)
			_M_deallocate( p, bytes );
	}

private:
	static void __cdecl _M_deallocate( void *p, unsigned bytes );
};

template <class T, class A> class _List_base
{
public:
	~_List_base()
	{
		clear();
		__node_alloc<true, 0>::deallocate( m_node, 0x1c );
	}
	void clear();

private:
	void *m_node;
};
}

// Element types of the containers, named after the matched container bodies.
struct Rva007715B0Element;
struct Gen_t_00770500_p24cd;
struct Gen_t_007684f0_k4;
struct Z1Elem0076AE50;

typedef _STL::vector<ICoord2D, _STL::allocator<ICoord2D> > BoneList;
typedef _STL::vector<BoneList, _STL::allocator<BoneList> > BoneListVector;

// Destructor 0x007556A0; clear() goes through the shared erase at 0x00755E10.
class BfmeDtorMemberB
{
public:
	~BfmeDtorMemberB();
	void clear() { ((BoneListVector *)this)->clear(); }

private:
	void *m_start;
	void *m_finish;
	void *m_endOfStorage;
};

class Rva0076A8E0Vector
{
public:
	~Rva0076A8E0Vector();

private:
	void *m_start;
	void *m_finish;
	void *m_endOfStorage;
};

class GenNode_006fa270
{
public:
	~GenNode_006fa270() throw();

private:
	unsigned char m_pad[0x1c];
};

class RadiusDecal
{
public:
	~RadiusDecal();
	void clear();

private:
	void *m_template;
	void *m_decal;
	Bool m_empty;
	Int m_0c;
};

class RadiusDecalTemplate
{
	AsciiString m_name;
	AsciiString m_texture;
	unsigned char m_pad08[0x2c];
};

class RenderObjClass
{
public:
	virtual void Delete_This();
#define PAD(n) virtual void pad##n();
#define PAD10(n) PAD(n##0) PAD(n##1) PAD(n##2) PAD(n##3) PAD(n##4) PAD(n##5) PAD(n##6) PAD(n##7) PAD(n##8) PAD(n##9)
	PAD(1) PAD(2) PAD(3) PAD(4) PAD(5) PAD(6) PAD(7) PAD(8) PAD(9)
	PAD10(1) PAD10(2) PAD10(3) PAD10(4) PAD10(5) PAD10(6) PAD10(7) PAD10(8) PAD10(9) PAD10(10) PAD10(11)
	PAD(120) PAD(121)
	virtual Bool Is_In_Scene();		// slot 0x1E8

	void Release_Ref()
	{
		NumRefs--;
		if (NumRefs == 0)
			Delete_This();
	}

private:
	Int NumRefs;
};

class SceneClass
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void Remove_Render_Object( RenderObjClass *obj );
};

class W3DDisplay
{
public:
	static SceneClass *m_3DScene;
};

class Shadow
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void release();
};

class Overridable
{
public:
	const Overridable *getFinalOverride() const;
};

class ThingTemplate
{
public:
	const ThingTemplate *getFinalOverride() const
	{
		return m_nextOverride ? (const ThingTemplate *)m_nextOverride->getFinalOverride() : this;
	}

	void *m_vtable;
	const Overridable *m_nextOverride;
	unsigned char m_pad08[0x398];
	Real m_removeTerrainRadius;		// +0x3A0
};

class Drawable
{
public:
	const Coord3D *getPosition() const;
	const ThingTemplate *getTemplate() const
	{
		const ThingTemplate *t = m_template;
		return t ? t->getFinalOverride() : 0;
	}

private:
	void *m_vtable;
	const ThingTemplate *m_template;
};

class BFMERopeDrawableGetPositionShim
{
public:
	const Coord3D *get() const;
};

class WorldHeightMap
{
public:
	void rva0074B480( const Coord3D *center, Real radius, Bool clear );
};

class BaseHeightMapRenderObjClass;
struct TerrainMapView
{
	unsigned char m_pad[0x2ff4];
	WorldHeightMap *m_map;
};
extern BaseHeightMapRenderObjClass *TheTerrainRenderObject;
inline WorldHeightMap *getTerrainMap() { return ((TerrainMapView *)TheTerrainRenderObject)->m_map; }

class TerrainTracksRenderObjClassSystem;
extern TerrainTracksRenderObjClassSystem *TheTerrainTracksRenderObjClassSystem;

class Rva0072EB40
{
public:
	void set( Rva0072EB40Obj *obj );
};

class Cleanup0076B550
{
public:
	void stopParticles( Bool now );
};

class BfmeHostYB
{
public:
	void bfmeResetYB( Int slot );
};

class Rva0002B8C8TailBase
{
public:
	virtual ~Rva0002B8C8TailBase();

private:
	const void *m_moduleData;
};

class DrawModule : public Rva0002B8C8TailBase
{
public:
	virtual ~DrawModule() {}

protected:
	Drawable *getDrawable() const { return m_drawable; }

private:
	Drawable *m_drawable;
};

// The ledger owns neither of the two tables this class installs, and their
// symbols are spelled after the base each belongs to, so both bases carry the
// address of the table: 0x01123D38 at +0 and 0x01123C68 at +0x0C.
class __declspec(novtable) Rva01123D38Module : public DrawModule
{
};

class Rva01123C68Interface
{
public:
	virtual void slot00();
};

class W3DModelDraw : public Rva01123D38Module, public Rva01123C68Interface
{
public:
	void rva0077AB30();

protected:
	virtual ~W3DModelDraw();

private:
	unsigned char m_pad10[8];
	GenNode_006fa270 m_18;
	RenderObjClass *m_renderObject;			// +0x34
	AsciiString m_38;
	Shadow *m_shadow;						// +0x3C
	Shadow *m_shadow2;						// +0x40
	Rva0072EB40Obj *m_trackRenderObject;	// +0x44
	_STL::_List_base<Z1Elem0076AE50, _STL::allocator<Z1Elem0076AE50> > m_particles;
	_STL::vector<Gen_t_00770500_p24cd, _STL::allocator<Gen_t_00770500_p24cd> > m_4c;
	_STL::vector<Gen_t_00770500_p24cd, _STL::allocator<Gen_t_00770500_p24cd> > m_58;
	unsigned char m_pad64;
	Bool m_65;
	unsigned char m_pad66[0x26];
	_STL::_Rb_tree<Gen_t_007684f0_k4, Gen_t_007684f0_k4, _STL::_Identity<Gen_t_007684f0_k4>,
		_STL::less<Gen_t_007684f0_k4>, _STL::allocator<Gen_t_007684f0_k4> > m_8c;
	AsciiString m_98;
	unsigned char m_pad9c[0x10];
	Rva0076A8E0Vector m_ac[4];
	unsigned char m_padDc[0x54];
	_STL::vector<Rva007715B0Element, _STL::allocator<Rva007715B0Element> > m_130;
	BfmeDtorMemberB m_13c;
	unsigned char m_pad148[0x30];
	RadiusDecal m_178;
	RadiusDecalTemplate m_188;
	RadiusDecal m_1bc;
	RadiusDecalTemplate m_1cc;
	AsciiString m_200;
	AsciiString m_204[2];
};

// ??1W3DModelDraw@@MAE@XZ
W3DModelDraw::~W3DModelDraw()
{
	((Cleanup0076B550 *)this)->stopParticles( false );
	rva0077AB30();
	m_13c.clear();

	if (m_trackRenderObject && TheTerrainTracksRenderObjClassSystem)
	{
		((Rva0072EB40 *)TheTerrainTracksRenderObjClassSystem)->set( m_trackRenderObject );
		m_trackRenderObject = 0;
	}

	((BfmeHostYB *)this)->bfmeResetYB( 0 );
	((BfmeHostYB *)this)->bfmeResetYB( 1 );
	((BfmeHostYB *)this)->bfmeResetYB( 2 );

	m_65 = false;
	if (m_shadow)
		m_shadow->release();
	m_shadow = 0;
	if (m_shadow2)
		m_shadow2->release();
	m_shadow2 = 0;

	if (m_renderObject)
	{
		if (m_renderObject->Is_In_Scene())
			W3DDisplay::m_3DScene->Remove_Render_Object( m_renderObject );
		if (m_renderObject)
		{
			m_renderObject->Release_Ref();
			m_renderObject = 0;
		}
		m_renderObject = 0;
	}

	const Drawable *draw = getDrawable();
	const ThingTemplate *tmplate = draw->getTemplate();
	if (tmplate->m_removeTerrainRadius > 1.0f)
	{
		const Coord3D *position = ((const BFMERopeDrawableGetPositionShim *)draw)->get();
		Real radius = tmplate->m_removeTerrainRadius;
		getTerrainMap()->rva0074B480( position, radius, true );
	}
	m_178.clear();
}

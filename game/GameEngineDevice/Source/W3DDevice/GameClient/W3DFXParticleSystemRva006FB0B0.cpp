// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Igame/Libraries/Source/WWVegas /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WW3D2 /Igame/Libraries/Source/WWVegas/WWDebug /Igame/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/shims/sweep
// stlport
// Retail 0x006FB0B0, slot 12 of the table at VA 0x0112039C. It is the second
// particle pass next to doParticles006FA9B0, which skips the systems of kind 6
// that this one draws. Evidence for the owner and the slot:
// targets/game/reverse/identity_evidence/006fb0b0-w3d-particle-manager-extra-render-slot.md
// The original method name is not known, so render006FB0B0 keeps the address.
#define Matrix4x4 Matrix4
#define __PLACEMENT_VEC_NEW_INLINE
#include "winbase_shim.h"
#include "camera.h"
#include "ww3d.h"
#include "rinfo.h"
#include "aabox.h"
#include "texture.h"
#include "sortingrenderer.h"
#include <vector>
#include <list>
#include <stddef.h>

class BaseHeightMapRenderObjClass
{
public:
	bool getMaximumVisibleBox( const FrustumClass &frustum, AABoxClass *box, bool ignoreMaxHeight );
};
extern BaseHeightMapRenderObjClass *TheTerrainRenderObject;

// Cleared while the deferred systems draw.
extern bool Rva012D6D75;

class RenderBackend006FB0B0
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0c();
	virtual int render( RenderInfoClass &rinfo, const AABoxClass &box, int *count );
};

struct GenNode_006fa270;

// A particle system. Every handle to it is linked into its handle list.
struct GenOwner_006fa270
{
	unsigned char m_beforeKind[0x0c];
	int m_kind;								///< +0x0C
	unsigned char m_beforePriority[0x14];
	unsigned int m_deferredIndex24;			///< +0x24
	unsigned char m_beforeHandles[0x70];
	GenNode_006fa270 *m_head;				///< +0x98
	GenNode_006fa270 *m_tail;				///< +0x9C
	unsigned char m_beforeRenderer[0x128];
	RenderBackend006FB0B0 *m_renderer;		///< +0x1C8
};

// The 12-byte handle to a particle system.
struct GenNode_006fa270
{
	GenOwner_006fa270 *m_owner;
	GenNode_006fa270 *m_prev;
	GenNode_006fa270 *m_next;

	GenNode_006fa270( const GenNode_006fa270 &other )
	{
		m_owner = other.m_owner;
		if( m_owner )
		{
			m_prev = m_owner->m_tail;
			m_next = 0;
			m_owner->m_tail = this;
			if( m_prev )
				m_prev->m_next = this;
			else
				m_owner->m_head = this;
		}
		else
		{
			m_next = 0;
			m_prev = 0;
		}
	}

	~GenNode_006fa270()
	{
		if( m_owner )
		{
			if( m_prev )
				m_prev->m_next = m_next;
			else
				m_owner->m_head = m_next;
			if( m_next )
				m_next->m_prev = m_prev;
			else
				m_owner->m_tail = m_prev;
			m_prev = 0;
			m_next = 0;
		}
	}

	void unlink()
	{
		if( m_owner )
		{
			if( m_prev )
				m_prev->m_next = m_next;
			else
				m_owner->m_head = m_next;
			if( m_next )
				m_next->m_prev = m_prev;
			else
				m_owner->m_tail = m_prev;
			m_prev = 0;
			m_next = 0;
		}
	}

	GenNode_006fa270 &operator=( const GenNode_006fa270 &other )
	{
		if( this != &other )
		{
			unlink();
			GenOwner_006fa270 *owner = other.m_owner;
			m_owner = owner;
			if( owner )
			{
				m_prev = owner->m_tail;
				m_next = 0;
				owner->m_tail = this;
				if( m_prev )
					m_prev->m_next = this;
				else
					m_owner->m_head = this;
			}
		}
		return *this;
	}
};

class TextureHandle006FB0B0
{
public:
	TextureHandle006FB0B0() : p( 0 ) {}
	~TextureHandle006FB0B0() { if( p ) p->Release_Ref(); }

	TextureClass *p;
};

class ParticleSystemManager
{
public:
	unsigned char m_beforeList[0x80];
	std::list<GenNode_006fa270> m_allParticleSystemList;	///< +0x80
};
extern ParticleSystemManager *TheParticleSystemManager;

class W3DParticleSystemManager
{
public:
	virtual void doParticles006FA9B0( RenderInfoClass &rinfo );
	virtual void render006FB0B0( RenderInfoClass &rinfo );

private:
	unsigned char m_beforeFieldCount[0x84];
	int m_fieldParticleCount;								///< +0x88
	unsigned char m_beforeOnScreen[4];
	int m_onScreenParticleCount;							///< +0x90
	unsigned char m_beforeDeferred[0x2c];
	std::vector<GenNode_006fa270> m_deferred[2];			///< +0xC0
};

typedef char check_owner_renderer[offsetof( GenOwner_006fa270, m_renderer ) == 0x1c8 ? 1 : -1];
typedef char check_handle[sizeof( GenNode_006fa270 ) == 12 ? 1 : -1];
typedef char check_manager[sizeof( W3DParticleSystemManager ) == 0xd8 ? 1 : -1];

void W3DParticleSystemManager::render006FB0B0( RenderInfoClass &rinfo )
{
	m_onScreenParticleCount = 0;
	const FrustumClass &frustum = rinfo.Camera.Get_Frustum();
	AABoxClass bbox;
	TheTerrainRenderObject->getMaximumVisibleBox( frustum, &bbox, true );
	m_fieldParticleCount = 0;

	TextureHandle006FB0B0 texture;
	std::list<GenNode_006fa270> &systems = TheParticleSystemManager->m_allParticleSystemList;
	for( std::list<GenNode_006fa270>::iterator it = systems.begin(); it != systems.end(); ++it )
	{
		GenNode_006fa270 sys( *it );
		if( !sys.m_owner )
			continue;
		if( sys.m_owner->m_kind != 6 )
			continue;

		if( WW3D::Are_Static_Sort_Lists_Enabled() && sys.m_owner->m_deferredIndex24 > 0 && sys.m_owner->m_deferredIndex24 < 2 )
		{
			m_deferred[sys.m_owner->m_deferredIndex24].push_back( sys );
			continue;
		}

		if( RenderBackend006FB0B0 *renderer = sys.m_owner->m_renderer )
			m_onScreenParticleCount += renderer->render( rinfo, bbox, &m_fieldParticleCount );
		else
			continue;
	}

	// The deferred systems draw afterwards, last one first.
	if( WW3D::Are_Static_Sort_Lists_Enabled() )
	{
		bool sorting = Rva012D6D75;
		if( sorting )
			Rva012D6D75 = false;
		for( int pass = 1; pass >= 0; --pass )
		{
			for( int i = (int)m_deferred[pass].size() - 1; i >= 0; --i )
			{
				GenNode_006fa270 sys( m_deferred[pass][i] );
				if( !sys.m_owner )
					continue;
				if( RenderBackend006FB0B0 *renderer = sys.m_owner->m_renderer )
					m_onScreenParticleCount += renderer->render( rinfo, bbox, &m_fieldParticleCount );
			}
			m_deferred[pass].clear();
		}
		if( sorting )
			Rva012D6D75 = true;
	}

	SortingRendererClass::Flush();
}

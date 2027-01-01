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


#include "../../../../Libraries/Source/templates/templates_trackingptr.h"

namespace FXParticleSystem
{
class ParticleSystem
{
public:
	unsigned char m_beforeKind[0x0c];
	int m_kind;								///< +0x0C
	unsigned char m_beforePriority[0x14];
	unsigned int m_deferredIndex24;			///< +0x24
	unsigned char m_beforeHandles[0x70];
	TrackingPtr<ParticleSystem> *m_firstTrackingPtr;				///< +0x98
	TrackingPtr<ParticleSystem> *m_lastTrackingPtr;				///< +0x9C
	unsigned char m_beforeRenderer[0x128];
	RenderBackend006FB0B0 *m_renderer;		///< +0x1C8
};
}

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
	std::list<TrackingPtr<FXParticleSystem::ParticleSystem> > m_allParticleSystemList;	///< +0x80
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
	std::vector<TrackingPtr<FXParticleSystem::ParticleSystem> > m_deferred[2];			///< +0xC0
};

typedef char check_owner_renderer[offsetof( FXParticleSystem::ParticleSystem, m_renderer ) == 0x1c8 ? 1 : -1];
typedef char check_handle[sizeof( TrackingPtr<FXParticleSystem::ParticleSystem> ) == 12 ? 1 : -1];
typedef char check_manager[sizeof( W3DParticleSystemManager ) == 0xd8 ? 1 : -1];

void W3DParticleSystemManager::render006FB0B0( RenderInfoClass &rinfo )
{
	m_onScreenParticleCount = 0;
	const FrustumClass &frustum = rinfo.Camera.Get_Frustum();
	AABoxClass bbox;
	TheTerrainRenderObject->getMaximumVisibleBox( frustum, &bbox, true );
	m_fieldParticleCount = 0;

	TextureHandle006FB0B0 texture;
	std::list<TrackingPtr<FXParticleSystem::ParticleSystem> > &systems = TheParticleSystemManager->m_allParticleSystemList;
	for( std::list<TrackingPtr<FXParticleSystem::ParticleSystem> >::iterator it = systems.begin(); it != systems.end(); ++it )
	{
		TrackingPtr<FXParticleSystem::ParticleSystem> sys( *it );
		if( !sys.m_obj )
			continue;
		if( sys.m_obj->m_kind != 6 )
			continue;

		if( WW3D::Are_Static_Sort_Lists_Enabled() && sys.m_obj->m_deferredIndex24 > 0 && sys.m_obj->m_deferredIndex24 < 2 )
		{
			m_deferred[sys.m_obj->m_deferredIndex24].push_back( sys );
			continue;
		}

		if( RenderBackend006FB0B0 *renderer = sys.m_obj->m_renderer )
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
				TrackingPtr<FXParticleSystem::ParticleSystem> sys( m_deferred[pass][i] );
				if( !sys.m_obj )
					continue;
				if( RenderBackend006FB0B0 *renderer = sys.m_obj->m_renderer )
					m_onScreenParticleCount += renderer->render( rinfo, bbox, &m_fieldParticleCount );
			}
			m_deferred[pass].clear();
		}
		if( sorting )
			Rva012D6D75 = true;
	}

	SortingRendererClass::Flush();
}

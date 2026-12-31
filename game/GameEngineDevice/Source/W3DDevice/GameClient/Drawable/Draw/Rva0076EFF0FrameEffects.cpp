// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Igame/Libraries/Source/WWVegas/WWLib
// stlport
// ?rva0076EFF0@Rva0077B3F0@@QAEXXZ
// Retail 0x0076EFF0 (1254 bytes): the frame-timed effects of a scripted model's
// animation. Rva0077B3F0::method (Rva0077B3F0.cpp) calls it once per draw and is
// where the owner and the address-derived name come from. It plays the state's
// effects whose frame has come, starts or stops the particle systems of its timed
// events, and plays the effects of the current condition.
// BFME 2 has a later version at 0x000BD6C2 (open-bfme-2,
// W3DScriptedModelDrawEventUpdate.cpp); layouts and flow here are BFME 1's.
#include "../../../../../../Libraries/Source/string/StringBase.h"
#include "ascii_string.h"

// The list element the FXEvent parser (0x007764E0) also pushes; its _Construct
// is pinned at ILT 0x00028524.
struct Rva0076CEE0Element
{
	AsciiString at00;
	bool at04;
	int at08, at0c, at10, at14, at18, at1c;
	bool at20;
	Rva0076CEE0Element() : at04( false ), at08( 0 ), at0c( 0 ), at10( 0 ), at14( 0 ), at18( 0 ), at1c( 0 ), at20( false ) {}
};
namespace _STL
{
template <class T, class U> void __cdecl _Construct( T *, const U & );
inline void _Construct( Rva0076CEE0Element *destination, const Rva0076CEE0Element &value )
{
	_Construct<Rva0076CEE0Element, Rva0076CEE0Element>( destination, value );
}
}
#include <list>
#include <vector>

enum ParticleSystemID { INVALID_PARTICLE_SYSTEM_ID = 0 };

class ParticleSystemHandle;
class ParticleSystem
{
public:
	void stop( void );
	void destroy( void );

	unsigned char m_unmodelled000[ 0x98 ];
	ParticleSystemHandle *m_firstHandle;
	ParticleSystemHandle *m_lastHandle;
};
ParticleSystem *emptyParticleSystem( void );

class ParticleSystemHandle
{
public:
	~ParticleSystemHandle()
	{
		if( m_system )
		{
			if( m_previous )
				m_previous->m_next = m_next;
			else
				m_system->m_firstHandle = m_next;
			if( m_next )
				m_next->m_previous = m_previous;
			else
				m_system->m_lastHandle = m_previous;
			m_previous = 0;
			m_next = 0;
		}
	}
	operator bool() const { return m_system != 0; }
	ParticleSystem *operator->() const
	{
		if( !m_system )
			return emptyParticleSystem();
		return m_system;
	}

private:
	ParticleSystem *m_system;
	ParticleSystemHandle *m_previous;
	ParticleSystemHandle *m_next;
};

class ParticleSystemManager
{
public:
	ParticleSystemHandle findParticleSystemByID( ParticleSystemID id );
};
extern ParticleSystemManager *TheParticleSystemManager;
// Retail 0x005C3B30, reached through the ILT entry 0x0002A216.
#pragma comment(linker, "/alternatename:?findParticleSystemByID@ParticleSystemManager@@QAE?AVParticleSystemHandle@@W4ParticleSystemID@@@Z=?findParticleSystemByID@ParticleSystemManager@@AAE?AVBfmeParticleSystemHandle@@W4ParticleSystemID@@@Z")

struct FxNugget007764E0
{
	void *m_vtbl;
	int m_type;
	unsigned char m_unmodelled08[ 0xc8 - 8 ];
	ParticleSystemID m_systemID;
};
void __cdecl extractNugget007656B0( const FxNugget007764E0 *nugget, Rva0076CEE0Element *out );

// The nugget list of an FXList. The copy constructor and the destructor
// (0x004282D0) are calls.
struct FxNode007764E0
{
	FxNode007764E0 *next;
	FxNode007764E0 *prev;
	FxNugget007764E0 *value;
};
struct Rva0042D170Member04
{
	FxNode007764E0 *head;
	Rva0042D170Member04( const Rva0042D170Member04 & );
	// Same body as retail 0x004282D0.
	~Rva0042D170Member04()
	{
		FxNode007764E0 *node = head->next;
		while( node != head )
		{
			FxNode007764E0 *old = node;
			node = node->next;
			_STL::allocator<FxNode007764E0>().deallocate( old, 1 );
		}
		head->next = head;
		head->prev = head;
		_STL::allocator<FxNode007764E0>().deallocate( head, 1 );
	}
};

class FXList;
struct Rva00767DB0Value
{
	int at00, at04, at08;
	AsciiString at0c;
	FXList *at10;
};
class Rva00767DB0
{
public:
	void invoke( Rva00767DB0Value value );
};

class Rva0076EFF0Counted
{
public:
	virtual ~Rva0076EFF0Counted();
	void addRef() { ++m_references; }
	void release() { if( --m_references <= 0 ) delete this; }
	int m_references;
};
class Rva0076EFF0EffectsHead
{
public:
	virtual ~Rva0076EFF0EffectsHead();
	Rva0042D170Member04 m_nuggets;
	unsigned char m_unmodelled08[ 0x24 - 8 ];
};
class Rva0076EFF0Effects : public Rva0076EFF0EffectsHead, public Rva0076EFF0Counted
{
};
class Rva0076EFF0EffectsRef
{
public:
	Rva0076EFF0EffectsRef( const Rva0076EFF0EffectsRef &other ) : m_held( other.m_held )
	{
		if( m_held )
			m_held->addRef();
	}
	~Rva0076EFF0EffectsRef()
	{
		if( m_held )
			m_held->release();
	}
	Rva0076EFF0Effects *operator->() const { return m_held; }

private:
	Rva0076EFF0Effects *m_held;
};

// A frame-timed effect: with a negative first frame it repeats every m_period frames.
struct Rva0076EFF0Event
{
	int m_period;
	int m_firstFrame;
	int m_lastFrame;
	AsciiString m_boneName;
	Rva0076EFF0EffectsRef m_effects;
};

struct Rva0076EFF0State
{
	unsigned char m_unmodelled00[ 0x50 ];
	_STL::list<Rva0076CEE0Element> m_particleSystems;
	_STL::vector<Rva00767DB0Value> m_effects;
	_STL::vector<Rva0076EFF0Event> m_events;
};
struct Rva0076EFF0Condition
{
	unsigned char m_unmodelled00[ 0xa0 ];
	_STL::vector<Rva00767DB0Value> m_effects;
};
struct Rva0076EFF0Drawable
{
	unsigned char m_unmodelled000[ 0x110 ];
	unsigned char m_flags110;
};
struct Rva0076EFF0Running
{
	ParticleSystemID m_systemID;
	int m_unmodelled04;
	AsciiString m_boneName;
	int m_unmodelled0c[ 2 ];
};

class Rva0077B3F0
{
public:
	void rva0076EFF0();

private:
	unsigned char m_unmodelled000[ 8 ];
	Rva0076EFF0Drawable *m_drawable;
	unsigned char m_unmodelled00c[ 4 ];
	Rva0076EFF0Condition *m_condition;
	Rva0076EFF0State *m_state;
	unsigned char m_unmodelled018[ 0x2c - 0x18 ];
	bool m_particlesChanged;
	unsigned char m_unmodelled02d[ 0x48 - 0x2d ];
	_STL::list<Rva0076EFF0Running> m_running;
	unsigned char m_unmodelled04c[ 0xe0 - 0x4c ];
	float m_frame;
};

void Rva0077B3F0::rva0076EFF0()
{
	if( m_state )
	{
		int frame = (int)m_frame;

		if( !m_state->m_effects.empty() )
		{
			for( _STL::vector<Rva00767DB0Value>::iterator it = m_state->m_effects.begin(); it != m_state->m_effects.end(); ++it )
			{
				Rva00767DB0Value effect = *it;
				if( frame >= effect.at04 && frame <= effect.at08 )
					( (Rva00767DB0 *)this )->invoke( effect );
				else if( frame == effect.at04 || ( effect.at04 < 0 && ( effect.at00 == 0 || frame % effect.at00 == 0 ) ) )
					( (Rva00767DB0 *)this )->invoke( effect );
			}
		}

		if( !m_state->m_events.empty() )
		{
			for( _STL::vector<Rva0076EFF0Event>::iterator it = m_state->m_events.begin(); it != m_state->m_events.end(); ++it )
			{
				Rva0076EFF0Event event = *it;
				if( frame == event.m_firstFrame || ( event.m_firstFrame < 0 && ( event.m_period == 0 || frame % event.m_period == 0 ) ) )
				{
					Rva0042D170Member04 nuggets = event.m_effects->m_nuggets;
					for( FxNode007764E0 *nugget = nuggets.head->next; nugget != nuggets.head; nugget = nugget->next )
					{
						if( nugget->value->m_type == 9 )
						{
							Rva0076CEE0Element element;
							extractNugget007656B0( nugget->value, &element );
							m_state->m_particleSystems.push_back( element );
							const Rva0076EFF0Drawable *drawable = m_drawable;
							if( !( drawable->m_flags110 & 8 ) )
								m_particlesChanged = true;
						}
					}
				}
				else if( frame >= event.m_lastFrame )
				{
					Rva0042D170Member04 nuggets = event.m_effects->m_nuggets;
					for( FxNode007764E0 *nugget = nuggets.head->next; nugget != nuggets.head; nugget = nugget->next )
					{
						FxNugget007764E0 *particles = nugget->value;
						if( particles->m_type == 9 )
						{
							ParticleSystemHandle system = TheParticleSystemManager->findParticleSystemByID( particles->m_systemID );
							if( system )
							{
								system->stop();
								system->destroy();
							}
							for( _STL::list<Rva0076EFF0Running>::iterator running = m_running.begin(); running != m_running.end(); ++running )
							{
								if( running->m_systemID == particles->m_systemID )
								{
									m_running.erase( running );
									break;
								}
							}
						}
					}
				}
			}
		}
	}

	if( m_condition )
	{
		if( !m_condition->m_effects.empty() )
		{
			for( _STL::vector<Rva00767DB0Value>::iterator it = m_condition->m_effects.begin(); it != m_condition->m_effects.end(); ++it )
				( (Rva00767DB0 *)this )->invoke( *it );
		}
	}
}

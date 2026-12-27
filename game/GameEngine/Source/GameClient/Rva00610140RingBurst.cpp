// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWLib
// ?rva00610140@Rva00610140Owner@@QAEXUICoord2D@@@Z
// Retail 0x00610140 (924 bytes): a burst of rings around a screen point. Ring n
// holds 2^n flashes. Each flash is moved by a random direction times the ring's
// radius, placed on the ground below that point, shown, and given its start, rise,
// hold and end frames; its sound is played there. Afterwards every wave is shown
// and restarted. The owner has no known name, so its name comes from the address.
// BFME 2 has a later version at 0x0021193B (open-bfme-2, Rva0021193BRingBurst.cpp);
// layouts and slots here are BFME 1's.
#include "wwmath.h"
#include "vector2.h"
#include "../../../Libraries/Include/Lib/ICoord2D.h"
#include "../../../Libraries/Include/Lib/Coord3D.h"

template <class T> struct PointerVector
{
	T **m_begin;
	T **m_end;
	T **m_capacity;
	unsigned int size() const { return m_end - m_begin; }
	T *&operator[]( unsigned int i ) { return *( begin() + i ); }
	T **begin() { return m_begin; }
};

template <int N> class SlotRun : public SlotRun<N - 1>
{
public:
	virtual void unused( char (*)[ N ] ) = 0;
};
template <> class SlotRun<0>
{
};

// The position argument is built in the argument slot, as a class with a copy constructor is.
struct Rva00610140Position
{
	Rva00610140Position() {}
	Rva00610140Position( const Rva00610140Position &that ) : x( that.x ), y( that.y ), z( that.z ) {}
	~Rva00610140Position() {}
	float x;
	float y;
	float z;
};

class Rva00610140RenderObject : public SlotRun<100>
{
public:
	virtual void slot100( int value ) = 0;
};
bool Rva007397E0( void *object, float red, float green, float blue );

class BfmeThingDY : public SlotRun<7>
{
public:
	virtual void setPosition( Rva00610140Position position ) = 0;
	void bfmeSetRectDY( int left, int right, int top, int bottom, int value );
	unsigned char m_unmodelled_04[ 4 ];
	Rva00610140RenderObject *render() { return m_renderObject; }
	Rva00610140RenderObject *m_renderObject;
	unsigned char m_unmodelled_0C[ 0x8C - 0x0C ];
	float m_scale;
};

class BfmeThingDK
{
public:
	void bfmeSetDK( int what, int how );
	unsigned char m_unmodelled_00[ 8 ];
	Rva00610140RenderObject *render() { return m_renderObject; }
	Rva00610140RenderObject *m_renderObject;
	unsigned char m_unmodelled_0C[ 0x8C - 0x0C ];
	float m_scale;
	float m_defaultScale;
};

class BfmeStateDF : public SlotRun<8>
{
public:
	virtual void screenToWorld( const ICoord2D *screen, Rva00610140Position *world ) = 0;
};
extern "C" BfmeStateDF *__identifier("?g_rva012F7048LivingWorld@@3PAVRva006092D0State@@A");
#define g_bfmeStateDF __identifier("?g_rva012F7048LivingWorld@@3PAVRva006092D0State@@A")
// Retail 0x012F7048 is defined by LivingWorld.cpp under this name.

class AsciiString;

// Holds an AsciiString; the null test on its data pointer is inline in retail.
struct Rva00610140Name
{
	bool isSet() const { return m_data != 0; }
	const AsciiString &string() const { return *(const AsciiString *)this; }
	void *m_data;
};

class LwsAudioEventRTS
{
public:
	LwsAudioEventRTS( const AsciiString &name, const Coord3D *position, int extra );
	// The call target is ILT 0x000113C4 (AudioEventRTS constructor, body 0x000B2F00).
	#pragma comment(linker, "/alternatename:??0LwsAudioEventRTS@@QAE@ABVAsciiString@@PBUCoord3D@@H@Z=?j_000113c4@@YAXXZ")
	~LwsAudioEventRTS();
	// The call target is ILT 0x00026F35 (AudioEventRTS destructor, body 0x000B31F0).
	#pragma comment(linker, "/alternatename:??1LwsAudioEventRTS@@QAE@XZ=?j_00026f35@@YAXXZ")
	char m_storage[ 0x70 ];
};

class AudioManager : public SlotRun<17>
{
public:
	virtual unsigned int addAudioEvent( const LwsAudioEventRTS *event ) = 0;
};
extern AudioManager *TheAudio;

class CloudEffectSystem : public SlotRun<12>
{
public:
	virtual void slot12() = 0;
};
extern CloudEffectSystem *TheCloudEffectSystem;

class Rva00610140Owner
{
public:
	void rva00610140( ICoord2D center );

	unsigned char m_unmodelled_000[ 0xE0 ];
	float m_scale;
	int m_ringCount;
	int m_radius;
	int m_duration;
	Rva00610140Name m_soundName;
	unsigned char m_unmodelled_0F4[ 0x240 - 0xF4 ];
	PointerVector<BfmeThingDK> m_waves;
	PointerVector<BfmeThingDY> m_flashes;
};

void Rva00610140Owner::rva00610140( ICoord2D center )
{
	int ringCount = m_ringCount;
	if( ringCount > 0 )
	{
		int delayStep = m_duration / ringCount;
		int radiusStep = m_radius / ringCount;
		int radius = 0;
		int delay = 0;
		int index = 0;
		int count = 1;
		for( int ring = 0; ring < ringCount; ++ring )
		{
			for( int i = 0; i < count; ++i, ++index )
			{
				ICoord2D screen = center;
				int start = delay;
				if( index > 0 )
				{
					Vector2 offset;
					offset[0] = WWMath::Random_Float( -1.0f, 1.0f );
					offset[1] = WWMath::Random_Float( -1.0f, 1.0f );
					offset.Normalize();
					offset *= (float)radius;
					screen.x += (int)offset[0];
					screen.y += (int)offset[1];
					start = (int)( WWMath::Random_Float( 0.8f, 1.0f ) * delay );
				}
				else
				{
					BfmeThingDY *flash = m_flashes[ index ];
					flash->m_scale = m_scale * 1.2f;
				}
				Rva00610140Position world;
				g_bfmeStateDF->screenToWorld( &screen, &world );
				m_flashes[ index ]->setPosition( world );
				m_flashes[ index ]->render()->slot100( 0 );
				Rva007397E0( m_flashes[ index ]->render(), 0.0f, 0.0f, 0.0f );
				int first = start + (int)( WWMath::Random_Float( 0.2f, 0.35f ) * delayStep );
				int second = start + (int)( WWMath::Random_Float( 0.4f, 0.6f ) * delayStep );
				int third = start + (int)( WWMath::Random_Float( 0.85f, 1.0f ) * delayStep );
				m_flashes[ index ]->bfmeSetRectDY( start, first, second, third, 0 );
				if( m_soundName.isSet() && TheAudio )
				{
					LwsAudioEventRTS event( m_soundName.string(), (const Coord3D *)&world, 1 );
					TheAudio->addAudioEvent( &event );
				}
			}
			radius += radiusStep;
			delay += delayStep;
			count *= 2;
		}
		for( unsigned int i = 0; i < m_waves.size(); ++i )
		{
			m_waves[ i ]->render()->slot100( 0 );
			m_waves[ i ]->m_scale = m_waves[ i ]->m_defaultScale;
			m_waves[ i ]->bfmeSetDK( m_duration, 0 );
		}
	}
	TheCloudEffectSystem->slot12();
}

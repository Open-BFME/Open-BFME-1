// ?rva1f8f2@InGameUI@@QAEXXZ
// cl: /O2 /MD /DNDEBUG /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS
// stlport
//
// InGameUI's particle cursor pass, retail 0x0044A6A0, 356 bytes. W3DDisplay
// calls it on TheInGameUI while drawing; the original method name is not
// known, so the row keeps the established address-derived name. The shape
// follows the Open BFME 2 version of the same method.
//
// Every entry is an animation that drifts and slows down, may fade over its
// last five frames, and is removed when it expires or finishes.

#include <list>

#include "../../Include/Common/ScalarTypes.h"
#include "../../../Libraries/Include/Lib/ICoord2D.h"

const Int PARTICLE_FADES = 1;
const Int PARTICLE_ENDS_WITH_ANIMATION = 2;
const UnsignedByte ANIM_2D_STATUS_COMPLETE = 4;
const UnsignedInt FADE_FRAMES = 5;

class Rva005BA910Anim2D
{
public:
	virtual ~Rva005BA910Anim2D();

	void setAlpha( Real value ) { alpha = value; }
	void setSize( const ICoord2D &value ) { size = value; }

	char pad04[0x10 - 0x04];
	UnsignedByte status;			// +0x10
	char pad11[0x1c - 0x11];
	Real alpha;						// +0x1c
	char pad20[0x2c - 0x20];
	ICoord2D size;					// +0x2c
};

struct Rva0044A6A0Entry
{
	Rva005BA910Anim2D *animation;
	Real x, y;
	UnsignedInt end;
	Int flags;
	Real vx, vy, drag;
	Int size;
};

class Rva00449790Owner
{
public:
	void rva0044a2e0();

	char pad[0x34];
	Int x, y;
};

// The thunk onto Rva005BA910Anim2D::draw. Retail pushes the whole opacity
// word, so the call is spelled with an int argument.
extern "C" void __identifier("?draw@Rva005BA910Anim2D@@QAEXMME@Z")() throw(...);
typedef void (Rva005BA910Anim2D::*Rva0044A6A0Draw)( Real x, Real y, UnsignedInt opacity );

class BfmeGameLogicPause
{
public:
	bool isGamePaused();
};

class GameLogic;
extern GameLogic *TheGameLogic;

class GameClient;
extern GameClient *TheGameClient;

class ClientRoot4120
{
public:
	virtual void slot00(); virtual void slot01(); virtual void slot02(); virtual void slot03();
	virtual void slot04(); virtual void slot05(); virtual void slot06(); virtual void slot07();
	virtual void slot08(); virtual void slot09(); virtual void slot10(); virtual void slot11();
	virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
	virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19();
	virtual void slot20(); virtual void slot21(); virtual void slot22(); virtual void slot23();
	virtual void slot24(); virtual void slot25();
	virtual UnsignedInt getFrame();
};

static inline ClientRoot4120 *getClient() { return reinterpret_cast<ClientRoot4120 *>( TheGameClient ); }

class GameClientRandomVariable
{
public:
	Real getValue() const;
	char pad[12];
};

class GlobalData;
extern GlobalData *TheWritableGlobalData;

struct Rva0044A6A0Globals
{
	char pad[0xe28];
	GameClientRandomVariable random;	// +0xe28
	bool randomized;				// +0xe34
	char pad35[3];
	UnsignedInt opacity;			// +0xe38
};

static inline const Rva0044A6A0Globals *getGlobals() { return reinterpret_cast<const Rva0044A6A0Globals *>( TheWritableGlobalData ); }

class InGameUI
{
public:
	void rva1f8f2();

private:
	char pad[0x12c4];
	_STL::list<Rva0044A6A0Entry *> entries;	// +0x12c4
	Rva00449790Owner owner;			// +0x12c8
};

void InGameUI::rva1f8f2()
{
	owner.rva0044a2e0();

	for( _STL::list<Rva0044A6A0Entry *>::iterator it = entries.begin(); it != entries.end(); )
	{
		Rva0044A6A0Entry *entry = *it;

		if( !reinterpret_cast<BfmeGameLogicPause *>( TheGameLogic )->isGamePaused() )
		{
			if( getClient()->getFrame() >= entry->end ||
				( ( entry->flags & PARTICLE_ENDS_WITH_ANIMATION ) && ( entry->animation->status & ANIM_2D_STATUS_COMPLETE ) ) )
			{
				delete entry->animation;
				delete entry;
				it = entries.erase( it );
				continue;
			}
		}

		// The volatile reads keep retail's operand order on the x87 stack.
		entry->x = *(volatile Real *)&entry->x + entry->vx;
		entry->vx = *(volatile Real *)&entry->vx * entry->drag;
		entry->y = *(volatile Real *)&entry->y + entry->vy;
		entry->vy *= entry->drag;

		if( entry->flags & PARTICLE_FADES )
		{
			UnsignedInt remaining = entry->end - getClient()->getFrame();
			if( remaining < FADE_FRAMES )
			{
				Real alpha = (Real)remaining;
				Rva005BA910Anim2D *anim = entry->animation;
				alpha *= 1.0f / FADE_FRAMES;
				anim->setAlpha( alpha );
			}
		}

		const Rva0044A6A0Globals *globals = getGlobals();
		Int size = globals->randomized ? (Int)( globals->random.getValue() + 0.5f ) : entry->size;
		ICoord2D extent;
		extent.x = size;
		extent.y = size;
		entry->animation->setSize( extent );

		union { void (*raw)(); Rva0044A6A0Draw member; } drawCall;
		drawCall.raw = __identifier("?draw@Rva005BA910Anim2D@@QAEXMME@Z");
		( entry->animation->*drawCall.member )( entry->x, entry->y, getGlobals()->opacity );
		++it;
	}

	if( entries.size() == 0 )
	{
		owner.x = -1;
		owner.y = -1;
	}
}

// Open-BFME5: Drawable::drawIconUI.
// ?drawIconUI@Drawable@@QAEXXZ
// This body matches the retail control flow, stack layout, and x87 sequence
// through the projection and icon queue paths.

#include "../../Include/Common/ScalarTypes.h"



#include "../../../Libraries/Source/math/MathCoord3D.h"

#include "../../../Libraries/Include/Lib/ICoord2D.h"

class Object;
class Player;

class BFMEDrawableAIChain
{
public:
	unsigned char m_padding[0xfc];
	Object *m_object;
};

class Drawable
{
public:
	void drawIconUI();
};

class DrawableIconGameLogic
{
public:
	unsigned char m_padding[ 0x92 ];
	unsigned char m_drawIconUI;
};

class DrawableIconScriptEngine
{
public:
	unsigned char m_padding[ 0x170b4 ];
	Int m_fade;
};

class DrawableIconTacticalView
{
public:
#define DRAWABLE_ICON_VIEW_SLOT( n ) virtual void slot##n();
	DRAWABLE_ICON_VIEW_SLOT( 0 ) DRAWABLE_ICON_VIEW_SLOT( 1 )
	DRAWABLE_ICON_VIEW_SLOT( 2 ) DRAWABLE_ICON_VIEW_SLOT( 3 )
	DRAWABLE_ICON_VIEW_SLOT( 4 ) DRAWABLE_ICON_VIEW_SLOT( 5 )
	DRAWABLE_ICON_VIEW_SLOT( 6 ) DRAWABLE_ICON_VIEW_SLOT( 7 )
	DRAWABLE_ICON_VIEW_SLOT( 8 ) DRAWABLE_ICON_VIEW_SLOT( 9 )
	DRAWABLE_ICON_VIEW_SLOT( 10 ) DRAWABLE_ICON_VIEW_SLOT( 11 )
	DRAWABLE_ICON_VIEW_SLOT( 12 ) DRAWABLE_ICON_VIEW_SLOT( 13 )
	DRAWABLE_ICON_VIEW_SLOT( 14 ) DRAWABLE_ICON_VIEW_SLOT( 15 )
	DRAWABLE_ICON_VIEW_SLOT( 16 ) DRAWABLE_ICON_VIEW_SLOT( 17 )
	DRAWABLE_ICON_VIEW_SLOT( 18 ) DRAWABLE_ICON_VIEW_SLOT( 19 )
	DRAWABLE_ICON_VIEW_SLOT( 20 ) DRAWABLE_ICON_VIEW_SLOT( 21 )
	DRAWABLE_ICON_VIEW_SLOT( 22 ) DRAWABLE_ICON_VIEW_SLOT( 23 )
	DRAWABLE_ICON_VIEW_SLOT( 24 ) DRAWABLE_ICON_VIEW_SLOT( 25 )
	DRAWABLE_ICON_VIEW_SLOT( 26 ) DRAWABLE_ICON_VIEW_SLOT( 27 )
	DRAWABLE_ICON_VIEW_SLOT( 28 ) DRAWABLE_ICON_VIEW_SLOT( 29 )
	DRAWABLE_ICON_VIEW_SLOT( 30 ) DRAWABLE_ICON_VIEW_SLOT( 31 )
	DRAWABLE_ICON_VIEW_SLOT( 32 ) DRAWABLE_ICON_VIEW_SLOT( 33 )
	DRAWABLE_ICON_VIEW_SLOT( 34 ) DRAWABLE_ICON_VIEW_SLOT( 35 )
	DRAWABLE_ICON_VIEW_SLOT( 36 ) DRAWABLE_ICON_VIEW_SLOT( 37 )
	DRAWABLE_ICON_VIEW_SLOT( 38 ) DRAWABLE_ICON_VIEW_SLOT( 39 )
	DRAWABLE_ICON_VIEW_SLOT( 40 ) DRAWABLE_ICON_VIEW_SLOT( 41 )
	DRAWABLE_ICON_VIEW_SLOT( 42 ) DRAWABLE_ICON_VIEW_SLOT( 43 )
	DRAWABLE_ICON_VIEW_SLOT( 44 ) DRAWABLE_ICON_VIEW_SLOT( 45 )
	DRAWABLE_ICON_VIEW_SLOT( 46 ) DRAWABLE_ICON_VIEW_SLOT( 47 )
	DRAWABLE_ICON_VIEW_SLOT( 48 ) DRAWABLE_ICON_VIEW_SLOT( 49 )
	DRAWABLE_ICON_VIEW_SLOT( 50 ) DRAWABLE_ICON_VIEW_SLOT( 51 )
	DRAWABLE_ICON_VIEW_SLOT( 52 ) DRAWABLE_ICON_VIEW_SLOT( 53 )
	DRAWABLE_ICON_VIEW_SLOT( 54 ) DRAWABLE_ICON_VIEW_SLOT( 55 )
	DRAWABLE_ICON_VIEW_SLOT( 56 ) DRAWABLE_ICON_VIEW_SLOT( 57 )
	DRAWABLE_ICON_VIEW_SLOT( 58 ) DRAWABLE_ICON_VIEW_SLOT( 59 )
	DRAWABLE_ICON_VIEW_SLOT( 60 ) DRAWABLE_ICON_VIEW_SLOT( 61 )
	DRAWABLE_ICON_VIEW_SLOT( 62 ) DRAWABLE_ICON_VIEW_SLOT( 63 )
	DRAWABLE_ICON_VIEW_SLOT( 64 ) DRAWABLE_ICON_VIEW_SLOT( 65 )
	DRAWABLE_ICON_VIEW_SLOT( 66 ) DRAWABLE_ICON_VIEW_SLOT( 67 )
	DRAWABLE_ICON_VIEW_SLOT( 68 ) DRAWABLE_ICON_VIEW_SLOT( 69 )
	DRAWABLE_ICON_VIEW_SLOT( 70 ) DRAWABLE_ICON_VIEW_SLOT( 71 )
	virtual Real getZoom() const;
	DRAWABLE_ICON_VIEW_SLOT( 73 ) DRAWABLE_ICON_VIEW_SLOT( 74 )
	DRAWABLE_ICON_VIEW_SLOT( 75 ) DRAWABLE_ICON_VIEW_SLOT( 76 )
	DRAWABLE_ICON_VIEW_SLOT( 77 ) DRAWABLE_ICON_VIEW_SLOT( 78 )
	virtual Real getMaxZoom() const;
	DRAWABLE_ICON_VIEW_SLOT( 80 ) DRAWABLE_ICON_VIEW_SLOT( 81 )
	DRAWABLE_ICON_VIEW_SLOT( 82 ) DRAWABLE_ICON_VIEW_SLOT( 83 )
	DRAWABLE_ICON_VIEW_SLOT( 84 ) DRAWABLE_ICON_VIEW_SLOT( 85 )
	DRAWABLE_ICON_VIEW_SLOT( 86 )
	virtual Int worldToScreen( const Coord3D *world, ICoord2D *screen );
#undef DRAWABLE_ICON_VIEW_SLOT
};

class DrawableIconObjectCall
{
public:
	Int getHealthBoxDimensions( Real &height, Real &width ) const;
	Bool testStatus( Int status ) const;
	Bool isKindOf( Int kind ) const;
	Bool isLocallyControlled() const;
	Player *getControllingPlayer() const;
};

class DrawableIconPlayerCall
{
public:
	Int getSquadNumberForObject( const Object *object ) const;
};

class DrawableIconSelfCall
{
public:
	void getHealthBoxPosition( Coord3D &position );
	const Coord3D *getPosition() const;
};

class DrawableIconClientCall
{
public:
	void addIcon( Int stage, Drawable *drawable );
};

class DrawableIconRegion
{
public:
	unsigned char m_padding[ 0x3c4 ];
	Int m_left;
	Int m_top;
	Int m_right;
	Int m_bottom;
};

struct DrawableIconLocals
{
	Real m_width;
	Real m_height;
	Int m_left;
	union
	{
		Int m_top;
		ICoord2D m_adjustedScreen;
	};
	ICoord2D m_screenCenter;
	Coord3D m_adjustedHealthBoxPosition;
	Coord3D m_healthBoxPosition;
};

union DrawableIconHealthPositionCall
{
	void (*freeFunction)();
	void (DrawableIconSelfCall::*memberFunction)( Coord3D & );
};

union DrawableIconPositionCall
{
	void (*freeFunction)();
	const Coord3D *(DrawableIconSelfCall::*memberFunction)() const;
};

union DrawableIconDimensionsCall
{
	void (*freeFunction)();
	Bool (DrawableIconObjectCall::*memberFunction)( Real &, Real & ) const;
};

union DrawableIconStatusCall
{
	void (*freeFunction)();
	Bool (DrawableIconObjectCall::*memberFunction)( Int ) const;
};

union DrawableIconObjectPredicateCall
{
	void (*freeFunction)();
	Bool (DrawableIconObjectCall::*memberFunction)() const;
};

union DrawableIconKindCall
{
	void (*freeFunction)();
	Bool (DrawableIconObjectCall::*memberFunction)( Int ) const;
};

union DrawableIconOwnerCall
{
	void (*freeFunction)();
	Player *(DrawableIconObjectCall::*memberFunction)() const;
};

union DrawableIconPlayerCallValue
{
	void (*freeFunction)();
	Int (DrawableIconPlayerCall::*memberFunction)( const Object * ) const;
};

union DrawableIconQueueCall
{
	void (*freeFunction)();
	void (DrawableIconClientCall::*memberFunction)( Int, Drawable * );
};

class GameLogic;
class ScriptEngine;
class View;
class GameClient;
extern GameLogic *TheGameLogic;
extern ScriptEngine *TheScriptEngine;
extern View *TheTacticalView;
extern GameClient *TheGameClient;
extern float g_bfmeDefaultBU;

#define DRAWABLE_ICON_GAME_LOGIC ((DrawableIconGameLogic *)TheGameLogic)
#define DRAWABLE_ICON_SCRIPT_ENGINE ((DrawableIconScriptEngine *)TheScriptEngine)
#define DRAWABLE_ICON_TACTICAL_VIEW ((DrawableIconTacticalView *)TheTacticalView)
#define DRAWABLE_ICON_CLIENT ((DrawableIconClientCall *)TheGameClient)
#define DRAWABLE_ICON_DEFAULT g_bfmeDefaultBU
#define DRAWABLE_ICON_VERTICAL_SCALE 0.333f
#define DRAWABLE_ICON_WIDTH_SCALE 0.45f
#define DRAWABLE_ICON_TWO 2.0f
#define DRAWABLE_ICON_FOUR 4.0f

extern "C" void __identifier("?testStatus@BFMEActionObject@@QBE_NH@Z")() throw(...);
extern "C" void __identifier("?isLocallyControlled@Object@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?getControllingPlayer@Object@@QBEPAVPlayer@@XZ")() throw(...);
extern "C" void __identifier("?getSquadNumberForObject@Player@@QBEHPBVObject@@@Z")() throw(...);
extern "C" void __identifier("?bfmeGo1047A@BfmeA1047@@QAEXHH@Z")() throw(...);
extern "C" void __identifier("?getHealthBoxPosition@Drawable@@QBEXAAVCoord3D@@@Z")() throw(...);
extern "C" void __identifier("?isKindOf@Thing@@QBE_NW4KindOfType@@@Z")() throw(...);
extern "C" void __identifier("?getPositionLinear@BFMERopeDrawableGetPositionShim@@QBEPBUBfmeLinearCoord3D@@XZ")() throw(...);
extern "C" void __identifier("?getHealthBoxDimensions@Object@@QBE_NAAM0@Z")() throw(...);

void Drawable::drawIconUI( void )
{
	if ( DRAWABLE_ICON_GAME_LOGIC->m_drawIconUI == 0 )
		return;
	if ( DRAWABLE_ICON_SCRIPT_ENGINE->m_fade != 0 )
		return;

	Object *object = (Object *)((BFMEDrawableAIChain *)this)->m_object;
	if ( object == 0 )
		return;

	DrawableIconLocals locals;
	DrawableIconHealthPositionCall healthPosition = { __identifier("?getHealthBoxPosition@Drawable@@QBEXAAVCoord3D@@@Z") };
	(reinterpret_cast<DrawableIconSelfCall *>( this )->*healthPosition.memberFunction)(
		locals.m_healthBoxPosition );

	DrawableIconDimensionsCall dimensions = { __identifier("?getHealthBoxDimensions@Object@@QBE_NAAM0@Z") };
	if ( !(reinterpret_cast<DrawableIconObjectCall *>( object )->*dimensions.memberFunction)(
		locals.m_height, locals.m_width ) )
		return;

	if ( DRAWABLE_ICON_TACTICAL_VIEW->worldToScreen(
		&locals.m_healthBoxPosition, &locals.m_screenCenter ) )
	{
		DrawableIconStatusCall status = { __identifier("?testStatus@BFMEActionObject@@QBE_NH@Z") };
		if ( !(reinterpret_cast<DrawableIconObjectCall *>( object )->*status.memberFunction)( 2 ) )
			return;

		(reinterpret_cast<DrawableIconSelfCall *>( this )->*healthPosition.memberFunction)(
			locals.m_adjustedHealthBoxPosition );
		DrawableIconPositionCall position = { __identifier("?getPositionLinear@BFMERopeDrawableGetPositionShim@@QBEPBUBfmeLinearCoord3D@@XZ") };
		const Coord3D *drawablePosition =
			(reinterpret_cast<DrawableIconSelfCall *>( this )->*position.memberFunction)();
		DrawableIconTacticalView *tacticalView = DRAWABLE_ICON_TACTICAL_VIEW;
	// Retail reads drawable z, adjusted z, then the adjusted-z destination a second time.
	// The volatile read casts preserve that MSVC 7.1 x87 order; they add no read
	// beyond the three memory operands present in the retail body.
	Real *adjustedZ = &locals.m_adjustedHealthBoxPosition.z;
	const Real positionZ = *(const volatile Real *)&drawablePosition->z;
	const Real adjusted = *(const volatile Real *)adjustedZ;
	*adjustedZ = *adjustedZ - (adjusted - positionZ) * DRAWABLE_ICON_VERTICAL_SCALE;

		if ( tacticalView->worldToScreen(
			&locals.m_adjustedHealthBoxPosition, &locals.m_adjustedScreen ) )
			return;
	}

	locals.m_width *= DRAWABLE_ICON_DEFAULT / DRAWABLE_ICON_TACTICAL_VIEW->getZoom();
	locals.m_height = 4.0f;
	DrawableIconRegion *region = reinterpret_cast<DrawableIconRegion *>( this );
	locals.m_left = (Int)(locals.m_screenCenter.x - locals.m_width * DRAWABLE_ICON_WIDTH_SCALE);
	region->m_left = locals.m_left;
	locals.m_top = (Int)(locals.m_screenCenter.y - DRAWABLE_ICON_TWO);
	region->m_top = locals.m_top;
	region->m_right = (Int)(locals.m_left + locals.m_width);
	region->m_bottom = (Int)(locals.m_top + DRAWABLE_ICON_FOUR);

	DrawableIconQueueCall queue = { __identifier("?bfmeGo1047A@BfmeA1047@@QAEXHH@Z") };
	(DRAWABLE_ICON_CLIENT->*queue.memberFunction)( 0, this );
	if ( ((unsigned char *)object)[ 0x344 ] & 1 )
		return;
	DrawableIconKindCall kind = { __identifier("?isKindOf@Thing@@QBE_NW4KindOfType@@@Z") };
	if ( (reinterpret_cast<DrawableIconObjectCall *>( object )->*kind.memberFunction)( 0x2f ) )
		return;
	(DRAWABLE_ICON_CLIENT->*queue.memberFunction)( 1, this );
	(DRAWABLE_ICON_CLIENT->*queue.memberFunction)( 2, this );
	if ( ((unsigned char *)this)[ 0x3ac ] == 0 )
		return;
	DrawableIconObjectPredicateCall local = { __identifier("?isLocallyControlled@Object@@QBE_NXZ") };
	if ( !(reinterpret_cast<DrawableIconObjectCall *>( object )->*local.memberFunction)() )
		return;
	DrawableIconOwnerCall owner = { __identifier("?getControllingPlayer@Object@@QBEPAVPlayer@@XZ") };
	Player *player = (reinterpret_cast<DrawableIconObjectCall *>( object )->*owner.memberFunction)();
	DrawableIconPlayerCallValue squadNumber = { __identifier("?getSquadNumberForObject@Player@@QBEHPBVObject@@@Z") };
	Int squad = (reinterpret_cast<DrawableIconPlayerCall *>( player )->*squadNumber.memberFunction)( object );
	if ( squad <= -1 || squad >= 10 )
		return;
	(DRAWABLE_ICON_CLIENT->*queue.memberFunction)( 3, this );
}

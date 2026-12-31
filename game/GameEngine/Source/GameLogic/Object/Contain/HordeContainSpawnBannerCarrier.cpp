// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
//
// HordeContain::spawnBannerCarrier, 0x0023CEC0 (492 bytes): creates the
// horde's banner carrier from the first name in the module data, puts it at the
// horde or sends it out of the producer's exit, and adds it to the horde.
//
// The body follows Open BFME 2's 0x0046CF21 (HordeContainRva0046CF21.cpp at
// e2e99959), whose WorldBuilder twin is named HordeContain::spawnBannerCarrier.
// Retail's thunk table confirms that name as a protected void method.
//
// Differences from the BFME 2 body: no saved and restored player flag, no copy
// of weapon set flags 0x18 to 0x1A, and the original-team test reads the status
// word at +0x94 directly.
//
// The class views carry only the offsets this body reads. Fields whose meaning
// no matched caller proves keep address-derived names.

#include <string.h>
#pragma intrinsic( memset )

#include "../../../../../Libraries/Source/string/StringBase.h"
#include "ascii_string.h"

typedef int Int;
typedef bool Bool;
typedef float Real;
typedef unsigned int UnsignedInt;

class ThingTemplate;
class Team;
class Object;

enum PathfindLayerEnum { LAYER_INVALID };
enum ObjectShroudStatus { OBJECTSHROUD_INVALID };

template <int NUMBITS>
class BitFlags
{
public:
	BitFlags() { memset( m_bits, 0, sizeof( m_bits ) ); }
	UnsignedInt m_bits[ ( NUMBITS + 31 ) / 32 ];
};

class Matrix3D
{
	Real m_rows[ 12 ];
};

class Drawable
{
public:
	void setDrawableHidden( Bool hidden );
};

class Player
{
public:
	Int getPlayerIndex( void ) const { return m_playerIndex; }

private:
	char m_head[ 0x24 ];
	Int m_playerIndex;									///< +0x24
};

class PlayerList
{
public:
	Player *getLocalPlayer( void ) { return m_local; }

private:
	char m_head[ 0x0C ];
	Player *m_local;									///< +0x0C
};

class ExitInterface
{
public:
	virtual Bool isExitBusy( void ) const = 0;
	virtual Int reserveDoorForExit( const ThingTemplate *objType, Object *specificObject ) = 0;
	virtual void exitObjectViaDoor( Object *newObj, Int exitDoor ) = 0;
};

class Thing
{
public:
	const ThingTemplate *getTemplate( void ) const;
	void rva00132200( const Matrix3D *matrix );
	void setMatrix( const Matrix3D *matrix ) { rva00132200( matrix ); }

	virtual void slot0();
	virtual void slot1();
	virtual void slot2();
	virtual void slot3();
	virtual void slot4();
	virtual void slot5();
	virtual void slot6();
	virtual void slot7();
	virtual void slot8();
	virtual void slot9();
	virtual Drawable *getDrawable( void );
};

class Rva00235D20Host
{
public:
	AsciiString copyStringAt240( void );
};

class Object : public Thing
{
public:
	ObjectShroudStatus getShroudedStatus( Int playerIndex ) const;
	void bfmeTransferReplacementState( Object *other );
	Bool testStatus( Int status ) const;
	ExitInterface *getObjectExitInterface( void ) const;
	Int getLayer( void ) const;
	void setLayer( PathfindLayerEnum layer );
	Team *getTeam( void ) const { return m_team; }
	const Matrix3D *getTransformMatrix( void ) const { return &m_transform; }

	char m_pad04[ 4 ];
	Matrix3D m_transform;								///< +0x08
	char m_pad38[ 0x78 - 0x38 ];
	Int m_producerID;									///< +0x78
	char m_pad7C[ 0x94 - 0x7C ];
	UnsignedInt m_status94;								///< +0x94
	char m_pad98[ 0x23C - 0x98 ];
	Team *m_team;										///< +0x23C
	char m_pad240[ 0x370 - 0x240 ];
	Int m_370;											///< +0x370
};

enum { STATUS94_ORIGINAL_TEAM = 0x20000000 };

class ThingFactory
{
public:
	ThingTemplate *findTemplate( const AsciiString &name );
	Object *newObject( const ThingTemplate *tmplate, Team *team, const BitFlags<86> &statusMask, UnsignedInt flags );
};

class TeamFactory
{
public:
	Team *findTeam( const AsciiString &name );
};

class GameLogic
{
public:
	Object *findObjectByID( Int id );
};

class BfmeGlobFEA
{
public:
	void bfmeCallFEA( void *object, Int value );
};

extern ThingFactory *TheThingFactory;
extern TeamFactory *TheTeamFactory;
extern PlayerList *ThePlayerList;
extern GameLogic *TheGameLogic;

struct AsciiStringVector
{
	Bool empty( void ) const { return m_start == m_finish; }
	const AsciiString &front( void ) const { return *m_start; }

	AsciiString *m_start;
	AsciiString *m_finish;
	AsciiString *m_endOfStorage;
};

struct HordeContainModuleData
{
	char m_head[ 0x2B0 ];
	AsciiStringVector m_bannerCarrierNames;				///< +0x2B0
};

struct BannerCarrierUpdateModuleData
{
	char m_head[ 0x14 ];
	UnsignedInt m_countdown;							///< +0x14
};

struct BfmeX1002
{
	void *m_vtable;
	BannerCarrierUpdateModuleData *m_moduleData;		///< +0x04
};

struct BfmeArg1002;

class BfmeThingCQB
{
public:
	void bfmeGoCQB( void *object );
};

class RvaE4Interface
{
public:
	virtual void slot00(); virtual void slot04(); virtual void slot08(); virtual void slot0C();
	virtual void slot10(); virtual void slot14(); virtual void slot18(); virtual void slot1C();
	virtual void slot20(); virtual void slot24(); virtual void slot28(); virtual void slot2C();
	virtual void slot30(); virtual void slot34(); virtual void slot38(); virtual void slot3C();
	virtual void slot40(); virtual void slot44(); virtual void slot48(); virtual void slot4C();
	virtual void slot50(); virtual void slot54(); virtual void slot58(); virtual void slot5C();
	virtual void slot60(); virtual void slot64(); virtual void slot68(); virtual void slot6C();
	virtual void slot70( Object *newObj, Object *source, Bool flag );
};

class HordeContain
{
public:
	BfmeX1002 *bfmeFind1002( BfmeArg1002 *arg );
	BfmeX1002 *findBannerCarrierUpdate( Object *object ) { return bfmeFind1002( (BfmeArg1002 *)object ); }

protected:
	void spawnBannerCarrier( void );

	void *m_vtable;
	HordeContainModuleData *m_moduleData;				///< +0x04
	Object *m_object;									///< +0x08
	char m_rva0023cec0_00c[ 0xE4 - 0x0C ];
	RvaE4Interface m_ifaceE4;							///< +0xE4
	char m_rva0023cec0_0e8[ 0x1BC - 0xE8 ];
	Int m_1BC;											///< +0x1BC
	char m_rva0023cec0_1c0[ 0x1CC - 0x1C0 ];
	UnsignedInt m_1CC;									///< +0x1CC, reloaded from the banner carrier's module data
};

void HordeContain::spawnBannerCarrier( void )
{
	if( m_1BC != 0 )
		return;

	const HordeContainModuleData *data = m_moduleData;
	if( data->m_bannerCarrierNames.empty() )
		return;

	const ThingTemplate *carrierTemplate = TheThingFactory->findTemplate( data->m_bannerCarrierNames.front() );
	if( !carrierTemplate )
		return;

	BitFlags<86> statusMask;
	Object *obj = m_object;
	Object *newObj;

	UnsignedInt status = obj->m_status94;
	if( !( status & STATUS94_ORIGINAL_TEAM ) )
	{
		newObj = TheThingFactory->newObject( carrierTemplate, obj->getTeam(), statusMask, 0 );
	}
	else
	{
		Team *team = TheTeamFactory->findTeam( ( (Rva00235D20Host *)obj )->copyStringAt240() );
		if( !team )
			return;
		newObj = TheThingFactory->newObject( carrierTemplate, team, statusMask, 0 );
	}

	if( newObj->getDrawable() )
	{
		if( obj->getShroudedStatus( ThePlayerList->getLocalPlayer()->getPlayerIndex() ) >= 3 )
			newObj->getDrawable()->setDrawableHidden( true );
	}

	if( obj->m_status94 & STATUS94_ORIGINAL_TEAM )
		obj->bfmeTransferReplacementState( newObj );

	( (BfmeGlobFEA *)TheGameLogic )->bfmeCallFEA( newObj, obj->m_370 );

	Bool exited = false;
	Object *producer = TheGameLogic->findObjectByID( obj->m_producerID );
	if( producer && obj->testStatus( 2 ) )
	{
		ExitInterface *exitInterface = producer->getObjectExitInterface();
		if( exitInterface )
		{
			Int door = exitInterface->reserveDoorForExit( newObj->getTemplate(), newObj );
			if( door != -1 )
			{
				exitInterface->exitObjectViaDoor( newObj, door );
				exited = true;
			}
		}
	}
	if( !exited )
	{
		newObj->setMatrix( obj->getTransformMatrix() );
		newObj->setLayer( (PathfindLayerEnum)obj->getLayer() );
	}

	m_ifaceE4.slot70( newObj, obj, true );
	( (BfmeThingCQB *)this )->bfmeGoCQB( newObj );
	BfmeX1002 *update = findBannerCarrierUpdate( newObj );
	if( update )
		m_1CC = update->m_moduleData->m_countdown;
}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:?findTemplate@ThingFactory@@QAEPAVThingTemplate@@ABVAsciiString@@@Z=?findTemplate@BfmeThingFactory@@QAEPBVThingTemplate@@ABVAsciiString@@@Z")
#pragma comment(linker, "/alternatename:?copyStringAt240@Rva00235D20Host@@QAE?AVAsciiString@@XZ=?copyStringAt240@Rva00235D20Host@@QAE?AV?$BFMERetailStringBase@D@@XZ")

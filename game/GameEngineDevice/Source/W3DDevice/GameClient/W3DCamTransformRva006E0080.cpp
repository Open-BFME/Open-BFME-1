// ?step006E0080@Rva006E0080Owner@@QAEXPAVVector3@@0PAURva006E0080Context@@@Z
// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWDebug /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWLib
// stlport

typedef int Int;
typedef float Real;
typedef bool Bool;

#define TRUE true
#define FALSE false

#include "../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include/Lib/BaseType.h
#include "../../../../Libraries/Include/Lib/Coord3D.h"
#include <new>
#define _OPERATOR_NEW_DEFINED_
#include "../../../../Libraries/Source/WWVegas/WWMath/vector3.h"
#include "../../../../Libraries/Include/Lib/ICoord2D.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Thing.h
class Object
{
public:
	const Coord3D *getPosition() const { return &m_cachedPos; }

private:
	char m_unmodelled_00[0x38];
	Coord3D m_cachedPos;								///< Thing+0x38
};

#define BFME_GAMELOGIC_LOOKUP_VISIBLE
#include "../../../../GameEngine/Source/Common/Thing/GameLogicObjectLookup.h"

extern GameLogic *TheGameLogic;

class View
{
public:
#define BFME_VIEW_SLOT( n ) virtual void slot##n() = 0;
	BFME_VIEW_SLOT( 00 ) BFME_VIEW_SLOT( 01 ) BFME_VIEW_SLOT( 02 ) BFME_VIEW_SLOT( 03 )
	BFME_VIEW_SLOT( 04 ) BFME_VIEW_SLOT( 05 ) BFME_VIEW_SLOT( 06 ) BFME_VIEW_SLOT( 07 )
	BFME_VIEW_SLOT( 08 ) BFME_VIEW_SLOT( 09 ) BFME_VIEW_SLOT( 10 ) BFME_VIEW_SLOT( 11 )
	BFME_VIEW_SLOT( 12 ) BFME_VIEW_SLOT( 13 ) BFME_VIEW_SLOT( 14 ) BFME_VIEW_SLOT( 15 )
	BFME_VIEW_SLOT( 16 ) BFME_VIEW_SLOT( 17 ) BFME_VIEW_SLOT( 18 ) BFME_VIEW_SLOT( 19 )
	BFME_VIEW_SLOT( 20 ) BFME_VIEW_SLOT( 21 ) BFME_VIEW_SLOT( 22 ) BFME_VIEW_SLOT( 23 )
	BFME_VIEW_SLOT( 24 ) BFME_VIEW_SLOT( 25 ) BFME_VIEW_SLOT( 26 ) BFME_VIEW_SLOT( 27 )
	BFME_VIEW_SLOT( 28 ) BFME_VIEW_SLOT( 29 ) BFME_VIEW_SLOT( 30 ) BFME_VIEW_SLOT( 31 )
	BFME_VIEW_SLOT( 32 ) BFME_VIEW_SLOT( 33 ) BFME_VIEW_SLOT( 34 ) BFME_VIEW_SLOT( 35 )
	BFME_VIEW_SLOT( 36 ) BFME_VIEW_SLOT( 37 ) BFME_VIEW_SLOT( 38 ) BFME_VIEW_SLOT( 39 )
	BFME_VIEW_SLOT( 40 ) BFME_VIEW_SLOT( 41 ) BFME_VIEW_SLOT( 42 ) BFME_VIEW_SLOT( 43 )
	BFME_VIEW_SLOT( 44 ) BFME_VIEW_SLOT( 45 ) BFME_VIEW_SLOT( 46 ) BFME_VIEW_SLOT( 47 )
	BFME_VIEW_SLOT( 48 ) BFME_VIEW_SLOT( 49 ) BFME_VIEW_SLOT( 50 ) BFME_VIEW_SLOT( 51 )
	BFME_VIEW_SLOT( 52 ) BFME_VIEW_SLOT( 53 ) BFME_VIEW_SLOT( 54 ) BFME_VIEW_SLOT( 55 )
	BFME_VIEW_SLOT( 56 ) BFME_VIEW_SLOT( 57 ) BFME_VIEW_SLOT( 58 ) BFME_VIEW_SLOT( 59 )
	BFME_VIEW_SLOT( 60 ) BFME_VIEW_SLOT( 61 ) BFME_VIEW_SLOT( 62 ) BFME_VIEW_SLOT( 63 )
	BFME_VIEW_SLOT( 64 ) BFME_VIEW_SLOT( 65 ) BFME_VIEW_SLOT( 66 ) BFME_VIEW_SLOT( 67 )
	BFME_VIEW_SLOT( 68 ) BFME_VIEW_SLOT( 69 ) BFME_VIEW_SLOT( 70 ) BFME_VIEW_SLOT( 71 )
	BFME_VIEW_SLOT( 72 ) BFME_VIEW_SLOT( 73 ) BFME_VIEW_SLOT( 74 ) BFME_VIEW_SLOT( 75 )
	BFME_VIEW_SLOT( 76 ) BFME_VIEW_SLOT( 77 ) BFME_VIEW_SLOT( 78 ) BFME_VIEW_SLOT( 79 )
	BFME_VIEW_SLOT( 80 ) BFME_VIEW_SLOT( 81 ) BFME_VIEW_SLOT( 82 ) BFME_VIEW_SLOT( 83 )
	BFME_VIEW_SLOT( 84 ) BFME_VIEW_SLOT( 85 ) BFME_VIEW_SLOT( 86 ) BFME_VIEW_SLOT( 87 )
	BFME_VIEW_SLOT( 88 )
#undef BFME_VIEW_SLOT
	virtual Bool screenToTerrain( const ICoord2D *pixel, Coord3D *world, Bool clamp ) = 0;	///< +0x164
};

extern View *TheTacticalView;


struct Rva006E0080Context
{
	char m_unmodelled_00[0x9C];
	Bool m_flag9C;
	char m_unmodelled_9D[0x07];
	Int m_objectIDA4;
	char m_unmodelled_A8[0x0C];
	Int m_fieldB4;
	Int m_fieldB8;
	Int m_widthBC;
	Int m_heightC0;
};

class Rva006E0080Owner
{
public:
	void step006E0080( Vector3 *pos, Vector3 *target, Rva006E0080Context *context );
private:
	char m_unmodelled_00[0x2C];
	Int m_state2C;
	Vector3 m_target30;
	Vector3 m_pos3C;
};

// ABI and scheduling evidence: targets/game/reverse/identity_evidence/0x006e0080-lookup-visibility.md
// Donor structure: inputs/reference/open-bfme-2 e2e99959950e
// Code/GameEngineDevice/Source/W3DDevice/GameClient/W3DCamTransform.cpp (Vector3 tracks,
// inline Vector3::Lerp and Vector3 assignment give retail's x87 compare/copy schedule).

// retail [0x012F8044]: recorded DIR32 global, defined in
// game/GameEngine/Source/Common/StaticInit/Rva00C6C450Init.cpp ("Zoom").
extern "C" { extern AsciiString __identifier("?TheBfmeObject_00C70970@@3VGen_00C70970Target@@A"); }

void Rva006E0080Owner::step006E0080( Vector3 *pos, Vector3 *target, Rva006E0080Context *context )
{
	// Two guarded twelve-byte statics; the second is unused in retail.
	static Vector3 s_savedPos012F8020;					///< retail [0x012F8020]
	static Vector3 s_unused;
	static Real s_blend012F803C = 0.0f;					///< retail [0x012F803C]
	static Real s_blend012F8038 = 0.0f;					///< retail [0x012F8038]
	static Real s_blend012F8034 = 0.0f;					///< retail [0x012F8034]
	static Real s_blend012F8030 = 0.0f;					///< retail [0x012F8030]
	static Real s_limit012BA8B0 = 0.5f;					///< retail [0x012BA8B0]
	static Real s_step012BA8B4 = 0.05f;					///< retail [0x012BA8B4]
	static Real s_limit012BA8B8 = 0.4f;					///< retail [0x012BA8B8]
	static Real s_step012BA8BC = 0.03f;					///< retail [0x012BA8BC]

	Int requested = -1;
	if( __identifier("?TheBfmeObject_00C70970@@3VGen_00C70970Target@@A").compare( "Target" ) == 0 )
		requested = 2;
	else if( __identifier("?TheBfmeObject_00C70970@@3VGen_00C70970Target@@A").compare( "Zoom" ) == 0 )
		requested = 3;

	Object *controlledObject = TheGameLogic->findObjectByID( context->m_objectIDA4 );
	if( !controlledObject )
	{
		s_blend012F803C = 0.0f;
		s_blend012F8038 = 0.0f;
		s_blend012F8034 = 0.0f;
		s_blend012F8030 = 0.0f;
		m_state2C = 0;
	}

	if( !context->m_flag9C )
	{
		m_target30 = *target;
		m_pos3C = *pos;
	}

	switch( m_state2C )
	{
		case 0:
			if( context->m_flag9C )
			{
				m_state2C = 3;
				if( requested == m_state2C )
				{
					s_savedPos012F8020 = m_pos3C;
					context->m_fieldB4 = 16;
					context->m_fieldB8 = 2;
				}
			}
			break;
		case 1:
			if( !context->m_flag9C )
				m_state2C = 4;
			break;
		case 2:
		{
			s_blend012F803C += s_blend012F8038;
			if( s_blend012F8038 < s_limit012BA8B8 )
				s_blend012F8038 += s_step012BA8BC;
			Object *lockObj = TheGameLogic->findObjectByID( context->m_objectIDA4 );
			Vector3 objPos;
			objPos.Set( lockObj->getPosition()->x, lockObj->getPosition()->y, lockObj->getPosition()->z );
			Vector3::Lerp( m_target30, objPos, s_blend012F803C, target );
			*pos = m_pos3C;
			if( s_blend012F803C >= 1.0f )
			{
				m_state2C = 3;
				s_savedPos012F8020 = m_pos3C;
				s_blend012F803C = 0.0f;
				s_blend012F8038 = 0.0f;
				if( requested == m_state2C )
				{
					context->m_fieldB4 = 16;
					context->m_fieldB8 = 2;
				}
			}
			break;
		}
		case 3:
		{
			s_blend012F8034 += s_blend012F8030;
			if( s_blend012F8030 < s_limit012BA8B0 )
				s_blend012F8030 += s_step012BA8B4;
			if( s_blend012F8034 < 0.9f )
			{
				Object *lockObj = TheGameLogic->findObjectByID( context->m_objectIDA4 );
				Vector3 objPos;
				objPos.Set( lockObj->getPosition()->x, lockObj->getPosition()->y, lockObj->getPosition()->z );
				Coord3D terrainPosition;
				ICoord2D screenCenter;
				screenCenter.x = context->m_widthBC / 2;
				screenCenter.y = context->m_heightC0 / 2;
				TheTacticalView->screenToTerrain( &screenCenter, &terrainPosition, FALSE );
				Vector3::Lerp( m_target30, objPos, s_blend012F8034, target );
				Vector3::Lerp( s_savedPos012F8020, m_target30, s_blend012F8034, pos );
			}
			else
			{
				m_state2C = 1;
				context->m_fieldB4 = 0;
				context->m_fieldB8 = 0;
				s_blend012F8034 = 0.0f;
				s_blend012F8030 = 0.0f;
			}
			break;
		}
		case 4:
			m_state2C = 0;
			break;
	}
}

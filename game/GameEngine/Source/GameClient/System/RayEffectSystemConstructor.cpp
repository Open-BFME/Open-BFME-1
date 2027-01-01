#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?b_005d36d0@@YAXXZ")() throw(...);
extern "C" void __identifier("?init@RayEffectSystem@@UAEXXZ")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?reset@FunctionLexicon@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);

class SubsystemInterface
{
public:
	SubsystemInterface();
	virtual ~SubsystemInterface();

private:
	char m_name[ 4 ];
public:
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	BFME_TABLE_SLOT( tableSlot02, SubsystemInterface, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot03, SubsystemInterface, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	virtual void tableSlot04() = 0;
	virtual void tableSlot05() = 0;
	BFME_TABLE_SLOT( tableSlot06, SubsystemInterface, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( tableSlot07, SubsystemInterface, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot08, SubsystemInterface, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
};

#include "../../../../Libraries/Source/math/MathCoord3D.h"

struct RayEffectData
{
	RayEffectData( void ) {}
	~RayEffectData( void ) {}

	const void *draw;
	Coord3D startLoc;
	Coord3D endLoc;
};

class RayEffectSystem : public SubsystemInterface
{
public:
	RayEffectSystem( void );
	virtual ~RayEffectSystem( void );

private:
	RayEffectData m_effectData[ 128 ];
public:
	BFME_TABLE_SLOT( tableSlot01, SubsystemInterface, "?init@RayEffectSystem@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot04, SubsystemInterface, "?reset@FunctionLexicon@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot05, SubsystemInterface, "?b_005d36d0@@YAXXZ" )
};

RayEffectSystem::RayEffectSystem( void )
{
	// retail inlines the init() loop here; init() itself is owned by RayEffect.cpp
	for ( int i = 0; i < 128; ++i )
	{
		m_effectData[ i ].draw = 0;
		{ Coord3D *const position = &m_effectData[ i ].startLoc; position->x = 0.0f; position->y = 0.0f; position->z = 0.0f; }
		{ Coord3D *const position = &m_effectData[ i ].endLoc; position->x = 0.0f; position->y = 0.0f; position->z = 0.0f; }
	}
}

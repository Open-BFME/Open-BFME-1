// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// BFME widened WeaponTemplate::getAttackRange.  The source object and its
// position are part of the retail call, unlike the reference signature.

#include "../../../Include/Common/ScalarTypes.h"



// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include/Lib/BaseType.h
#include "../../../../Libraries/Include/Lib/Coord3D.h"


// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Object.h
class Object
{
public:
	Bool getAttributeModifierBonus( Int which, Real *value ) const;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Weapon.h
class WeaponBonus
{
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Weapon.h
class WeaponTemplate
{
private:
	Real bfmeRangeBase( const Object *source, const WeaponBonus &bonus,
		Real sourceZ ) const;

public:
	Real getAttackRange( const Object *source, const WeaponBonus &bonus,
		const Coord3D *sourcePos ) const;
};

Real WeaponTemplate::getAttackRange( const Object *source,
	const WeaponBonus &bonus, const Coord3D *sourcePos ) const
{
	// Retail reuses the now-dead source-position parameter slot for the range
	// temporary.  Keeping that lifetime explicit preserves the two stack slots
	// without introducing a frame or an assembly body.
	Real *rangeStorage = reinterpret_cast<Real *>( &sourcePos );
	*rangeStorage = bfmeRangeBase( source, bonus, -sourcePos->z );
	Real rangeBonus;
	rangeBonus = 0.0f;
	if( source )
	{
		if( source->getAttributeModifierBonus( 6, &rangeBonus ) )
			return ( rangeBonus + 1.0f ) * *rangeStorage;
	}
	return *rangeStorage;
}

// Weapon.cpp calls the body above through its own template view.
class BfmeRangedWeaponTemplate
{
public:
	Real getAttackRange( const Object *source, const WeaponBonus &bonus,
		const Coord3D *sourcePos ) const;
};

// ?getAttackRange@BfmeRangedWeaponTemplate@@QBEMPBVObject@@ABVWeaponBonus@@PBUCoord3D@@@Z absent-from-retail (only a jump; the retail body is matched under the name called here)
Real BfmeRangedWeaponTemplate::getAttackRange( const Object *source,
	const WeaponBonus &bonus, const Coord3D *sourcePos ) const
{
	return ( ( const WeaponTemplate * )( const void * )this )->getAttackRange( source, bonus, sourcePos );
}

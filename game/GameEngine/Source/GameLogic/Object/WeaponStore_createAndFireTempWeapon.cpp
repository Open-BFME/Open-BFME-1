// cl: /DNDEBUG /MD /EHs-c-
// readable body of ?createAndFireTempWeapon@WeaponStore@@: game/GameEngine/Source/GameLogic/Object/Weapon.cpp
//
// BFME WeaponStore::createAndFireTempWeapon overloads. allocateNewWeapon and
// loadAmmoNow are already matched; privateFireWeapon is the nine-arg body at
// 0x001E9FD0. Named like the Zero Hour store methods: they reload TheWeaponStore
// rather than using this.

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include/Lib/BaseType.h
#include "../../../../Libraries/Include/Lib/Coord3D.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Object.h
class Object
{
public:
	char m_pad[0x38];
	Coord3D m_position;
	char m_pad44[0x74 - 0x44];
	int m_id;
};

class WeaponTemplate;

#include "../../../Include/Common/Enums/WeaponSlotType.h"




// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Weapon.h
class Weapon
{
public:
	virtual ~Weapon();
	void loadAmmoNow(const Object *source);
	void deleteInstance() { delete this; }

	int m_pad04; // +0x04
	int m_sourceId; // +0x08
	char m_pad0C[0x50 - 0x0C];
	int m_when; // +0x50
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/GameLogic.h
class GameLogic
{
public:
	char m_pad[0x3c];
	int m_frame;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Weapon.h
class WeaponStore
{
public:
	Weapon *allocateNewWeapon(const WeaponTemplate *tmpl, WeaponSlotType slot) const;
	void createAndFireTempWeapon(const WeaponTemplate *weaponTemplate, const Coord3D *sourcePos,
		const Object *source, const Coord3D *pos, int extra);
	void createAndFireTempWeapon(const WeaponTemplate *weaponTemplate, const Object *source, const Coord3D *pos);
	void createAndFireTempWeapon(const WeaponTemplate *weaponTemplate, const Object *source, Object *target);
};

extern WeaponStore *TheWeaponStore;
extern GameLogic *TheGameLogic;

extern "C" void __identifier("?rva001E9FD0@Weapon@@QAE_NPBVObject@@PBUCoord3D@@PAV2@H1_N3IPAH@Z")() throw(...);

void WeaponStore::createAndFireTempWeapon(const WeaponTemplate *weaponTemplate, const Coord3D *sourcePos,
	const Object *source, const Coord3D *pos, int extra)
{
	Weapon *temporaryWeapon = TheWeaponStore->allocateNewWeapon(weaponTemplate, PRIMARY_WEAPON);
	if (source)
		temporaryWeapon->m_sourceId = source->m_id;
	temporaryWeapon->loadAmmoNow(source);
	union { void (*raw)(); void (Weapon::*member)(const Object *, const Coord3D *,
		const Object *, int, const Coord3D *, int, int, int, int *); }
		fire = { __identifier("?rva001E9FD0@Weapon@@QAE_NPBVObject@@PBUCoord3D@@PAV2@H1_N3IPAH@Z") };
	(temporaryWeapon->*fire.member)(source, sourcePos, 0, 0, pos, 1, 0, extra, 0);
	if (temporaryWeapon)
		temporaryWeapon->deleteInstance();
}

void WeaponStore::createAndFireTempWeapon(const WeaponTemplate *weaponTemplate, const Object *source, const Coord3D *pos)
{
	if (weaponTemplate == 0)
		return;
	Weapon *temporaryWeapon = TheWeaponStore->allocateNewWeapon(weaponTemplate, PRIMARY_WEAPON);
	if (source)
		temporaryWeapon->m_sourceId = source->m_id;
	temporaryWeapon->loadAmmoNow(source);
	temporaryWeapon->m_when = TheGameLogic->m_frame + 1;
	union { void (*raw)(); void (Weapon::*member)(const Object *, const Coord3D *,
		const Object *, int, const Coord3D *, int, int, int, int *); }
		fire = { __identifier("?rva001E9FD0@Weapon@@QAE_NPBVObject@@PBUCoord3D@@PAV2@H1_N3IPAH@Z") };
	(temporaryWeapon->*fire.member)(source, &source->m_position, 0, 0, pos, 0, 0, 0, 0);
	temporaryWeapon->deleteInstance();
}

void WeaponStore::createAndFireTempWeapon(const WeaponTemplate *weaponTemplate, const Object *source, Object *target)
{
	if (weaponTemplate == 0)
		return;
	Weapon *temporaryWeapon = TheWeaponStore->allocateNewWeapon(weaponTemplate, PRIMARY_WEAPON);
	if (source)
		temporaryWeapon->m_sourceId = source->m_id;
	temporaryWeapon->loadAmmoNow(source);
	temporaryWeapon->m_when = TheGameLogic->m_frame + 1;
	union { void (*raw)(); void (Weapon::*member)(const Object *, const Coord3D *,
		const Object *, int, const Coord3D *, int, int, int, int *); }
		fire = { __identifier("?rva001E9FD0@Weapon@@QAE_NPBVObject@@PBUCoord3D@@PAV2@H1_N3IPAH@Z") };
	(temporaryWeapon->*fire.member)(source, &source->m_position, target, target->m_id, 0, 0, 0, 0, 0);
	temporaryWeapon->deleteInstance();
}

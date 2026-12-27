// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/stringinline
//
// Retail 0x002579D0 (529 bytes): one arrow of an arrow storm.  Its __FILE__
// strings name ArrowStormUpdate.cpp, lines 217 and 218.  The only caller is
// BfmeOwnBZ::bfmeRunBZ (BfmeConv1762.cpp, through ILT 0x00039257), whose class
// name is kept here.
//
// The weapon is fired at the current target until that target has had its share
// of arrows; then the next living target comes off the list.  With no target
// left it is fired at a random point around the storm's centre, if the module
// allows that.  Returns true once the storm is spent.
//
// Control flow follows the BFME 2 counterpart (0x0049083C there,
// GameLogic/Object/Update/ArrowStormFire.cpp in open-bfme-2).  Offsets and the
// order of the reads are BFME 1 retail's.

#define _STLP_USE_STATIC_LIB 1
#define _STLP_NO_EXCEPTIONS 1
// stlport
#include <hash_map>
#include <list>

class AsciiString;
#include "StringInline.h"
#include "../../../../../Libraries/Include/Lib/Coord3D.h"

typedef int ObjectID;

class Object
{
public:
	unsigned char m_unreconstructed000[0x344];
	unsigned char m_status;		// +0x344, bit 0 rules the object out as a target
};

class WeaponTemplate;

class WeaponStore
{
public:
	const WeaponTemplate *findWeaponTemplate(AsciiString name) const;
	void createAndFireTempWeapon(const WeaponTemplate *wt, const Object *source, const Coord3D *pos);
	void createAndFireTempWeapon(const WeaponTemplate *wt, const Object *source, Object *target);
};

extern WeaponStore *TheWeaponStore;

typedef _STL::hash_map<ObjectID, Object *, _STL::hash<ObjectID>,
	_STL::equal_to<ObjectID> > ObjectPtrHash;

class GameLogic
{
public:
	Object *findObjectByID(ObjectID id);

	// Retail calls the lookup out of line for the current target and expands it
	// in the loop below, so the expanded copy has its own name here.
	__forceinline Object *findObjectByIDInline(ObjectID id)
	{
		if (id == 0)
			return 0;

		ObjectPtrHash::iterator it = m_objHash.find(id);
		if (it == m_objHash.end())
			return 0;

		return (*it).second;
	}

private:
	unsigned char m_unreconstructed00[0xb0];
	ObjectPtrHash m_objHash;
};

extern "C" GameLogic *__identifier("?TheGameLogic@@3PAVGameLogic@@A");
#define TheBfmeGameLogic __identifier("?TheGameLogic@@3PAVGameLogic@@A")

class TerrainLogic
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0c();
	virtual void slot10();
	virtual void slot14();
	virtual float getGroundHeight(float x, float y, Coord3D *normal);
};

extern TerrainLogic *TheTerrainLogic;

float GetGameLogicRandomValueReal(float low, float high, char *file, int line);

struct ArrowStormModuleData
{
	unsigned char m_unreconstructed000[0x254];
	AsciiString m_weaponName;	// +0x254
	float m_targetRadius;		// +0x258
	int m_shotsPerTarget;		// +0x25c
	int m_shotsPerBurst;		// +0x260
	int m_maxShots;			// +0x264
	bool m_canShootEmptyGround;	// +0x268
};

class BfmeOwnBZ
{
public:
	char bfmeStepBZ();

private:
	unsigned char m_unreconstructed00[4];
	const ArrowStormModuleData *m_moduleData;	// +0x04
	Object *m_object;				// +0x08
	unsigned char m_unreconstructed0c[0xb0 - 0xc];
	Coord3D m_targetPosition;			// +0xb0
	unsigned char m_unreconstructedBC[0xe8 - 0xbc];
	_STL::list<ObjectID> m_targets;			// +0xe8
	ObjectID m_currentTarget;			// +0xec
	int m_shotsAtCurrentTarget;			// +0xf0
	int m_shotsFired;				// +0xf4
};

char BfmeOwnBZ::bfmeStepBZ()
{
	Object *source = m_object;
	const ArrowStormModuleData *data = m_moduleData;

	if (m_shotsAtCurrentTarget >= data->m_shotsPerTarget)
	{
		m_currentTarget = 0;
		m_shotsAtCurrentTarget = 0;
	}

	Object *target = 0;
	if (m_currentTarget)
		target = TheBfmeGameLogic->findObjectByID(m_currentTarget);

	while (!target && !m_targets.empty())
	{
		m_currentTarget = m_targets.front();
		m_shotsAtCurrentTarget = 0;
		m_targets.pop_front();
		target = TheBfmeGameLogic->findObjectByIDInline(m_currentTarget);
		if (target && (target->m_status & 1))
			target = 0;
	}

	const WeaponTemplate *weapon = TheWeaponStore->findWeaponTemplate(data->m_weaponName);
	if (!target)
	{
		if (data->m_canShootEmptyGround)
		{
			Coord3D pos;
			pos.x = GetGameLogicRandomValueReal(
				m_targetPosition.x - data->m_targetRadius,
				m_targetPosition.x + data->m_targetRadius,
				"F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\Object\\Update\\ArrowStormUpdate.cpp", 217);
			pos.y = GetGameLogicRandomValueReal(
				m_targetPosition.y - data->m_targetRadius,
				m_targetPosition.y + data->m_targetRadius,
				"F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\Object\\Update\\ArrowStormUpdate.cpp", 218);
			pos.z = TheTerrainLogic->getGroundHeight(pos.x, pos.y, 0);
			TheWeaponStore->createAndFireTempWeapon(weapon, source, &pos);
		}
		else
			return true;
	}
	else
	{
		TheWeaponStore->createAndFireTempWeapon(weapon, source, target);
		++m_shotsAtCurrentTarget;
	}

	++m_shotsFired;
	return m_shotsFired >= data->m_maxShots;
}

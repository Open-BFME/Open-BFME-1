// ?select@SelectProjectile00373090@@QAEPAVObject@@PAXPBUCoord3D@@H@Z
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib 
// stlport
//
// Retail 0x00373090, 317 bytes (RET 0xC at +0x13A, INT3 from +0x13D).
//
// Owner: ILT 0x0002D015 jumps here. The matched caller
// Rva002FE590ScriptActions::apply (Rva002FE590CastleBuild.cpp) calls it with
// ecx = the module Object::findModule returns for nameToKey("CastleBehavior"),
// then the template, a Coord3D pointer and a mode, and reads EAX as Object*.
// Nothing names the method. It keeps the established bank names
// (SelectProjectile00373090::select, Range00373090), which name_regression
// requires; they are not proven, and SelectProjectile00373090 is a view of
// the CastleBehavior members. Renaming is left to the naming tools.
//
// It picks the ObjectID vector at +0xB8, or the one at +0xDC when the dword at
// +0xCC of the template has its sign bit set (as CastleBehaviorRva00372FA0.cpp
// does), skips members that are gone, whose final template has bit 0x200000 at
// +0xD8, or whose ProjectileUpdateInterface is missing or answers true at slot
// 3 (the tests Rva00372E40.cpp makes), and keeps the ID of the member nearest
// to (mode 0, bound 9999999) or farthest from (mode 1, bound 0) the position
// by the squared XY distance. Any other mode returns null. The kept ID goes to
// Rva00372E40 with the word at +0xA0, and its result is returned.
//
// Shape ported from Open-BFME-2 e2e99959950e CastleBehavior::rva0039815B
// (Code/GameEngine/Source/GameLogic/Object/Behavior/CastleBehaviorNearestTemplate.cpp,
// BFME 2 retail 0x0039815B); the offsets, bit tests and callees are BFME 1's,
// read from retail. Includes and flags follow Rva00372E40.cpp, which makes the
// same member tests.
//
// Callees (tools/callees.py): GameLogic::findObjectByID via ILT 0x0001F253,
// Overridable::getFinalOverride via ILT 0x000022BB,
// Object::getProjectileUpdateInterface via ILT 0x0000DE9F, Rva00372E40 via
// ILT 0x000386FE.

#include "../../../../Include/Common/ScalarTypes.h"

#define __PLACEMENT_VEC_NEW_INLINE
#define BFME_GAMELOGIC_LOOKUP_VISIBLE 1
#include "../../../Common/Thing/GameLogicObjectLookup.h"
extern GameLogic *TheGameLogic;

#include "Common/GameMemory.h"
#include "Common/Overridable.h"
#include "Common/Override.h"
#include "../../../../Include/Common/NameKeyType.h"
class Module;
class Player;

class ProjectileUpdateInterface;
class ThingTemplate : public Overridable {
public:
 unsigned char m_pad0C[0xCC];
 unsigned int m_kindOf0xd8;
};
#define OBJECT_TU_MEMBERS public: ProjectileUpdateInterface *getProjectileUpdateInterface() const;
#include "../object.h"

// The two virtual slots Rva00372E40.cpp witnesses; this body reads slot 3.
class ProjectileUpdateInterfaceView
{
public:
	virtual void _pad00();
	virtual void _pad01();
	virtual void _pad02();
	virtual Bool queryStatus();
};

int Rva00372E40(void *unused, int id, const void *cArg, bool flag);

// The CastleBehavior ObjectID vectors, read as begin/end/capacity words.
struct Range00373090
{
	const ObjectID *begin() const { return m_begin; }
	const ObjectID *end() const { return m_end; }
	ObjectID *m_begin;
	ObjectID *m_end;
	ObjectID *m_capacity;
};

// The CastleBehavior members this body reads (layout as in
// CastleBehaviorRva00372FA0.cpp).
class SelectProjectile00373090
{
public:
	Object *select(void *thingTemplate, const Coord3D *pos, int mode);

private:
	unsigned char m_unmodelled00[0xA0];
	ObjectID m_objectID;
	unsigned char m_unmodelledA4[0xB8 - 0xA4];
	Range00373090 m_objectIDsB8;
	unsigned char m_unmodelledC4[0xDC - 0xC4];
	Range00373090 m_objectIDsDC;
};

Object *SelectProjectile00373090::select(void *thingTemplate, const Coord3D *pos, int mode)
{
	if (thingTemplate == 0)
		return 0;
	float best;
	switch (mode)
	{
	case 0: best = 9999999.0f; break;
	case 1: best = 0.0f; break;
	default: return 0;
	}
	ObjectID bestID = (ObjectID)0;
	const Range00373090 *ids = &m_objectIDsB8;
	if ((*(const unsigned int *)((const char *)thingTemplate + 0xCC) & 0x80000000u) != 0)
		ids = &m_objectIDsDC;
	for (const ObjectID *it = ids->begin(); it != ids->end(); ++it)
	{
		Object *obj = (Object *)TheGameLogic->findObjectByID(*it);
		if (obj == 0)
			continue;
		const ThingTemplate *finalTemplate = OVERRIDE<ThingTemplate>(obj->m_template);
		if (finalTemplate->m_kindOf0xd8 & 0x00200000)
			continue;
		ProjectileUpdateInterfaceView *state =
			(ProjectileUpdateInterfaceView *)obj->getProjectileUpdateInterface();
		if (state == 0 || state->queryStatus())
			continue;
		float dx = obj->m_cachedPos[0] - pos->x;
		float dy = obj->m_cachedPos[1] - pos->y;
		float dist = dx * dx + dy * dy;
		switch (mode)
		{
		case 0: if (best >= dist) { bestID = obj->m_id; best = dist; } break;
		case 1: if (best <= dist) { bestID = obj->m_id; best = dist; } break;
		}
	}
	return (Object *)Rva00372E40((void *)m_objectID, bestID, thingTemplate, false);
}

// ?IsEndPortalAboveWall@DynamicPortalBehaviour@@QBE_NPAVCoord3D@@@Z
// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWMath /Igame/GameEngine/Source/GameLogic/Object
// stlport
//
// DynamicPortalBehaviour::IsEndPortalAboveWall -- retail 0x001F9180, 342 bytes, ret 4.
//
// Identity: both callers fetch the module through 0x001F8AB0, which scans for the
// DynamicPortalBehaviour name key, and retail's thunk table confirms this exact name.
// The name comes from the Open BFME 2 donor DynamicPortalBehaviour.cpp (e2e99959950e),
// whose body also gives the statement order. BFME 1 offsets: bone count +0x70, bone
// prefix +0xA4, waypoint vector +0xA8 (the WayPoint parser at 0x001FA0B0 fills it with
// eight-byte elements) and the selected waypoint +0xC8.

#include <vector>
#include <string.h>
#include "ascii_string.h"
#include "../../../../../Libraries/Source/math/MathCoord3D.h"

#include "../../../../Include/Common/ScalarTypes.h"

#define TRUE true
#define FALSE false

inline Coord3D::Coord3D() {}
inline Coord3D::~Coord3D() {}
inline Coord3D::Coord3D(const Coord3D &that) { x = that.x; y = that.y; z = that.z; }
inline Coord3D &Coord3D::operator=(const Coord3D &that) { memcpy(this, &that, sizeof(Coord3D)); return *this; }

#define BFME_HAVE_COORD3D
class Matrix3D;

#define OBJECT_TU_MEMBERS \
    Int getMultiLogicalBonePosition(const char *boneNamePrefix, Int maxBones, Coord3D *positions, Matrix3D *transforms, Bool convertToWorld, Int extra) const; \
    const Coord3D *getPosition() const { return &m_cachedPos; }
#include "object.h"
#undef OBJECT_TU_MEMBERS

class Pathfinder
{
public:
	Bool bfmeGroundCellThreshold(const Coord3D *position, Bool flag);
};

class AI
{
public:
	Pathfinder *pathfinder() { return m_pathfinder; }

private:
	char m_pad00[0x0c];
	Pathfinder *m_pathfinder;
};

extern AI *TheAI;

// One WayPoint of the module data: bone index and waypoint kind. The spelled-out
// copy constructor is what makes the compiler keep retail's index-then-base loads.
struct DynamicPortalWaypoint
{
	Int m_boneIndex;
	Int m_kind;

	__forceinline DynamicPortalWaypoint(const DynamicPortalWaypoint &that) : m_boneIndex(that.m_boneIndex), m_kind(that.m_kind) {}
};

class DynamicPortalBehaviourModuleData
{
public:
	char m_pad00[0x70];
	Int m_numBones;									// +0x70
	char m_pad74[0x30];
	AsciiString m_bonePrefix;						// +0xA4
	_STL::vector<DynamicPortalWaypoint> m_waypoints;	// +0xA8
	char m_padB4[0x14];
	Int m_aboveWallWaypoint;						// +0xC8
};

class DynamicPortalBehaviour
{
public:
	Bool IsEndPortalAboveWall(Coord3D *position) const;

	const DynamicPortalBehaviourModuleData *getModuleData() const { return m_moduleData; }
	const Object *getObject() const { return m_object; }

private:
	void *m_vtable;
	const DynamicPortalBehaviourModuleData *m_moduleData;
	Object *m_object;
};

// Whether the portal end is on a wall. Reports the world position of the selected
// waypoint's bone, or of the object itself when no waypoint is selected.
Bool DynamicPortalBehaviour::IsEndPortalAboveWall(Coord3D *position) const
{
	const DynamicPortalBehaviourModuleData *data = getModuleData();
	Int index = data->m_aboveWallWaypoint;

	if (index < 0)
	{
		if (position)
			*position = *getObject()->getPosition();
		return TRUE;
	}
	if (index >= (Int)data->m_waypoints.size())
	{
		if (position)
			*position = *getObject()->getPosition();
		return TRUE;
	}

	Coord3D bones[16];
	const Object *obj = getObject();
	obj->getMultiLogicalBonePosition(data->m_bonePrefix.str(), data->m_numBones, bones, NULL, TRUE, 0);

	const DynamicPortalWaypoint &waypoint = data->m_waypoints[data->m_aboveWallWaypoint];
	Coord3D selected(bones[waypoint.m_boneIndex]);
	if (position)
		*position = selected;

	return TheAI->pathfinder()->bfmeGroundCellThreshold(&selected, FALSE);
}

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:?getMultiLogicalBonePosition@Object@@QBEHPBDHPAVCoord3D@@PAVMatrix3D@@_NH@Z=?getMultiLogicalBonePosition@Object@@QBEHPBDHPAUCoord3D@@PAVMatrix3D@@_NH@Z")

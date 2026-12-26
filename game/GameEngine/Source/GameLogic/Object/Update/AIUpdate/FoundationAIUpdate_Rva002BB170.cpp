// ?rva002BB170@FoundationAIUpdate@@QAE_NPBVThingTemplate@@PBUCoord3D@@MPAVPlayer@@@Z
// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/GameEngine/Source /Igame/GameEngine/Include /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug
// stlport
//
// FoundationAIUpdate, retail 0x002BB170 (1261 bytes, ret 0x10): clears the
// ground for a building placed on a foundation.
//
// Identity: the three GetGameLogicRandomValueReal calls pass the literal
// "F:\bfme\Code\gameengine\Source\GameLogic\Object\Update\AIUpdate\
// FoundationAIUpdate.cpp" (lines 637, 641 and 649); the body calls the
// FoundationAIUpdate member at 0x002BA9C0 with its own this and reads the
// module's object at this+0x08. The real member name is unproven, so the
// row keeps the address (BFME 2's twin is the unconverted 1180-byte
// rva00455C98 in its FoundationAIUpdate.cpp, same four arguments).
//
// The algorithm is BuildAssistant::moveObjectsForConstruction (0x001012B0)
// with BFME's foundation changes, all read from the retail body:
//  * a GEOMETRY_BOX 50-high GeometryInfo from the template's box radii times
//    1.5, one PartitionFilterWouldCollide on its bounding sphere times 1.5;
//  * a contained object stands in for its container;
//  * skip INERT, BASE_FOUNDATION, WALK_ON_TOP_OF_WALL and MOVE_ONLY templates,
//    ALWAYS_SELECTABLE objects and the module's removable objects;
//  * two candidate destinations, the nearer one wins: two random directions
//    for an ordinary building; for a wall piece (template WALK_ON_TOP_OF_WALL)
//    either side of the wall, along the line to the foundation's own object
//    (kind 119) or along the object's facing.

#define _STLP_NO_EXCEPTIONS 1
#define __PLACEMENT_VEC_NEW_INLINE
#include <vector>
#include "vector3.h"

#include "Common/ScalarTypes.h"

#define NULL 0

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/GameCommon.h
struct Coord3DBase
{
	Real x;
	Real y;
	Real z;
};

// class-gate: allow Coord3D the retail copies here are the member-wise ones of a user copy constructor; the canonical plain struct compiles to different bytes
// A struct, as the matched Thing::getUnitDirectionVector3D (0x00132970) requires.
struct Coord3D : public Coord3DBase
{
	Coord3D() {}
	Coord3D(const Coord3D &v) { x = v.x; y = v.y; z = v.z; }
	Coord3D &Sub(const Coord3DBase &that);
};

// The member at 0x000C3D40 is ledgered with a class-keyed Coord3D, while
// getUnitDirectionVector3D needs the struct key, so it is called by its thunk.
extern void j_000179ef(void);
inline Coord3D &Coord3D::Sub(const Coord3DBase &that)
{
	union
	{
		void (*raw)(void);
		Coord3D &(Coord3D::*member)(const Coord3DBase &);
	} call;
	call.raw = j_000179ef;
	return (this->*call.member)(that);
}
#define BFME_HAVE_COORD3D

#include "Common/Enums/KindOfType.h"

class Team;

#define THING_TU_MEMBERS \
	Bool isKindOf(KindOfType t) const; \
	void getUnitDirectionVector3D(Coord3D &dir) const; \
	const ThingTemplate *getTemplate() const; \
	const Coord3D *getPosition() const { return &m_cachedPos; }
#define OBJECT_TU_MEMBERS \
	Team *getTeam() const { return m_team; }
#include "GameLogic/Object/object.h"

#include "GameLogic/command_source_type.h"

extern Real GetGameLogicRandomValueReal(Real lo, Real hi, char *file, int line);

#include "Common/Enums/GeometryType.h"

// BFME's 0x5C-byte GeometryInfo (see GeometryInfoConstructor.cpp).
class GeometryInfo
{
public:
	GeometryInfo(GeometryType type, Bool isSmall, Real height,
		Real majorRadius, Real minorRadius);
	virtual ~GeometryInfo();								///< 0x000FFCA0

	Real getRadiusAt10() const { return m_radius10; }
	Real getBoundingSphereRadius() const { return m_boundingSphereRadius; }

private:
	Bool m_isSmall;
	UnsignedInt m_word08;
	UnsignedInt m_word0c;
	Real m_radius10;
	Real m_boundingSphereRadius;
	UnsignedByte m_unmodelled18[0x44];
};

// The box radii of a template's geometry (BfmeGeometryInfo_boxRadii.cpp).
class BfmeGeometryInfo
{
public:
	Real boxMajorRadius() const;							///< 0x0087DC20
	Real boxMinorRadius() const;							///< 0x0087DC30
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Overridable.h
class Overridable
{
public:
	const Overridable *getFinalOverride() const;

	void *_vptr;
	Overridable *m_nextOverride;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/ThingTemplate.h
class ThingTemplate : public Overridable
{
public:
	const BfmeGeometryInfo &getBoxGeometry() const
	{
		return *(const BfmeGeometryInfo *)m_geometryInfo;
	}
	Bool isKindOf(KindOfType t) const;					///< 0x000A2CB0
	Bool testKindOf(KindOfType t) const
	{
		return (m_kindof[(UnsignedInt)t >> 5] & (1 << ((UnsignedInt)t & 31))) != 0;
	}

private:
	UnsignedByte m_unmodelled08[0x58];
	UnsignedByte m_geometryInfo[0x5c];					///< +0x60
	UnsignedByte m_unmodelledBC[0x0c];
	UnsignedInt m_kindof[6];							///< +0xC8
};

inline const ThingTemplate *Thing::getTemplate() const
{
	const ThingTemplate *tmpl = m_template;
	if (tmpl == 0)
		return 0;
	if (tmpl->m_nextOverride)
		tmpl = (const ThingTemplate *)tmpl->m_nextOverride->getFinalOverride();
	return tmpl;
}

#include "Common/Enums/Relationship.h"

class Player
{
public:
	Relationship getRelationship(const Team *that) const;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/AI.h
// BFME places AICommandInterface's vptr at AIUpdateInterface +0x20.
class AICommandParms;

class AICommandInterface
{
public:
	virtual void aiDoCommand(const AICommandParms *parms) = 0;
	void aiBfmeCommand54(const Coord3D *pos, CommandSourceType cmdSource);	///< 0x000FFB80
};

class UpdateModule
{
public:
	virtual ~UpdateModule();

private:
	UnsignedByte m_unmodelled04[0x1c];
};

class AIUpdateInterface : public UpdateModule, public AICommandInterface
{
public:
	Bool isMoving() const;					///< 0x00278830
};

// 2D distance squared from an object's position (Rva000CBA20DistSq.cpp).
class Rva000CBA20Point;
class Rva000CBA20
{
public:
	float distSq(const Rva000CBA20Point *p);			///< 0x000CBA20
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/PartitionManager.h
class Object;
class PartitionFilter
{
public:
	PartitionFilter() : m_next(0) {}
	virtual ~PartitionFilter() {}
	virtual bool Allow(const Object &object) const = 0;
	virtual unsigned int AllowPlayer() const;

	PartitionFilter *m_next;
};

// vtable 0x010860A0; the Zero Hour members, as in clearRemovableForConstruction.
class PartitionFilterWouldCollide : public PartitionFilter
{
public:
	PartitionFilterWouldCollide(const Coord3D &pos, const GeometryInfo &geom,
		Real angle, Bool desired)
		: m_position(pos), m_geom(geom), m_angle(angle), m_desired(desired)
	{
	}
	virtual bool Allow(const Object &) const;

	Coord3D m_position;
	const GeometryInfo &m_geom;
	Real m_angle;
	Bool m_desired;
};

// The owning query result: a pointer to the refcounted iterator payload.
struct SimpleObjectIteratorClump
{
	Object *m_object;
	Int m_distanceBits;
};

struct SimpleObjectIterator
{
	_STL::vector<SimpleObjectIteratorClump> m_entries;
	SimpleObjectIteratorClump *m_cursor;
	Int m_refCount;
};

struct BfmeWideResult
{
	SimpleObjectIterator *m_mpo;
	BfmeWideResult();
	BfmeWideResult(const BfmeWideResult &that);
	~BfmeWideResult()
	{
		if (--m_mpo->m_refCount == 0)
			delete m_mpo;
	}

	Object *next() const
	{
		if (m_mpo->m_cursor == m_mpo->m_entries.end())
			return NULL;
		return (m_mpo->m_cursor++)->m_object;
	}
};

#include "Common/Enums/DistanceCalculationType.h"

// The 0x009F2960 range query, spelled as in clearRemovableForConstruction.
class BfmeWideForwardC
{
private:
	UnsignedByte m_pad[0x0c];
	void *m_source;

public:
	BfmeWideResult bfmeForwardWideC(Int a, Real b, Int c, Int d, Int e);
};

class PartitionManager;
extern PartitionManager *ThePartitionManager;

class ModuleData;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Module.h
class FoundationAIUpdate
{
public:
	Object *getObject() const { return m_object; }

	Bool isRemovableForConstruction(Object *obj);
	Bool rva002BB170(const ThingTemplate *whatToBuild, const Coord3D *pos,
		Real angle, Player *playerToBuild);

private:
	void *_vptr;
	const ModuleData *m_moduleData;
	Object *m_object;									///< +0x08
};

// ?isRemovableForConstruction@FoundationAIUpdate@@QAE_NPAVObject@@@Z absent-from-retail
// Always inlined: the call to 0x002BA9C0 through its ILT thunk.
extern void j_0000bb9f(void);
inline Bool FoundationAIUpdate::isRemovableForConstruction(Object *obj)
{
	union
	{
		void (*raw)(void);
		Bool (FoundationAIUpdate::*member)(Object *);
	} call;
	call.raw = j_0000bb9f;
	return (this->*call.member)(obj);
}

#define PI 3.14159265359f
#define FOUNDATION_AI_UPDATE_FILE \
	"F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\Object\\Update\\AIUpdate\\FoundationAIUpdate.cpp"

// ?rva002BB170@FoundationAIUpdate@@QAE_NPBVThingTemplate@@PBUCoord3D@@MPAVPlayer@@@Z
Bool FoundationAIUpdate::rva002BB170(const ThingTemplate *whatToBuild,
	const Coord3D *pos, Real angle, Player *playerToBuild)
{
	const BfmeGeometryInfo &box = whatToBuild->getBoxGeometry();
	GeometryInfo gi(GEOMETRY_BOX, false, 50.0f,
		box.boxMajorRadius() * 1.5f, box.boxMinorRadius() * 1.5f);

	Real radius = gi.getRadiusAt10() * 1.5f;
	Bool anyUnmovables = false;
	const BfmeWideResult &iter =
		((BfmeWideForwardC *)ThePartitionManager)->bfmeForwardWideC(
			(Int)pos,
			gi.getBoundingSphereRadius() * 1.5f,
			FROM_BOUNDINGSPHERE_3D,
			(Int)&PartitionFilterWouldCollide(*pos, gi, angle, true),
			0);

	Object *them;
	while ((them = iter.next()) != NULL)
	{
		if (them->m_containedBy)
			them = them->m_containedBy;
		if (them == NULL)
			continue;

		if (them->getTemplate()->testKindOf(KINDOF_INERT))
			continue;
		if (them->getTemplate()->testKindOf(KINDOF_BASE_FOUNDATION))
			continue;
		if (them->getTemplate()->testKindOf(KINDOF_WALK_ON_TOP_OF_WALL))
			continue;
		if (them->getTemplate()->testKindOf(KINDOF_MOVE_ONLY))
			continue;
		if (them->isKindOf(KINDOF_ALWAYS_SELECTABLE))
			continue;
		if (isRemovableForConstruction(them))
			continue;

		Relationship rel = playerToBuild->getRelationship(them->getTeam());
		if (rel == NEUTRAL || rel == ALLIES)
		{
			AIUpdateInterface *ai = them->m_ai;
			if (ai)
			{
				Real variedRadius = GetGameLogicRandomValueReal(0.5f, 1.5f,
					FOUNDATION_AI_UPDATE_FILE, 637) * radius;

				Coord3D destA;
				Coord3D destB;
				if (!whatToBuild->isKindOf(KINDOF_WALK_ON_TOP_OF_WALL))
				{
					Real dir = GetGameLogicRandomValueReal(-PI, PI,
						FOUNDATION_AI_UPDATE_FILE, 641);
					Vector3 vec(variedRadius, 0, 0);
					vec.Rotate_Z(dir);

					destA.x = pos->x + vec.X;
					destA.y = pos->y + vec.Y;
					destA.z = pos->z;

					dir = GetGameLogicRandomValueReal(-PI, PI,
						FOUNDATION_AI_UPDATE_FILE, 649);
					vec.Rotate_Z(dir);

					destB.x = pos->x + vec.X;
					destB.y = pos->y + vec.Y;
					destB.z = pos->z;
				}
				else
				{
					Coord3D offset;
					Object *me = getObject();
					if (me->isKindOf((KindOfType)119))
					{
						// Retail steps the object register to its position before the copy.
						me = (Object *)me->getPosition();
						_ReadWriteBarrier();
						offset = *(const Coord3D *)me;
						offset.Sub(*pos);
						offset.x *= 0.5f;
						offset.y *= 0.5f;
						offset.z *= 0.5f;
					}
					else
					{
						them->getUnitDirectionVector3D(offset);
						Real scale = variedRadius + radius;
						offset.x *= scale;
						offset.y *= scale;
						offset.z *= scale;
					}

					destA.x = pos->x + offset.x;
					destA.y = pos->y + offset.y;
					destA.z = pos->z + offset.z;

					destB.x = pos->x - offset.x;
					destB.y = pos->y - offset.y;
					destB.z = pos->z - offset.z;
				}

				Coord3D destPos;
				Real distA = (Real)(((Rva000CBA20 *)them)->distSq((const Rva000CBA20Point *)&destA));
				Real distB = (Real)(((Rva000CBA20 *)them)->distSq((const Rva000CBA20Point *)&destB));
				if (distA < distB)
					destPos = destA;
				else
					destPos = destB;

				if (ai->isMoving())
					continue;
				ai->aiBfmeCommand54(&destPos, CMD_FROM_AI);
			}
			else
			{
				anyUnmovables = true;
			}
		}
		else
		{
			anyUnmovables = true;
		}
	}

	return !anyUnmovables;
}

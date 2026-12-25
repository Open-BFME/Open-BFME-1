// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS
// stlport
//
// ?rva002666A0@SiegeDeploySpecialPower@@QAE?AVCoord3D@@PAVObject@@PAV2@PA_N@Z
// Retail 0x002666A0..0x00266975 (725 bytes, ret 0x10).
//
// The point a siege weapon drives to before it docks with target. If target has
// a SiegeDockingBehavior with a free dock for this object, *docked is set, the
// dock's own point goes to *dockPosition and its approach point is the start.
// A start point more than one unit from the target is then bent around
// obstacles and pushed outwards, up to ten steps, while it lies on a wall.
//
// The structure is that of the matched Open-BFME-2 body
// SiegeDeploySpecialPowerComputeApproachPoint.cpp. BFME 1 has no approach
// distance at the end. Retail's thunk table contradicts the BFME 2 name with
// this signature, so the name is address-derived. Callers: update 0x00266F40
// and rva002672B0.
//
// class-gate: allow Coord3D the callees 0x003E3B20 and 0x003D8BC0 are keyed on class Coord3D; inline copies and arithmetic decide the x87 order here
#include <bitset>

typedef int Int;
typedef float Real;
typedef bool Bool;

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

enum NameKeyType { NAMEKEY_INVALID = 0 };
enum ObjectID { INVALID_ID = 0 };

class NameKeyGenerator
{
public:
	NameKeyType nameToKey(const char *name);
};
extern NameKeyGenerator *TheNameKeyGenerator;

// This unit's Coord3D view emits an inline normalize that differs from
// retail's 0x000FB930; rename it so only retail-equal copies carry the
// name in the link. The calls in this file are unchanged.
#define normalize normalize_LocalView
class Coord3D
{
public:
	Real x;
	Real y;
	Real z;

	Coord3D() {}
	Coord3D(const Coord3D &other) : x(other.x), y(other.y), z(other.z) {}
	void add(const Coord3D *other) { x += other->x; y += other->y; z += other->z; }
	void sub(const Coord3D *other) { x -= other->x; y -= other->y; z -= other->z; }
	void scale(Real factor) { x *= factor; y *= factor; z *= factor; }
	Real lengthSqr() const { return x * x + y * y + z * z; }
	void normalize() { scale(1.0f / (Real)sqrt(lengthSqr())); }
};

template <int NUMBITS>
class BitFlags
{
public:
	enum BogusInitType { kInit = 0 };
	BitFlags(BogusInitType, Int bit) { m_bits.set(bit); }

private:
	_STL::bitset<NUMBITS> m_bits;
};

enum { OBJECT_STATUS_63 = 63 };

class Module;

class Object
{
	friend class SiegeDeploySpecialPower;

public:
	const Coord3D *getPosition() const { return &m_position; }
	ObjectID getID() const { return m_id; }
	void setStatus(const BitFlags<86> &status, Bool set);
	void setStatusBit(Int bit, Bool set);

protected:
	Module *findModule(NameKeyType key) const;

private:
	char m_unknown00[0x38];
	Coord3D m_position; // +0x38
	char m_unknown44[0x30];
	ObjectID m_id; // +0x74
};

// SiegeDockingBehavior's interface at +0x20.
class SiegeDockingInterface
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual Int getDockIndex(ObjectID id); // 0x00206B40, negative without a dock
};

class SiegeDockingBehavior
{
public:
	SiegeDockingInterface *getInterface() { return &m_interface; }

private:
	char m_unknown00[0x20];
	SiegeDockingInterface m_interface; // +0x20
};

// Dock point lookups, by the names of their rows: 0x002060B0 returns the
// approach point of a dock and 0x00206100 the dock itself.
class Rva002060B0Triple
{
public:
	Rva002060B0Triple(const Rva002060B0Triple &other) : a(other.a), b(other.b), c(other.c) {}
	Int a, b, c;
};
class Rva002060B0Owner
{
public:
	Rva002060B0Triple copyAt(Int index);
};
class Rva00206100Point
{
public:
	Rva00206100Point(const Rva00206100Point &other) : a(other.a), b(other.b), c(other.c) {}
	Int a, b, c;
};
class Rva00206100Owner
{
public:
	Rva00206100Point point(Int index);
};

struct Object003E3B20;
class VectorAdjust003E3B20
{
public:
	void adjust(Object003E3B20 *object, Object003E3B20 *target, Coord3D *offset);
};

class Pathfinder
{
public:
	Bool bfmeGroundCellThreshold(const Coord3D *position, Bool requireClearType); // 0x003D8BC0
};

class AI
{
public:
	Pathfinder *pathfinder() const { return m_pathfinder; }

private:
	char m_unknown00[0x0c];
	Pathfinder *m_pathfinder; // +0x0C
};
extern AI *TheAI;

struct SiegeDeploySpecialPowerModuleData
{
	char m_unknown000[0x1da];
	Bool m_noAdjust; // +0x1DA
};

class SiegeDeploySpecialPower
{
public:
	Coord3D rva002666A0(Object *target, Coord3D *dockPosition, Bool *docked);
	Object *getObject() const { return m_object; }

private:
	void *m_vtable;
	const SiegeDeploySpecialPowerModuleData *m_moduleData; // +0x04
	Object *m_object;                                      // +0x08
};

Coord3D SiegeDeploySpecialPower::rva002666A0(Object *target, Coord3D *dockPosition, Bool *docked)
{
	Coord3D position = *target->getPosition();
	static NameKeyType key = TheNameKeyGenerator->nameToKey("SiegeDockingBehavior");
	SiegeDockingBehavior *dock = (SiegeDockingBehavior *)target->findModule(key);
	if (dock)
	{
		getObject()->setStatus(BitFlags<86>(BitFlags<86>::kInit, OBJECT_STATUS_63), false);
		Int index = dock->getInterface()->getDockIndex(getObject()->getID());
		if (index >= 0)
		{
			getObject()->setStatusBit(OBJECT_STATUS_63, true);
			position = (const Coord3D &)((Rva002060B0Owner *)dock)->copyAt(index);
			*dockPosition = (const Coord3D &)((Rva00206100Owner *)dock)->point(index);
			*docked = true;
		}
		else
		{
			*docked = false;
		}
	}

	if (*docked)
	{
		Coord3D offset = position;
		offset.sub(target->getPosition());
		if (offset.lengthSqr() > 1.0f)
		{
			offset.scale(0.1f);
			if (!m_moduleData->m_noAdjust)
			{
				((VectorAdjust003E3B20 *)TheAI->pathfinder())->adjust(
					(Object003E3B20 *)getObject(), (Object003E3B20 *)target, &offset);
				position = *target->getPosition();
				position.add(&offset);
			}
			offset.normalize();
			offset.scale(5.0f);
			for (Int i = 0; i < 10; ++i)
			{
				if (!TheAI->pathfinder()->bfmeGroundCellThreshold(&position, false))
					break;
				position.add(&offset);
			}
		}
	}
	return position;
}

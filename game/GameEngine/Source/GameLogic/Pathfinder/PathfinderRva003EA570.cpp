// ?isAttackViewBlockedByObstacle@Pathfinder@@QAE_NPBVObject@@ABUCoord3D@@0@Z
// cl: /DNDEBUG /MD /EHsc
//
// Retail body 0x003EA570 is the three-argument Pathfinder overload that
// Weapon::isGoalPosWithinAttackRange calls through ILT 0x000441C0. The matched
// Weapon body at 0x001E6930 and that ILT pin identify its name and arguments.
// This body checks cells along a path, wall range, and siege tower reach. The
// KindOf bit indexes come from the retail table at 0x012AA068.

#include "../../../Include/Common/ScalarTypes.h"




extern "C" double fabs(double);
#pragma intrinsic(fabs)

#include "../ScriptEngine/game_logic_dispatch.h"

#include "../../../Include/Common/Enums/KindOfType.h"







// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include/Lib/BaseType.h
struct Coord3D
{
	Real x;
	Real y;
	Real z;

	void set(const Coord3D *p)
	{
		x = p->x;
		y = p->y;
		z = p->z;
	}

	void sub(const Coord3D *p)
	{
		x -= p->x;
		y -= p->y;
		z -= p->z;
	}

	Real lengthSqr() const
	{
		return x * x + y * y + z * z;
	}
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Overridable.h
class Overridable
{
public:
	virtual ~Overridable();

	const Overridable *getFinalOverride() const
	{
		if (m_nextOverride)
			return m_nextOverride->getFinalOverride();
		return this;
	}

private:
	Overridable *m_nextOverride;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Override.h
template <class T>
class OVERRIDE
{
public:
	const T *operator*() const
	{
		if (!m_overridable)
			return 0;
		return (T *)m_overridable->getFinalOverride();
	}

	operator const T *() const
	{
		return operator*();
	}

private:
	const T *m_overridable;
};

class ThingTemplate : public Overridable
{
public:
	Bool isStructure() const { return (((unsigned char)m_kindof[0] & 0x80) != 0); }
	UnsignedInt isWalkOnTopOfWall() const { return (m_kindof[1] & 0x08000000) != 0; }
	UnsignedInt isSiegeTower() const { return (m_kindof[2] & 0x10000000) != 0; }
	UnsignedInt wallUpgradeFlags() const { return m_kindof[4]; }

private:
	unsigned char m_unreconstructed_08[0xC8 - 0x08];
	UnsignedInt m_kindof[6];
};

class Module;

class Thing
{
public:
	const ThingTemplate *getTemplate() const { return m_template; }
	const Coord3D *getPosition() const { return &m_cachedPos; }

protected:
	virtual ~Thing();

	OVERRIDE<ThingTemplate> m_template;
	char m_unreconstructed_008[0x38 - 0x08];
	Coord3D m_cachedPos;
};

extern "C" void __identifier("?rva001c2380Distance@Object@@QBEMPBUCoord3D@@PBV1@0@Z")() throw(...);
class Object : public Thing
{
public:
	UnsignedInt getID() const { return m_id; }
	Module *findModule(NameKeyType key) const;

	// Retail 0x001C2380 (ILT 0x0001D31D); its semantic name is not evidenced.
	__forceinline Real rva001C2380(const Coord3D *pos, const Object *other, const Coord3D *goalPos) const
	{
		union { void (*symbol)(); Real (Object::*member)(const Coord3D *, const Object *, const Coord3D *) const; } call;
		call.symbol = &__identifier("?rva001c2380Distance@Object@@QBEMPBUCoord3D@@PBV1@0@Z");
		return (this->*call.member)(pos, other, goalPos);
	}
	// Nothing defines this name; its pin is the five-byte ILT ?j_0001d31d@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.

	char m_unreconstructed_044[0x74 - 0x44];
	UnsignedInt m_id;
	char m_unreconstructed_078[0xbc - 0x78];
	Real m_unreconstructed_0BC;
};



extern NameKeyGenerator *TheNameKeyGenerator;

// ILT 0x0002FC7A records this helper's result as a MemoryPool pointer.
class MemoryPool;

// Retail 0x001F8E20 (ILT 0x00034A0E), the matched Rva001F8E20Owner row.
class Rva001F8E20Owner
{
public:
	void method(Coord3D *out);
};

extern "C" void __identifier("?rva001F8AB0@@YAPAVBehaviorModule@@PAVObject@@@Z")() throw(...);
static __forceinline MemoryPool * SiegeDeploySpecialPower_getPool(Object *object)
{
    typedef MemoryPool * (__cdecl *Function)(Object *);
    return reinterpret_cast<Function>(&__identifier("?rva001F8AB0@@YAPAVBehaviorModule@@PAVObject@@@Z"))(object);
}
// Nothing defines this spelling; its pin is the five-byte ILT ?j_0002fc7a@@YAXXZ,
// a matched gen-thunk to the body at 0x001F8AB0 the retail call reaches, so bind
// it there (docs/shape_levers.md, pinned-yet-unresolved).

class Rva00266340
{
public:
	bool is() const;
};

class Rva001F8DC0
{
public:
	float get() const;
};

extern "C" void __identifier("?rva003E49F0@Pathfinder@@QAEHPAVObject@@PAVCoord3D@@PAX@Z")() throw(...);
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/AIPathfind.h
class Pathfinder
{
public:
	__forceinline Int bfmeCheckAttackViewHelper(Object *object, Coord3D *pos, void *ids)
	{
		union { void (*symbol)(); Int (Pathfinder::*member)(Object *, Coord3D *, void *); } call;
		call.symbol = &__identifier("?rva003E49F0@Pathfinder@@QAEHPAVObject@@PAVCoord3D@@PAX@Z");
		return (this->*call.member)(object, pos, ids);
	}
	// Nothing defines this name; its pin is the five-byte ILT ?j_00005484@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	Int bfmeCheckAttackViewAltHelper(Object *object, Coord3D *pos, void *ids);
	// Retail 0x003E4DA0 (ILT 0x00037196).
	Bool rva003E4DA0(const Object *source, const Coord3D *goalPos);
	// Nothing defines this name; its pin is the five-byte ILT ?j_00037196@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?rva003E4DA0@Pathfinder@@QAE_NPBVObject@@PBUCoord3D@@@Z=?j_00037196@@YAXXZ")

	Bool isAttackViewBlockedByObstacle(const Object *source, const Coord3D &goalPos,
		const Object *target);
};

Bool Pathfinder::isAttackViewBlockedByObstacle(const Object *source, const Coord3D &goalPos,
	const Object *target)
{
	UnsignedInt ids[16];
	Int count = bfmeCheckAttackViewHelper(const_cast<Object *>(source),
		const_cast<Coord3D *>(&goalPos), ids);
	Int i;
	for (i = 0; i < count; ++i)
	{
		if (ids[i] == target->getID())
		{
			count = bfmeCheckAttackViewAltHelper(const_cast<Object *>(source),
				const_cast<Coord3D *>(&goalPos), ids);
			for (i = 0; i < count; ++i)
			{
				if (ids[i] == target->getID())
					return false;
			}
			return true;
		}
	}

	Coord3D delta;
	delta.set(source->getPosition());
	delta.sub(&goalPos);
	if (delta.lengthSqr() < 1.0f && !target->getTemplate()->isStructure())
	{
		count = bfmeCheckAttackViewAltHelper(const_cast<Object *>(target),
			const_cast<Coord3D *>(target->getPosition()), ids);
		for (i = 0; i < count; ++i)
		{
			if (ids[i] == source->getID())
				return true;
		}
	}

	if (target->getTemplate()->isWalkOnTopOfWall())
	{
		Real range = source->m_unreconstructed_0BC;
		if ((target->getTemplate()->wallUpgradeFlags() & 0x00200000))
			range = 0.0f;
		range += 20.0f;
		Real metric = target->rva001C2380(target->getPosition(), source, &goalPos);
		if (metric < range * range)
		{
			if ((target->getTemplate()->wallUpgradeFlags() & 0x00200000))
				return true;
			if (rva003E4DA0(source, &goalPos))
				return true;
		}
	}

	if (target->getTemplate()->isSiegeTower())
	{
		MemoryPool *tower = SiegeDeploySpecialPower_getPool(const_cast<Object *>(target));
		static NameKeyType key = TheNameKeyGenerator->nameToKey("SiegeDeploySpecialPower");
		Module *module = target->findModule(key);
		if (tower && module && ((const Rva00266340 *)module)->is())
		{
			Coord3D offset;
			((Rva001F8E20Owner *)tower)->method(&offset);
			offset.sub(&goalPos);
			if ((Real)fabs(offset.z) < 20.0f)
			{
				Real range = source->m_unreconstructed_0BC;
				Real reach = ((const Rva001F8DC0 *)tower)->get() + range;
				if ((Real)fabs(offset.x) < reach && (Real)fabs(offset.y) < reach)
					return true;
			}
		}
	}

	return false;
}

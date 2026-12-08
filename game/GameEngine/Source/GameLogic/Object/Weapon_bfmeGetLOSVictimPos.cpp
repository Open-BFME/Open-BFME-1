// cl: /DNDEBUG /MD /EHsc

class Object;
class WeaponTemplate;

struct Coord3D
{
	__forceinline Coord3D(WeaponTemplate *weaponTemplate, const Object *source,
		const Object *victim, int weaponSlot);

	float x, y, z;
};

class WeaponTemplate
{
public:
	Coord3D *j_00001c17(Coord3D *result, const Object *source,
		const Object *victim, int flags);
};

// This split and its callers expose the hidden buffer as a struct-keyed
// pointer. The retail ILT preserves ECX and every incoming stack slot.
extern "C" void __identifier("?adjustTargetPositionOnVictim@WeaponTemplate@@QBE?AVCoord3D@@PBVObject@@0_N@Z")();

__declspec(noinline) Coord3D *WeaponTemplate::j_00001c17(Coord3D *result,
	const Object *source, const Object *victim, int flags)
{
	typedef Coord3D *(WeaponTemplate::*Body)(Coord3D *, const Object *, const Object *, int);
	union { void (*raw)(); Body member; } call;
	call.raw = __identifier("?adjustTargetPositionOnVictim@WeaponTemplate@@QBE?AVCoord3D@@PBVObject@@0_N@Z");
	return (this->*call.member)(result, source, victim, flags);
}

Coord3D::Coord3D(WeaponTemplate *weaponTemplate, const Object *source,
	const Object *victim, int weaponSlot)
{
	weaponTemplate->j_00001c17(this, source, victim, weaponSlot);
}

class Weapon
{
public:
	Coord3D bfmeGetLOSVictimPos(const Object *source, const Object *victim,
		int weaponSlot) const;

private:
	void *m_vtable;
	WeaponTemplate *m_template;
};

Coord3D Weapon::bfmeGetLOSVictimPos(const Object *source, const Object *victim,
	int weaponSlot) const
{
	return Coord3D(m_template, source, victim, weaponSlot);
}

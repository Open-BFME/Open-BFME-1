// cl: /Igame/Libraries/Source/WWVegas/WWMath /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// By-value AsciiString getter, RVA 0x001E2640, 35 bytes: copies the string at
// this+0x80 into the caller's return slot through the out-of-line
// StringBase<char> copy constructor (0x00887B60) and returns it (ret 4).
// Its ?dup_ row used to borrow PeerDefs.cpp's
// GameSpyInfo::getCachedLocalPlayerStats, which copies a PSPlayerStats from
// the same offset instead. It sits among the WeaponTemplate bodies
// (0x001E2670 bfmeRangeBase, 0x001E2730 getAttackRange). Identity not
// recovered: the owner is named for the address.
#include "ascii_string.h"
#include "../../../../Libraries/Source/math/MathCoord3D.h"
#include "../../../Include/Common/ScalarTypes.h"
#include <string.h>

struct Rva001E2640AsciiView { struct Header { int ref; unsigned short length; unsigned short cap; } *m_data; };
static inline bool rva001E2640IsNotEmpty(const AsciiString &s) { const Rva001E2640AsciiView &v = (const Rva001E2640AsciiView &)s; return v.m_data && v.m_data->length != 0; }

inline Coord3D::Coord3D() {}
inline Coord3D::~Coord3D() {}
inline Coord3D::Coord3D(const Coord3D &other)
{
	x = other.x;
	y = other.y;
	z = other.z;
}

#include "../../../Include/Common/Enums/KindOfType.h"
#define BFME_HAVE_COORD3D
#define THING_TU_MEMBERS Bool isKindOf(KindOfType kind) const;
#define OBJECT_TU_MEMBERS Bool testStatus(Int status) const;
#include "object.h"
#undef OBJECT_TU_MEMBERS
#undef THING_TU_MEMBERS
#undef BFME_HAVE_COORD3D

// Object.cpp and Object_getWorldspaceBestContactPoint.cpp export the struct-keyed
// coordinate. This caller returns the class-keyed coordinate. Both have the
// retail x/y/z layout and the two queries take their coordinates by pointer.
extern "C" void __identifier("?getSingleLogicalBonePosition@Object@@QBE_NPBDPAUCoord3D@@PAVMatrix3D@@@Z")();
extern "C" void __identifier("?getWorldspaceBestContactPoint@Object@@QBE_NPAUCoord3D@@PBU2@PBDHH_N@Z")();

class GeometryInfo
{
public:
	float getZDeltaToCenterPosition() const;
};

class GlobalData
{
private:
	char m_padding[0x1274];

public:
	float m_bfmeAimHeight;
};

extern GlobalData *TheWritableGlobalData;
extern Int GetGameLogicRandomValue(Int minimum, Int maximum,
	char *format, Int value);

class Rva001E2640Owner
{
public:
	AsciiString rva001E2640() const;

private:
	char m_unknown00[0x80];
	AsciiString m_text;						// +0x80
};

// The caller uses the retail out-of-line copy at 0x001E2640.
AsciiString Rva001E2640Owner::rva001E2640() const
{
	return m_text;
}

class WeaponTemplate
{
public:
	Coord3D adjustTargetPositionOnVictim(const Object *source,
		const Object *victim, bool useContactPoint) const;
};

// ?adjustTargetPositionOnVictim@WeaponTemplate@@QBE?AVCoord3D@@PBVObject@@0_N@Z
Coord3D WeaponTemplate::adjustTargetPositionOnVictim(
	const Object *source, const Object *victim, bool useContactPoint) const
{
	Coord3D pos;
	pos.x = 0.0f;
	pos.y = 0.0f;
	pos.z = 0.0f;
	if (victim == 0)
	{
		return pos;
	}
	AsciiString preferredTargetBone =
		((const Rva001E2640Owner *)this)->rva001E2640();
	typedef bool (Object::*BoneQuery)(const char *, Coord3D *, Matrix3D *) const;
	union { void (*symbol)(); BoneQuery member; } bone;
	bone.symbol = __identifier("?getSingleLogicalBonePosition@Object@@QBE_NPBDPAUCoord3D@@PAVMatrix3D@@@Z");
	if (rva001E2640IsNotEmpty(preferredTargetBone) &&
		(victim->*bone.member)(preferredTargetBone.str(), &pos, 0))
	{
		return pos;
	}
	if (useContactPoint)
	{
		typedef bool (Object::*ContactQuery)(Coord3D *, const Coord3D *,
			const char *, int, int, bool) const;
		union { void (*symbol)(); ContactQuery member; } contact;
		contact.symbol = __identifier("?getWorldspaceBestContactPoint@Object@@QBE_NPAUCoord3D@@PBU2@PBDHH_N@Z");
		(victim->*contact.member)(&pos,
			&source->m_cachedPos, 0, 3,
			GetGameLogicRandomValue(0, 12345678,
				"F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\Object\\Weapon.cpp", 1581), false);
	}
	else
	{
		memcpy(&pos.x, &victim->m_cachedPos.x, 3 * sizeof(float));
		float zDelta = ((const GeometryInfo *)
			victim->m_geometryInfo)->getZDeltaToCenterPosition();

		if (victim->isKindOf(KINDOF_STRUCTURE) &&
			!source->isKindOf(KINDOF_MACHINE) &&
			!source->testStatus(0x54) && victim->testStatus(0x54))
		{
			if (TheWritableGlobalData->m_bfmeAimHeight < zDelta)
				pos.z = *(volatile float *)&TheWritableGlobalData->m_bfmeAimHeight + pos.z;
			else
				pos.z = zDelta + pos.z;
		}
		else
		{
			pos.z = *(volatile float *)&pos.z + zDelta;
		}
	}

	return pos;
}

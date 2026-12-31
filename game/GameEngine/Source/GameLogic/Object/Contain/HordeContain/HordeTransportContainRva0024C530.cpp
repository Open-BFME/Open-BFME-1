// ?rva0024C530@Rva0024C530Owner@@QAEXXZ
// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Include
// stlport
//
// BANKED NEAR MISS (not landed): retail 0x0024C530, 820 B, ledger row
// ?dup_0024c530@@YAXXZ (object-symbol ??1HordeTransportContain@@UAE@XZ, a name
// already refuted in re_attempts.log: the body writes no vptr and calls no base
// destructor). Probe: ours=820 retail=820, shape 1.000, 38 non-relocation bytes,
// every one a frame displacement (sub esp 0x6d4 here, 0x6cc in retail).
// Handoff: targets/game/reverse/attempt_support/0024c530-nested-rider-launch-frame-slots.md
//
// Identity (BFME 1): the only reference is ILT 0x0000A862, called once by the
// HordeTransportContain die callback 0x0024CEE0 with ecx = this - 0x28, i.e. on
// the HordeTransportContain object itself; no argument, plain ret.  The name
// stays address-derived.  Callees use the existing ledger and symbols.csv names
// (list copy 0x000385F5, list assignment 0x00049382, Vector4 ctor 0x00045561,
// OpenContain::getPassengerBoneName, Object::getMultiLogicalBonePosition /
// getSingleLogicalBonePosition, Thing::setPosition, GetGameLogicRandomValue,
// PhysicsBehavior::rva0029A6A0 (0x0000D81E), Object::notifyModelConditionChanged
// (0x0002191D), PhysicsBehavior::rva0029AC40 (0x0002A284), Object::kill
// (0x00014506)).  Shape of the nested walk from the matched sibling
// Rva0024C940ProcessNestedRiders.cpp (same slots 26 and 59 on the rider's
// contain).
//
// [BFME 2 donor] Open-BFME-2 e2e99959
// Code/GameEngine/Source/GameLogic/Object/Contain/HordeContain/HordeTransportContainRva00477BA2.cpp
// supplied the launch shape: the X column of the rider's transform with Z
// forced to 1, scaled by a random magnitude, copied memberwise into a Coord3D,
// around the model-condition bit set, then kill.  BFME 1 differs: the bone
// matrix is applied with setPosition(translation), not setTransformMatrix, and
// the random range is 5..10 at line 623.
#include <list>
#include "../../../../../../Libraries/Source/string/StringBase.h"
#include "ascii_string.h"
#include "Lib/Coord3D.h"

int GetGameLogicRandomValue(int lo, int hi, char *file, int line);

// WWMath Vector3 shape (vector3.h): body-assigning constructors and *=.
class Rva0024C530Vector3
{
public:
	float X, Y, Z;
	Rva0024C530Vector3(void) {}
	Rva0024C530Vector3(const Rva0024C530Vector3 &v) { X = v.X; Y = v.Y; Z = v.Z; }
	Rva0024C530Vector3(float x, float y, float z) { X = x; Y = y; Z = z; }
	Rva0024C530Vector3 &operator*=(float k) { X *= k; Y *= k; Z *= k; return *this; }
};

// Object model-condition words at +0x110; bit 120 is word 3 (+0x11C) mask
// 0x01000000.  This test/set spelling gives retail's mov eax,0x1000000 /
// test eax,ecx / or ecx,eax (open-coded masks and bitset<320> do not).
class Rva0024C530ConditionFlags
{
public:
	unsigned int test(unsigned int b) const { return m_words[b >> 5] & (1U << (b & 31)); }
	void set(unsigned int b) { m_words[b >> 5] |= 1U << (b & 31); }
	unsigned int m_words[10];
};

// Retail constructs the 32 matrices through ??_H with the out-of-line
// Vector4 default ctor (ILT 0x00045561), as SiegeDockingInitialize00206CB0.cpp.
class Vector4
{
public:
	Vector4();
	float X, Y, Z, W;
};

class Matrix3D
{
public:
	// WWMath matrix3d.h: Get_X_Vector by value (arguments evaluated right to
	// left: retail loads Row[1].X before Row[0].X) and Get_Translation through
	// an out pointer (retail reads X, Y, Z in order).
	Rva0024C530Vector3 Get_X_Vector(void) const { return Rva0024C530Vector3(Row[0].X, Row[1].X, Row[2].X); }
	void Get_Translation(Rva0024C530Vector3 *set) const { set->X = Row[0].W; set->Y = Row[1].W; set->Z = Row[2].W; }
	Vector4 Row[3];
};

enum DamageType { };
enum DeathType { };

class PhysicsBehavior
{
public:
	void rva0029A6A0(bool);
	void rva0029AC40(const Coord3D *force);
};

class Rva0024C530Result;

class Rva0024C530Contain
{
public:
#define S(n) virtual void slot##n();
	S(0) S(1) S(2) S(3) S(4) S(5) S(6) S(7) S(8) S(9)
	S(10) S(11) S(12) S(13) S(14) S(15) S(16) S(17) S(18) S(19)
	S(20) S(21) S(22) S(23) S(24) S(25)
#undef S
	virtual Rva0024C530Result *getResult(void);
};

class Thing
{
public:
	void setPosition(const Coord3D *pos);
	const Matrix3D *getTransformMatrix(void) const { return &m_transform; }
	void *m_vtbl;
	void *m_template;
	Matrix3D m_transform;
};

class Object : public Thing
{
public:
	int getMultiLogicalBonePosition(const char *boneNamePrefix, int maxBones,
		Coord3D *positions, Matrix3D *transforms, bool convertToWorld, int extra) const;
	bool getSingleLogicalBonePosition(const char *boneName, Coord3D *position,
		Matrix3D *transform) const;
	void notifyModelConditionChanged(void);
	void kill(DamageType damageType, DeathType deathType);

	char m_pad38[0x110 - 0x38];
	Rva0024C530ConditionFlags m_modelConditionFlags;
	char m_pad138[0x1fc - 0x138];
	Rva0024C530Contain *m_contain;
	char m_pad200[0x208 - 0x200];
	PhysicsBehavior *m_physics;
};

class Rva0024C530Result
{
public:
#define S(n) virtual void slot##n();
	S(0) S(1) S(2) S(3) S(4) S(5) S(6) S(7) S(8) S(9)
	S(10) S(11) S(12) S(13) S(14) S(15) S(16) S(17) S(18) S(19)
	S(20) S(21) S(22) S(23) S(24) S(25) S(26) S(27) S(28) S(29)
	S(30) S(31) S(32) S(33) S(34) S(35) S(36) S(37) S(38) S(39)
#undef S
	virtual void slot40(Object *object);
#define S(n) virtual void slot##n();
	S(41) S(42) S(43) S(44) S(45) S(46) S(47) S(48) S(49)
	S(50) S(51) S(52) S(53) S(54) S(55) S(56) S(57) S(58)
#undef S
	virtual _STL::list<Object *> *getNested(void);
};

class Rva0024C530Iface
{
public:
#define S(n) virtual void slot##n();
	S(0) S(1) S(2) S(3) S(4) S(5) S(6) S(7) S(8) S(9)
	S(10) S(11) S(12) S(13) S(14) S(15) S(16) S(17) S(18) S(19)
	S(20) S(21) S(22) S(23) S(24) S(25) S(26) S(27) S(28) S(29)
	S(30) S(31) S(32) S(33) S(34) S(35)
#undef S
	virtual void slot36(Object *object, int arg);
};

class OpenContain
{
public:
	AsciiString getPassengerBoneName(Object *rider);
};

struct PosC : public Coord3D { PosC(float a, float b, float c) { x = a; y = b; z = c; } };

class Rva0024C530Owner : public OpenContain
{
public:
	void rva0024C530(void);
	// An accessor, not a direct member read: retail loads m_object before
	// the bone-query arguments.
	Object *getObject(void) const { return m_object; }

private:
	void *m_vtbl;
	void *m_moduleData;
	Object *m_object;
	char m_pad0c[0x20 - 0x0c];
	void *m_iface20Vtbl;
	char m_pad24[0x38 - 0x24];
	_STL::list<Object *> m_objects;
};

void Rva0024C530Owner::rva0024C530(void)
{
	_STL::list<Object *> nested;
	_STL::list<Object *> objects(m_objects);
	Matrix3D transforms[32];
	int boneSlots[32];
	int boneIndex = 0;
	for (_STL::list<Object *>::iterator it = objects.begin(); it != objects.end(); ++it)
	{
		Object *outer = *it;
		if (outer == 0)
			continue;
		Rva0024C530Contain *contain = outer->m_contain;
		if (contain == 0)
			continue;
		Rva0024C530Result *result = contain->getResult();
		if (result == 0)
			continue;
		nested = *result->getNested();
		for (_STL::list<Object *>::iterator n = nested.begin(); n != nested.end(); ++n)
		{
			Object *rider = *n;
			AsciiString boneName = getPassengerBoneName(rider);
			int count = getObject()->getMultiLogicalBonePosition(boneName.str(), 32, 0,
				transforms, true, (int)boneSlots);
			if (count == 0 && getObject()->getSingleLogicalBonePosition(boneName.str(), 0, transforms))
				count = 1;
			if (boneIndex >= count)
				boneIndex = 0;
			result->slot40(rider);
			((Rva0024C530Iface *)&m_iface20Vtbl)->slot36(rider, 0);
			// Residue: retail keeps only a 4-byte slot for translation.Z
			// (S+0x24); this aggregate costs 12 and shifts every slot.
			Rva0024C530Vector3 translation;
			transforms[boneIndex].Get_Translation(&translation);
			PosC pos(translation.X, translation.Y, translation.Z);
			rider->setPosition(&pos);
			PhysicsBehavior *physics = rider->m_physics;
			if (physics)
			{
				const Matrix3D *matrix = rider->getTransformMatrix();
				Rva0024C530Vector3 direction = matrix->Get_X_Vector();
				direction.Z = 1.0f;
				float magnitude = (float)GetGameLogicRandomValue(5, 10,
					"F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\Object\\Contain\\HordeContain\\HordeTransportContain.cpp", 623);
				direction *= magnitude;
				Coord3D force;
				force.x = direction.X;
				force.y = direction.Y;
				force.z = direction.Z;
				physics->rva0029A6A0(true);
				if (!rider->m_modelConditionFlags.test(120))
				{
					rider->m_modelConditionFlags.set(120);
					rider->notifyModelConditionChanged();
				}
				physics->rva0029AC40(&force);
			}
			rider->kill((DamageType)8, (DeathType)0);
			++boneIndex;
		}
	}
}

// Retail calls this body through its incremental-link thunk.
#pragma comment(linker, "/alternatename:?rva0029AC40@PhysicsBehavior@@QAEXPBUCoord3D@@@Z=?j_0002a284@@YAXXZ")

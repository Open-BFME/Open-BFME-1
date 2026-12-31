// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Include
// stlport
#include <map>
#include "../../../../../../Libraries/Source/string/StringBase.h"
#include "ascii_string.h"
#include "Lib/Coord3D.h"

int GetGameLogicRandomValue(int lo, int hi, char *file, int line);

// WWMath Vector3 shape (vector3.h): body-assigning constructors and *=.
class Rva0024CF00Vector3
{
public:
	float X, Y, Z;
	Rva0024CF00Vector3(void) {}
	Rva0024CF00Vector3(const Rva0024CF00Vector3 &v) { X = v.X; Y = v.Y; Z = v.Z; }
	Rva0024CF00Vector3(float x, float y, float z) { X = x; Y = y; Z = z; }
	void operator*=(float k) { X = k * X; Y = k * Y; Z = k * Z; }
};

// Object model-condition words at +0x110; bit 120 is word 3 (+0x11C) mask
// 0x01000000.
class Rva0024CF00ConditionFlags
{
public:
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
	// WWMath matrix3d.h: Get_X_Vector by value.
	Rva0024CF00Vector3 Get_X_Vector(void) const { return Rva0024CF00Vector3(Row[0].X, Row[1].X, Row[2].X); }
	Vector4 Row[3];
};

enum DamageType { };
enum DeathType { };

class PhysicsBehavior
{
public:
	void rva0029AC40(const Coord3D *force);
	// Readable wrapper: called right before the random launch force.
	void randomForce(bool on) { rva0029A6A0(on); }
	void rva0029A6A0(bool);
};

class Thing
{
public:
	void setMatrix(const Matrix3D *transform) { rva00132200(transform); }
	void rva00132200(const Matrix3D *transform);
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

	char beforeId[0x74 - 0x38];
	int m_id;
	char afterId[0x110 - 0x78];
	Rva0024CF00ConditionFlags m_modelConditionFlags;
	char afterFlags[0x1fc - 0x138];
	void *m_contain;
	char beforePhysics[0x208 - 0x200];
	PhysicsBehavior *m_physics;
};

class Rva0024CF00OldContain
{
public:
#define S(n) virtual void slot##n();
	S(0) S(1) S(2) S(3) S(4) S(5) S(6) S(7) S(8) S(9)
	S(10) S(11) S(12) S(13) S(14) S(15) S(16) S(17) S(18) S(19)
	S(20) S(21) S(22) S(23) S(24) S(25) S(26) S(27) S(28) S(29)
	S(30) S(31) S(32) S(33) S(34) S(35) S(36) S(37) S(38) S(39)
#undef S
	virtual void removing(Object *object);
};

class Rva0024CF00Iface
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

struct Rva00226FA0Less : _STL::less<int> {};
typedef _STL::map<int, int, Rva00226FA0Less> Rva0024CF00Slots;

// The int-key tree find retail calls at 0x002230A0 (matched there under another
// view's name).
class Rva002230A0Map
{
public:
	Rva0024CF00Slots::iterator rva002230A0(const int &key);
};

struct Rva0024CF00SlotMap : Rva0024CF00Slots { iterator find(const int &key) { iterator it = ((Rva002230A0Map *)this)->rva002230A0(key); return it; } };

class OpenContain
{
public:
	AsciiString getPassengerBoneName(Object *rider);
};

class Rva0024CF00Owner : public OpenContain
{
public:
	void process(Rva0024CF00OldContain *old, Object *object);
	Object *getObject(void) const { return m_object; }

private:
	void *m_vtbl;
	void *m_moduleData;
	Object *m_object;
	char afterObject[0x20 - 0x0c];
	void *m_iface20Vtbl;
	char beforeSlots[0x4c - 0x24];
	Rva0024CF00SlotMap m_slots;
};

// Retail 0x0024CF00, 523 bytes, RET 8. Ported from the BFME 2 donor
// HordeTransportContainRva00477BA2.cpp (447 bytes): put the rider on its bone
// matrix (looked up by object id in the slot map at +0x4C), take it out of the
// old container, throw it forward with a random force and kill it.
void Rva0024CF00Owner::process(Rva0024CF00OldContain *old, Object *object)
{
	Matrix3D transforms[32];
	int boneSlots[32];
	int count = 0;
	int index = 0;
	AsciiString boneName = getPassengerBoneName(object);
	count = getObject()->getMultiLogicalBonePosition(boneName.str(), 32, 0,
		transforms, true, (int)boneSlots);
	if (count == 0 && getObject()->getSingleLogicalBonePosition(boneName.str(), 0, transforms))
		count = 1;
	int id = object->m_id;
	Rva0024CF00Slots::iterator it = m_slots.find(id); if (it != m_slots.end())
		index = m_slots[id];
	if (index >= count)
		index = 0;
	if (old)
		old->removing(object);
	((Rva0024CF00Iface *)&m_iface20Vtbl)->slot36(object, 0);
	object->setMatrix(&transforms[index]);
	PhysicsBehavior *physics = object->m_physics;
	if (physics)
	{
		const Matrix3D *matrix = object->getTransformMatrix();
		Rva0024CF00Vector3 direction = matrix->Get_X_Vector();
		direction.Z = 1.0f;
		direction *= (float)GetGameLogicRandomValue(3, 8,
			"F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\Object\\Contain\\HordeContain\\HordeTransportContain.cpp", 765);
		Coord3D force;
		force.x = direction.X;
		force.y = direction.Y;
		force.z = direction.Z;
		physics->randomForce(true);
		if (!(object->m_modelConditionFlags.m_words[3] & 0x1000000))
		{
			object->m_modelConditionFlags.m_words[3] |= 0x1000000;
			object->notifyModelConditionChanged();
		}
		physics->rva0029AC40(&force);
	}
	object->kill((DamageType)8, (DeathType)0);
}

// Retail calls this body through its incremental-link thunk.
#pragma comment(linker, "/alternatename:?rva0029AC40@PhysicsBehavior@@QAEXPBUCoord3D@@@Z=?j_0002a284@@YAXXZ")

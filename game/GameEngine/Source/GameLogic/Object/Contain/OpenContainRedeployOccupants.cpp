// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWDebug /Igame/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/shims/sweep
// stlport
// OpenContain::privateRedeployOccupants, retail 0x00228F10, 1965 bytes.
//
// Puts the passengers of a container back on its passenger bones. A passenger
// keeps the bone it had in the old point map when that bone still exists,
// otherwise it gets the first bone no other passenger uses. A passenger without
// a bone goes to the position of the container itself.
//
// The statement order and the name come from the Open BFME 2 twin
// (OpenContainRedeployOccupants.cpp); ilt_oracle confirms the decorated name
// below, and with it the map<ObjectID, int> parameter. BFME 1 differs: bone
// numbers and conditions sit at other offsets, the turret flag is at +0x155,
// and the last test reads the object status instead of the contain status.
#define _STLP_NO_EXCEPTIONS 1
#define __PLACEMENT_VEC_NEW_INLINE 1
#include <bitset>
#include <list>
#include <map>
#include <stdlib.h>
#include <string.h>
#include "matrix3d.h"
#include "ascii_string.h"
#include "../../../../Include/Common/ScalarTypes.h"
#include "../../../../../Libraries/Include/Lib/Coord3D.h"

enum ObjectID { INVALID_ID = 0 };
enum WhichTurretType
{
	TURRET_MAIN = 0
};

template <int NUMBITS> class BitFlags
{
public:
	enum BogusInitType { kInit = 0 };
	BitFlags() {}
	BitFlags(BogusInitType, Int a) { m_bits.set(a); }
	BitFlags(BogusInitType, Int a, Int b, Int c, Int d, Int e);
	Bool test(Int bit) const { return m_bits.test(bit); }

	_STL::bitset<NUMBITS> m_bits;
};
typedef BitFlags<86> ObjectStatusMaskType;
typedef BitFlags<320> ModelConditionFlags;
enum { OBJECT_STATUS_05 = 5 };

class Thing
{
public:
	void setTransformMatrix(const Matrix3D *matrix) { rva00132200(matrix); }
	void rva00132200(const Matrix3D *matrix);
	void setPosition(const Coord3D *position);
	const Matrix3D *getTransformMatrix() const { return &m_transform; }

	unsigned char m_pad00[8];
	Matrix3D m_transform;						// +0x08
};
class Object : public Thing
{
public:
	Int getMultiLogicalBonePosition(const char *name, Int max, Coord3D *positions, Matrix3D *matrices, Bool convertToWorld, Int indices) const;
	Bool getSingleLogicalBonePosition(const char *name, Coord3D *position, Matrix3D *matrix) const;
	Bool getSingleLogicalBonePositionOnTurret(WhichTurretType turret, const char *name, Coord3D *position, Matrix3D *matrix) const;
	void setStatus(const ObjectStatusMaskType &mask, Bool set);
	void clearAndSetModelConditionFlags(const ModelConditionFlags &clr, const ModelConditionFlags &set);
	void clearModelConditionFlags(const ModelConditionFlags &clr) { ModelConditionFlags empty; clearAndSetModelConditionFlags(clr, empty); }
	void setModelConditionFlags(const ModelConditionFlags &set) { ModelConditionFlags empty; clearAndSetModelConditionFlags(empty, set); }
	ObjectID getID() const { return m_id; }

	unsigned char m_pad38[0x74 - 0x38];
	ObjectID m_id;								// +0x74
	unsigned char m_pad78[0x90 - 0x78];
	UnsignedInt m_status[3];							// +0x90
};
struct OpenContainModuleData
{
	unsigned char m_pad000[0x120];
	_STL::map<UnsignedInt, ModelConditionFlags> m_modelConditions;	// +0x120
	unsigned char m_gap12C[0x155 - 0x12C];
	Bool m_passengersInTurret;					// +0x155
};

template <int N> class VirtualSlots : public VirtualSlots<N - 1>
{
public:
	virtual void gap(char (*)[N]) = 0;
};
template <> class VirtualSlots<0>
{
};
class ContainModuleInterface22 : public VirtualSlots<22>
{
public:
	virtual void setContainedObject(Object *obj, Bool set) = 0;
};
class ContainModuleInterface39 : public VirtualSlots<39>
{
public:
	virtual ObjectStatusMaskType getStatus(const Object *obj) const = 0;
};

class OpenContain : public VirtualSlots<12>
{
public:
	virtual Bool isEnclosingContainerFor(const Object *obj) const = 0;

	AsciiString getPassengerBoneName(Object *obj);
private:
	virtual void privateRedeployOccupants(const _STL::list<Object *> &objects, _STL::map<ObjectID, Int> &oldPoints);

	Object *getObject() const { return m_object; }
	const OpenContainModuleData *getOpenContainModuleData() const { return m_moduleData; }
	ContainModuleInterface22 *getContain22() { return (ContainModuleInterface22 *)m_contain; }
	ContainModuleInterface39 *getContain39() { return (ContainModuleInterface39 *)m_contain; }

	const OpenContainModuleData *m_moduleData;	// +0x04
	Object *m_object;							// +0x08
	unsigned char m_pad0C[0x20 - 0x0C];
	unsigned char m_contain[0x40 - 0x20];		// +0x20
	_STL::map<ObjectID, AsciiString> m_boneNames;	// +0x40
};

static __forceinline void appendChar(AsciiString &str, char c)
{
	((StringBase<char> &)str).concat(&c, 1);
}
static __forceinline void appendText(AsciiString &str, const char *text)
{
	((StringBase<char> &)str).concat(text, strlen(text));
}

void OpenContain::privateRedeployOccupants(const _STL::list<Object *> &objects, _STL::map<ObjectID, Int> &oldPoints)
{
	AsciiString lastBone("");
	Bool multiple = true;
	__declspec(align(8)) Matrix3D firePoints[32];
	Int indices[32];
	Int loaded = 0;
	for (_STL::list<Object *>::const_iterator it = objects.begin(); it != objects.end(); ++it)
	{
		Object *object = *it;
		if ((object->m_status[1] & 0x80) != 0)
			continue;
		AsciiString bone = getPassengerBoneName(object);
		if (bone.compare(lastBone) != 0)
		{
			loaded = getObject()->getMultiLogicalBonePosition(bone.str(), 32, 0, firePoints, true, (Int)indices);
			lastBone = bone;
			if (!loaded)
			{
				if (getObject()->getSingleLogicalBonePosition(bone.str(), 0, firePoints))
				{
					loaded = 1;
					multiple = false;
				}
			}
		}
		ObjectID objectID = object->getID();
		Int point = -1;
		if (oldPoints.find(objectID) != oldPoints.end())
		{
			Int oldPoint = oldPoints[objectID];
			if (oldPoint < loaded)
				point = oldPoint;
		}
		else
		{
			Int p;
			Bool taken = false;
			for (p = 0; p < loaded;)
			{
				taken = false;
				AsciiString candidate(bone);
				if (multiple)
				{
					char suffix[8];
					_itoa(p + 1, suffix, 10);
					if (point < 10)
						appendChar(candidate, '0');
					appendText(candidate, suffix);
				}
				for (_STL::map<ObjectID, AsciiString>::const_iterator name = m_boneNames.begin(); name != m_boneNames.end(); ++name)
				{
					if (name->second.compare(candidate) == 0)
					{
						taken = true;
						++p;
						break;
					}
				}
				if (!taken)
					break;
			}
			if (!taken)
			{
				point = p;
				oldPoints[objectID] = point;
			}
		}
		Matrix3D placement;
		if (point != -1)
		{
			if (getContain39()->getStatus(object).test(1) && !getContain39()->getStatus(object).test(60))
				object->setStatus(ObjectStatusMaskType(ObjectStatusMaskType::kInit, OBJECT_STATUS_05), false);
			AsciiString fullBone(bone);
			if (multiple)
			{
				char suffix[8];
				_itoa(point + 1, suffix, 10);
				if (point < 10)
					appendChar(fullBone, '0');
				appendText(fullBone, suffix);
			}
			m_boneNames[object->getID()] = fullBone;
			const OpenContainModuleData *moduleData = getOpenContainModuleData();
			if (moduleData->m_passengersInTurret)
			{
				getObject()->getSingleLogicalBonePositionOnTurret(TURRET_MAIN, fullBone.str(), 0, &placement);
			}
			else
			{
				placement = firePoints[point];
				object->clearModelConditionFlags((const ModelConditionFlags &)BitFlags<304>(BitFlags<304>::kInit, 184, 185, 186, 187, 188));
				const _STL::map<UnsignedInt, ModelConditionFlags> &conditions = moduleData->m_modelConditions;
				_STL::map<UnsignedInt, ModelConditionFlags>::const_iterator mod = conditions.find((UnsignedInt)indices[point]);
				if (mod != conditions.end())
					object->setModelConditionFlags(mod->second);
			}
			getContain22()->setContainedObject(object, false);
		}
		else
		{
			if (getContain39()->getStatus(object).test(1) && !getContain39()->getStatus(object).test(60))
				object->setStatus(ObjectStatusMaskType(ObjectStatusMaskType::kInit, OBJECT_STATUS_05), true);
			placement = *getObject()->getTransformMatrix();
			getContain22()->setContainedObject(object, true);
		}
		if (!(object->m_status[1] & 0x10000000) && isEnclosingContainerFor(object))
			object->setTransformMatrix(&placement);
		else
		{
			Coord3D pos;
			pos.x = placement[0][3];
			pos.y = placement[1][3];
			pos.z = placement[2][3];
			object->setPosition(&pos);
		}
	}
}

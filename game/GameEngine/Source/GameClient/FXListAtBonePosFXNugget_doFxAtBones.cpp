// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// Open-BFME5: FXListAtBonePosFXNugget::doFxAtBones, retail 0x0042D8E0, 356B.
// Layout matches the landed ctor thunk: m_fx at +0xB4, m_boneName at +0xB8.
// BFME uses getPristineBonePositions (not ZH getCurrentClientBonePositions)
// and skips an empty FXList before the four-arg doFXPos.

enum { MAX_BONE_POINTS = 40 };

// Retail's empty Coord3D constructor (0x00083330) and destructor (0x0005BC40) are owned by
// game/GameEngine/Source/GameLogic/Object/Behavior/BridgeBehaviorHandleObjectsOnDie.cpp; a
// second strong definition here collided at link.  Declared but not defined, exactly like
// Vector4 below: __ehvec_ctor/__ehvec_dtor still emit their loops and their calls still reach
// those two retail bodies.
struct Coord3D
{
	Coord3D();
	~Coord3D();
	float x;
	float y;
	float z;
};

struct WorldPos
{
	float x;
	float y;
	float z;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath/matrix3d.h
// One implicit Matrix3D ctor is ??_H over three 16-byte rows. Trivial dtor so
// the 40-element array is a counted ??_H loop, not ehvec.
class Vector4
{
public:
	// Declared, not defined: an empty body in this TU inlines to nothing and
	// drops the 40-iteration ??_H row-ctor loop retail emits for Matrix3D[40].
	Vector4();

	float X;
	float Y;
	float Z;
	float W;
};

// The arrays use a same-layout stand-in: an implicit ??0Matrix3D@@QAE@XZ from
// this TU is not retail's 3-byte body (0x000C8DD0), so the local name keeps the
// emitted COMDAT apart.  Matrix3D itself only names the callee parameters.
class Matrix3D;
class BoneMatrix3D
{
	Vector4 Row[3];
};

struct BfmeAsciiStringData
{
	unsigned short m_refCount;
	unsigned short m_numCharsAllocated;
	unsigned short m_len;
	unsigned short m_pad;
};

#include "ascii_string.h"

class FXList
{
public:
	bool isEmpty() const;
	void doFXPos(const Coord3D *pos, const Matrix3D *mtx, float speed, const Coord3D *secondary) const;
};

class Drawable
{
public:
	int getPristineBonePositions(const char *boneNamePrefix, int startIndex,
		Coord3D *positions, Matrix3D *transforms, int maxBones) const;
};

class Object
{
public:
	virtual void v00();
	virtual void v04();
	virtual void v08();
	virtual void v0c();
	virtual void v10();
	virtual void v14();
	virtual void v18();
	virtual void v1c();
	virtual void v20();
	virtual void v24();
	virtual Drawable *getDrawable() const;
	void convertBonePosToWorldPos(const Coord3D *bonePos, const Matrix3D *boneTransform,
		Coord3D *worldPos, Matrix3D *worldTransform) const;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/FXList.h
class FXNugget
{
public:
	virtual ~FXNugget();

protected:
	int m_nuggetType;

private:
	unsigned char m_bfmeBaseData[0xAC];
};

class FXListAtBonePosDoFxAtBonesShim : public FXNugget
{
public:
	void run(const Object *obj, int startIndex) const;

private:
	const FXList *m_fx;
	AsciiString m_boneName;
};

// ?run@FXListAtBonePosDoFxAtBonesShim@@QBEXPBVObject@@H@Z
void FXListAtBonePosDoFxAtBonesShim::run(const Object *obj, int startIndex) const
{
	const Object *object = obj;
	Coord3D bonePositions[MAX_BONE_POINTS];
	BoneMatrix3D boneTransforms[MAX_BONE_POINTS];

	Drawable *drawable = object->getDrawable();
	if (drawable)
	{
		int boneCount = drawable->getPristineBonePositions(m_boneName.str(), startIndex, bonePositions, reinterpret_cast<Matrix3D *>(boneTransforms), MAX_BONE_POINTS);
		for (int boneIndex = 0; boneIndex < boneCount; ++boneIndex)
		{
			WorldPos worldPosition;
			BoneMatrix3D worldMtx[1];
			object->convertBonePosToWorldPos(&bonePositions[boneIndex], reinterpret_cast<Matrix3D *>(&boneTransforms[boneIndex]),
				reinterpret_cast<Coord3D *>(&worldPosition), reinterpret_cast<Matrix3D *>(worldMtx));
			const FXList *fxList = m_fx;
			if (fxList && !fxList->isEmpty())
				fxList->doFXPos(reinterpret_cast<const Coord3D *>(&worldPosition), reinterpret_cast<const Matrix3D *>(worldMtx), 0.0f, 0);
		}
	}
}

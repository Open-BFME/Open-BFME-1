// cl: /O2 /GR- /DNDEBUG /DWIN32 /MD /EHsc-
// Retail 0x001BC560 is the 210-byte BFME locomotor helper called by the
// appearance-2 branch of the typed dispatcher at 0x001BC820.  The first two
// calls are the established 1054 setup pair, and the third is the established
// 1282 movement finisher.  The tail is BFME's over-water model-condition
// synchronization, which is absent from the unchanged ZH helper.
// stlport

#include "../../../Include/Common/ScalarTypes.h"


#define _STLP_NO_EXCEPTIONS 1
#define _STLP_USE_STATIC_LIB 1
#include <bitset>


struct Coord3D
{
	Real x;
	Real y;
	Real z;
	Coord3D() {}
	Coord3D(const Coord3D &other)
		: x(other.x), y(other.y), z(other.z) {}
};

class BfmeSubC1054
{
public:
	char m_pad000[4];
};

// Retail calls ILT 0x000361CE, which jumps to the matched
// Thing::rva00132200 (0x00132200, Rva00132200ThingTransform.cpp).
class Matrix3D;
class Thing
{
public:
	void rva00132200(const Matrix3D *m);
};

// Retail calls ILT 0x00012F5D, which jumps to the matched
// BfmeSub1CC_EC3::copyMatrixAndGo (0x001B9C50, Locomotor_copyMatrixAndGo.cpp).
struct Mat12;
class BfmeSub1CC_EC3
{
public:
	void copyMatrixAndGo(Mat12 *m, int a, int b);
};

class BfmeQ1282
{
};

class BfmeA1282
{
public:
	void bfmeFinish1282(BfmeQ1282 *item, const Coord3D *goal,
		Real onPathDistToGoal, Real desiredSpeed);
};

// The finish step is retail 0x001B8D30, whose only definition is the carved body
// in game/gen_asm/d_001b5b40.asm under its address name, ?d_001b8d30@@YAXXZ
// (1676 B, matched, ghidra FUN_005b8d30). symbols.csv pins this spelling at the
// same address, so the two names are one body and the link only has to know
// that: without it the unit fails the census with `unresolved 2`.
// Same mechanism as BfmeNode1236Activate.cpp's bfmeEmit1281 -> ?d_008d22c0.
// The alias is ABI-forced rather than a respelling: the dump's symbol is a
// zero-argument __cdecl, but its bytes end `ret 0x10` and read ecx, so this
// call site is a thiscall whose callee cleans 16 bytes. Declaring ?d_001b8d30
// and calling it directly would make the caller pop the arguments and change
// the matched bytes of move@Rva001BC560Mover. Aliasing the ILT
// ?j_0001c7ec@@YAXXZ instead would not resolve at all: that stub lives in
// game/gen_small/thunks_013.cpp, whose own ?b_001b8d30@@YAXXZ is unresolved.
#pragma comment(linker, "/alternatename:?bfmeFinish1282@BfmeA1282@@QAEXPAVBfmeQ1282@@PBUCoord3D@@MM@Z=?d_001b8d30@@YAXXZ")

template<int NUMBITS>
class BfmeBitFlags
{
public:
	Bool test(Int idx) const { return m_bits.test(idx); }
	void set(Int idx) { m_bits.set(idx); }
	void clear(Int idx) { m_bits.reset(idx); }

private:
	_STL::bitset<NUMBITS> m_bits;
};

typedef BfmeBitFlags<288> BfmeModelConditionFlags;

enum BfmeModelConditionFlagType
{
	BFME_MODELCONDITION_OVER_WATER = 4
};

class TerrainLogic
{
public:
	virtual void v00() = 0;
	virtual void v01() = 0;
	virtual void v02() = 0;
	virtual void v03() = 0;
	virtual void v04() = 0;
	virtual void v05() = 0;
	virtual void v06() = 0;
	virtual void v07() = 0;
	virtual void v08() = 0;
	virtual void v09() = 0;
	virtual void v10() = 0;
	virtual void v11() = 0;
	virtual void v12() = 0;
	virtual void v13() = 0;
	virtual void v14() = 0;
	virtual void v15() = 0;
	virtual void v16() = 0;
	virtual void v17() = 0;
	virtual void v18() = 0;
	virtual Bool isUnderwater(Real x, Real y, Real *waterZ, Real *terrainZ) = 0;
};

extern TerrainLogic *TheTerrainLogic;

class BfmeObjectModelCondition
{
public:
	void notifyModelConditionChanged();
};

class Object
{
public:
	char m_pad000[0x38];
	Coord3D m_position;
	char m_pad044[0x11c - 0x44];
	BfmeModelConditionFlags m_modelConditionFlags;
	const Coord3D *getPosition() const { return &m_position; }

	void setModelConditionState(BfmeModelConditionFlagType bit)
	{
		if (!m_modelConditionFlags.test(bit))
		{
			m_modelConditionFlags.set(bit);
			((BfmeObjectModelCondition *)this)->notifyModelConditionChanged();
		}
	}

	void clearModelConditionState(BfmeModelConditionFlagType bit)
	{
		if (m_modelConditionFlags.test(bit))
		{
			m_modelConditionFlags.clear(bit);
			((BfmeObjectModelCondition *)this)->notifyModelConditionChanged();
		}
	}

};

class Rva001BC560Mover
{
public:
	void move(Object *object, const Coord3D *goalPos,
		Real onPathDistToGoal, Real desiredSpeed);

private:
	void *m_vtable;
	char m_pad004[0x3c];
	unsigned m_flags;
	char m_pad044[0x20];
	BfmeSubC1054 m_bfmeSub;

	enum LocoFlag
	{
		OVER_WATER = 5
	};

	Bool getFlag(LocoFlag flag) const
	{
		return (m_flags >> flag) & 1;
	}

	void setFlag(LocoFlag flag, Bool value)
	{
		if (value)
			m_flags |= (1 << flag);
		else
			m_flags &= ~(1 << flag);
	}
};

void Rva001BC560Mover::move(Object *object, const Coord3D *goalPos,
	Real onPathDistToGoal, Real desiredSpeed)
{
	((BfmeSub1CC_EC3 *)this)->copyMatrixAndGo((Mat12 *)object,
		(int)goalPos, 0);
	((Thing *)object)->rva00132200((const Matrix3D *)&m_bfmeSub);
	((BfmeA1282 *)this)->bfmeFinish1282((BfmeQ1282 *)object,
		goalPos, onPathDistToGoal, desiredSpeed);

	Coord3D newPosition = *object->getPosition();
	if (TheTerrainLogic->isUnderwater(newPosition.x, newPosition.y, 0, 0))
	{
		if (!getFlag(OVER_WATER))
		{
			setFlag(OVER_WATER, true);
			object->setModelConditionState(BFME_MODELCONDITION_OVER_WATER);
		}
	}
	else
	{
		if (getFlag(OVER_WATER))
		{
			setFlag(OVER_WATER, false);
			object->clearModelConditionState(BFME_MODELCONDITION_OVER_WATER);
		}
	}
}

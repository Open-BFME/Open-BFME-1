// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
//
// StructureCollapseUpdate::update, retail 0x002AE950 (944 bytes, ret at +0x3AF).
// Zero Hour twin: GeneralsMD StructureCollapseUpdate.cpp update().
//
// BFME runs update() through the UpdateModuleInterface subobject at module+0x10:
// the module data is read at this-0x0C (+0x000C), the object at this-0x08
// (+0x0027, +0x015A), and doPhaseStuff, getCollapseHeight and
// doCollapseDoneStuff run on this-0x10 (+0x0114, +0x0245). The views below give
// those offsets; the vendored Zero Hour header does not.
//
// BFME changes against the twin, each read off the retail body:
//  - the collapsing shudder is added to the collapse origin that
//    beginStructureCollapse caches at module+0x38 (this+0x28/2C/30, retail
//    +0x01C3/+0x01D8/+0x01E3) and moves the object through Thing::setPosition
//    instead of the instance matrix;
//  - after getCollapseHeight() the body checks for the end of the collapse and,
//    when 0.7 of the height is reached, runs phase ALMOST_FINAL (3) and refreshes
//    the body particle systems; the phase-name table at VA 0x012B232C
//    (?StructureCollapsePhaseNames@@3QBQBDB, StructureCollapsePhaseParsers.cpp)
//    lists INITIAL, DELAY, BURST, ALMOST_FINAL and FINAL;
//  - the done branch works on the object's own model condition flags, which
//    start at object+0x110 (object.h's layout check; notifyModelConditionChanged
//    0x001BE1C0 passes object+0x110). It clears bits 0x42, 0x43, 0x44 and 5
//    (BitFlags<304> ctor 0x001C5DE0, clearModelConditionFlags 0x001B6E60), then
//    tests and sets bit 58 in the flags' second word ([object+0x114] &
//    0x4000000) before notifyModelConditionChanged. Retail's model-condition
//    name table at VA 0x012A6918 (?Rva00EA6918ModelConditionNames@@3PAPBDA,
//    the index list the parser 0x0076A580 scans) names those bits
//    AWAITING_CONSTRUCTION, PARTIALLY_CONSTRUCTED, ACTIVELY_BEING_CONSTRUCTED,
//    RUBBLE and POST_RUBBLE. The twin clears RUBBLE and sets POST_COLLAPSE on
//    the drawable; POST_COLLAPSE is index 59 in retail's table, not 58.
//
// Statement shapes kept from the twin, each measured with tools/probe.py:
//  - the shudder is filled by one set(x, y, z) call, whose arguments are evaluated
//    right to left, so the random call for y runs first and its result waits in
//    its own slot; the collapse origin is then added with add(). Spelling the two
//    components as separate assignments put both results in the shudder itself,
//    gave a 0x70 frame instead of 0x74 and moved every slot;
//  - the POST_RUBBLE flag is a BitFlags test(58) and set(58) over the STLport
//    bitset: the bit constant sits in EAX for both the test and the OR, as in retail
//    +0x02A6..+0x02B7. A single masked write folded it into both instructions,
//    and that difference alone swapped EDI and EBX across the whole body.
// currentPosition stays volatile: without it the compiler rebuilds the pointer
// at its use and the waiting block is emitted in another order (936 bytes).
// Matrix3D copies are __forceinline as WWINLINE expands to under MSVC
// (WWLib/always.h).

#include <bitset>

#include "../../../../Include/Common/ScalarTypes.h"
#include "../../../../Include/GameLogic/Module/UpdateSleepTime.h"
#include "../../../../../Libraries/Include/Lib/Coord3D.h"

const char *const kRetailSourceFile =
	"F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\Object\\Update\\StructureCollapseUpdate.cpp";

// retail's phase-name table (VA 0x012B232C) names five phases; BFME inserted
// ALMOST_FINAL between BURST and FINAL.
enum StructureCollapsePhaseType
{
	SCPHASE_INITIAL = 0,
	SCPHASE_DELAY = 1,
	SCPHASE_BURST = 2,
	SCPHASE_ALMOST_FINAL = 3,
	SCPHASE_FINAL = 4
};

enum StructureCollapseStateType
{
	COLLAPSESTATE_STANDING = 0,
	COLLAPSESTATE_WAITINGFORCOLLAPSESTART = 1,
	COLLAPSESTATE_COLLAPSING = 2,
	COLLAPSESTATE_DONE = 3
};

// Zero Hour's Coord3D::set and Coord3D::add (Lib/BaseType.h) over the canonical
// Coord3D: the call passes its three values as arguments, so they are evaluated
// right to left before any store, as the twin's shudder.Set(...) is.
static void coord3DSet( Coord3D *c, Real ax, Real ay, Real az )
{
	c->x = ax;
	c->y = ay;
	c->z = az;
}

static void coord3DAdd( Coord3D *c, const Coord3D *a )
{
	c->x += a->x;
	c->y += a->y;
	c->z += a->z;
}

// WWMath Matrix3D: three rows of four reals, translation in the fourth column.
class Matrix3D
{
public:
	Matrix3D() {}
	__forceinline Matrix3D(const Matrix3D &m)
	{
		m00 = m.m00; m01 = m.m01; m02 = m.m02; m03 = m.m03;
		m10 = m.m10; m11 = m.m11; m12 = m.m12; m13 = m.m13;
		m20 = m.m20; m21 = m.m21; m22 = m.m22; m23 = m.m23;
	}
	__forceinline Matrix3D &operator=(const Matrix3D &m)
	{
		m00 = m.m00; m01 = m.m01; m02 = m.m02; m03 = m.m03;
		m10 = m.m10; m11 = m.m11; m12 = m.m12; m13 = m.m13;
		m20 = m.m20; m21 = m.m21; m22 = m.m22; m23 = m.m23;
		return *this;
	}

	void Set_Translation(const Coord3D &t) { m03 = t.x; m13 = t.y; m23 = t.z; }

	Real m00, m01, m02, m03;
	Real m10, m11, m12, m13;
	Real m20, m21, m22, m23;
};

Real GetGameClientRandomValueReal(Real lo, Real hi, char *file, Int line);
Int GetGameLogicRandomValue(Int lo, Int hi, char *file, Int line);
Real GetGameLogicRandomValueReal(Real lo, Real hi, char *file, Int line);

// The instance matrix is the Drawable member at +0x198, read inline.
class Drawable
{
public:
	Matrix3D *getInstanceMatrix()
	{
		return reinterpret_cast<Matrix3D *>(reinterpret_cast<char *>(this) + 0x198);
	}
	void setInstanceMatrix(const Matrix3D *transform, Bool updatePartition);
};

template <size_t NUMBITS>
class BitFlags
{
public:
	enum BogusInitType
	{
		kInit = 0
	};

	BitFlags(BogusInitType, Int idx1, Int idx2, Int idx3, Int idx4);

	inline void set(Int i, Int val = 1)
	{
		m_bits.set(i, val);
	}

	inline Bool test(Int i) const
	{
		return m_bits.test(i);
	}

private:
	_STL::bitset<NUMBITS> m_bits;
};

typedef BitFlags<304> ModelConditionFlags;

// The body module is refreshed through its vtable slot 10 (+0x28).
class BodyModuleInterface
{
public:
	virtual void slot00() = 0;
	virtual void slot01() = 0;
	virtual void slot02() = 0;
	virtual void slot03() = 0;
	virtual void slot04() = 0;
	virtual void slot05() = 0;
	virtual void slot06() = 0;
	virtual void slot07() = 0;
	virtual void slot08() = 0;
	virtual void slot09() = 0;
	virtual void updateBodyParticleSystems() = 0;
};

// Thing sits at object+0x00 with the vptr: retail passes the object pointer itself
// to setPosition (+0x01D2 `mov ecx,ebx`) and setOrientation (+0x02C8).
class Thing
{
public:
	virtual void slot00() = 0;
	virtual void slot01() = 0;
	virtual void slot02() = 0;
	virtual void slot03() = 0;
	virtual void slot04() = 0;
	virtual void slot05() = 0;
	virtual void slot06() = 0;
	virtual void slot07() = 0;
	virtual void slot08() = 0;
	virtual void slot09() = 0;

	void setPosition(const Coord3D *position);
	void setOrientation(Real angle);

	unsigned char m_unreconstructed04[0x34];
	Coord3D m_cachedPos;									///< +0x38
	Real m_cachedAngle;									///< +0x44
};

class Object : public Thing
{
public:
	virtual Drawable *getDrawable() = 0;				///< slot 10, +0x28

	void clearModelConditionFlags(const ModelConditionFlags &clear);
	void notifyModelConditionChanged();

	// The 40-byte model condition flags start at object+0x110, as in object.h;
	// retail reads bit 58 in their second word at object+0x114 (+0x02A6) and the
	// body module at object+0x200 (+0x02CF).
	unsigned char m_unreconstructed48[0xC8];
	ModelConditionFlags m_modelConditionFlags;			///< +0x110
	unsigned char m_unreconstructed138[0xC8];
	BodyModuleInterface *m_body;						///< +0x200
};

class GameLogic
{
public:
	// the frame counter is read as the field at +0x3C.
	UnsignedInt getFrame() const { return m_frame; }

private:
	unsigned char m_unreconstructed00[0x3C];
	UnsignedInt m_frame;
};

class GlobalData
{
public:
	unsigned char m_unreconstructed00[0x1AC];
	Real m_gravity;
};

extern "C" GameLogic *__identifier("?TheGameLogic@@3PAVGameLogic@@A");
#define TheBfmeGameLogic __identifier("?TheGameLogic@@3PAVGameLogic@@A")
extern GlobalData *TheWritableGlobalData;

// getCollapseHeight() (0x002AE680) runs on the module at object+0x00.
class StructureCollapseRetailLayout
{
public:
	Real getCollapseHeight();
};

class StructureCollapseUpdateModuleDataView
{
public:
	char m_unreconstructed00[0x34];
	Int m_minCollapseDelay;
	Int m_maxCollapseDelay;
	Int m_minBurstDelay;
	Int m_maxBurstDelay;
	Int m_bigBurstFrequency;
	Real m_collapseDamping;
	Real m_maxShudder;
};

class StructureCollapseUpdate
{
public:
	virtual UpdateSleepTime update();

protected:
	void doPhaseStuff(StructureCollapsePhaseType scphase, const Coord3D *target);
	void doCollapseDoneStuff();

private:
	const StructureCollapseUpdateModuleDataView *getRetailModuleData() const
	{
		return *reinterpret_cast<const StructureCollapseUpdateModuleDataView *const *>(
			reinterpret_cast<const char *>(this) - 0x0C);
	}

	Object *getRetailObject() const
	{
		return *reinterpret_cast<Object *const *>(
			reinterpret_cast<const char *>(this) - 0x08);
	}

	StructureCollapseUpdate *getRetailModule() const
	{
		return const_cast<StructureCollapseUpdate *>(
			reinterpret_cast<const StructureCollapseUpdate *>(
				reinterpret_cast<const char *>(this) - 0x10));
	}

	// The vptr takes the first four bytes of the subobject at module+0x10.
	char m_unreconstructed00[0x10];
	UnsignedInt m_collapseFrame;						///< module+0x24
	UnsignedInt m_burstFrame;							///< module+0x28
	Int m_collapseState;								///< module+0x2C
	Real m_collapseVelocity;							///< module+0x30
	Real m_currentHeight;								///< module+0x34
	Coord3D m_collapseOrigin;							///< module+0x38
};

UpdateSleepTime StructureCollapseUpdate::update(void)
{
	const StructureCollapseUpdateModuleDataView *d = getRetailModuleData();

	if (m_collapseState == COLLAPSESTATE_STANDING)
		return UPDATE_SLEEP_FOREVER;

	// We are in the dramatic pause between when the building has lost all its hit
	// points and when it starts toppling over.
	if (m_collapseState == COLLAPSESTATE_WAITINGFORCOLLAPSESTART)
	{
		Object *building = getRetailObject();
		UnsignedInt now = TheBfmeGameLogic->getFrame();

		// retail keeps the pointer in a frame slot across the random calls
		// (+0x004C store, +0x010D reload).
		const Coord3D *volatile currentPosition = &building->m_cachedPos;
		Coord3D shudder;
		coord3DSet(&shudder,
			GetGameClientRandomValueReal(-d->m_maxShudder, d->m_maxShudder, const_cast<char *>(kRetailSourceFile), 192),
			GetGameClientRandomValueReal(-d->m_maxShudder, d->m_maxShudder, const_cast<char *>(kRetailSourceFile), 192),
			0.0f);

		const Matrix3D *instMatrix = building->getDrawable()->getInstanceMatrix();
		Matrix3D newInstMatrix;
		newInstMatrix = *instMatrix;
		newInstMatrix.Set_Translation(shudder);
		building->getDrawable()->setInstanceMatrix(&newInstMatrix, true);

		if (now >= m_collapseFrame)
		{
			m_collapseState = COLLAPSESTATE_COLLAPSING;
			getRetailModule()->doPhaseStuff(SCPHASE_BURST, currentPosition);
			// This has to use a game logic random value since the bursts can spawn
			// debris, and debris is sync'd.
			m_burstFrame = now + GetGameLogicRandomValue(
				d->m_minBurstDelay, d->m_maxBurstDelay,
				const_cast<char *>(kRetailSourceFile), 206);
		}
	}

	// The building is in the process of falling over.
	if (m_collapseState == COLLAPSESTATE_COLLAPSING)
	{
		UnsignedInt now = TheBfmeGameLogic->getFrame();
		Object *building = getRetailObject();

		m_currentHeight -= m_collapseVelocity;
		m_collapseVelocity -= TheWritableGlobalData->m_gravity * (1.0 - d->m_collapseDamping);

		Coord3D shudder;
		coord3DSet(&shudder,
			GetGameLogicRandomValueReal(-d->m_maxShudder, d->m_maxShudder, const_cast<char *>(kRetailSourceFile), 228),
			GetGameLogicRandomValueReal(-d->m_maxShudder, d->m_maxShudder, const_cast<char *>(kRetailSourceFile), 228),
			m_currentHeight);
		coord3DAdd(&shudder, &m_collapseOrigin);
		building->setPosition(&shudder);

		if (now >= m_burstFrame)
		{
			const Coord3D *currentPosition = &building->m_cachedPos;
			if (GetGameLogicRandomValue(1, d->m_bigBurstFrequency,
				const_cast<char *>(kRetailSourceFile), 237) == 1)
			{
				getRetailModule()->doPhaseStuff(SCPHASE_BURST, currentPosition);
			}
			else
			{
				getRetailModule()->doPhaseStuff(SCPHASE_DELAY, currentPosition);
			}
			// This has to use a game logic random value since the bursts can spawn
			// debris, and debris is sync'd.
			m_burstFrame += GetGameLogicRandomValue(
				d->m_minBurstDelay, d->m_maxBurstDelay,
				const_cast<char *>(kRetailSourceFile), 246);
		}

		const Real collapseHeight =
			reinterpret_cast<StructureCollapseRetailLayout *>(getRetailModule())
				->getCollapseHeight();

		if ((collapseHeight + m_currentHeight) <= 0.0f)
		{
			m_collapseState = COLLAPSESTATE_DONE;
			getRetailModule()->doPhaseStuff(SCPHASE_FINAL, &building->m_cachedPos);
			Drawable *drawable = building->getDrawable();

			getRetailModule()->doCollapseDoneStuff();

			// AWAITING_CONSTRUCTION, PARTIALLY_CONSTRUCTED, ACTIVELY_BEING_CONSTRUCTED
			// and RUBBLE in retail's name table (VA 0x012A6918).
			building->clearModelConditionFlags(
				ModelConditionFlags(ModelConditionFlags::kInit, 0x42, 0x43, 0x44, 5));
			// POST_RUBBLE in retail's name table.
			if (!building->m_modelConditionFlags.test(58))
			{
				building->m_modelConditionFlags.set(58);
				building->notifyModelConditionChanged();
			}
			building->setOrientation(building->m_cachedAngle);

			// Need to update body particle systems, now
			building->m_body->updateBodyParticleSystems();

			// The matrix is read through a second getDrawable() call (+0x02DA);
			// the setter gets the drawable saved before doCollapseDoneStuff (+0x0284).
			const Matrix3D *instMatrix = building->getDrawable()->getInstanceMatrix();
			Matrix3D newInstMatrix;
			newInstMatrix = *instMatrix;
			Coord3D zero;
			zero.x = 0.0f;
			zero.y = 0.0f;
			zero.z = 0.0f;
			newInstMatrix.Set_Translation(zero);
			drawable->setInstanceMatrix(&newInstMatrix, true);

			return UPDATE_SLEEP_FOREVER;
		}

		if ((0.7f * collapseHeight + m_currentHeight) <= 0.0f)
		{
			getRetailModule()->doPhaseStuff(SCPHASE_ALMOST_FINAL, &building->m_cachedPos);
			building->m_body->updateBodyParticleSystems();
		}
	}

	return UPDATE_SLEEP_NONE;
}

// cl: /DNDEBUG /MD /EHsc
#pragma comment(linker, "/alternatename:?setPathExtraDistance@AIUpdateInterface@@QAEXM@Z=?j_0000ebab@@YAXXZ")
// ?rva002417E0@HordeContain002417E0@@QAEXPAVObject@@PBUCoord3D@@M@Z
// Retail 0x002417E0, 1467 bytes, thiscall ret 12: moves one member of a horde
// to its place.  Reached through ILT 0x0001FB9A from the matched
// HordeMemberOrder00245420.cpp.  The two updateGoal calls pass the
// HordeContain.cpp source path with lines 2021 and 2025, which places the body
// in that module; the method name is not known, so the class and the method
// keep the address.
// class-gate: allow Coord3D the member copies decide the load order of the opening

#include <math.h>
#include "../../../../../../Libraries/Include/Lib/ICoord2D.h"
#pragma intrinsic(fabs)

typedef float Real;
typedef int Int;
typedef unsigned int UnsignedInt;
typedef bool Bool;
typedef unsigned char UnsignedByte;

#define TRUE true
#define FALSE false

struct Coord3D
{
	Real x;
	Real y;
	Real z;
	void set(const Coord3D *a) { x = a->x; y = a->y; z = a->z; }

	Real length() const;
	Coord3D() {}
	Coord3D(const Coord3D &a) { x = a.x; y = a.y; z = a.z; }
};

class Object;
enum PathfindLayerEnum { LAYER_INVALID = 0 };

Real normalizeAngle(Real angle);


// Nine-dword output of Path::computePointOnPath; the body reads the first.
struct Rva001B7200PathPoint
{
	Real m_distance;
	Real m_unmodelled_04[8];
};

class Rva001B7200Locomotor;

class Path
{
public:
	void computePointOnPath(Object *obj, Rva001B7200Locomotor *locomotor, Rva001B7200PathPoint *out, Bool advance);
};

class BfmeSub1CC_EC3
{
public:
	Real queryDivMin40(void *obj);
	Real effectiveMaxSpeed(void *obj);
};

class Rva00233D20
{
public:
	Int value() const;
};

class Locomotor
{
public:
	Real getPreferredHeight() const;
	Real rva001B8010(Object *obj) { return ((BfmeSub1CC_EC3 *)this)->queryDivMin40(obj); }
	Real rva001B7E90(Object *obj) { return ((BfmeSub1CC_EC3 *)this)->effectiveMaxSpeed(obj); }
	Int rva00233D20() const { return ((const Rva00233D20 *)this)->value(); }
};

class LocomotorSet
{
public:
	UnsignedInt surfaceMask10() const { return m_surfaceMask10; }
	UnsignedByte m_unmodelled_00[0x10];
	UnsignedInt m_surfaceMask10;
};

enum CommandSourceType
{
	CMD_FROM_AI = 2
};

class AICommandInterface
{
public:
	void aiIdle(CommandSourceType cmdSource);
};

class BfmeInnerCPB
{
public:
	void bfmeOneCPB(Int a, Int b);
};

#define SLOT(n) virtual void slot##n();

class AIUpdateInterface
{
public:
	SLOT(000) SLOT(004) SLOT(008) SLOT(00c) SLOT(010) SLOT(014) SLOT(018) SLOT(01c)
	SLOT(020) SLOT(024) SLOT(028) SLOT(02c) SLOT(030) SLOT(034) SLOT(038) SLOT(03c)
	SLOT(040) SLOT(044) SLOT(048) SLOT(04c) SLOT(050) SLOT(054) SLOT(058) SLOT(05c)
	SLOT(060) SLOT(064) SLOT(068) SLOT(06c) SLOT(070) SLOT(074) SLOT(078) SLOT(07c)
	SLOT(080) SLOT(084) SLOT(088) SLOT(08c) SLOT(090) SLOT(094) SLOT(098) SLOT(09c)
	SLOT(0a0) SLOT(0a4) SLOT(0a8) SLOT(0ac) SLOT(0b0) SLOT(0b4) SLOT(0b8) SLOT(0bc)
	SLOT(0c0) SLOT(0c4) SLOT(0c8) SLOT(0cc) SLOT(0d0) SLOT(0d4) SLOT(0d8) SLOT(0dc)
	SLOT(0e0) SLOT(0e4) SLOT(0e8) SLOT(0ec) SLOT(0f0) SLOT(0f4) SLOT(0f8) SLOT(0fc)
	SLOT(100) SLOT(104) SLOT(108) SLOT(10c) SLOT(110) SLOT(114) SLOT(118) SLOT(11c)
	SLOT(120) SLOT(124) SLOT(128) SLOT(12c) SLOT(130) SLOT(134) SLOT(138) SLOT(13c)
	SLOT(140) SLOT(144) SLOT(148) SLOT(14c) SLOT(150) SLOT(154) SLOT(158) SLOT(15c)
	SLOT(160) SLOT(164) SLOT(168) SLOT(16c) SLOT(170) SLOT(174) SLOT(178) SLOT(17c)
	virtual Bool slot180();
	virtual Bool slot184();
	SLOT(188)
	virtual Bool slot18c();
	SLOT(190) SLOT(194) SLOT(198) SLOT(19c)
	SLOT(1a0) SLOT(1a4) SLOT(1a8) SLOT(1ac) SLOT(1b0) SLOT(1b4) SLOT(1b8) SLOT(1bc)
	SLOT(1c0) SLOT(1c4) SLOT(1c8) SLOT(1cc) SLOT(1d0) SLOT(1d4)
	virtual void slot1d8(const Coord3D *pos);
	virtual void slot1dc(const Coord3D *pos);
	SLOT(1e0)
	virtual void slot1e4(Real angle);
	virtual void slot1e8();
	SLOT(1ec) SLOT(1f0)
	virtual void slot1f4(const Coord3D *pos);

	Bool isMoving() const;
	void setPathExtraDistance(Real distance);

	Locomotor *getCurLocomotor() const { return m_curLocomotor1cc; }
	Path *getPath() const { return m_path140; }
	UnsignedInt surfaces() const { return m_locomotorSet1a8.surfaceMask10(); }
	AICommandInterface *getCommand() { return &m_command20; }

	UnsignedByte m_unmodelled_004[0x20 - 4];
	AICommandInterface m_command20;
	UnsignedByte m_unmodelled_021[0x140 - 0x21];
	Path *m_path140;
	UnsignedByte m_unmodelled_144[0x1a8 - 0x144];
	LocomotorSet m_locomotorSet1a8;
	UnsignedByte pad1BC[0x1cc - 0x1bc];
	Locomotor *m_curLocomotor1cc;
};

struct Rva001B3F60Payload;

class Rva001B3F60Target
{
public:
	void copy(Rva001B3F60Payload *payload);
};

// Object+0x110 is the 320-bit model-condition array.  test returns the masked
// word (docs/shape_levers.md, model-condition bit masks).
struct Rva002417E0ConditionFlags
{
	UnsignedInt test(Int i) const { return m_bits[i >> 5] & (1u << (i & 31)); }
	void set(Int i) { m_bits[i >> 5] |= (1u << (i & 31)); }
	void reset(Int i) { m_bits[i >> 5] &= ~(1u << (i & 31)); }
	UnsignedInt m_bits[10];
};

class Object
{
public:
	void notifyModelConditionChanged();
	Int getLayer() const;
	void setPosition(const Coord3D *pos);

	ICoord2D cellA4() const { return m_cellA4; }
	const Coord3D *getPosition() const { return &m_position38; }
	Real getOrientation() const { return m_orientation44; }
	AIUpdateInterface *getAI() const { return m_ai204; }

	__forceinline void setCondition(Int bit)
	{
		if (!m_conditions110.test(bit))
		{
			m_conditions110.set(bit);
			notifyModelConditionChanged();
		}
	}
	// ?clearModelCondition_LocalView@Object@@QAEXH@Z absent-from-retail
	__forceinline void clearModelCondition_LocalView(Int bit)
	{
		if (m_conditions110.test(bit))
		{
			m_conditions110.reset(bit);
			notifyModelConditionChanged();
		}
	}

	UnsignedByte m_unmodelled_000[0x38];
	Coord3D m_position38;
	Real m_orientation44;
	UnsignedByte m_unmodelled_048[0x74 - 0x48];
	Int m_id;
	UnsignedByte m_unmodelled_078[0x9c - 0x78];
	ICoord2D m_cell9c;
	ICoord2D m_cellA4;
	UnsignedByte m_unmodelled_0ac[0x110 - 0xac];
	Rva002417E0ConditionFlags m_conditions110;
	UnsignedByte m_unmodelled_138[0x204 - 0x138];
	AIUpdateInterface *m_ai204;
};

class Pathfinder
{
public:
	Bool validMovementPosition(const Coord3D *pos, PathfindLayerEnum layer, UnsignedInt surfaces, Object *obj);
	Bool adjustDestination(Object *obj, const LocomotorSet &locomotorSet, Coord3D *dest, const Coord3D *groupDest);
	void updateGoal003E9720(Object *obj, const Coord3D *goal, Int layer, const char *file, Int line);
	void removeGoal(Object *obj);
};

class AI
{
public:
	Pathfinder *pathfinder() { return m_pathfinder0c; }

	UnsignedByte m_unmodelled_00[0xc];
	Pathfinder *m_pathfinder0c;
};
extern AI *TheAI;

class TerrainLogic
{
public:
	virtual void slot000();
	SLOT(004) SLOT(008) SLOT(00c) SLOT(010) SLOT(014) SLOT(018)
	virtual Real getLayerHeight(Real x, Real y, Int layer, Coord3D *normal = 0, Bool clip = true);
};
extern TerrainLogic *TheTerrainLogic;

class BfmeAODHordeContainOwner
{
public:
	Int bfmeGetMemberIndex(Int id);
};

class Rva0023BE60Receiver
{
public:
	Bool rva0023BE60(Object *obj);
};

// Not declared here as members of their real classes: only the calls are known.
class Thing
{
public:
	void setOrientation(Real angle);
};

class BfmeThingAIA
{
public:
	Bool bfmeAskAIA(Int kind);
};

class BfmeUpdVKP
{
public:
	void bfmeUpdateVKP();
};

class Rva0026F110
{
public:
	void set();
};

// 0x001B49C0 reads only its argument, but the caller has the member's
// locomotor in ecx: the call is a member call on the locomotor.
extern void j_000131a6();

class LocomotorCall002417E0
{
public:
	__forceinline Bool rva001b49c0(Object *obj)
	{
		union
		{
			void (*raw)();
			Bool (LocomotorCall002417E0::*member)(Object *);
		} call;
		call.raw = j_000131a6;
		return (this->*call.member)(obj);
	}
};

struct GameLogicFrame002417E0
{
	UnsignedByte m_unmodelled_00[0x3c];
	UnsignedInt m_frame3c;
};
extern class GameLogic *TheGameLogic;
#define GAME_FRAME (((GameLogicFrame002417E0 *)TheGameLogic)->m_frame3c)

struct Rva002417E0MemberRecord
{
	Int m_state;
	UnsignedByte m_unmodelled_04[0x10];
	UnsignedInt m_untilFrame14;
	UnsignedByte m_unmodelled_18[4];
};

class HordeContain002417E0
{
public:
	void rva002417E0(Object *member, const Coord3D *destination, Real orientation);
	Object *object08() const { return m_object08; }

	UnsignedByte m_unmodelled_000[8];
	Object *m_object08;
	UnsignedByte m_unmodelled_00c[0xe8 - 0xc];
	Bool m_byteE8;
	UnsignedByte m_unmodelled_0e9[0x1ac - 0xe9];
	Int word1AC;
	UnsignedByte m_unmodelled_1b0[0x1d8 - 0x1b0];
	Rva002417E0MemberRecord *m_records1d8;
	UnsignedByte m_unmodelled_1dc[0x1fc - 0x1dc];
	Bool flag1FC;
	UnsignedByte m_unmodelled_1fd[0x204 - 0x1fd];
	Bool m_byte204;
};

#define HORDE_CONTAIN_FILE "F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\Object\\Contain\\HordeContain\\HordeContain.cpp"

void HordeContain002417E0::rva002417E0(Object *member, const Coord3D *destination, Real orientation)
{
	Object *owner = m_object08;
	Coord3D myPos = *member->getPosition();
	AIUpdateInterface *ownerAI = owner->m_ai204;
	AIUpdateInterface *ai = member->m_ai204;
	if (!ownerAI || !ai)
		return;

	Coord3D dest;
	dest.x = destination->x;
	dest.y = destination->y;
	dest.z = destination->z;
	Locomotor *locomotor = ai->getCurLocomotor();
	Locomotor *ownerLocomotor = ownerAI->getCurLocomotor();
	if (!locomotor || !ownerLocomotor)
		return;

	if (((LocomotorCall002417E0 *)locomotor)->rva001b49c0(member))
	{
		member->clearModelCondition_LocalView(60);
		return;
	}

	if (!ownerAI->isMoving() && word1AC == 0)
	{
		ICoord2D cell = member->cellA4();
		if (member->m_cell9c.x >= 0 && member->m_cell9c.x == cell.x && member->m_cell9c.y == cell.y)
			dest = *member->getPosition();
	}

	Real dist;
	{
		Coord3D delta;
		delta.x = dest.x - myPos.x;
		delta.y = dest.y - myPos.y;
		delta.z = 0.0f;
		dist = delta.length();
	}
	Real extraDistance = dist;
	if (ownerAI->getPath())
	{
		Rva001B7200PathPoint point;
		ownerAI->getPath()->computePointOnPath(owner, (Rva001B7200Locomotor *)ownerAI->getCurLocomotor(), &point, FALSE);
		extraDistance = point.m_distance - ownerLocomotor->getPreferredHeight() + dist;
	}

	// The flag is read once; the second test decides which arm stands first.
	Bool idle = flag1FC;
	if (idle || ((!ai->slot184() || !ownerAI->slot184()) && (ownerAI->isMoving() || ai->slot180())))
	{
		if (idle)
		{
			if (!ai->slot180() && !ai->slot184())
				ai->getCommand()->aiIdle(CMD_FROM_AI);
		}
		else if (!ai->slot18c())
			((BfmeInnerCPB *)ai->getCommand())->bfmeOneCPB(0, CMD_FROM_AI);
	}

	Real minDist = locomotor->rva001B8010(member);
	Real maxSpeed = locomotor->rva001B7E90(member);
	if (minDist > maxSpeed * 0.2f)
		minDist = maxSpeed * 0.2f;

	{
		// Shares its stack slot with delta, so its scope starts here.
		Coord3D goal;
		if (dist < minDist)
		{
			Coord3D spot = dest;
			if (locomotor->rva00233D20() != 8)
			{
				spot.z = myPos.z;
				if (TheAI->pathfinder()->validMovementPosition(&spot, (PathfindLayerEnum)member->getLayer(), ai->surfaces(), object08()))
					spot.z = TheTerrainLogic->getLayerHeight(spot.x, spot.y, member->getLayer(), 0, true);
			}
			member->setPosition(&spot);
			((Rva001B3F60Target *)member)->copy((Rva001B3F60Payload *)&spot);

			Real diff = orientation - member->m_orientation44;
			Real angle = normalizeAngle(diff);
			Real turnAngle = (Real)fabs((double)angle);
			Bool turn = turnAngle > 0.17453294f;
			if (flag1FC)
			{
				Int index = ((BfmeAODHordeContainOwner *)this)->bfmeGetMemberIndex(member->m_id);
				turn = FALSE;
				if (m_records1d8[index].m_state == 1)
				{
					turn = turnAngle > 1.5707964f;
					if (m_records1d8[index].m_untilFrame14 > GAME_FRAME)
						turn = TRUE;
				}
				if (m_records1d8[index].m_state == 2 && turnAngle > 0.17453294f)
					turn = TRUE;
				if (turn)
					m_records1d8[index].m_state = 2;
			}
			if (turn)
			{
				if (((BfmeThingAIA *)member)->bfmeAskAIA(14))
				{
					((Thing *)member)->setOrientation(orientation);
					ai->slot1e8();
					m_byteE8 = TRUE;
					return;
				}
				ai->slot1e4(orientation);
				((BfmeUpdVKP *)ai)->bfmeUpdateVKP();
				m_byteE8 = TRUE;
				return;
			}

			if (ai->isMoving())
				((Rva0026F110 *)ai)->set();
			member->clearModelCondition_LocalView(60);
			ai->slot1e8();
			if (flag1FC)
			{
				Int id = member->m_id;
				Int index = ((BfmeAODHordeContainOwner *)this)->bfmeGetMemberIndex(id);
				if (m_records1d8[index].m_state == 1 || m_records1d8[index].m_state == 2)
					m_records1d8[index].m_state = 3;
			}

			if (ownerAI->isMoving())
			{
				m_byteE8 = TRUE;
				return;
			}
			if (!((Rva0023BE60Receiver *)this)->rva0023BE60(member))
			{
				if (!TheAI->pathfinder()->adjustDestination(member, ai->m_locomotorSet1a8, &spot, 0))
					return;
				ai->slot1f4(&spot);
				TheAI->pathfinder()->updateGoal003E9720(member, &spot, member->getLayer(), HORDE_CONTAIN_FILE, 2021);
			}
			else
			{
				TheAI->pathfinder()->updateGoal003E9720(member, member->getPosition(), member->getLayer(), HORDE_CONTAIN_FILE, 2025);
				return;
			}
			m_byteE8 = TRUE;
			return;
		}
		else
		{
			m_byteE8 = TRUE;
			if (!flag1FC && ownerAI->isMoving())
				TheAI->pathfinder()->removeGoal(member);
			goal.set(&dest);
			if (m_byte204)
				ai->slot1d8(&goal);
			else
				ai->slot1dc(&goal);
			ai->setPathExtraDistance(extraDistance);
			member->setCondition(60);
		}
	}
}

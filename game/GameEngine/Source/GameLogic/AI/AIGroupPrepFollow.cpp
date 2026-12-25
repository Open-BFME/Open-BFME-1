// AIGroup::prepFollow, 0x0015AB50, 2425 bytes.
// Sorts the group into formation squads, places the squads beside each other and
// swaps units between slots while that shortens their way.
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include
#include "Lib/BaseType.h"

enum CommandSourceType { CMD_FROM_PLAYER = 0 };
enum FormationID { NO_FORMATION_ID = 0 };

class Overridable
{
public:
	const Overridable *getFinalOverride() const
	{
		if (m_nextOverride)
			return m_nextOverride->getFinalOverride();
		return this;
	}

	void *m_vtable;
	Overridable *m_nextOverride;
};

template <class T> class OVERRIDE
{
public:
	const T *operator->() const
	{
		if (!m_overridable)
			return 0;
		return (const T *)m_overridable->getFinalOverride();
	}

private:
	const T *m_overridable;
};

class ThingTemplate : public Overridable
{
public:
	char m_unreconstructed_08[0x43C - 0x08];
	Int m_formationWidth;		// +0x43C
	Int m_formationDepth;		// +0x440
};

class LocomotorTemplate : public Overridable
{
public:
	char m_unreconstructed_08[0x74 - 0x08];
	Int m_formationPriority;	// +0x74
};

class Locomotor
{
public:
	Int getFormationPriority() const { return m_template->m_formationPriority; }

private:
	void *m_vtable;
	OVERRIDE<LocomotorTemplate> m_template;	// +0x04
};

class AIUpdateInterface
{
public:
	const Locomotor *getCurLocomotor() const { return m_curLocomotor; }

private:
	char m_unreconstructed_00[0x1CC];
	Locomotor *m_curLocomotor;	// +0x1CC
};

class BfmeAIUpdateInterface;
class BfmeUpdateObject { public: BfmeAIUpdateInterface *getAIUpdateInterface(); };

class Object
{
public:
	const OVERRIDE<ThingTemplate> &getTemplate() const { return m_template; }
	const Coord3D *getPosition() const { return &m_position; }
	AIUpdateInterface *getAIUpdateInterface() { return m_ai; }
	const Locomotor *getCurLocomotor() { return (const Locomotor *)((BfmeUpdateObject *)this)->getAIUpdateInterface(); }
	void setFormationID(FormationID id) { m_formationID = id; }
	void getFormationOffset(Coord2D *offset) const { *offset = m_formationOffset; }
	void setFormationOffset(const Coord2D &offset) { m_formationOffset = offset; }

	void *m_vtable;
	OVERRIDE<ThingTemplate> m_template;		// +0x004
	char m_unreconstructed_08[0x38 - 0x08];
	Coord3D m_position;						// +0x038
	char m_unreconstructed_44[0x204 - 0x44];
	AIUpdateInterface *m_ai;				// +0x204
	char m_unreconstructed_208[0x31C - 0x208];
	FormationID m_formationID;				// +0x31C
	Coord2D m_formationOffset;				// +0x320
};

enum IterOrderType { ITER_FASTEST, ITER_SORTED_NEAR_TO_FAR };

class SimpleObjectIterator
{
public:
	SimpleObjectIterator();
	virtual ~SimpleObjectIterator();
	virtual Object *first();
	virtual Object *next();

	void insert(Object *object, Real numeric);
	void sort(IterOrderType order);
	Int getCount() const { return m_clumpCount; }

private:
	void *m_firstClump;
	void *m_curClump;
	Int m_clumpCount;		// +0x0C
};

class TAiData
{
public:
	char m_unreconstructed_00[0xA0];
	Real m_formationDepthSpacing;	// +0xA0
	Real m_formationWidthSpacing;	// +0xA4
	Real m_formationSquadSpacing;	// +0xA8
	char m_unreconstructed_AC[0xB0 - 0xAC];
	Int m_formationColumns;			// +0xB0
};

class AI
{
public:
	FormationID getNextFormationID();
	const TAiData *getAiData() const { return m_aiData; }

	char m_unreconstructed_00[0x14];
	TAiData *m_aiData;				// +0x14
};
extern AI *TheAI;

struct Rva0015AAC0Size
{
	Rva0015AAC0Size() {}
	Rva0015AAC0Size(const Rva0015AAC0Size &that) : x(that.x), y(that.y) {}
	Real x;
	Real y;
};
class Rva0015A390Owner { public: Rva0015A390Owner(); };
class Rva0015A560List { public: Int maxOverrideField43C() const; };
class Rva0015AAC0Owner { public: Rva0015AAC0Size computeSize(); };

class Rva0015A600Bucket
{
public:
	Int apply(const Coord2D *offset, Int formationID);
	Int maxOverrideField43C() const { return ((const Rva0015A560List *)this)->maxOverrideField43C(); }

	Int m_count;
	Object *m_items[6];
};

struct BucketStartPoint
{
	Real x, y;
	BucketStartPoint(Real ax, Real ay) : x(ax), y(ay) {}
};

class Rva0015A960BucketOwner
{
public:
	void process(const Coord2D *start, Int formationID);

	Int m_count;
	char m_unreconstructed_04[4];
	Rva0015A600Bucket m_buckets[10];
	char m_unreconstructed_120[0x1B4 - 0x120];
	Int m_maxValue;
};

// The body has to be visible here: the compiler then knows that the caller's
// point is not kept, and moves the store of its x past the settings loads.
inline __declspec(noinline) void Rva0015A960BucketOwner::process(const Coord2D *start, Int formationID)
{
	Real halfSpacing = TheAI->getAiData()->m_formationWidthSpacing * 0.5f;
	Int count = m_count;
	Real maxOffset = m_maxValue * TheAI->getAiData()->m_formationDepthSpacing;
	Int total = 0;
	if (count > 10)
		m_count = 10;
	for (Int i = 0; i < m_count; ++i)
	{
		Rva0015A600Bucket *bucket = &m_buckets[i];
		Int bucketTotal = 0;
		Int n = bucket->m_count;
		for (Int j = 0; j < n; ++j)
			bucketTotal += bucket->m_items[j]->getTemplate()->m_formationDepth;
		BucketStartPoint pos(start->x, start->y);
		const TAiData *data = TheAI->getAiData();
		Coord2D offset;
		offset.x = pos.x - total * data->m_formationWidthSpacing + halfSpacing;
		offset.y = pos.y + (maxOffset - bucketTotal * data->m_formationDepthSpacing) * 0.5f;
		bucket->apply(&offset, formationID);
		total += bucket->maxOverrideField43C();
	}
}


class FormationSquad
{
public:
	FormationSquad() { ((Rva0015A390Owner *)this)->Rva0015A390Owner::Rva0015A390Owner(); }
	void setWidth(Int width)
	{
		if (width < 2)
			width = 2;
		else if (width > 6)
			width = 6;
		m_width = width;
	}
	Rva0015AAC0Size computeSize() { return ((Rva0015AAC0Owner *)this)->computeSize(); }
	void process(const Coord2D *origin, Int formationID) { ((Rva0015A960BucketOwner *)this)->process(origin, formationID); }

public:
	Int m_rows;
	Int m_width;
	Int m_buckets[10][7];
	Int m_unitCount;		// +0x120
	Object *m_units[36];
	Int m_depth;
	Bool m_ready;			// +0x1B8
};

struct MemberNode
{
	MemberNode *m_next;
	MemberNode *m_prev;
	Object *m_object;
};

class AIGroup
{
public:
	void prepFollowRva0015AB50(CommandSourceType source, Int unused);

private:
	void *m_vtable;
	MemberNode *m_memberList;		// +0x04
	char m_unreconstructed_08[0x1C - 0x08];
	Coord3D m_start;			// +0x1C
	Coord3D m_end;				// +0x28
};

inline void Rva0015A2D0Normalize2D(Coord3D &dir)
{
	Real xSquared = dir.x * dir.x;
	xSquared += dir.y * dir.y;
	Real len = (Real)sqrt(xSquared);
	if (len != 0) {
		dir.x /= len;
		dir.y /= len;
	}
}

static void Rva0015A2D0Rotate(const Coord2D *start, const Coord2D *end, Coord2D *pt)
{
	Coord3D dir;
	dir.x = end->x;
	dir.y = end->y;
	dir.x -= start->x;
	dir.y -= start->y;
	Rva0015A2D0Normalize2D(dir);
	dir.y = -dir.y;
	Coord3D perp;
	perp.x = -dir.y;
	perp.y = dir.x;
	Real px = pt->x;
	dir.x *= px;
	dir.y *= px;
	double py = pt->y;
	perp.x *= py;
	perp.y *= py;
	Coord2D result;
	result.x = perp.x + dir.x;
	result.y = perp.y + dir.y;
	pt->x = result.x;
	pt->y = result.y;
}

struct FlatVector : public Coord3D
{
	FlatVector(const Coord3D &that) { x = that.x; y = that.y; z = that.z; }
	FlatVector(const FlatVector &that) { x = that.x; y = that.y; z = that.z; }
	void add(const Coord3D &that) { x += that.x; y += that.y; z += that.z; }
	void subtract(const Coord3D &that) { x -= that.x; y -= that.y; z -= that.z; }
	void scale(Real factor) { x *= factor; y *= factor; z *= factor; }
	Real getLength() const { return (Real)sqrt(x * x + y * y + z * z); }
	void normalize()
	{
		const Real yy = y * y;
		Real len = (Real)sqrt(x * x + yy);
		if (len != 0.0f)
		{
			scale(1.0f / len);
		}
	}
};

struct SquadSet
{
	FormationSquad squads[12];

	FormationSquad &at(Int i) { return squads[i]; }
	Int getCount(Int i) const { return squads[i].m_unitCount; }
};

static inline Real distanceSquared2D(const Object *unit, const Coord3D &point)
{
	Coord2D delta;
	delta.x = unit->getPosition()->x - point.x;
	delta.y = unit->getPosition()->y - point.y;
	return delta.x * delta.x + delta.y * delta.y;
}

static __forceinline void rotateIntoFrame(const Coord3D &start, const Coord3D &end, Coord2D *point)
{
	Rva0015A2D0Rotate((const Coord2D *)&start, (const Coord2D *)&end, point);
}

void AIGroup::prepFollowRva0015AB50(CommandSourceType source, Int unused)
{
	FormationID formationID = TheAI->getNextFormationID();
	SimpleObjectIterator *ordered = new SimpleObjectIterator;
	SimpleObjectIterator *candidates = new SimpleObjectIterator;
	Int squadWidth = TheAI->getAiData()->m_formationColumns * 2;
	Int squadCapacity = squadWidth * 6;
	FormationSquad squads[12];
	Int i;
	for (i = 0; i < 12; ++i)
		squads[i].setWidth(squadWidth);

	Int area = 0;
	Int specialCount = 0;
	for (MemberNode *node = m_memberList->m_next; node != m_memberList; node = node->m_next)
	{
		Object *unit = node->m_object;
		ordered->insert(unit, distanceSquared2D(unit, m_end));
		candidates->insert(unit, distanceSquared2D(unit, m_end));
		unit->setFormationID(NO_FORMATION_ID);
		Int width = unit->getTemplate()->m_formationWidth;
		Int unitArea = width * unit->getTemplate()->m_formationDepth;
		if (unitArea < 1)
			unitArea = 1;
		area += unitArea;
		Int priority = unit->getCurLocomotor()->getFormationPriority();
		if (priority >= 4 && priority <= 6)
			++specialCount;
	}
	if (ordered->getCount() == 0)
	{
		delete ordered;
		delete candidates;
		return;
	}
	ordered->sort(ITER_SORTED_NEAR_TO_FAR);
	candidates->sort(ITER_SORTED_NEAR_TO_FAR);

	Int squadCount = (area + squadCapacity - 1) / squadCapacity;
	Bool forceTwoSquads = false;
	if (squadCount == 1 && squadWidth <= specialCount && forceTwoSquads)
		squadCount = 2;
	if (squadCount > 12)
		squadCount = 12;

	Int squadIndex = 0;
	const TAiData *data;
	SquadSet &set = *(SquadSet *)squads;
	for (Int priority = 0; priority < 13; ++priority)
	{
		for (Object *unit = ordered->first(); unit; unit = ordered->next())
		{
			if (unit->getAIUpdateInterface() && unit->getAIUpdateInterface()->getCurLocomotor()
				&& unit->getAIUpdateInterface()->getCurLocomotor()->getFormationPriority() == priority)
			{
				Int count = set.getCount(squadIndex);
				FormationSquad &squad = set.at(squadIndex);
				unit->setFormationID(NO_FORMATION_ID);
				if (count < 36)
				{
					squad.m_units[count] = unit;
					++squad.m_unitCount;
				}
				squad.m_ready = false;
				++squadIndex;
				if (squadIndex >= squadCount)
					squadIndex = 0;
			}
		}
	}

	Real left = 0.0f;
	Real right = 0.0f;
	for (i = 0; i < squadCount; ++i)
	{
		Rva0015AAC0Size size = squads[i].computeSize();
		Coord2D origin;
		if (i & 1)
		{
			origin.x = right;
			data = TheAI->getAiData();
			origin.y = data->m_formationSquadSpacing * 0.5f;
			right += size.x + data->m_formationSquadSpacing;
		}
		else
		{
			origin.x = left;
			data = TheAI->getAiData();
			origin.y = -size.y - data->m_formationSquadSpacing * 0.5f;
			left += size.x + data->m_formationSquadSpacing;
		}

		if (squadCount == 1)
			origin.y = size.y * -0.5f;
		squads[i].process(&origin, formationID);
	}

	Object *firstUnit = ordered->first();
	if (firstUnit == 0)
	{
		delete ordered;
		delete candidates;
		return;
	}
	FlatVector first(*ordered->first()->getPosition());

	FlatVector anchor(m_start);
	FlatVector direction(m_end);
	direction.subtract(m_start);
	direction.z = 0.0f;
	direction.normalize();
	FlatVector halfStep(direction);
	halfStep.scale(TheAI->getAiData()->m_formationWidthSpacing * 0.5f);
	Real along = (first.y - m_start.y) * direction.y + (first.x - m_start.x) * direction.x;
	direction.scale(along);
	direction.add(halfStep);
	anchor.add(direction);
	Object *unit;
	for (unit = ordered->first(); unit; unit = ordered->next())
	{
		Int attempts = 6;
		Bool swapped = true;
		while (attempts > 0 && swapped)
		{
			swapped = false;
			AIUpdateInterface *ai = unit->getAIUpdateInterface();
			if (!ai || !ai->getCurLocomotor())
				break;
			--attempts;
			Coord2D slot;
			unit->getFormationOffset(&slot);
			Coord2D position;
			position.x = unit->getPosition()->x - anchor.x;
			position.y = unit->getPosition()->y - anchor.y;
			rotateIntoFrame(m_start, m_end, &position);
			Real oldY = fabs(slot.y - position.y);
			Real oldX = fabs(slot.x - position.x);
			Bool pastCurrent = false;
			for (Object *other = candidates->first(); other; other = candidates->next())
			{
				if (other == unit)
				{
					pastCurrent = true;
					continue;
				}
				if (!pastCurrent)
					continue;
				if (!other->getAIUpdateInterface() || !other->getAIUpdateInterface()->getCurLocomotor())
					continue;
				if (ai->getCurLocomotor()->getFormationPriority() != other->getAIUpdateInterface()->getCurLocomotor()->getFormationPriority())
					continue;
				Coord2D otherSlot;
				other->getFormationOffset(&otherSlot);
				Coord2D otherPosition;
				otherPosition.x = other->getPosition()->x - anchor.x;
				otherPosition.y = other->getPosition()->y - anchor.y;
				rotateIntoFrame(m_start, m_end, &otherPosition);
				Real otherY = fabs(otherSlot.y - otherPosition.y);
				Real otherX = fabs(otherSlot.x - otherPosition.x);
				Real swappedY = fabs(otherSlot.y - position.y);
				Real swappedX = fabs(otherSlot.x - position.x);
				Real otherSwappedY = fabs(slot.y - otherPosition.y);
				Real otherSwappedX = fabs(slot.x - otherPosition.x);
				Real oldCost = (oldY + otherY) * 2.0f + fabs(oldX - otherX) * 0.25f + otherX + oldX;
				Real newCost = (swappedY + otherSwappedY) * 2.0f + fabs(swappedX - otherSwappedX) * 0.25f + otherSwappedX + swappedX;
				Real gain = (oldY + oldX) - (swappedY + swappedX);
				if (gain < 0.0f)
					continue;
				if (newCost < gain * 0.3f + oldCost)
				{
					Coord2D temporary = unit->m_formationOffset;
					unit->m_formationOffset = other->m_formationOffset;
					other->m_formationOffset = temporary;
					swapped = true;
					break;
				}
			}
			if (!swapped || attempts <= 0)
				break;
		}
	}

	Object *front = 0;
	Real nearestY = 1.0e9f;
	Real farthestX = -1.0e9f;
	for (unit = ordered->first(); unit; unit = ordered->next())
	{
		Coord2D offset;
		unit->getFormationOffset(&offset);
		if (offset.y < 0.0f)
			continue;
		if (offset.x < farthestX)
			continue;
		if (offset.x == farthestX && offset.y > nearestY)
			continue;
		nearestY = offset.y;
		farthestX = offset.x;
		front = unit;
	}

	Real shiftY = 0.0f;
	Real shiftX = 0.0f;
	if (front)
	{
		if (front->getTemplate()->m_formationDepth > 1)
		{
			Coord2D offset;
			front->getFormationOffset(&offset);
			const TAiData *data = TheAI->getAiData();
			shiftY = data->m_formationDepthSpacing * 0.25f - offset.y;
			if (offset.y == 0.0f)
				shiftY = 0.0f;
			shiftX = -offset.x - data->m_formationWidthSpacing * 0.25f;
		}
		else
		{
			Coord2D offset;
			front->getFormationOffset(&offset);
			shiftY = -offset.y;
		}
	}
	for (unit = ordered->first(); unit; unit = ordered->next())
	{
		Coord2D offset;
		unit->getFormationOffset(&offset);
		offset.y += shiftY;
		offset.x += shiftX;
		unit->setFormationOffset(offset);
	}
	delete ordered;
	delete candidates;
}

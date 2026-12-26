// ?queryPointImplAt001A4630@Rva001A4630TerrainRecordQuery@@QAEXPBUCoord3D@@MPAURva001A62D0TerrainQueryResult@@_NH@Z
// cl: /Igame/GameEngine/Include /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main /Igame/GameEngine/Source/Common/System /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad
// stlport
// Retail 0x001A4630: 777 bytes ending in ret 0x14. The matched 0x001A62D0
// wrapper calls this on TheTerrainLogic. This address-derived receiver view
// describes only the witnessed vptr and +0x55C record vector / +0x568 grid.
// The final argument is read as a full Int and compared with both 1 and 2;
// the older wrapper pin's Bool spelling is not used as a source type here.
// Callback: ILT 0x0004846E -> 0x001A31D0 Rva001A31D0Candidate::consider, defined
// below.  Its body, this one and the kind filter's constructor (0x000C3DD0,
// matched in VptrZeroPrefixBlockCtors.cpp) have to be visible to 0x001AA5B0:
// retail reuses the query result's stack slots there, which the compiler only
// does when it sees that no callee keeps the address.
// Re-reading the indexed occupied member retains retail's address allocation.

#define _STLP_NO_EXCEPTIONS 1
#include <bitset>

#include "Lib/BaseType.h"

extern "C" __declspec(dllimport) double __cdecl floor(double);
extern "C" __declspec(dllimport) double __cdecl ceil(double);

#undef REAL_TO_INT_FLOOR
#undef REAL_TO_INT_CEIL
#define REAL_TO_INT_FLOOR(x) (fast_float2long_round((Real)floor((double)(x))))
#define REAL_TO_INT_CEIL(x) (fast_float2long_round((Real)ceil((double)(x))))

class ThingTemplate;

struct Rva001A4630Record
{
	Coord3D m_position;
	Int m_occupied;
	Int m_field10;
	const ThingTemplate *m_template14;
	Bool m_flag18;
	char m_unreconstructed_019[0x0F];
	Int m_field28;
	Bool m_flag2c;
	Bool m_flag2d;
	Short m_next;

	void clear()
	{
		m_position.x = 0;
		m_position.y = 0;
		m_position.z = 0;
		m_occupied = 0;
		m_field10 = 0;
		m_template14 = 0;
		m_flag18 = false;
		m_field28 = 1;
		m_flag2c = true;
		m_flag2d = true;
	}
};

struct Rva001A4630Region
{
	Coord3D lo;
	Coord3D hi;
};

struct Rva001A31D0Position
{
	float m_x;
	float m_y;
	int m_z;
};

struct Rva001A31D0Point
{
	Rva001A31D0Position m_position;
	int m_tag;
};

class Rva001A31D0Candidate
{
public:
	void consider(Rva001A31D0Point *candidate, Rva001A31D0Point *query);

private:
	Rva001A31D0Position m_position;
	int m_tag;
	float m_score;
	Rva001A31D0Point *m_source;
};

// Retail 0x001A31D0, 103 bytes: keep the candidate when it is the first one or
// nearer to the query point in the plane than the best so far.
inline __declspec(noinline) void Rva001A31D0Candidate::consider(Rva001A31D0Point *candidate,
	Rva001A31D0Point *query)
{
	volatile Rva001A31D0Point *orderedQuery = query;
	float dy = orderedQuery->m_position.m_y;
	Rva001A31D0Point *point = candidate;
	float dx = orderedQuery->m_position.m_x;
	int tag = m_tag;
	dx -= point->m_position.m_x;
	volatile float work[3];
	work[0] = dx;
	dy -= point->m_position.m_y;
	float score = dy * dy;
	score += work[0] * work[0];
	if (tag == 0 || score < m_score)
	{
		m_tag = candidate->m_tag;
		m_position = candidate->m_position;
		m_score = score;
		m_source = candidate;
	}
}

struct Rva001A62D0TerrainQueryResult;

class Rva001A4630TerrainRecordQuery
{
public:
	virtual void slot00(void);
	virtual void slot04(void);
	virtual void slot08(void);
	virtual void slot0c(void);
	virtual void slot10(void);
	virtual void slot14(void);
	virtual void slot18(void);
	virtual void slot1c(void);
	virtual void slot20(void);
	virtual void slot24(void);
	virtual void getMaximumPathfindExtent(Rva001A4630Region *extent) const;
	void queryPointImplAt001A4630(const Coord3D *position, Real radius,
		Rva001A62D0TerrainQueryResult *result, Bool firstConstraint,
		Int secondConstraint);

private:
	char m_unreconstructed_004[0x558];
	Rva001A4630Record *m_recordsBegin;
	Rva001A4630Record *m_recordsEnd;
	Int m_unreconstructed_564;
	Short m_partition[100 * 100];
};

// ?queryPointImplAt001A4630@Rva001A4630TerrainRecordQuery@@QAEXPBUCoord3D@@MPAURva001A62D0TerrainQueryResult@@_NH@Z
__declspec(noinline) void Rva001A4630TerrainRecordQuery::queryPointImplAt001A4630(
	const Coord3D *position, Real radius,
	Rva001A62D0TerrainQueryResult *result, Bool firstConstraint,
	Int secondConstraint)
{
	Int numRecords = m_recordsEnd - m_recordsBegin;
	if (numRecords == 0)
		return;

	radius += 7.0f;
	Rva001A4630Region bounds;
	getMaximumPathfindExtent(&bounds);

	Real x = position->x - radius;
	Real y = position->y - radius;
	if (x < bounds.lo.x) x = bounds.lo.x;
	if (y < bounds.lo.y) y = bounds.lo.y;
	if (x > bounds.hi.x) x = bounds.hi.x;
	if (y > bounds.hi.y) y = bounds.hi.y;
	// Retail scales by 49.9, a 50-cell grid; Zero Hour's grid was 100 cells (99.9).
	Int xIndex = REAL_TO_INT_FLOOR(((x - bounds.lo.x) / (bounds.hi.x - bounds.lo.x)) * (50 - 0.1f));
	Int yIndex = REAL_TO_INT_FLOOR(((y - bounds.lo.y) / (bounds.hi.y - bounds.lo.y)) * (50 - 0.1f));

	x = position->x + radius;
	y = position->y + radius;
	if (x < bounds.lo.x) x = bounds.lo.x;
	if (y < bounds.lo.y) y = bounds.lo.y;
	if (x > bounds.hi.x) x = bounds.hi.x;
	if (y > bounds.hi.y) y = bounds.hi.y;
	Int xMax = REAL_TO_INT_CEIL(((x - bounds.lo.x) / (bounds.hi.x - bounds.lo.x)) * (50 - 0.1f));
	Int yMax = REAL_TO_INT_CEIL(((y - bounds.lo.y) / (bounds.hi.y - bounds.lo.y)) * (50 - 0.1f));

	for (Int i = xIndex; i < xMax; ++i)
	{
		for (Int j = yIndex; j < yMax; ++j)
		{
			Int recordIndex = m_partition[i + 50 * j];
			while (recordIndex != -1)
			{
				if (recordIndex < 0 || recordIndex >= numRecords)
					break;
				Rva001A4630Record &record = m_recordsBegin[recordIndex];
				Int occupied = m_recordsBegin[recordIndex].m_occupied;
				if (occupied != 0)
				{
					Int secondConstraintValue = secondConstraint;
					if (firstConstraint && record.m_flag18)
						goto next_record;
					if (secondConstraintValue == 1)
					{
						if (record.m_flag2c)
							goto candidate_record;
						goto next_record;
					}
					if (secondConstraintValue == 2)
					{
						if (!record.m_flag2d)
						goto next_record;
				}

			candidate_record:
				Coord3D delta;
					delta.x = record.m_position.x;
					delta.y = record.m_position.y;
					delta.z = record.m_position.z;
					delta.sub(position);
					if (radius * radius >
						delta.x * delta.x + delta.y * delta.y + delta.z * delta.z)
					{
						Rva001A31D0Candidate *best =
							reinterpret_cast<Rva001A31D0Candidate *>(result);
						best->consider(
							reinterpret_cast<Rva001A31D0Point *>(&record),
							reinterpret_cast<Rva001A31D0Point *>(
								const_cast<Coord3D *>(position)));
					}
				}

next_record:
				recordIndex = record.m_next;
			}
		}
	}
}

// ---------------------------------------------------------------------------
// Retail 0x001AA5B0, 367 bytes, called by FireSpreadUpdate with TheTerrainLogic:
// the object a fire can spread to near a point.  The nearest terrain record
// within 10 units wins: it is turned into a real object of its template on the
// neutral player's default team, cleared, and dropped from the terrain logic.
// Without one, the partition manager looks for an object of kind 85 that the
// root filter (vtable 0x01083B80, Rva0025ED50ChargeTargets.cpp) accepts.
// Open-BFME-2 has the same body at 0x00283D70.

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/BitFlags.h
template <size_t NUMBITS>
class BitFlags
{
public:
	enum BogusInitType { kInit };
	BitFlags() {}
	BitFlags(BogusInitType, Int idx1) { m_bits.set(idx1); }
private:
	_STL::bitset<NUMBITS> m_bits;
};

class Object;

class Team;

class Player
{
public:
	Team *getDefaultTeam() const { return m_defaultTeam; }
private:
	char m_unmodelled000[0x230];
	Team *m_defaultTeam;					// +0x230
};

class PlayerList
{
public:
	Player *getNeutralPlayer() const { return m_neutralPlayer; }
private:
	char m_unmodelled000[0x14];
	Player *m_neutralPlayer;				// +0x14
};
extern PlayerList *ThePlayerList;

class ThingFactory
{
public:
	Object *newObject(const ThingTemplate *thing, Team *team, const BitFlags<86>& status, UnsignedInt id);
};
extern ThingFactory *TheThingFactory;

// Object::setPosition's matched row and the terrain logic's remover keep the
// owners the ledger gives them.
class BfmePosTP;
class BfmeHostTP
{
public:
	void bfmeSetPositionTP(const BfmePosTP *position, Bool flag);
};

class TerrainLogicP48Clear
{
public:
	void clear(Int key);
};

class TerrainLogic;
extern TerrainLogic *TheTerrainLogic;

extern const BitFlags<192> KINDOFMASK_NONE;

class PartitionFilter
{
public:
	PartitionFilter() : m_next(0) {}
	virtual ~PartitionFilter() {}
	virtual bool Allow(const Object &object) const = 0;
	virtual unsigned int AllowPlayer() const;
	PartitionFilter *link(PartitionFilter *filter);
private:
	PartitionFilter *m_next;
};

class PartitionFilterAcceptByKindOf : public PartitionFilter
{
public:
	__declspec(noinline) PartitionFilterAcceptByKindOf(const BitFlags<192>& mustBeSet, const BitFlags<192>& mustBeClear)
		: m_mustBeSet(mustBeSet), m_mustBeClear(mustBeClear) {}
	virtual ~PartitionFilterAcceptByKindOf() {}
	virtual bool Allow(const Object &) const;
private:
	BitFlags<192> m_mustBeSet;
	BitFlags<192> m_mustBeClear;
};

class Rva0025ED50RootFilter : public PartitionFilter
{
public:
	Rva0025ED50RootFilter() {}
	virtual bool Allow(const Object &) const;
};

enum DistanceCalculationType
{
	FROM_CENTER_2D = 0,
	FROM_CENTER_3D = 1
};

class PartitionManager
{
public:
	Object *getClosestObject(const Coord3D *position, Real radius,
		DistanceCalculationType distance, PartitionFilter *filters);
};
extern PartitionManager *ThePartitionManager;

struct Rva001A62D0TerrainQueryResult
{
	Rva001A62D0TerrainQueryResult()
		: m_field0C(0), m_bestDistanceSquared(10000000.0f), m_record(0)
	{
		m_position.x = 0;
		m_position.y = 0;
		m_position.z = 0;
	}

	Coord3D m_position;
	Int m_field0C;
	Real m_bestDistanceSquared;
	Rva001A4630Record *m_record;
};

class Rva001AA5B0Receiver : public Rva001A4630TerrainRecordQuery
{
public:
	Object *invoke(const Coord3D *position);
};

Object *Rva001AA5B0Receiver::invoke(const Coord3D *position)
{
	Rva001A4630Record *record;
	{
		Rva001A62D0TerrainQueryResult query;
		queryPointImplAt001A4630(position, 10.0f, &query, false, 0);
		record = query.m_record;
	}

	Object *object = 0;
	if (record != 0)
	{
		if (record->m_template14 != 0)
		{
			BitFlags<86> status;
			Team *team = ThePlayerList->getNeutralPlayer()->getDefaultTeam();
			object = TheThingFactory->newObject(record->m_template14, team, status, 0);
			reinterpret_cast<BfmeHostTP *>(object)->bfmeSetPositionTP(
				reinterpret_cast<const BfmePosTP *>(&record->m_position), false);
		}
		Int key = record->m_occupied;
		record->clear();
		reinterpret_cast<TerrainLogicP48Clear *>(TheTerrainLogic)->clear(key);
		return object;
	}
	else
	{
		BitFlags<192> wanted(BitFlags<192>::kInit, 85);
		PartitionFilterAcceptByKindOf kindFilter(wanted, KINDOFMASK_NONE);
		Rva0025ED50RootFilter rootFilter;
		kindFilter.link(&rootFilter);
		return ThePartitionManager->getClosestObject(position, 10.0f, FROM_CENTER_3D, &kindFilter);
	}
}

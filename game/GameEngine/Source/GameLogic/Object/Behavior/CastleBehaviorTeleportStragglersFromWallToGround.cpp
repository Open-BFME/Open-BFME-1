// ?teleportStragglersFromWallToGround@CastleBehavior@@AAEX_N@Z
// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /DBFME_STLP_NODE_ALLOC
// stlport
//
// CastleBehavior::teleportStragglersFromWallToGround(Bool) (private), retail
// 0x00373530, 1221 bytes, ret 4 at +0x4C2.
// Identity: the BFME 2 donor CastleBehaviorRegisterOwnedObject.cpp has the same
// body (CastleSystem.cpp:2477 in its trace), and the ILT table confirms the
// private spelling. For each wall object of the castle it finds the units
// standing on it and moves them, with their contained members, to a free
// position beside the castle.
// Overridable::getFinalOverride needs its header-inline body here: with only a
// declaration VC7.1 keeps the vector start in a register instead of
// TheGameLogic across the outer loop.

#define _STLP_USE_STATIC_LIB 1
#define _STLP_NO_EXCEPTIONS 1
#define BFME_STLP_NODE_ALLOC 1
#include <math.h>
#include <vector>
#include <list>
#include <bitset>
#include <hash_map>

#include "../../../../Include/Common/ScalarTypes.h"
#include "../../../../Include/Common/BitFlags/BitFlags.h"
#include "../../../../../Libraries/Include/Lib/Coord3D.h"

static inline Real length(const Coord3D &v)
{
	return (Real)sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

typedef BitFlags<192> KindOfMaskType;
extern const KindOfMaskType KINDOFMASK_NONE;
typedef Int ObjectID;

class Object;
class Drawable
{
public:
	void bfmeDelayB(Int frames);
};

class PartitionFilter
{
public:
	PartitionFilter() : m_next(0) {}
	virtual ~PartitionFilter() {}
	virtual bool Allow(const Object &object) const = 0;
	virtual unsigned int AllowPlayer() const;
	PartitionFilter *link(PartitionFilter *next);
	PartitionFilter *m_next;
};

class PartitionFilterAcceptByKindOf : public PartitionFilter
{
public:
	PartitionFilterAcceptByKindOf(const KindOfMaskType &mustBeSet, const KindOfMaskType &mustBeClear)
		: m_mustBeSet(mustBeSet), m_mustBeClear(mustBeClear) {}
	virtual bool Allow(const Object &) const;
private:
	KindOfMaskType m_mustBeSet;
	KindOfMaskType m_mustBeClear;
};

class Rva0025ED50RootFilter : public PartitionFilter
{
public:
	virtual bool Allow(const Object &) const;
};

struct WideResultEntry
{
	Object *object;
	UnsignedInt unknown04;
};

struct WideResultData
{
	std::vector<WideResultEntry> entries;
	WideResultEntry *current;
	Int references;
};

struct BfmeIterEntry { Object *m_obj; void *m_extra; };
struct BfmeObjectIterator { std::vector<BfmeIterEntry> m_entries; BfmeIterEntry *m_cur; int m_refCount; };

struct BfmeWideResult
{
	WideResultData *value;

	BfmeWideResult(const BfmeWideResult &);
	~BfmeWideResult()
	{
		if (--value->references == 0)
			::delete reinterpret_cast<BfmeObjectIterator *>(value);
	}
	Object *next()
	{
		if (value->current == value->entries.end())
			return 0;
		return (value->current++)->object;
	}
};

class BfmeWideForwardC
{
public:
	BfmeWideResult bfmeForwardWideC(Int, Real, Int, Int, Int);
};
extern "C" BfmeWideForwardC *__identifier("?ThePartitionManager@@3PAVPartitionManager@@A");
#define ThePartitionManager __identifier("?ThePartitionManager@@3PAVPartitionManager@@A")

struct FindPositionOptions
{
	FindPositionOptions()
	{
		flags = 0;
		minRadius = 0.0f;
		maxRadius = 0.0f;
		startAngle = -99999.9f;
		maxZDelta = 1e10f;
		ignoreObject = 0;
		sourceToPathToDest = 0;
		relationshipObject = 0;
	}
	UnsignedInt flags;
	Real minRadius;
	Real maxRadius;
	Real startAngle;
	Real maxZDelta;
	const Object *ignoreObject;
	const Object *sourceToPathToDest;
	const Object *relationshipObject;
};
Bool findPositionAround(const Coord3D *center, const FindPositionOptions *options, Coord3D *result);

class Overridable
{
public:
	void *m_vtable;
	const Overridable *m_nextOverride;
	const Overridable *getFinalOverride() const
	{
		if (m_nextOverride)
			return m_nextOverride->getFinalOverride();
		return this;
	}
};

class ThingTemplate : public Overridable
{
public:
	unsigned char m_pad08[0xcc - 0x08];
	UnsignedInt m_kindOf[6];
	UnsignedInt kindOfWord(Int word, UnsignedInt mask) const { return m_kindOf[word] & mask; }
};

enum Relationship { ENEMIES = 0, NEUTRAL = 1, ALLIES = 2 };

namespace _STL
{
template <> _List_base<Object *, allocator<Object *> >::~_List_base();
}

class Rva001BFE20Contain
{
public:
	virtual void slot00(); virtual void slot01(); virtual void slot02(); virtual void slot03();
	virtual void slot04(); virtual void slot05(); virtual void slot06(); virtual void slot07();
	virtual void slot08(); virtual void slot09(); virtual void slot10(); virtual void slot11();
	virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
	virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19();
	virtual void slot20(); virtual void slot21(); virtual void slot22(); virtual void slot23();
	virtual void slot24(); virtual void slot25(); virtual void slot26(); virtual void slot27();
	virtual void slot28(); virtual void slot29(); virtual void slot30(); virtual void slot31();
	virtual void slot32(); virtual void slot33(); virtual void slot34(); virtual void slot35();
	virtual void slot36(); virtual void slot37(); virtual void slot38(); virtual void slot39();
	virtual void slot40(); virtual void slot41(); virtual void slot42(); virtual void slot43();
	virtual void slot44(); virtual void slot45(); virtual void slot46(); virtual void slot47();
	virtual void slot48(); virtual void slot49(); virtual void slot50(); virtual void slot51();
	virtual void slot52(); virtual void slot53(); virtual void slot54(); virtual void slot55();
	virtual void slot56(); virtual void slot57(); virtual void slot58(); virtual void slot59();
	virtual void listObjects(std::list<Object *> &objects);
};

class Thing
{
public:
	Real bfmeRelativeAngleTo(const Coord3D *pos) const;
};

// Pinned spelling of the position setter's ILT thunk 0x0001621B.
class StructureCollapsePosition;
class StructureCollapseRetailObject
{
public:
	void setPosition(const StructureCollapsePosition &pos, Bool flag);
};

class Object
{
public:
	virtual void slot00(); virtual void slot01(); virtual void slot02();
	virtual void slot03(); virtual void slot04(); virtual void slot05();
	virtual void slot06(); virtual void slot07(); virtual void slot08();
	virtual void slot09();
	virtual Drawable *getDrawable() const;

	Int getLayer() const;
	Relationship getRelationship(const Object *that) const;
	Coord3D bfmeGo941G(const Object *that) const;
	Object *bfmeResolveMeleeTarget(Int flag);
	void *unidentified_001BFE20() const;

	const Coord3D *getPosition() const { return &m_position; }
	Real getBoundingCircleRadius() const { return m_radius; }
	const ThingTemplate *getTemplate() const 
	{
		if (!m_template)
			return 0;
		return (const ThingTemplate *)m_template->getFinalOverride();
	}
	void teleportTo(const Coord3D *pos, Bool flag) { ((StructureCollapseRetailObject *)this)->setPosition(*(const StructureCollapsePosition *)pos, flag); }
	UnsignedInt isContainedStatus() const { return m_status & 0x20; }

	const ThingTemplate *m_template;
	unsigned char m_pad08[0x30];
	Coord3D m_position;
	unsigned char m_pad44[0x50];
	UnsignedInt m_status;
	unsigned char m_pad98[0x24];
	Real m_radius;
};

class GameLogic
{
public:
	__forceinline Object *findObjectByID(ObjectID id)
	{
		if (id == 0)
			return 0;
		ObjectPtrHash::iterator it = m_objHash.find(id);
		if (it == m_objHash.end())
			return 0;
		return it->second;
	}

private:
	typedef std::hash_map<ObjectID, Object *, std::hash<ObjectID>, std::equal_to<ObjectID> > ObjectPtrHash;
	unsigned char m_pad00[0xb0];
	ObjectPtrHash m_objHash;
};
extern GameLogic *TheGameLogic;

class CastleBehavior
{
private:
	void teleportStragglersFromWallToGround(Bool onlyWallLayers);

	unsigned char m_pad00[8];
	Object *m_object;
	unsigned char m_pad0c[0xb8];
	std::vector<ObjectID> m_wallIDs;
};

void CastleBehavior::teleportStragglersFromWallToGround(Bool onlyWallLayers)
{
	FindPositionOptions options;
	options.flags = 0x80;
	Coord3D center;
	center.x = m_object->getPosition()->x;
	center.y = m_object->getPosition()->y;
	center.z = m_object->getPosition()->z;

	for (UnsignedInt i = 0; i < m_wallIDs.size(); ++i)
	{
		Object *wall = TheGameLogic->findObjectByID(m_wallIDs[i]);
		if (!wall || !wall->getTemplate()->kindOfWord(0, 0x08000000))
			continue;

		const Coord3D *pos = wall->getPosition();
		Coord3D out;
		out.x = pos->x;
		out.y = pos->y;
		out.z = pos->z;
		BfmeWideResult result = ThePartitionManager->bfmeForwardWideC((Int)pos, wall->getBoundingCircleRadius(), 1,
			(Int)PartitionFilterAcceptByKindOf(KINDOFMASK_NONE, KindOfMaskType(KindOfMaskType::kInit, 2)).link(&Rva0025ED50RootFilter()), 0);
		options.startAngle = ((Thing *)m_object)->bfmeRelativeAngleTo(pos);

		Object *object;
		while ((object = result.next()) != 0)
		{
			if (onlyWallLayers && object->getLayer() < 17)
				continue;

			Object *owner = m_object;
			Real distance = length(owner->bfmeGo941G(wall));
			if (object->getRelationship(wall) == ENEMIES)
			{
				options.minRadius = distance * 1.3;
				options.maxRadius = distance * 4.0;
			}
			else
			{
				options.minRadius = distance * 0.4f;
				options.maxRadius = distance * 0.8f;
			}

			Bool found = findPositionAround(&center, &options, &out);
			if (found)
			{
				if (object->isContainedStatus())
					object = object->bfmeResolveMeleeTarget(0);
				if (object)
				{
					if (object->getTemplate()->kindOfWord(2, 0x1000))
					{
						Rva001BFE20Contain *contain = (Rva001BFE20Contain *)object->unidentified_001BFE20();
						if (contain)
						{
							std::list<Object *> objects;
							contain->listObjects(objects);
							for (std::list<Object *>::iterator it = objects.begin(); it != objects.end(); ++it)
							{
								Object *member = *it;
								member->teleportTo(&out, false);
								if (member->getDrawable())
									member->getDrawable()->bfmeDelayB(10);
							}
						}
					}
					object->teleportTo(&out, false);
					if (object->getDrawable())
						object->getDrawable()->bfmeDelayB(10);
				}
			}
		}
	}
}

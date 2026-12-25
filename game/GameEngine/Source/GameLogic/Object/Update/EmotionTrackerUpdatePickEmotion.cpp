// cl: /O2 /MD /EHsc /DNDEBUG
//
// EmotionTrackerUpdate's walk over its emotions at 0x00290B90: returns the first
// one that may play now, or null. The member layout comes from the matched
// constructor at 0x00290740. While a forced type is set (m_forcedRetry) only
// that type is tried; when nothing fits, the walk runs once more without it.
class Player;
class Overridable;
#include "../../../../../Libraries/Include/Lib/Coord3D.h"
#define BFME_HAVE_COORD3D
#define OBJECT_TU_MEMBERS Player *getControllingPlayer() const;
#include "../object.h"

class Overridable
{
public:
	const Overridable *getFinalOverride() const;
};

struct Rva00290B90Template
{
	unsigned char m_pad00[4];
	Overridable *m_override;
	unsigned char m_pad08[0xc0];
	unsigned int m_flags;
};

struct Rva00290B90Slot
{
	int getLevel() const { return m_value28; }
	unsigned char m_pad00[0x28];
	int m_value28;
};

class Player
{
public:
	int getPlayerIndex() const { return m_playerIndex; }
	unsigned char m_pad00[0x24];
	int m_playerIndex;
};

class EmotionTrackerUpdateEntry
{
public:
	unsigned char m_pad00[4];
	int m_type;
	unsigned char m_pad08[4];
	int m_flag0c;
};

class Emotion
{
public:
	int getType() const { return m_entry->m_type; }
	const EmotionTrackerUpdateEntry *getEntry() const { return m_entry; }
	unsigned char m_pad00[4];
	EmotionTrackerUpdateEntry *m_entry;
};

class Rva0037C310Owner
{
public:
	bool Rva0037C310(int a, int b, Object *target);
};

class GameLogic
{
public:
	Object *findObjectByID(int id);
};

class PlayerList
{
public:
	unsigned short getPlayersWithRelationship(int index, int relation, bool flag);
};

class Rva002EEDA0ShroudManager
{
public:
	int lookup(const Coord3D *position, int mode, unsigned int mask);
};

class Gen_001BEC20
{
public:
	int bfmeScale() const;
};

extern GameLogic *TheGameLogic;
extern PlayerList *ThePlayerList;
extern class ShroudManager *TheShroudManager;

class ModuleData;

// upstream layout: reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Module.h
class ObjectModule
{
public:
	ObjectModule(Object *thing, const ModuleData *moduleData);
	virtual ~ObjectModule();

protected:
	const ModuleData *m_moduleData;
	Object *m_object;
};

// upstream layout: reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModuleInterface
{
public:
	virtual void getBehaviorModuleInterface() = 0;
};

// upstream layout: reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModuleInterface
{
public:
	virtual void updateModuleInterface() = 0;
};

class BehaviorModule : public ObjectModule, public BehaviorModuleInterface
{
public:
	BehaviorModule(Object *thing, const ModuleData *moduleData)
		: ObjectModule(thing, moduleData) {}
	virtual ~BehaviorModule();
};

class UpdateModule : public BehaviorModule, public UpdateModuleInterface
{
public:
	UpdateModule(Object *thing, const ModuleData *moduleData)
		: BehaviorModule(thing, moduleData) {}
	virtual ~UpdateModule();

private:
	unsigned int m_nextCallFrameAndPhase;
	int m_indexInLogic;
	int m_updateState;
};

class EmotionTrackerUpdateSecondaryBase
{
public:
	virtual void slot();
};

class EmotionTrackerUpdateModuleData
{
public:
	unsigned char m_pad00[0x2c];
	bool m_flag2c;
};

class EmotionTrackerUpdate
	: public UpdateModule,
	  public EmotionTrackerUpdateSecondaryBase
{
public:
	Emotion *rva00290B90();

private:
	const EmotionTrackerUpdateModuleData *getData() const { return (const EmotionTrackerUpdateModuleData *)m_moduleData; }
	Object *getObject() const { return m_object; }
	Object *targetOf(int type) { return TheGameLogic->findObjectByID(m_endFrame[type]); }

	bool m_active[10];
	unsigned int m_startFrame[10];
	unsigned int m_endFrame[10];
	Emotion **m_emotionsBegin;
	Emotion **m_emotionsEnd;
	Emotion **m_emotionsCapacity;
	Emotion *m_currentEmotion;
	unsigned int m_distributionIndex;
	unsigned char m_pad94[0x0c];
	int m_activeEmotionType;
	int m_forcedRetry;
};

static inline bool canPlay(Emotion *e, int enemies, int allies, Object *target)
{
	return ((Rva0037C310Owner *)e)->Rva0037C310(enemies, allies, target);
}

static inline const Rva00290B90Template *templateOf(const Object *o)
{
	const Rva00290B90Template *t = reinterpret_cast<const Rva00290B90Template *>(o->m_template);
	if (t != 0 && t->m_override != 0)
		t = (const Rva00290B90Template *)t->m_override->getFinalOverride();
	return t;
}

// Never called: the dead use below only keeps the loop's iterator in memory, as retail does.
void keepInMemory(void *);

Emotion *EmotionTrackerUpdate::rva00290B90()
{
	int enemyCount, allyCount, level;
	Emotion **it;
	for (;;)
	{
		enemyCount = 0;
		allyCount = 0;
		Player *player = m_object ? m_object->getControllingPlayer() : 0;
		if (player)
		{
			int enemies = ThePlayerList->getPlayersWithRelationship(player->getPlayerIndex(), 3, false);
			int allies = ThePlayerList->getPlayersWithRelationship(player->getPlayerIndex(), 4, false);
			Object *host = m_object;
			enemyCount = reinterpret_cast<Rva002EEDA0ShroudManager *>(TheShroudManager)->lookup(&host->m_cachedPos, 1, allies);
			Object *host2 = m_object;
			allyCount = reinterpret_cast<Rva002EEDA0ShroudManager *>(TheShroudManager)->lookup(&host2->m_cachedPos, 1, enemies);
		}

		level = 0;
		Rva00290B90Slot *tracker = reinterpret_cast<Rva00290B90Slot *>(m_object->m_experienceTracker);
		if (tracker)
			level = tracker->getLevel();

		for (it = m_emotionsBegin; it != m_emotionsEnd; ++it)
		{
			Emotion *e = *it;
			if (e == m_currentEmotion && e->getEntry()->m_flag0c != 0)
			{
				if (canPlay(e, enemyCount, allyCount, targetOf(e->getType())))
					return e;
			}

			int kind = e->getType();
			const EmotionTrackerUpdateEntry *entry = e->getEntry();
			if (m_forcedRetry > 0)
			{
				if (kind != m_activeEmotionType)
					continue;
			}
			else if (!m_active[entry->m_type])
				continue;

			kind = e->getType();
			if (!getData()->m_flag2c && level >= 2)
			{
				if (e->getType() == 4)
					continue;
				if (kind == 5)
					continue;
				if (kind == 6)
					continue;
			}

			if (e->getType() == 6)
			{
				Object *other = targetOf(6);
				if (other)
				{
					if ((templateOf(other)->m_flags & 0x2000000) == 0 && (other->m_status[0] & 0x40) == 0)
					{
						if (((Gen_001BEC20 *)getObject())->bfmeScale() != ((Gen_001BEC20 *)other)->bfmeScale())
							continue;
					}
				}
			}

			Object *target = targetOf(e->getType());
			if (canPlay(e, enemyCount, allyCount, target))
				return e;
			nextEmotion: ;
			if (0)
				keepInMemory(&it);
		}

		if (m_forcedRetry <= 0)
			return 0;
		m_forcedRetry = 0;
	}
}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:?lookup@Rva002EEDA0ShroudManager@@QAEHPBUCoord3D@@HI@Z=?m@Gen_008f7470@@QAEXXZ")
#pragma comment(linker, "/alternatename:?Rva0037C310@Rva0037C310Owner@@QAE_NHHPAVObject@@@Z=?CanBeActivatedFor@EmotionNugget@@QAE_NHHPBVObject@@@Z")

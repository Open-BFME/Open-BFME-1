// cl: /O2 /MD /EHsc /DNDEBUG /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport
#include <vector>
#include <hash_map>

// EmotionTrackerUpdate::update, retail 0x00290E50. Every few frames it looks for
// something to taunt or fear near the object, scans the emotion targets for
// allies and enemies, and starts, keeps or stops the matching emotion.
// Slot 0 of the UpdateModuleInterface vtable 0x010BE1D8, which the matched
// constructor at 0x00290740 installs, leads here. The statements follow Open
// BFME 2's EmotionTrackerUpdate::update (0x004B1633).

enum UpdateSleepTime
{
	UPDATE_SLEEP_NONE = 1,
	UPDATE_SLEEP_FOREVER = 0x3fffffff
};

enum Relationship
{
	ENEMIES = 0,
	NEUTRAL,
	ALLIES
};

enum KindOfType
{
	KINDOF_59 = 0x59,
	KINDOF_8F = 0x8f
};

typedef int ObjectID;

// class-gate: allow Coord3D the shared copy adds members that change the copies here
struct Coord3D
{
	float x, y, z;
};

#include "ascii_string.h"

class ThingTemplate
{
public:
	bool isEquivalentTo(const ThingTemplate *other) const;
};

class Player
{
public:
	int getPlayerIndex() const { return m_playerIndex; }
	char m_pad00[0x24];
	int m_playerIndex;
};

class Thing
{
public:
	bool isKindOf(KindOfType kind) const;
	const ThingTemplate *getTemplate() const;
};

class Object : public Thing
{
public:
	const Coord3D *getPosition() const { return &m_position; }
	ObjectID getID() const { return m_id; }
	bool isAirborne() const { return (m_flags90 & 0x40) != 0; }
	Object *getContainedBy() const { return m_containedBy; }
	bool isEmotionTarget() const { return m_flag368; }
	bool testStatus(int status) const;
	float getDistanceSquared(const Object *other) const;
	int getLayer() const;
	Player *getControllingPlayer() const;
	Relationship getRelationship(const Object *other) const;
	float getShroudClearingRange() const;

	char m_pad00[0x38];
	Coord3D m_position;
	char m_pad44[0x74 - 0x44];
	ObjectID m_id;
	char m_pad78[0x90 - 0x78];
	unsigned char m_flags90;
	char m_pad91[0x214 - 0x91];
	Object *m_containedBy;
	char m_pad218[0x368 - 0x218];
	bool m_flag368;
};

class Rva2225E0Filter
{
public:
	bool accepts(Object *object, Player *player);
	void *m_filter;
};

struct EmotionTrackerUpdateModuleData
{
	char m_pad00[8];
	float m_range;
	int m_interval;
	char m_pad10[4];
	Rva2225E0Filter m_filter14;
	Rva2225E0Filter m_filter18;
	Rva2225E0Filter m_filter1c;
	float m_range20;
	float m_range24;
	float m_probability;
};

struct EmotionEntry
{
	char m_pad00[4];
	int m_type;
};

class Rva0037C310Owner
{
public:
	bool Rva0037C310(int enemyCount, int allyCount, Object *object);
	bool update0037B9F0();
	void rva0037C600();
	void apply0037C030(Object *object);
	int getType() const { return m_entry->m_type; }
	char m_pad00[4];
	EmotionEntry *m_entry;
};

class PartitionFilter
{
public:
	PartitionFilter() : m_next(0) {}
	virtual ~PartitionFilter() {}
	virtual bool Allow(const Object &object) const = 0;
	virtual unsigned int AllowPlayer() const;
	PartitionFilter *m_next;
};

class EmotionTrackerUpdate;
class __declspec(novtable) Rva010BE170 : public PartitionFilter
{
public:
	Rva010BE170(EmotionTrackerUpdate *module);
	virtual bool Allow(const Object &) const;
	virtual unsigned int AllowPlayer() const;
	bool wasTested() const { return m_tested; }
	EmotionTrackerUpdate *m_module;
	Object *m_object;
	Player *m_player;
	int m_enemyCount;
	int m_allyCount;
	Object *m_cached;
	bool m_tested;
};

enum DistanceCalculationType
{
	FROM_CENTER_2D = 0
};

class PartitionManager
{
public:
	Object *getClosestObject(const Coord3D *position, float range, DistanceCalculationType distance, PartitionFilter *filter);
};

struct Rva002EEDA0ShroudManager
{
	int lookup(const Coord3D *position, int value, unsigned int playerMask);
};

class PlayerList
{
public:
	unsigned short getPlayersWithRelationship(int player, int relationship, bool flag);
};

class BfmeThingFactory
{
public:
	const ThingTemplate *findTemplate(const AsciiString &name);
};

typedef _STL::hash_map<ObjectID, Object *, _STL::hash<ObjectID>, _STL::equal_to<ObjectID> > ObjectPtrHash;

class GameLogic
{
public:
	Object *findObjectByID(ObjectID id);
	unsigned int getFrame() const { return m_frame; }
private:
	char m_pad00[0x3c];
	unsigned int m_frame;
	char m_pad40[0xb0 - 0x40];
	ObjectPtrHash m_objHash;
};

// The matched row is in SelectionAll00595230.cpp; this copy shows the caller
// that the lookup only reads memory.
// ?findObjectByID@GameLogic@@QAEPAVObject@@H@Z present-unmatched
inline __declspec(noinline) Object *GameLogic::findObjectByID(ObjectID id)
{
	if( id == 0 )
		return 0;
	ObjectPtrHash::iterator it = m_objHash.find( id );
	if( it == m_objHash.end() )
		return 0;
	return (*it).second;
}

class EmotionSystem
{
public:
	const _STL::vector<ObjectID> &getObjects() const { return m_objects; }
	char m_pad00[0x14];
	_STL::vector<ObjectID> m_objects;
};

struct GlobalData
{
	char m_pad000[0xec8];
	bool m_flagEC8;
};

class TerrainLogic
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0c();
	virtual void slot10();
	virtual void slot14();
	virtual float getGroundHeight(float x, float y, Coord3D *normal);
};

class View
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0c();
	virtual void slot10();
	virtual void slot14();
	virtual void slot18();
	virtual void slot1c();
	virtual void slot20();
	virtual void slot24();
	virtual void slot28();
	virtual void slot2c();
	virtual void drawCircle(const Coord3D *position, float radius, unsigned int color, int flags);
};

extern "C" GlobalData *__identifier("?TheWritableGlobalData@@3PAVGlobalData@@A");
#define TheGlobalData __identifier("?TheWritableGlobalData@@3PAVGlobalData@@A")
extern TerrainLogic *TheTerrainLogic;
extern "C" View *__identifier("?TheTacticalView@@3PAVView@@A");
#define ShaderTacticalView __identifier("?TheTacticalView@@3PAVView@@A")
extern PartitionManager *ThePartitionManager;
extern "C" PlayerList *__identifier("?ThePlayerList@@3PAVPlayerList@@A");
#define Rva002EE330ThePlayers __identifier("?ThePlayerList@@3PAVPlayerList@@A")
extern "C" Rva002EEDA0ShroudManager *__identifier("?TheShroudManager@@3PAVShroudManager@@A");
#define Rva002EEDA0TheShroudManager __identifier("?TheShroudManager@@3PAVShroudManager@@A")
extern EmotionSystem *TheEmotionSystem;
extern GameLogic *TheGameLogic;
extern "C" BfmeThingFactory *__identifier("?TheThingFactory@@3PAVThingFactory@@A");
#define Rva0020AA00TheRegistry __identifier("?TheThingFactory@@3PAVThingFactory@@A")

float GetGameLogicRandomValueReal(float low, float high, char *file, int line);

class EmotionModuleBase
{
public:
	virtual ~EmotionModuleBase();
	Object *getObject() const { return m_object; }
	EmotionTrackerUpdateModuleData *getModuleData() const { return m_moduleData; }
	EmotionTrackerUpdateModuleData *m_moduleData;
	Object *m_object;
};

class BehaviorModuleInterface
{
public:
	virtual void getBehaviorModuleInterface();
};

class UpdateModuleInterface
{
public:
	virtual UpdateSleepTime update() = 0;
};

class EmotionTrackerUpdate : public EmotionModuleBase, public BehaviorModuleInterface, public UpdateModuleInterface
{
public:
	virtual UpdateSleepTime update();
	Rva0037C310Owner *rva00290B90();
	void pulse(int type, ObjectID target, int frames)
	{
		m_active[type] = true;
		m_startFrame[type] = TheGameLogic->getFrame() + frames;
		m_endFrame[type] = target;
	}

	char m_pad14[0x24 - 0x14];
	bool m_active[10];
	unsigned int m_startFrame[10];
	ObjectID m_endFrame[10];
	_STL::vector<Rva0037C310Owner *> m_emotions;
	Rva0037C310Owner *m_currentEmotion;
	int m_distributionIndex;
	char m_pad94[0xa4 - 0x94];
	int m_forcedRetry;
	ObjectID m_objectID;
	unsigned int m_deadline;
	bool m_enabled;
};

UpdateSleepTime EmotionTrackerUpdate::update()
{
	EmotionTrackerUpdateModuleData *data = getModuleData();
	if( !data )
		return UPDATE_SLEEP_FOREVER;
	Object *obj = getObject();
	if( !obj )
		return UPDATE_SLEEP_FOREVER;

	if( obj->getContainedBy() )
	{
		if( m_currentEmotion )
		{
			m_currentEmotion->rva0037C600();
			m_currentEmotion = 0;
		}
		return UPDATE_SLEEP_NONE;
	}

	if( m_forcedRetry > 0 )
		--m_forcedRetry;

	if( TheGlobalData->m_flagEC8 )
	{
		Coord3D pos;
		pos.x = obj->m_position.x;
		pos.y = obj->m_position.y;
		pos.z = obj->m_position.z;
		pos.z = TheTerrainLogic->getGroundHeight( pos.x, pos.y, 0 );
		if( data->m_interval )
			ShaderTacticalView->drawCircle( &pos, data->m_range, 0xff0000ff, 0 );
		if( data->m_range20 != 0.0f )
			ShaderTacticalView->drawCircle( &pos, data->m_range20, 0xff00ffff, 0 );
		if( data->m_range24 != 0.0f )
			ShaderTacticalView->drawCircle( &pos, data->m_range24, 0xffff0000, 0 );
	}

	Object *closest = 0;
	float closestDist = 3.402823466e+38f;
	--m_distributionIndex;
	if( m_distributionIndex <= 0 && data->m_interval && m_forcedRetry <= 0 )
	{
		m_distributionIndex = data->m_interval;
		Rva010BE170 filter( this );
		if( !obj->testStatus( 0x43 ) )
			closest = ThePartitionManager->getClosestObject( obj->getPosition(), data->m_range, FROM_CENTER_2D, &filter );
		if( !closest )
		{
			if( filter.wasTested() )
			{
				m_active[9] = true;
				m_active[3] = false;
				m_active[0] = false;
			}
			else
			{
				m_active[9] = false;
				m_active[3] = false;
				m_active[0] = false;
			}
		}
		else
			// The one-pass block matters: without it the zero for the next section
			// is set after the filter's destructor instead of before it.
			do
			{
				if( !data->m_filter1c.accepts( closest, 0 ) &&
					!data->m_filter14.accepts( closest, 0 ) &&
					!data->m_filter18.accepts( closest, 0 ) )
				{
					m_active[9] = false;
					m_active[0] = true;
					m_active[3] = false;
				}
				else
				{
					m_active[9] = false;
					m_active[0] = false;
					m_active[3] = true;
					closestDist = obj->getDistanceSquared( closest );
				}
			} while( 0 );
	}

	Object *bestNeutral = 0;
	Object *bestAlly = 0;
	if( (data->m_range20 > 0.0f || data->m_range24 > 0.0f) && m_forcedRetry <= 0 )
	{
		bool found = false;
		int enemyCount = 0, allyCount = 0;
		Player *player = obj->getControllingPlayer();
		if( player )
		{
			unsigned int allies = Rva002EE330ThePlayers->getPlayersWithRelationship( player->getPlayerIndex(), 3, false );
			unsigned int enemies = Rva002EE330ThePlayers->getPlayersWithRelationship( player->getPlayerIndex(), 4, false );
			enemyCount = Rva002EEDA0TheShroudManager->lookup( getObject()->getPosition(), 1, enemies );
			allyCount = Rva002EEDA0TheShroudManager->lookup( getObject()->getPosition(), 1, allies );
		}
		float shroudRange = obj->getShroudClearingRange();
		float shroudDist = shroudRange * shroudRange;
		if( closestDist > shroudDist )
			closestDist = shroudDist;
		float neutralDist = data->m_range20 * data->m_range20;
		float allyDist = data->m_range24 * data->m_range24;
		const _STL::vector<ObjectID> &objects = TheEmotionSystem->getObjects();
		for( _STL::vector<ObjectID>::const_iterator it = objects.begin(); it != objects.end(); ++it )
		{
			Object *other = TheGameLogic->findObjectByID( *it );
			if( !other || !other->isEmotionTarget() )
				continue;
			Relationship rel = obj->getRelationship( other );
			if( other->isKindOf( KINDOF_8F ) &&
				(rel != ALLIES || data->m_filter18.accepts( other, 0 )) )
			{
				float dist = obj->getDistanceSquared( other );
				if( dist < allyDist &&
					(data->m_filter14.accepts( other, 0 ) || data->m_filter18.accepts( other, 0 )) )
				{
					if( other->isAirborne() || getObject()->getLayer() == other->getLayer() )
					{
						_STL::vector<Rva0037C310Owner *>::iterator n;
						for( n = m_emotions.begin(); n != m_emotions.end(); ++n )
						{
							Rva0037C310Owner *emotion = *n;
							if( emotion->getType() == 4 && emotion->Rva0037C310( enemyCount, allyCount, other ) )
								break;
						}
						if( n != m_emotions.end() )
						{
							bestAlly = other;
							allyDist = dist;
							continue;
						}
					}
				}
				if( dist < closestDist &&
					(data->m_filter14.accepts( other, 0 ) || data->m_filter18.accepts( other, 0 ) || data->m_filter1c.accepts( other, 0 )) )
				{
					_STL::vector<Rva0037C310Owner *>::iterator n;
					for( n = m_emotions.begin(); n != m_emotions.end(); ++n )
					{
						Rva0037C310Owner *emotion = *n;
						if( emotion->getType() == 3 && emotion->Rva0037C310( enemyCount, allyCount, other ) )
							break;
					}
					if( n != m_emotions.end() )
					{
						closest = other;
						closestDist = dist;
						if( other->isAirborne() || getObject()->getLayer() == other->getLayer() )
						{
							m_active[0] = false;
							m_active[3] = true;
						}
						else
						{
							m_active[0] = true;
							m_active[3] = false;
						}
					}
				}
			}
			if( other->isKindOf( KINDOF_59 ) )
			{
				const ThingTemplate *gollum;
				{
					AsciiString name( "NeutralGollum" );
					gollum = Rva0020AA00TheRegistry->findTemplate( name );
				}
				if( gollum && gollum->isEquivalentTo( other->getTemplate() ) )
					continue;
				if( rel == ALLIES )
				{
					float dist = obj->getDistanceSquared( other );
					if( dist < neutralDist )
					{
						bestNeutral = other;
						neutralDist = dist;
						found = true;
					}
				}
			}
		}
		if( !m_enabled && !found )
			m_enabled = true;
		unsigned int frame = TheGameLogic->getFrame();
		if( frame > m_deadline && bestNeutral && m_enabled )
		{
			m_deadline = frame + 300;
			m_active[2] = true;
			m_enabled = false;
		}
		else
			m_active[2] = false;
		m_active[4] = (bestAlly != 0);
	}

	if( GetGameLogicRandomValueReal( 0.0f, 1.0f,
			"F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\Object\\Update\\EmotionTrackerUpdate.cpp", 0x226 ) < data->m_probability &&
		obj->getLayer() == 1 )
		pulse( 8, 0, 1 );

	Rva0037C310Owner *selected = rva00290B90();
	bool changed = false;
	if( selected && closest && (selected->getType() == 0 || selected->getType() == 3) )
	{
		ObjectID oldID = m_endFrame[selected->getType()];
		ObjectID newID = closest->getID();
		if( newID != oldID )
		{
			Object *oldObj = TheGameLogic->findObjectByID( oldID );
			Object *newObj = TheGameLogic->findObjectByID( newID );
			if( oldObj && oldObj->getContainedBy() )
				oldObj = oldObj->getContainedBy();
			if( newObj && newObj->getContainedBy() )
				newObj = newObj->getContainedBy();
			if( oldObj != newObj )
				changed = true;
		}
	}

	if( selected == m_currentEmotion && !changed )
	{
		if( m_currentEmotion && !m_currentEmotion->update0037B9F0() )
		{
			m_currentEmotion->rva0037C600();
			m_currentEmotion = 0;
		}
	}
	else
	{
		if( m_currentEmotion )
			m_currentEmotion->rva0037C600();
		m_currentEmotion = selected;
		if( m_currentEmotion )
		{
			if( m_currentEmotion->getType() == 0 || m_currentEmotion->getType() == 3 )
			{
				if( closest )
					m_endFrame[m_currentEmotion->getType()] = closest->getID();
			}
			else if( m_currentEmotion->getType() == 2 )
			{
				if( bestNeutral )
					m_endFrame[2] = bestNeutral->getID();
			}
			else if( m_currentEmotion->getType() == 4 )
			{
				if( bestAlly )
					m_endFrame[4] = bestAlly->getID();
			}
			ObjectID target;
			if( m_forcedRetry > 0 )
				target = m_objectID;
			else
				target = m_endFrame[m_currentEmotion->getType()];
			m_currentEmotion->apply0037C030( TheGameLogic->findObjectByID( target ) );
		}
	}

	for( int i = 0; i < 10; ++i )
	{
		if( m_startFrame[i] && TheGameLogic->getFrame() >= m_startFrame[i] )
		{
			m_active[i] = false;
			m_startFrame[i] = 0;
		}
	}
	return UPDATE_SLEEP_NONE;
}

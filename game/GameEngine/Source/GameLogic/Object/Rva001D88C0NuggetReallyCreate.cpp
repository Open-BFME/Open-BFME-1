// ?rva001D88C0@GenericObjectCreationNugget@@QBE?AV?$vector@PAVObject@@V?$allocator@PAVObject@@@_STL@@@_STL@@PBUCoord3D@@PBVMatrix3D@@MPBVObject@@I@Z
// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib /Igame/GameEngine/Source/GameLogic/Object /Igame/Libraries/Include/Lib /Igame/Libraries/Source/WWVegas/WWMath
// stlport
//
// Zero Hour's GenericObjectCreationNugget::reallyCreate (ObjectCreationList.cpp) with BFME's additions. Retail's thunk
// table contradicts that decorated name, so the method carries its address; see
// identity_evidence/001d88c0-method-name.md.
// The body stays inside the class, as in Zero Hour: VC7.1 then compiles it before the small helpers it
// uses are known, which keeps the vector destructor and Matrix3D row constructor calls retail has.
// Evidence: targets/game/reverse/identity_evidence/001d88c0-layout-and-cleanup.md
#define __PLACEMENT_VEC_NEW_INLINE // always.h supplies placement new[]
#include <vector>
#include <list>
#include <bitset>
#include "ascii_string.h"
template <typename T> inline bool StringBase<T>::isNotEmpty() const { return m_data != 0 && m_data->length != 0; }

namespace _STL {
template<> void __node_alloc<true, 0>::deallocate(void *, size_t);
}
typedef bool Bool;
enum ObjectID { INVALID_ID = 0 };
#define BFME_HAVE_OBJECTID
#define BFME_HAVE_ASCIISTRING
#include "Coord3D.h"
#define BFME_HAVE_COORD3D
#include "matrix3d.h"
class Player;
class Team;
enum KindOfType { KINDOF_TREE = 93, KINDOF_SHRUB = 94, KINDOF_OPTIMIZED_PROP = 99, KINDOF_HORDE = 108 };
enum PathfindLayerEnum { LAYER_INVALID = 0, LAYER_GROUND = 1 };
#define THING_TU_MEMBERS Bool isKindOf(KindOfType t) const;
#define OBJECT_TU_MEMBERS \
	BehaviorModule **getBehaviorModules() const { return m_behaviors; } \
	const AsciiString &getName() const { return m_name; } \
	ObjectID getID() const { return m_id; } \
	ContainModuleInterface *getContain() const { return m_contain; } \
	ExperienceTracker *getExperienceTracker() const { return m_experienceTracker; } \
	Player *getControllingPlayer() const; \
	void setProducer(const Object *obj); \
	int getLayer() const; \
	void setLayer(PathfindLayerEnum layer); \
	const Coord3D *getPosition() const { return &m_cachedPos; }
#include "object.h"

class Drawable
{
private:
	friend class GenericObjectCreationNugget;
	void applyPendingModelConditionFlags(Bool);
public:
	void bfmeDelayB(int frames); // fade in
	void bfmeDelayA(int frames); // fade out
};

class ThingTemplate
{
public:
	unsigned char m_pad000[0xc8];
	_STL::bitset<181> m_kindof; // +0xc8
	unsigned char m_pad0e0[0x3c0 - 0xe0];
	Real m_3c0; // +0x3c0
	unsigned char m_pad3c4[0x480 - 0x3c4];
	unsigned short m_maxSimultaneousOfType; // +0x480
	__forceinline Bool isKindOf(KindOfType t) const { return m_kindof._Unchecked_test((UnsignedInt)t); }
};

struct Rva000C7CD0Obj;
class Rva000C7CD0
{
	unsigned char m_storage[0xc];
public:
	unsigned char ok(Rva000C7CD0Obj *tmpl, int count);
};

class Player
{
public:
	unsigned char m_pad000[0x30];
	Rva000C7CD0 m_030; // +0x30
	unsigned char m_pad031[0x230 - 0x3c];
	Team *m_defaultTeam; // +0x230
	Bool isPlayerActive() const;
	void countObjectsByThingTemplate(int numTmplates, const ThingTemplate *const *things, Bool ignoreDead, int *counts, Bool ignoreUnderConstruction) const;
	Team *getDefaultTeam() { return m_defaultTeam; }
};

#include <string.h>
template <int N> class BitFlags { public: UnsignedInt m_bits[3]; BitFlags() { memset(m_bits, 0, sizeof(m_bits)); } };

class ThingFactory
{
public:
	const ThingTemplate *findTemplate(const AsciiString &name);
	Object *newObject(const ThingTemplate *tmpl, Team *team, const BitFlags<86> &flags, UnsignedInt reserved);
};

extern void j_000364ad();
extern "C" void __identifier("?Rva001A7A90AddShrub@@YGXPBVThingTemplate@@PBUCoord3D@@MM@Z")() throw(...);
extern void j_00037f83();

// Placement helpers at 0x001AD080, 0x001A7A90 and 0x001A34C0, called through their thunks. The last two
// ignore ECX, but this caller loads TheTerrainLogic for all three.
class TerrainLogic
{
public:
	typedef void (TerrainLogic::*Placer)(const ThingTemplate *, const Coord3D *, const Matrix3D *, Real);
	__forceinline void placeTree(const ThingTemplate *tmpl, const Coord3D *pos, const Matrix3D *mtx, Real scale)
	{
		union { void (*entry)(); Placer member; } call;
		call.entry = j_000364ad;
		(this->*call.member)(tmpl, pos, mtx, scale);
	}
	__forceinline void addShrub(const ThingTemplate *tmpl, const Coord3D *pos, const Matrix3D *mtx, Real scale)
	{
		union { void (*entry)(); Placer member; } call;
		call.entry = __identifier("?Rva001A7A90AddShrub@@YGXPBVThingTemplate@@PBUCoord3D@@MM@Z");
		(this->*call.member)(tmpl, pos, mtx, scale);
	}
	__forceinline void addProp(const ThingTemplate *tmpl, const Coord3D *pos, const Matrix3D *mtx, Real scale)
	{
		union { void (*entry)(); Placer member; } call;
		call.entry = j_00037f83;
		(this->*call.member)(tmpl, pos, mtx, scale);
	}
};

class GameLODManager
{
public:
	unsigned char m_pad[0x16d8];
	UnsignedInt m_debrisCounter; // +0x16d8
	UnsignedInt m_debrisMask; // +0x16dc
	Bool isDebrisSkipped() { return (++m_debrisCounter & m_debrisMask) != m_debrisMask; }
};

class ScriptEngine
{
public:
#define BFME_SE_SLOT(n) virtual void slot##n();
	BFME_SE_SLOT(00) BFME_SE_SLOT(01) BFME_SE_SLOT(02) BFME_SE_SLOT(03) BFME_SE_SLOT(04)
	BFME_SE_SLOT(05) BFME_SE_SLOT(06) BFME_SE_SLOT(07) BFME_SE_SLOT(08) BFME_SE_SLOT(09)
	BFME_SE_SLOT(10) BFME_SE_SLOT(11) BFME_SE_SLOT(12) BFME_SE_SLOT(13) BFME_SE_SLOT(14)
	BFME_SE_SLOT(15) BFME_SE_SLOT(16) BFME_SE_SLOT(17) BFME_SE_SLOT(18) BFME_SE_SLOT(19)
	BFME_SE_SLOT(20) BFME_SE_SLOT(21) BFME_SE_SLOT(22) BFME_SE_SLOT(23) BFME_SE_SLOT(24)
	BFME_SE_SLOT(25) BFME_SE_SLOT(26) BFME_SE_SLOT(27) BFME_SE_SLOT(28) BFME_SE_SLOT(29)
	BFME_SE_SLOT(30)
#undef BFME_SE_SLOT
	virtual void transferObjectName(const AsciiString &name, Object *obj); // +0x7c
};

typedef _STL::list<Object *> ContainedItemsList;

class Rva001D88C0Horde
{
public:
#define BFME_H_SLOT(n) virtual void slot##n();
	BFME_H_SLOT(00) BFME_H_SLOT(01) BFME_H_SLOT(02) BFME_H_SLOT(03) BFME_H_SLOT(04)
	BFME_H_SLOT(05) BFME_H_SLOT(06) BFME_H_SLOT(07) BFME_H_SLOT(08) BFME_H_SLOT(09)
	BFME_H_SLOT(10) BFME_H_SLOT(11) BFME_H_SLOT(12) BFME_H_SLOT(13) BFME_H_SLOT(14)
	BFME_H_SLOT(15) BFME_H_SLOT(16) BFME_H_SLOT(17) BFME_H_SLOT(18) BFME_H_SLOT(19)
	BFME_H_SLOT(20) BFME_H_SLOT(21) BFME_H_SLOT(22) BFME_H_SLOT(23) BFME_H_SLOT(24)
	BFME_H_SLOT(25) BFME_H_SLOT(26) BFME_H_SLOT(27) BFME_H_SLOT(28) BFME_H_SLOT(29)
	BFME_H_SLOT(30) BFME_H_SLOT(31) BFME_H_SLOT(32) BFME_H_SLOT(33) BFME_H_SLOT(34)
	BFME_H_SLOT(35) BFME_H_SLOT(36) BFME_H_SLOT(37) BFME_H_SLOT(38) BFME_H_SLOT(39)
	BFME_H_SLOT(40) BFME_H_SLOT(41) BFME_H_SLOT(42) BFME_H_SLOT(43) BFME_H_SLOT(44)
	BFME_H_SLOT(45) BFME_H_SLOT(46) BFME_H_SLOT(47) BFME_H_SLOT(48) BFME_H_SLOT(49)
	BFME_H_SLOT(50) BFME_H_SLOT(51) BFME_H_SLOT(52) BFME_H_SLOT(53) BFME_H_SLOT(54)
	BFME_H_SLOT(55) BFME_H_SLOT(56) BFME_H_SLOT(57) BFME_H_SLOT(58)
#undef BFME_H_SLOT
	virtual const ContainedItemsList *getMembers(); // +0xec
};

class ContainModuleInterface
{
public:
#define BFME_C_SLOT(n) virtual void slot##n();
	BFME_C_SLOT(00) BFME_C_SLOT(01) BFME_C_SLOT(02) BFME_C_SLOT(03) BFME_C_SLOT(04)
	BFME_C_SLOT(05) BFME_C_SLOT(06) BFME_C_SLOT(07) BFME_C_SLOT(08) BFME_C_SLOT(09)
	BFME_C_SLOT(10) BFME_C_SLOT(11) BFME_C_SLOT(12) BFME_C_SLOT(13) BFME_C_SLOT(14)
	BFME_C_SLOT(15) BFME_C_SLOT(16) BFME_C_SLOT(17) BFME_C_SLOT(18) BFME_C_SLOT(19)
	BFME_C_SLOT(20) BFME_C_SLOT(21) BFME_C_SLOT(22) BFME_C_SLOT(23) BFME_C_SLOT(24)
#undef BFME_C_SLOT
	virtual Rva001D88C0Horde *getHorde(); // +0x64
	virtual void slot26(); virtual void slot27(); virtual void slot28(); virtual void slot29();
	virtual void slot30(); virtual void slot31(); virtual void slot32();
	virtual Bool isValidContainerFor(const Object *obj, Bool checkCapacity); // +0x84
	virtual void addToContain(Object *obj); // +0x88
};

class CreateModuleInterface
{
public:
	virtual void slot00();
	virtual void onBuildComplete(); // +0x4
};

class BehaviorModuleInterface
{
public:
	virtual void slot00(); virtual void slot04(); virtual void slot08();
	virtual CreateModuleInterface *getCreate(); // +0xc
};

class BehaviorModule
{
public:
	unsigned char m_pad[0xc];
	BehaviorModuleInterface m_interface; // +0xc
};

class ExperienceTracker
{
public:
	Bool gainExpForLevel(int levelsToGain, Bool canScaleForBonus, Bool dontGiveExperience);
};

class AudioEventRTS
{
public:
	AudioEventRTS(const AsciiString &eventName, int ownerID);
	~AudioEventRTS();
	void setObjectID(ObjectID id);
	unsigned char m_storage[0x70];
};

class AudioManager
{
public:
#define BFME_A_SLOT(n) virtual void slot##n();
	BFME_A_SLOT(00) BFME_A_SLOT(01) BFME_A_SLOT(02) BFME_A_SLOT(03) BFME_A_SLOT(04)
	BFME_A_SLOT(05) BFME_A_SLOT(06) BFME_A_SLOT(07) BFME_A_SLOT(08) BFME_A_SLOT(09)
	BFME_A_SLOT(10) BFME_A_SLOT(11) BFME_A_SLOT(12) BFME_A_SLOT(13) BFME_A_SLOT(14)
	BFME_A_SLOT(15) BFME_A_SLOT(16)
#undef BFME_A_SLOT
	virtual void addAudioEvent(const AudioEventRTS *event); // +0x44
};

struct FindPositionOptions
{
	UnsignedInt flags;
	Real minRadius;
	Real maxRadius;
	union { Real minZ; Real startAngle; };
	union { Real maxZ; Real maxZDelta; };
	const Object *ignoreObject;
	const Object *sourceToPathToDest;
	const Object *relationshipObject;
	__forceinline FindPositionOptions()
	{
		flags = 0; minRadius = 0.0f; maxRadius = 0.0f; startAngle = -99999.9f; maxZDelta = 1e10f;
		ignoreObject = 0; sourceToPathToDest = 0; relationshipObject = 0;
	}
};

extern ThingFactory *TheThingFactory;
extern TerrainLogic *TheTerrainLogic;
extern GameLODManager *TheGameLODManager;
extern ScriptEngine *TheScriptEngine;
extern AudioManager *TheAudio;
#define Rva01336E50EmptyString AsciiString::TheEmptyString

// File-local so that the static and its guard flag (0x012EF720) stay file-local too; inlined into reallyCreate.
static __forceinline const ThingTemplate *&genericDebrisTemplate()
{
	static const ThingTemplate *debrisTemplate = TheThingFactory->findTemplate("GenericDebris");
	return debrisTemplate;
}

int GetGameLogicRandomValue(int lo, int hi, char *file, int line);
Real GetGameLogicRandomValueReal(Real lo, Real hi, char *file, int line);
Bool findPositionAround(const Coord3D *center, const FindPositionOptions *options, Coord3D *result);

class ObjectCreationNugget
{
public:
	virtual ~ObjectCreationNugget();
};

class GenericObjectCreationNugget : public ObjectCreationNugget
{
public:
	// Zero Hour doStuffToObj; see identity_evidence/001d9630-method-name.md
	void rva001D9630(Object *obj, const AsciiString &name, const Coord3D *pos, const Matrix3D *mtx, Real orientation, const Object *sourceObj, UnsignedInt lifetimeFrames, int index) const;

	_STL::vector<AsciiString> m_names; // +0x4
	AsciiString m_putInContainer; // +0x10
	unsigned char m_animSets[0xc]; // +0x14
	void *m_fxFinal; // +0x20
	AsciiString m_particleSysName; // +0x24
	int m_debrisToGenerate; // +0x28
	unsigned char m_pad02c[0x7c - 0x2c];
	int m_fadeFrames; // +0x7c
	AsciiString m_fadeSoundName; // +0x80
	Real m_minDistanceAFormation; // +0x84
	Real m_minDistanceBFormation; // +0x88
	Real m_maxDistanceFormation; // +0x8c
	int m_objectCount; // +0x90
	unsigned char m_bounceSound[0x70]; // +0x94
	Bool m_requiresLivePlayer; // +0x104
	Bool m_ignoreCommandPointLimit; // +0x105
	Bool m_inheritAttributesFromSource; // +0x106
	Bool m_inheritScriptingName; // +0x107
	Bool m_useJustBuiltFlag; // +0x108
	Bool m_containInsideSourceObject; // +0x109
	Bool m_preserveLayer; // +0x10a
	Bool m_ignoreAllObjects; // +0x10b
	Bool m_ignoreAllyUnits; // +0x10c
	Bool m_ignoreEnemyUnits; // +0x10d
	unsigned char m_pad10e[2];
	int m_startingBusyTime; // +0x110
	Bool m_nameAreObjects; // +0x114
	Bool m_okToChangeModelColor; // +0x115
	Bool m_orientInForceDirection; // +0x116
	Bool m_spreadFormation; // +0x117
	Bool m_fadeIn; // +0x118
	Bool m_fadeOut; // +0x119
	Bool m_inheritsVeterancy; // +0x11a
	Bool m_skipIfSignificantlyAirborne; // +0x11b
	int m_veterancyLevel; // +0x11c

	enum EmitRva001D88C0 { EMIT_RVA001D88C0 };
	GenericObjectCreationNugget(EmitRva001D88C0); // TU-local, absent from retail: emits the vtable, whose create reaches the in-class body
	virtual void create(const Object *s, const Object *t, UnsignedInt f) const
	{
		if (s) {
			if (m_skipIfSignificantlyAirborne && s->isKindOf(KINDOF_TREE))
				return;
			rva001D88C0(s->getPosition(), (const Matrix3D *)s, 0.0f, s, f);
		}
	}
	_STL::vector<Object *> rva001D88C0(const Coord3D *pos, const Matrix3D *mtx, Real orientation, const Object *sourceObj, UnsignedInt lifetimeFrames) const
	{
		const ThingTemplate *&debrisTemplate = genericDebrisTemplate();

		_STL::vector<Object *> objects;
		objects.clear();

		if (m_names.size() <= 0)
			return objects;

		if (m_requiresLivePlayer && (!sourceObj || !sourceObj->getControllingPlayer()->isPlayerActive()))
			return objects; // don't spawn useful objects for dead players.  Avoid the zombie units from Yuri's.

		// Object type debris might need this information to process visual UpgradeModules.
		Object *debris = NULL;
		Team *debrisOwner = NULL;
		if (sourceObj)
			debrisOwner = sourceObj->getControllingPlayer()->getDefaultTeam();

		Object *container = NULL;
		if (m_putInContainer.isNotEmpty())
		{
			const ThingTemplate *containerTmpl = TheThingFactory->findTemplate(m_putInContainer);
			if (containerTmpl)
			{
				if (containerTmpl->isKindOf(KINDOF_OPTIMIZED_PROP) || containerTmpl->isKindOf(KINDOF_TREE) || containerTmpl->isKindOf(KINDOF_SHRUB))
				{
					Matrix3D rows(*mtx);
					rows[2][3] = 0.0f; rows[1][3] = 0.0f; rows[0][3] = 0.0f;
					Real scale = containerTmpl->m_3c0;
					if (containerTmpl->isKindOf(KINDOF_TREE))
						TheTerrainLogic->placeTree(containerTmpl, pos, &rows, scale);
					else if (containerTmpl->isKindOf(KINDOF_SHRUB))
						TheTerrainLogic->addShrub(containerTmpl, pos, &rows, scale);
					else
						TheTerrainLogic->addProp(containerTmpl, pos, &rows, scale);
				}
				else
				{
					container = TheThingFactory->newObject(containerTmpl, debrisOwner, BitFlags<86>(), 0);
					container->setProducer(sourceObj);
				}
			}
		}

		for (int nn = 0; nn < m_debrisToGenerate; nn++)
		{
			int hi = m_names.size() - 1;
			int pick = GetGameLogicRandomValue(0, hi, "F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\Object\\ObjectCreationList.cpp", 1373);

			const ThingTemplate *tmpl;
			if (m_nameAreObjects)
			{
				Player *player = sourceObj->getControllingPlayer();
				tmpl = TheThingFactory->findTemplate(m_names[pick]);
				if (!tmpl)
					continue;
				if (!m_ignoreCommandPointLimit)
				{
					if (!player->m_030.ok((Rva000C7CD0Obj *)tmpl, 1))
						return objects;
				}
				if (tmpl->m_maxSimultaneousOfType != 0)
				{
					int count;
					player->countObjectsByThingTemplate(1, &tmpl, true, &count, false);
					if ((UnsignedInt)count >= tmpl->m_maxSimultaneousOfType)
						return objects;
				}
			}
			else
			{
				//this is using the generic debris type so it's probably safe to
				//remove if requested by the GameLOD manager.
				if (TheGameLODManager->isDebrisSkipped())
					continue;
				tmpl = debrisTemplate;
			}
			if (!tmpl)
				continue;

			if (tmpl->isKindOf(KINDOF_OPTIMIZED_PROP) || tmpl->isKindOf(KINDOF_TREE) || tmpl->isKindOf(KINDOF_SHRUB))
			{
				Matrix3D rows(*mtx);
				rows[2][3] = 0.0f; rows[1][3] = 0.0f; rows[0][3] = 0.0f;
				Real scale = tmpl->m_3c0;
				if (tmpl->isKindOf(KINDOF_TREE))
					TheTerrainLogic->placeTree(tmpl, pos, &rows, scale);
				else if (tmpl->isKindOf(KINDOF_SHRUB))
					TheTerrainLogic->addShrub(tmpl, pos, &rows, scale);
				else
					TheTerrainLogic->addProp(tmpl, pos, &rows, scale);
				continue;
			}

			debris = TheThingFactory->newObject(tmpl, debrisOwner, BitFlags<86>(), 0);
			objects.push_back(debris);

			Drawable *draw = debris->getDrawable();
			if (m_inheritAttributesFromSource && draw)
				draw->applyPendingModelConditionFlags(true);

			if (m_nameAreObjects && m_inheritScriptingName && sourceObj && !sourceObj->getName().isEmpty())
				if (m_debrisToGenerate == 1)
					TheScriptEngine->transferObjectName(sourceObj->getName(), debris);

			if (m_preserveLayer && sourceObj && container == NULL)
			{
				int layer = sourceObj->getLayer();
				if (layer != LAYER_GROUND)
					debris->setLayer((PathfindLayerEnum)layer);
			}

			if (container != NULL && container->getContain() != NULL && container->getContain()->isValidContainerFor(debris, true))
				container->getContain()->addToContain(debris);

			// if we want the objects being created to appear in a spread formation
			// PLEASE NOTE --> if/when the object placement logic is modified so that
			// objects that are placed in the same location are no longer placed in a
			// diagonal line but rather in random locations nearby, this logic will no
			// longer be necessary and can be taken out -- amit
			if (m_spreadFormation)
			{
				UnsignedInt flags = 0x80;
				Coord3D resultPos;
				FindPositionOptions fpOptions;
				fpOptions.minRadius = GetGameLogicRandomValueReal(m_minDistanceAFormation, m_minDistanceBFormation, "F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\Object\\ObjectCreationList.cpp", 1482);
				fpOptions.maxRadius = m_maxDistanceFormation;
				if (m_ignoreAllObjects)
					flags |= 0x4;
				if (m_ignoreEnemyUnits)
					flags |= 0x20;
				if (m_ignoreAllyUnits)
					flags |= 0x8;
				fpOptions.flags = flags;
				if (!findPositionAround(pos, &fpOptions, &resultPos))
					resultPos = *sourceObj->getPosition();
				rva001D9630(debris, m_names[pick], &resultPos, mtx, orientation, sourceObj, lifetimeFrames, nn);
			}
			else
			{
				// do stuff to contained objects too
				rva001D9630(debris, m_names[pick], pos, mtx, orientation, sourceObj, lifetimeFrames, nn);
			}

			for (BehaviorModule **m = debris->getBehaviorModules(); *m; ++m)
			{
				CreateModuleInterface *create = (*m)->m_interface.getCreate();
				if (create)
					create->onBuildComplete();
			}

			if (m_veterancyLevel > 0)
				debris->getExperienceTracker()->gainExpForLevel(m_veterancyLevel, true, false);

			debris->setProducer(sourceObj);

			if (m_fadeIn)
			{
				AudioEventRTS fadeAudioEvent(m_fadeSoundName, 0);
				fadeAudioEvent.setObjectID(sourceObj->getID());
				TheAudio->addAudioEvent(&fadeAudioEvent);
				if (debris->isKindOf(KINDOF_HORDE))
				{
					ContainModuleInterface *contain = debris->getContain();
					Rva001D88C0Horde *horde;
					if (contain && (horde = contain->getHorde()) != NULL)
					{
						ContainedItemsList members(*horde->getMembers());
						for (ContainedItemsList::iterator it = members.begin(); it != members.end(); ++it)
						{
							if (*it)
								(*it)->getDrawable()->bfmeDelayB(m_fadeFrames);
						}
					}
				}
				else
				{
					debris->getDrawable()->bfmeDelayB(m_fadeFrames);
				}
			}

			if (m_fadeOut)
			{
				AudioEventRTS fadeAudioEvent(m_fadeSoundName, 0);
				fadeAudioEvent.setObjectID(sourceObj->getID());
				TheAudio->addAudioEvent(&fadeAudioEvent);
				debris->getDrawable()->bfmeDelayA(m_fadeFrames);
			}

		}

		if (container)
		{
			rva001D9630(container, Rva01336E50EmptyString, pos, mtx, orientation, sourceObj, lifetimeFrames, 0);
			container->setProducer(sourceObj);
		}

		return objects;
	}
};

GenericObjectCreationNugget::GenericObjectCreationNugget(EmitRva001D88C0) {}

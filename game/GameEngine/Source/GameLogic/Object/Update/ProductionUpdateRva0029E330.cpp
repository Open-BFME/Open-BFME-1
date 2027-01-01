// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Iinputs/reference/shims/stringbaseunicode /Igame/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include
// ProductionUpdate::update, 0x0029E330 (4,685 bytes), the UpdateModuleInterface
// entry of the production queue. Ported from the BFME 2 body in
// ProductionUpdateQueue.cpp with this game's offsets; names of the form rvaXXXXXXXX
// are callees whose real names are not known yet.
// stlport
#define _STLP_NO_EXCEPTIONS 1
#include "../../../../../Libraries/Source/string/StringBase.h"
template <> inline const char *StringBase<char>::str() const {
  static const char TheNullChr = 0;
  return m_data ? m_data->data : &TheNullChr;
}
template <>
inline const unsigned short *StringBase<unsigned short>::str() const {
  static const unsigned short TheNullChr = 0;
  return m_data ? m_data->data : &TheNullChr;
}
#include "ascii_string.h"
#include "basetype.h"
#include <bitset>
#include <list>
#include <vector>
#include <wchar.h>
#include "Common/UnicodeString.h"
#include <string.h>
inline UnicodeString::~UnicodeString() {
  ((StringBase<wchar_t> *)this)->releaseBuffer();
}
template <> inline __declspec(noinline) bool StringBase<char>::isEmpty() const {
  return m_data == 0 || m_data->length == 0;
}

enum ObjectID { INVALID_ID = 0 };
enum NameKeyType { NAMEKEY_INVALID = 0 };
enum UpdateSleepTime { UPDATE_SLEEP_NONE = 1 };
enum DisabledType { DISABLED_3 = 3 };
enum UpgradeStatusType { UPGRADE_STATUS_COMPLETE = 2 };
enum RadarEventType { RADAR_EVENT_UPGRADE = 2 };
enum ObjectShroudStatus { OBJECTSHROUD_FOGGED = 3 };
enum EvaMessage { EVA_6 = 6, EVA_13 = 13 };
enum CommandSourceType { CMD_FROM_AI = 2 };
enum ExitDoorType { DOOR_1 = 0, DOOR_COUNT_MAX = 4, DOOR_NONE_AVAILABLE = -1 };
enum ProductionType { PRODUCTION_INVALID, PRODUCTION_UNIT, PRODUCTION_UPGRADE, PRODUCTION_HORDE_UNIT };

class Object; class Player; class Team; class Drawable; class Upgrade; class UpgradeTemplate; class ThingTemplate;
class Module; class ExitInterface; class FXList; class PickAndPlayInfo; class BfmeThingEM; class BfmePosTP; class BfmeArg1158;
struct Rva000C7CD0Obj; struct Rva000FA140Source; struct Rva0029C380Record;

template <int N> class BitFlags {
public:
  enum BogusInitType { kInit = 0 };
  BitFlags() { clear(); }
  BitFlags(BogusInitType, int);
  __forceinline void set(unsigned i, bool v = true) { if (v) m_words[i >> 5] |= 1u << (i & 31); else m_words[i >> 5] &= ~(1u << (i & 31)); }
  __forceinline void clear() { for (int i = 0; i < (N + 31) / 32; ++i) m_words[i] = 0; }
  unsigned test(int i) const { return m_words[i >> 5] & (1u << (i & 31)); }
  unsigned m_words[(N + 31) / 32];
};
typedef BitFlags<320> ModelConditionFlags;


class NameKeyGenerator { public: NameKeyType nameToKey(const char *); };
extern NameKeyGenerator *TheNameKeyGenerator;

#include "../../../../../Libraries/Source/templates/templates_referenceptr.h"
class AudioEventInfo;

class AudioEventRTS {
public:
  AudioEventRTS(const ReferencePtr<const AudioEventInfo> &, ObjectID);
  AudioEventRTS(const AudioEventRTS &);
  virtual ~AudioEventRTS();
  AudioEventRTS &operator=(const AudioEventRTS &);
  void setPlayerIndex(int);
  void setObjectID(ObjectID);
private:
  char unknown04[108];
};
class AudioManager { public: virtual void slot00(); virtual void slot04(); virtual void slot08(); virtual void slot0c(); virtual void slot10(); virtual void slot14(); virtual void slot18(); virtual void slot1c(); virtual void slot20(); virtual void slot24(); virtual void slot28(); virtual void slot2c(); virtual void slot30(); virtual void slot34(); virtual void slot38(); virtual void slot3c(); virtual void slot40(); virtual int addAudioEvent(const AudioEventRTS *); virtual void slot48(); virtual void removeAudioEvent(int); virtual void slot50(); virtual void slot54(); virtual void slot58(); virtual bool isValidAudioEvent(const AudioEventRTS *); virtual void slot60(); virtual void slot64(); virtual void slot68(); virtual void slot6c(); virtual void slot70(); virtual void slot74(); virtual void slot78(); virtual void slot7c(); virtual void slot80(); virtual void slot84(); virtual void slot88(); virtual void slot8c(); virtual void slot90(); virtual void slot94(); virtual void slot98(); virtual void slot9c(); virtual void slota0(); virtual void slota4(); virtual void slota8(); virtual void slotac(); virtual bool isCurrentlyPlaying(int); };
extern AudioManager *TheAudio;
class Eva { public: bool setShouldPlay(EvaMessage, const Coord3D *); };
extern Eva *TheEva;
class Radar { public: void createEvent(const Coord3D *, RadarEventType, float); };
extern Radar *TheRadar;
class GameTextInterface { public: virtual void slot00(); virtual void slot04(); virtual void slot08(); virtual void slot0c(); virtual void slot10(); virtual void slot14(); virtual void slot18(); virtual void slot1c(); virtual void slot20(); virtual void slot24(); virtual UnicodeString fetch(const char *, bool *exists = 0); };
extern GameTextInterface *TheGameText;
class InGameUI { public: virtual void slot00(); virtual void slot04(); virtual void slot08(); virtual void slot0c(); virtual void slot10(); virtual void slot14(); virtual void slot18(); virtual void slot1c(); virtual void slot20(); virtual void slot24(); virtual void slot28(); virtual void slot2c(); virtual void slot30(); virtual void message(UnicodeString, ...); virtual void slot38(); virtual void slot3c(); virtual void slot40(); virtual void slot44(); virtual void slot48(); virtual void slot4c(); virtual void slot50(); virtual void slot54(); virtual void slot58(); virtual void slot5c(); virtual void slot60(); virtual void slot64(); virtual void slot68(); virtual void slot6c(); virtual void slot70(); virtual void slot74(); virtual void slot78(); virtual void slot7c(); virtual void slot80(); virtual void slot84(); virtual void slot88(); virtual void slot8c(); virtual void slot90(); virtual void slot94(); virtual void slot98(); virtual void slot9c(); virtual void slota0(); virtual void slota4(); virtual void slota8(); virtual void slotac(); virtual void slotb0(); virtual void slotb4(); virtual void slotb8(); virtual void slotbc(); virtual void slotc0(); virtual void slotc4(); virtual void slotc8(); virtual void slotcc(); virtual void slotd0(); virtual void slotd4(); virtual void slotd8(); virtual void slotdc(); virtual void slote0(); virtual void slote4(); virtual void slote8(); virtual void slotec(); virtual void slotf0(); virtual void slotf4(); virtual void slotf8(); virtual void slotfc(); virtual void slot100(); virtual Drawable *getFirstSelectedDrawable(); };
extern InGameUI *TheInGameUI;
class ScriptEngine { public: virtual void slot00(); virtual void slot04(); virtual void slot08(); virtual void slot0c(); virtual void slot10(); virtual void slot14(); virtual void slot18(); virtual void slot1c(); virtual void slot20(); virtual void slot24(); virtual void slot28(); virtual void slot2c(); virtual void slot30(); virtual void slot34(); virtual void slot38(); virtual void slot3c(); virtual void slot40(); virtual void slot44(); virtual void slot48(); virtual void slot4c(); virtual void slot50(); virtual void slot54(); virtual void slot58(); virtual void slot5c(); virtual void slot60(); virtual void slot64(); virtual void slot68(); virtual void slot6c(); virtual void slot70(); virtual void slot74(); virtual void slot78(); virtual void slot7c(); virtual void slot80(); virtual void slot84(); virtual void slot88(); virtual void slot8c(); virtual void slot90(); virtual void slot94(); virtual void notifyOfCompletedUpgrade(int, const AsciiString &, ObjectID); };
extern ScriptEngine *TheScriptEngine;
class FXList { public: static void doFXObj(const FXList *, const Object *, const Object *); };
class FXListStore { public: const FXList *findFXList(const char *) const; };
extern FXListStore *TheFXListStore;
class UpgradeCenter { public: const UpgradeTemplate *findUpgrade(const AsciiString &) const; };
extern UpgradeCenter *TheUpgradeCenter;
class ControlBar { public: void markUIDirty_LocalView() { m_uiDirty = true; } char m_unmodelled_00[0x24]; bool m_uiDirty; };
extern ControlBar *TheControlBar;
class ExperienceLevelSystem { public: void gainLevels(Object *, int, bool); };
extern ExperienceLevelSystem *TheExperienceLevelSystem;
class ThingFactory { public:
  const ThingTemplate *findTemplate(const AsciiString &);
  Object *newObject(const ThingTemplate *, Team *, const BitFlags<86> &, unsigned int);
};
extern ThingFactory *TheThingFactory;
class BfmeGlobFEA { public: void bfmeCallFEA(void *, int); };
class GameLogic { public:
  unsigned getFrame() const { return m_frame; }
  Object *findObjectByID(ObjectID);
  void setHandle(Object *o, int v) { ((BfmeGlobFEA *)this)->bfmeCallFEA(o, v); }
  char m_unmodelled_00[0x3c]; unsigned m_frame;
};
extern GameLogic *TheGameLogic;
class ExperienceTracker { public: bool isAcceptingExperiencePoints() const; void addExperiencePoints(float, bool, bool, bool, bool); char m_unmodelled_00[0x28]; int m_level28; };
class Overridable { public: const Overridable *getFinalOverride() const; };

class ThingTemplate { public:
  int calcTimeToBuild(const Player *, int) const;
  int calcCostToBuild(const Player *, int) const;
  const AudioEventRTS *getSound(int) const;
  void *m_vptr; Overridable *m_nextOverride; char m_unmodelled_08[0x2e8 - 8];
  _STL::vector<AsciiString> m_auxiliaryNames; float m_buildFadeInOnCreateTime;
};
class Rva0029C410 { public: AsciiString rva0029C410(); };
class Rva0029C440 { public: AsciiString rva0029C440(int index); };

class UpgradeTemplate { public:
  int calcTimeToBuild(Player *) const; int calcCostToBuild(Player *, const ThingTemplate *) const;
  int getUpgradeType() const { return m_type; } const AsciiString &getUpgradeName() const { return m_name; }
  void *m_vptr; int m_type; AsciiString m_name; int m_unmodelled_0c; AsciiString m_displayNameLabel;
  char m_unmodelled_14[0x28 - 0x14]; char m_researchSound[0x70]; char m_unitSpecificSound[0x70];
};
class Rva000F9780 { public: float method(int); };
class ProductionEntry; class ThingTemplate;
class Rva000F95C0 { public: void *lookup(int); int rva000FA8B0(const ThingTemplate *, int); Object *rva000FAB10(int, const Coord3D *); };
class Rva000C7CD0 { public: unsigned char ok(Rva000C7CD0Obj *, int); };
class Gen_000D5110 { public: bool bfmeAllows(const BfmeThingEM *) const; };
class Gen_000E8AF0 { public: void bfmeAddTotal(int); };
class Rva000C9530 { public: void wrap(int, int); };
class Player { public:
  float getProductionTimeChangePercent(const AsciiString &) const;
  Upgrade *addUpgrade(const UpgradeTemplate *, UpgradeStatusType);
  bool allowedToBuild(const ThingTemplate *t) const { return ((const Gen_000D5110 *)this)->bfmeAllows((const BfmeThingEM *)t); }
  Rva000C7CD0 *buildGate() { return (Rva000C7CD0 *)m_unmodelled_30; }
  int getPlayerIndex() const { return m_playerIndex; }
  Rva000F95C0 *revivalTracker() { return (Rva000F95C0 *)m_revivalTracker; }
  Gen_000E8AF0 *scoreKeeper() { return (Gen_000E8AF0 *)m_scoreKeeper; }
  char m_unmodelled_00[0x24]; int m_playerIndex; char m_unmodelled_28[8]; char m_unmodelled_30[0x230 - 0x30]; Team *m_defaultTeam;
  char m_unmodelled_234[0x348 - 0x234]; char m_scoreKeeper[0x684 - 0x348]; char m_revivalTracker[4];
};
class PlayerList { public: Player *getLocalPlayer() const { return m_local; } char m_unmodelled_00[0xc]; Player *m_local; };
extern PlayerList *ThePlayerList;

class Gen_00410d20 { public: void m(); };
class BfmeThing923B { public: void bfmeGo923B(char); };
class BfmeOwner1158 { public: void bfmeSubEAll1158(BfmeArg1158 *); };
class DrawableApplyPendingThunk { public: void apply(bool); };
class Drawable { public:
  void setDrawableHidden(bool); void rva00411DD0(bool); void bfmeDelayB(int);
  void rva00410D20() { ((Gen_00410d20 *)this)->m(); }
  Object *getObject() const { return m_object; }
  char m_unmodelled_00[0xfc]; Object *m_object;
};
class GameMessage { public: enum Type { MSG_7DA = 0x7da, MSG_7E2 = 0x7e2 }; };
bool pickAndPlayUnitVoiceResponse(const _STL::list<Drawable *> *, GameMessage::Type, PickAndPlayInfo *);

class CreateModuleInterface { public: virtual void slot00(); virtual void onBuildComplete(); };
class BehaviorModuleInterface { public: virtual void slot00(); virtual void slot04(); virtual void slot08(); virtual CreateModuleInterface *getCreate(); };
class ModuleHead { public: virtual void slot00(); const void *m_moduleData; Object *m_object; };
class BehaviorModule : public ModuleHead, public BehaviorModuleInterface { public: };
class RespawnUpdate { public: void rva002A1F80(Object *); };
class AICommandInterface { public: void aiMoveToPosition(const Coord3D *, CommandSourceType); };
class AIUpdateInterface { public: virtual void slot00(); virtual void slot04(); virtual void slot08(); virtual void slot0c(); virtual void slot10(); virtual void slot14(); virtual void slot18(); virtual void slot1c(); virtual void slot20(); virtual void slot24(); virtual void slot28(); virtual void slot2c(); virtual void slot30(); virtual void slot34(); virtual void slot38(); virtual void slot3c(); virtual void slot40(); virtual void slot44(); virtual void slot48(); virtual void slot4c(); virtual void slot50(); virtual void slot54(); virtual void slot58(); virtual void slot5c(); virtual void slot60(); virtual void slot64(); virtual void slot68(); virtual void slot6c(); virtual void slot70(); virtual void slot74(); virtual void slot78(); virtual void slot7c(); virtual void slot80(); virtual void slot84(); virtual void slot88(); virtual void slot8c(); virtual void slot90(); virtual void slot94(); virtual void slot98(); virtual void slot9c(); virtual void slota0(); virtual void slota4(); virtual void slota8(); virtual void slotac(); virtual void slotb0(); virtual void slotb4(); virtual void slotb8(); virtual void slotbc(); virtual void slotc0(); virtual void slotc4(); virtual void slotc8(); virtual void slotcc(); virtual void slotd0(); virtual void slotd4(); virtual void slotd8(); virtual void slotdc(); virtual void slote0(); virtual void slote4(); virtual void slote8(); virtual void slotec(); virtual void slotf0(); virtual void slotf4(); virtual void slotf8(); virtual void slotfc(); virtual void slot100(); virtual void slot104(); virtual void slot108(); virtual void slot10c(); virtual void slot110(); virtual void slot114(); virtual void slot118(); virtual void slot11c(); virtual void slot120(); virtual void slot124(); virtual void slot128(); virtual void slot12c(); virtual bool slotAI130(); char m_unmodelled_04[0x1c]; AICommandInterface m_command; };
class ExitInterface { public: virtual void slot00(); virtual ExitDoorType reserveDoorForExit(const ThingTemplate *, Object *); virtual void exitObjectViaDoor(Object *, ExitDoorType); virtual void slot0c(); virtual void slot10(); virtual void slot14(); virtual void slot18(); virtual void slot1c(); virtual void slot20(); virtual void slot24(); virtual bool getExitPosition(Coord3D &, float &); virtual void notifyProductionBurstFinished(); };
class HordeContainInterface { public: virtual void slot00(); virtual void slot04(); virtual void slot08(); virtual void slot0c(); virtual void slot10(); virtual void slot14(); virtual void slot18(); virtual void slot1c(); virtual void slot20(); virtual AsciiString getTemplateName(); virtual int getExtraCount(); };
class ContainModuleInterface { public: virtual void slot00(); virtual void slot04(); virtual void slot08(); virtual void slot0c(); virtual void slot10(); virtual void slot14(); virtual void slot18(); virtual void slot1c(); virtual void slot20(); virtual void slot24(); virtual void slot28(); virtual void slot2c(); virtual void slot30(); virtual void slot34(); virtual void slot38(); virtual void slot3c(); virtual void slot40(); virtual void slot44(); virtual void slot48(); virtual void slot4c(); virtual void slot50(); virtual void slot54(); virtual void slot58(); virtual void slot5c(); virtual void slot60(); virtual int slotContain64(); virtual HordeContainInterface *getHorde(); };
class BfmeHostTP { public: void bfmeSetPositionTP(const BfmePosTP *, bool); };
class Rva001BE220Receiver { public: void dispatch(int, unsigned int); };
class Rva000FA140 { public: void merge(const Rva000FA140Source &); };

class Thing { public:
  virtual void slot00(); virtual void slot04(); virtual void slot08(); virtual void slot0c(); virtual void slot10(); virtual void slot14(); virtual void slot18(); virtual void slot1c(); virtual void slot20(); virtual void slot24(); virtual Drawable *getDrawable();
  const ThingTemplate *getTemplate() const; void setOrientation(float); void setPosition(const Coord3D *);
  const ThingTemplate *getTemplateInline() const { const ThingTemplate *t = m_template; if (t && t->m_nextOverride) t = (const ThingTemplate *)t->m_nextOverride->getFinalOverride(); return t; }
  const ThingTemplate *m_template;
};
class Object : public Thing { public:
  int getPlayerIndex() const { return getControllingPlayer()->m_playerIndex; }
  Player *getControllingPlayer() const; void notifyModelConditionChanged(); void clearAndSetModelConditionFlags(const BitFlags<320> &, const BitFlags<320> &);
  bool affectedByUpgrade(const UpgradeTemplate *) const; bool getAttributeModifierMultiplier(int, float *) const; ExitInterface *getObjectExitInterface() const;
  bool isLocallyControlled() const; void giveUpgrade(const UpgradeTemplate *); void setProducer(const Object *); ObjectShroudStatus getShroudedStatus(int) const;
  void updateUpgradeModules(); void setDisabledUntil(DisabledType, unsigned int); bool clearDisabled(DisabledType); void rva001CE740(int); Module *findModule(NameKeyType) const;
  void teleportTo(const Coord3D *p, bool b) { ((BfmeHostTP *)this)->bfmeSetPositionTP((const BfmePosTP *)p, b); }
  void setSpecialModelConditionState(int c, unsigned f) { ((Rva001BE220Receiver *)this)->dispatch(c, f); }
  __forceinline void setModelConditionBit(int c) { if (!modelConditionBits().test(c)) { modelConditionBits().set(c); notifyModelConditionChanged(); } }
  __forceinline void clearModelConditionBit(int c) { if (modelConditionBits().test(c)) { modelConditionBits().set(c, 0); notifyModelConditionChanged(); } }
  _STL::bitset<320> &modelConditionBits() { return (_STL::bitset<320> &)m_modelConditionFlags; }
  __forceinline void setModelConditionState(int c) { if (!m_modelConditionFlags.test(c)) { m_modelConditionFlags.set(c); notifyModelConditionChanged(); } }
  __forceinline void clearModelConditionState(int c) { if (m_modelConditionFlags.test(c)) { m_modelConditionFlags.set(c, false); notifyModelConditionChanged(); } }
  ObjectID getID() const { return m_id; } ExperienceTracker *getExperienceTracker() const { return m_experience; } ContainModuleInterface *getContain() const { return m_contain; }
  AIUpdateInterface *getAI() const { return m_ai; } const Coord3D *getPosition() const { return &m_position; }
  char m_unmodelled_08[0x38 - 8]; Coord3D m_position; char m_unmodelled_44[0x74 - 0x44]; ObjectID m_id; ObjectID m_producerID; char m_unmodelled_7c[0x90 - 0x7c]; unsigned m_status;
  char m_unmodelled_94[0x110 - 0x94]; BitFlags<320> m_modelConditionFlags; char m_unmodelled_138[0x1f0 - 0x138]; BehaviorModule **m_behaviors; char m_unmodelled_1f4[0x1fc - 0x1f4]; ContainModuleInterface *m_contain;
  int m_unmodelled_200; AIUpdateInterface *m_ai; char m_unmodelled_208[8]; ExperienceTracker *m_experience; char m_unmodelled_214[0x258 - 0x214]; float m_float258; char m_unmodelled_25c[0x344 - 0x25c]; unsigned char m_flag344; char m_unmodelled_345[0x370 - 0x345]; int m_int370;
};

class ProductionEntry { public:
  virtual ~ProductionEntry();
  int getProductionQuantityRemaining() const { return m_productionQuantityTotal - m_productionQuantityProduced; }
  void setExitDoor(ExitDoorType d) { m_exitDoor = d; }
  void setHorde(const ThingTemplate *t, int n) { m_objectToProduce = t; m_productionQuantityTotal = n; special = true; m_cost = 0; }
  void oneProductionSuccessful() { ++m_productionQuantityProduced; }
  int getType() const { return m_type; } const ThingTemplate *getProductionObject() const { return m_objectToProduce; } int getProductionID() const { return m_productionID; }
  int m_type; const ThingTemplate *m_objectToProduce; const UpgradeTemplate *m_upgradeToResearch; int m_productionID; float m_percentComplete; float m_percentPerFrame;
  int m_framesUnderConstruction; int m_productionQuantityTotal; int m_productionQuantityProduced; int m_cost; int m_exitDoor; int field30; bool special; char m_unmodelled_35[3]; int m_int38; ProductionEntry *m_next; ProductionEntry *m_prev;
};
struct DoorInfo { unsigned m_doorOpenedFrame, m_doorWaitOpenFrame, m_doorClosedFrame; bool m_holdOpen; };

struct ProductionUpdateModuleData {
  char m_unmodelled_00[8]; int m_numDoorAnimations; char m_unmodelled_0c[0x18 - 0xc]; unsigned m_constructionCompleteDuration; char m_unmodelled_1c[0x30 - 0x1c]; bool m_noExperience; char m_unmodelled_31[3];
  unsigned m_unsigned34, m_unsigned38; bool m_bool3c; bool m_bool3d; char m_unmodelled_3e[2]; AsciiString m_name40; ReferencePtr<const AudioEventInfo> m_sound44;
};
class Rva0029C380 { public: Rva0029C380Record *m0029C380(); };
class BfmeThingFEA { public: void bfmeGoFEA(void *); };
class UpdateModuleInterface { public: virtual UpdateSleepTime update(); };
class ProductionUpdateInterface { public: virtual void slot00(); virtual void slot04(); virtual void slot08(); virtual void slot0c(); virtual void cancelUpgrade(const UpgradeTemplate *); };
class UpdateModule : public BehaviorModule, public UpdateModuleInterface { public: char m_unmodelled_14[0xc]; };

class ProductionUpdate : public UpdateModule, public ProductionUpdateInterface {
public:
  virtual UpdateSleepTime update();
protected:
  void updateDoors(); void removeFromProductionQueue(ProductionEntry *);
  const ProductionUpdateModuleData *getProductionUpdateModuleData() const { return (const ProductionUpdateModuleData *)m_moduleData; }
  Object *getObject() const { return m_object; }
  ProductionEntry *firstEntry() { return (ProductionEntry *)((Rva0029C380 *)this)->m0029C380(); }
  void onCreated(Object *o) { ((BfmeThingFEA *)this)->bfmeGoFEA(o); }
  char m_unmodelled_24[0x38 - 0x24]; unsigned m_constructionCompleteFrame; DoorInfo m_doors[4];
  BitFlags<320> m_clearFlags; BitFlags<320> m_setFlags; bool m_flagsDirty; char m_unmodelled_cd[3]; unsigned m_unsignedD0; bool m_boolD4; char m_unmodelled_d5[3];
  ObjectID m_objectD8; _STL::list<int> m_listDC; unsigned m_unsignedE0; int m_audioE4;
};
static const unsigned theDoorOpeningFlags[4] = {21, 25, 29, 33};
static const unsigned theDoorClosingFlags[4] = {22, 26, 30, 34};
static const unsigned theDoorWaitingOpenFlags[4] = {23, 27, 31, 35};

static inline Object *drawableObject(Drawable *d) { return d ? d->getObject() : 0; }
static inline void zero(Coord3D &c) { c.x = 0.0f; c.y = 0.0f; c.z = 0.0f; }

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

UpdateSleepTime ProductionUpdate::update()
{
	static NameKeyType respawnKey = TheNameKeyGenerator->nameToKey( "RespawnUpdate" );
	const ProductionUpdateModuleData *d = getProductionUpdateModuleData();
	unsigned now = TheGameLogic->getFrame();
	Object *us = getObject();
	ExperienceTracker *experience = us->getExperienceTracker();
	ProductionEntry *production = firstEntry();

	if( us->getControllingPlayer() )
	{
		if( d->m_bool3d )
		{
			if( us->getControllingPlayer()->getProductionTimeChangePercent( d->m_name40 ) < 0.0f )
				us->setModelConditionBit( 299 );
			else
				us->clearModelConditionState( 299 );
		}
		if( d->m_sound44.m_obj )
		{
			if( us->getControllingPlayer()->getProductionTimeChangePercent( d->m_name40 ) < 0.0f && !( us->m_flag344 & 1 ) && !( us->m_status & 4 ) )
			{
				if( !TheAudio->isCurrentlyPlaying( m_audioE4 ) )
				{
					AudioEventRTS sound( d->m_sound44, us->getID() );
					sound.setPlayerIndex( us->getPlayerIndex() );
					m_audioE4 = TheAudio->addAudioEvent( &sound );
				}
			}
			else
			{
				TheAudio->removeAudioEvent( m_audioE4 );
				m_audioE4 = 1;
			}
		}
	}

	// update the door behaviors
	if( d->m_numDoorAnimations > 0 )
		updateDoors();

	if( m_unsignedE0 > 0 )
		--m_unsignedE0;

	// leave the construction complete condition when its time is up
	if( m_constructionCompleteFrame && now - m_constructionCompleteFrame > d->m_constructionCompleteDuration )
	{
		m_constructionCompleteFrame = 0;
		m_clearFlags.set( 73, 1 );
		m_setFlags.set( 73, 0 );
		m_flagsDirty = true;
	}

	// apply every pending model condition change at once
	if( m_flagsDirty == true )
	{
		us->clearAndSetModelConditionFlags( m_clearFlags, m_setFlags );
		m_clearFlags.clear();
		m_setFlags.clear();
		m_flagsDirty = false;
	}

	if( !production )
		return UPDATE_SLEEP_NONE;
	if( us->m_status & 0x80000 )
		return UPDATE_SLEEP_NONE;

	Player *player = us->getControllingPlayer();
	if( !player )
	{
		removeFromProductionQueue( production );
		delete production;
		return UPDATE_SLEEP_NONE;
	}

	if( production->m_type == PRODUCTION_UNIT && m_objectD8 == INVALID_ID && m_unsignedD0 <= 0 )
	{
		bool allowed = player->allowedToBuild( production->getProductionObject() );
		unsigned char available = player->buildGate()->ok( (Rva000C7CD0Obj *)production->getProductionObject(), 1 );
		if( ( !allowed || !available ) && !production->special )
		{
			if( !available && player == ThePlayerList->getLocalPlayer() )
				TheEva->setShouldPlay( EVA_13, 0 );
			return UPDATE_SLEEP_NONE;
		}
	}

	if( production->getType() == PRODUCTION_UPGRADE )
	{
		const UpgradeTemplate *upgrade = production->m_upgradeToResearch;
		if( upgrade && upgrade->getUpgradeType() == 1 && !getObject()->affectedByUpgrade( upgrade ) )
		{
			cancelUpgrade( upgrade );
			return UPDATE_SLEEP_NONE;
		}
	}

	++production->m_framesUnderConstruction;

	int totalProductionFrames;
	switch( production->m_type )
	{
		case PRODUCTION_UNIT:
			totalProductionFrames = production->m_objectToProduce->calcTimeToBuild( player, -1 );
			break;
		case PRODUCTION_UPGRADE:
			totalProductionFrames = production->m_upgradeToResearch->calcTimeToBuild( player );
			break;
		case PRODUCTION_HORDE_UNIT:
			totalProductionFrames = (int)player->revivalTracker()->lookup( production->m_productionID );
			break;
		default:
			totalProductionFrames = 1;
			break;
	}
	if( totalProductionFrames < 1 )
		totalProductionFrames = 1;
	float multiplier = 1.0f;
	if( getObject()->getAttributeModifierMultiplier( 12, &multiplier ) )
		totalProductionFrames = (int)( (float)totalProductionFrames / multiplier );

	production->m_percentComplete = (float)production->m_framesUnderConstruction / (float)totalProductionFrames * 100.0f;
	production->m_percentPerFrame = 100.0f / (float)totalProductionFrames;

	bool ready = false;
	if( production->m_type == PRODUCTION_HORDE_UNIT && player->revivalTracker() )
	{
		Rva000F95C0 *tracker = player->revivalTracker();
		if( ((Rva000F9780 *)tracker)->method( tracker->rva000FA8B0( production->getProductionObject(), production->getProductionID() ) ) >= 1.0f && m_unsignedE0 == 0 )
			ready = true;
	}
	else if( production->m_percentComplete >= 100.0f )
		ready = true;
	if( ready )
	{
		switch( production->m_type )
		{
		case PRODUCTION_UNIT:
		case PRODUCTION_HORDE_UNIT:
		{
			bool revival = production->m_type == PRODUCTION_HORDE_UNIT;
			ExitInterface *exitInterface = us->getObjectExitInterface();
			if( exitInterface )
			{
				int numberToTry = production->getProductionQuantityRemaining();
				for( int i = 0; i < numberToTry; ++i )
				{
					ExitDoorType exitDoor = (ExitDoorType)production->m_exitDoor;
					if( exitDoor == DOOR_NONE_AVAILABLE )
					{
						exitDoor = exitInterface->reserveDoorForExit( production->m_objectToProduce, 0 );
						production->m_exitDoor = exitDoor;
					}
					if( exitDoor == DOOR_NONE_AVAILABLE )
						continue;

					DoorInfo *door = ( exitDoor >= DOOR_1 && exitDoor < DOOR_COUNT_MAX ) ? &m_doors[ exitDoor ] : 0;
					if( d->m_numDoorAnimations > 0 && door )
					{
						if( door->m_doorOpenedFrame == 0 && door->m_doorWaitOpenFrame == 0 && door->m_doorClosedFrame == 0 )
						{
							door->m_doorOpenedFrame = now;
							m_setFlags.set( theDoorOpeningFlags[ exitDoor ] );
							m_flagsDirty = true;
						}
						else if( door->m_doorWaitOpenFrame != 0 )
							door->m_doorWaitOpenFrame = now;
						else if( door->m_doorClosedFrame != 0 )
						{
							door->m_doorWaitOpenFrame = now;
							m_clearFlags.set( theDoorOpeningFlags[ exitDoor ], 1 );
							m_clearFlags.set( theDoorClosingFlags[ exitDoor ], 1 );
							m_setFlags.set( theDoorOpeningFlags[ exitDoor ], 0 );
							m_setFlags.set( theDoorClosingFlags[ exitDoor ], 0 );
							m_setFlags.set( theDoorWaitingOpenFlags[ exitDoor ] );
							m_flagsDirty = true;
						}
					}

					if( m_constructionCompleteFrame == 0 )
					{
						m_constructionCompleteFrame = now;
						m_setFlags.set( 73 );
						m_flagsDirty = true;
					}

					if( d->m_numDoorAnimations != 0 && door && door->m_doorWaitOpenFrame == 0 )
						continue;

					Object *newObj;
					if( m_objectD8 == INVALID_ID )
					{
						Coord3D pos;
						zero( pos );
						float angle = 0.0f;
						bool havePosition = exitInterface->getExitPosition( pos, angle );
						BitFlags<86> mask;
						if( revival )
						{
							newObj = us->getControllingPlayer()->revivalTracker()->rva000FAB10( production->m_productionID, &pos );
							if( !newObj )
							{
								removeFromProductionQueue( production );
								delete production;
								return UPDATE_SLEEP_NONE;
							}
							GameLogic *logic = TheGameLogic;
							if( newObj->m_int370 != -1 )
								logic->setHandle( newObj, newObj->m_int370 );
							else
								logic->setHandle( newObj, us->m_int370 );
						}
						else
						{
							if( production->special )
								mask.set( 54 );
							Team *team = us->getControllingPlayer()->m_defaultTeam;
							newObj = TheThingFactory->newObject( production->m_objectToProduce, team, (const BitFlags<86> &)mask, 0 );
							if( !newObj )
							{
								removeFromProductionQueue( production );
								delete production;
								return UPDATE_SLEEP_NONE;
							}
							onCreated( newObj );
							if( d->m_unsigned34 > 0 )
								newObj->setSpecialModelConditionState( 0x129, d->m_unsigned34 );
							newObj->m_float258 = (float)production->m_cost;
							GameLogic *logic = TheGameLogic;
							logic->setHandle( newObj, us->m_int370 );
						}
						m_objectD8 = newObj->getID();
						newObj->setProducer( us );
						if( newObj->getDrawable() && us->getShroudedStatus( ThePlayerList->getLocalPlayer()->getPlayerIndex() ) >= OBJECTSHROUD_FOGGED )
							newObj->getDrawable()->setDrawableHidden( true );
						ExperienceTracker *newExperience = newObj->getExperienceTracker();
						if( d->m_bool3c && newExperience && experience->m_level28 >= 3 )
							TheExperienceLevelSystem->gainLevels( newObj, 1, false );
						if( experience && !d->m_noExperience && experience->isAcceptingExperiencePoints() )
						{
							int cost = production->m_objectToProduce->calcCostToBuild( 0, -1 );
							if( cost > 0 )
								experience->addExperiencePoints( (float)cost, true, true, true, false );
						}
						if( havePosition )
						{
							AIUpdateInterface *ai = newObj->getAI();
							if( ai && ai->slotAI130() )
							{
								pos.z += 500.0f;
								newObj->teleportTo( &pos, true );
								newObj->setOrientation( angle );
								ai->m_command.aiMoveToPosition( &pos, CMD_FROM_AI );
							}
							else
							{
								newObj->setOrientation( angle );
								newObj->teleportTo( &pos, true );
							}
						}
						if( production->field30 != -1 )
							((Rva000FA140 *)newObj)->merge( (const Rva000FA140Source &)BitFlags<192>( BitFlags<192>::kInit, production->field30 ) );
						newObj->updateUpgradeModules();
						Drawable *drawable = newObj->getDrawable();
						drawable->rva00410D20();
						((BfmeThing923B *)drawable)->bfmeGo923B( 1 );
						AudioEventRTS voiceCreated( *((ThingTemplate *)drawable)->getSound( 98 ) );
						voiceCreated.setObjectID( m_objectD8 );
						voiceCreated.setPlayerIndex( us->getControllingPlayer()->getPlayerIndex() );
						TheAudio->addAudioEvent( &voiceCreated );
						((Rva000C9530 *)us->getControllingPlayer())->wrap( (int)us, (int)newObj );
						for( BehaviorModule **m = newObj->m_behaviors; *m; ++m )
						{
							CreateModuleInterface *create = (*m)->getCreate();
							if( create )
								create->onBuildComplete();
						}
						if( production->m_productionQuantityTotal == production->getProductionQuantityRemaining() )
						{
							_STL::list<Drawable *> list;
							list.push_back( drawable );
							pickAndPlayUnitVoiceResponse( &list, GameMessage::MSG_7DA, 0 );
						}
						const ThingTemplate *thingTemplate = newObj->getTemplate();
						m_unsignedD0 = (int)( thingTemplate->m_buildFadeInOnCreateTime * 5.0f );
						newObj->setSpecialModelConditionState( 0xcf, m_unsignedD0 );
						newObj->setSpecialModelConditionState( 0x12c, 5 );
						newObj->setDisabledUntil( DISABLED_3, TheGameLogic->getFrame() + m_unsignedD0 );
						if( !revival )
						{
							Drawable *draw = newObj->getDrawable();
							if( draw )
							{
								((BfmeOwner1158 *)drawable)->bfmeSubEAll1158( (BfmeArg1158 *)m_unsignedD0 );
								((DrawableApplyPendingThunk *)draw)->apply( true );
							}
						}
						const _STL::vector<AsciiString> &names = thingTemplate->m_auxiliaryNames;
						if( !names.empty() && names.begin() != names.end() )
						{
							for( const AsciiString *it = names.begin(); it != names.end(); ++it )
							{
								const ThingTemplate *extraTemplate = TheThingFactory->findTemplate( *it );
								if( !extraTemplate )
									continue;
								Team *team = us->getControllingPlayer()->m_defaultTeam;
								Object *extra = TheThingFactory->newObject( extraTemplate, team, (const BitFlags<86> &)mask, 0 );
								onCreated( extra );
								if( exitInterface->getExitPosition( pos, angle ) )
								{
									extra->setPosition( &pos );
									extra->setOrientation( angle );
								}
								extra->getDrawable()->rva00411DD0( true );
								extra->setModelConditionState( 207 );
								newObj->setSpecialModelConditionState( 0x12c, 5 );
								int id = extra->getID();
								m_listDC.push_back( id );
							}
							m_boolD4 = false;
						}
						Module *respawn = newObj->findModule( respawnKey );
						if( revival && respawn )
						{
							((RespawnUpdate *)respawn)->rva002A1F80( us );
							m_unsignedE0 = 20;
							newObj->rva001CE740( TheGameLogic->getFrame() + 20 );
						}
					}
					else
					{
						newObj = TheGameLogic->findObjectByID( m_objectD8 );
						if( !newObj )
						{
							removeFromProductionQueue( production );
							delete production;
							return UPDATE_SLEEP_NONE;
						}
					}

					ContainModuleInterface *contain = newObj->getContain();
					HordeContainInterface *horde = contain ? contain->getHorde() : 0;
					if( horde )
					{
						const ThingTemplate *hordeTemplate = TheThingFactory->findTemplate( horde->getTemplateName() );
						int extraCount = horde->getExtraCount();
						if( horde && hordeTemplate )
						{
							// keeps the production entry's reload inside this branch, as retail has it
							_ReadWriteBarrier();
							production->m_objectToProduce = hordeTemplate;
							production->m_productionQuantityTotal = extraCount + 1;
							production->special = true;
							production->m_cost = 0;
						}
					}

					if( !m_boolD4 )
					{
						float duration = getObject()->getTemplateInline()->m_buildFadeInOnCreateTime;
						if( !m_listDC.empty() )
						{
							for( _STL::list<int>::iterator it = m_listDC.begin(); it != m_listDC.end(); ++it )
							{
								Object *extra = TheGameLogic->findObjectByID( (ObjectID)*it );
								if( extra )
								{
									extra->getDrawable()->rva00411DD0( false );
									extra->getDrawable()->rva00410D20();
									extra->getDrawable()->bfmeDelayB( (int)( duration * 30.0f ) );
								}
							}
						}
						m_boolD4 = true;
					}

					if( m_unsignedD0 )
					{
						--m_unsignedD0;
						return UPDATE_SLEEP_NONE;
					}

					newObj->clearModelConditionState( 207 );
					if( d->m_unsigned38 > 0 )
						newObj->setSpecialModelConditionState( 0x5e, d->m_unsigned38 );
					if( newObj->m_modelConditionFlags.test( 207 ) )
						newObj->clearDisabled( DISABLED_3 );
					m_objectD8 = INVALID_ID;
					if( !newObj->findModule( respawnKey ) )
						exitInterface->exitObjectViaDoor( newObj, exitDoor );

					production->oneProductionSuccessful();
					production->m_exitDoor = DOOR_NONE_AVAILABLE;
					if( production->getProductionQuantityRemaining() == 0 )
					{
						ObjectID producerID = newObj->m_producerID;
						Object *container = TheGameLogic->findObjectByID( producerID );
						if( container && container->getContain() && container->getContain()->slotContain64() )
						{
							_STL::list<Drawable *> list;
							list.push_back( container->getDrawable() );
							pickAndPlayUnitVoiceResponse( &list, GameMessage::MSG_7E2, 0 );
						}
					}
				}
				if( production->getProductionQuantityRemaining() == 0 )
				{
					removeFromProductionQueue( production );
					delete production;
					exitInterface->notifyProductionBurstFinished();
				}
			}
			else
			{
				removeFromProductionQueue( production );
				delete production;
			}
			break;
		}
		case PRODUCTION_UPGRADE:
		{
			const UpgradeTemplate *upgrade = production->m_upgradeToResearch;
			if( experience && !d->m_noExperience && experience->isAcceptingExperiencePoints() )
			{
				int cost = upgrade->calcCostToBuild( 0, 0 );
				if( cost > 0 )
					experience->addExperiencePoints( (float)cost, true, true, true, false );
			}
			player->scoreKeeper()->bfmeAddTotal( upgrade->calcCostToBuild( player, 0 ) );
			ObjectID producerID = us->getID();
			int producerPlayer = us->getControllingPlayer()->m_playerIndex;
			TheScriptEngine->notifyOfCompletedUpgrade( producerPlayer, upgrade->getUpgradeName(), producerID );
			if( us->isLocallyControlled() )
			{
				UnicodeString msg;
				UnicodeString format = TheGameText->fetch( "UPGRADE:UpgradeComplete" );
				UnicodeString name = TheGameText->fetch( ((const StringBase<char> &)upgrade->m_displayNameLabel).str() );
				msg.format( UnicodeString( format.str() ), name.str() );
				TheInGameUI->message( msg );
				TheRadar->createEvent( us->getPosition(), RADAR_EVENT_UPGRADE, 4.0f );
				AudioEventRTS sound = *(const AudioEventRTS *)upgrade->m_researchSound;
				if( TheAudio->isValidAudioEvent( &sound ) )
				{
					sound.setObjectID( us->getID() );
					TheAudio->addAudioEvent( &sound );
				}
				else
					TheEva->setShouldPlay( EVA_6, 0 );
				sound = *(const AudioEventRTS *)upgrade->m_unitSpecificSound;
				sound.setObjectID( us->getID() );
				TheAudio->addAudioEvent( &sound );
			}
			if( !((const StringBase<char> &)((Rva0029C410 *)upgrade)->rva0029C410()).isEmpty() )
			{
				const FXList *fx = TheFXListStore->findFXList( ((const StringBase<char> &)((Rva0029C410 *)upgrade)->rva0029C410()).str() );
				if( fx )
					FXList::doFXObj( fx, us, 0 );
			}
			if( upgrade->getUpgradeType() == 0 )
				player->addUpgrade( upgrade, UPGRADE_STATUS_COMPLETE );
			else
				us->giveUpgrade( upgrade );
			Drawable *draw = TheInGameUI->getFirstSelectedDrawable();
			Object *selected = drawableObject( draw );
			if( selected )
			{
				const ThingTemplate *selectedTemplate = selected->getTemplate();
				for( int i = 0; i < 5; ++i )
				{
					AsciiString name = ((Rva0029C440 *)selectedTemplate)->rva0029C440( i );
					if( TheUpgradeCenter->findUpgrade( name ) == upgrade )
					{
						TheControlBar->markUIDirty_LocalView();
						break;
					}
				}
			}
			removeFromProductionQueue( production );
			delete production;
			m_objectD8 = INVALID_ID;
			break;
		}
		}
	}
	return UPDATE_SLEEP_NONE;
}

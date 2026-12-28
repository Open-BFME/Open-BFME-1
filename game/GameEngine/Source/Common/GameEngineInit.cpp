// ?init@GameEngine@@UAEXHQAPAD@Z
// cl: /DNDEBUG /MD /EHsc
//
// GameEngine::init, retail 0x00079060 (7322 bytes, the three catch handlers
// included).  Slot 9 (+0x24) of the GameEngine vtable at 0x01075BC8.
// It builds and registers every subsystem in order, then handles the start-up
// file, map cache and pacing fields.  Evidence, and what came from the Battle
// for Middle-earth 2 relative: identity_evidence/00079060-gameengine-init.md.
// Fields whose meaning is not proven are named by offset.
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include "../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"
#include <wchar.h>

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAD@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAE@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAF@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAG@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAH@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAI@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAM@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAUCoord3DBase@@@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAUICoord2D@@@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAUICoord3D@@@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAUIRegion2D@@@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAUIRegion3D@@@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAURGBAColorInt@@@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAURGBAColorReal@@@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAURGBColor@@@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAURealRange@@@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAURegion2D@@@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAURegion3D@@@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAVAsciiString@@@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAVCoord2D@@@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAVUnicodeString@@@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AAVVersion@0@@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AA_J@Z")() throw(...);
extern "C" void __identifier("??8Xfer@@UAEAAV0@AA_N@Z")() throw(...);
extern "C" void __identifier("?IsCRC@Xfer@@UBE_NXZ")() throw(...);
extern "C" void __identifier("?IsLightCRC@Xfer@@UBE_NXZ")() throw(...);
extern "C" void __identifier("?IsLoading@Xfer@@UBE_NXZ")() throw(...);
extern "C" void __identifier("?SkipBadBlock@Xfer@@UAEXAAVSnapshot@@I@Z")() throw(...);
extern "C" void __identifier("?XferEnum@Xfer@@UAEAAV1@PBDPAXI@Z")() throw(...);
extern "C" void __identifier("?XferEnum@XferSave@@UAEXPAXPBXI@Z")() throw(...);
extern "C" void __identifier("?XferImpl@XferMD5CRC@@QAEXPAXPBXI@Z")() throw(...);
extern "C" void __identifier("?XferRawBytes@Xfer@@UAEAAV1@PAXI@Z")() throw(...);
extern "C" void __identifier("?beginBlock@Rva009D8630BlockWriter@@UAEHPBD@Z")() throw(...);
extern "C" void __identifier("?bfmeAttach@Gen009D6E10@@QAEPAV1@PAVBfmePeer@@@Z")() throw(...);
extern "C" void __identifier("?endBlock@XferSave@@UAEXXZ")() throw(...);
extern "C" void __identifier("?get@Rva0006B390True@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?getShouldFade@AudioEventRTS@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?m@Gen_0006b3a0@@QAE_NXZ")() throw(...);
extern "C" void __identifier("?method@Rva009D6E00@@UAEXI@Z")() throw(...);
extern "C" void __identifier("?rva009D7DE0@XferSave@@UAEAAV1@AAUXferReservedTag@@@Z")() throw(...);

// compareNoCase (0x00075E00) is a header-inline body in retail's string base.
// The compiler has to see it here: that is how it knows the call cannot throw.
template <>
inline int StringBase<char>::compareNoCase(const char *str, int len) const
{
	const int myLen = m_data ? m_data->length : 0;
	const char *data = m_data ? &m_data->data[0] : "";
	int result = _memicmp(data, str, myLen < len ? myLen : len);
	if (result == 0)
		result = myLen - len;
	return result;
}
template <>
inline __declspec(noinline) int StringBase<char>::compareNoCase(const char *str) const
{
	return compareNoCase(str, str ? strlen(str) : 0);
}
class UnicodeString : public StringBase<unsigned short>
{
public:
	UnicodeString() {}
	UnicodeString(const unsigned short *text) : StringBase<unsigned short>(text) {}
	UnicodeString(const UnicodeString &that) : StringBase<unsigned short>(that) {}
	~UnicodeString() {}
	const wchar_t *str() const { return (const wchar_t *)StringBase<unsigned short>::str(); }
};

typedef int Int;
typedef unsigned int UnsignedInt;
typedef bool Bool;
class Xfer;

#define VSLOTS4(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3();
#define VSLOTS16(p) VSLOTS4(p##0) VSLOTS4(p##1) VSLOTS4(p##2) VSLOTS4(p##3)

class SubsystemInterface
{
public:
	SubsystemInterface();
	virtual ~SubsystemInterface();
	virtual void init();
	virtual bool loadIniFilesFromLegend();
	virtual void postProcessLoad();
	virtual void reset();
	virtual void update();
	virtual bool rva00067940(int arg);
	virtual void unidentifiedSlot07();
	virtual void unidentifiedSlot08(int arg);
	void setName(AsciiString name) { m_name = name; }
protected:
	AsciiString m_name;
};
class SubsystemInterfaceList
{
public:
	void postProcessLoadAll();
	void resetAll();
	char m_unreconstructed00[0xc];
	Xfer *m_xfer;
};
// SubsystemInterfaceList constructor (0x009A1E10): the plain name is taken by a
// different body at 0x0040D800.
class Rva009A1E10List : public SubsystemInterfaceList { public: Rva009A1E10List(); };
class Gen_009a16e0 { public: void m(int sys); };
class Rva009A1B70 { public: void call(); };
template <class SUBSYSTEM> void initSubsystem(SUBSYSTEM *&sysref, AsciiString name, SUBSYSTEM *sys, Xfer *pXfer, const char *path1 = 0, const char *path2 = 0, const char *dirpath = 0);

enum INILoadType { INI_LOAD_INVALID, INI_LOAD_OVERWRITE, INI_LOAD_CREATE_OVERRIDES, INI_LOAD_MULTIFILE };
class INI
{
public:
	INI();
	~INI();
	void load(AsciiString filename, INILoadType loadType, Xfer *pXfer);
	char m_data[0x848];
};
struct INIException { const char *mFailureMessage; };
enum ErrorCode { ERROR_INVALID_D3D = 0xDEAD0007 };

class Gen009D6DD0 { public: void bfmeClose(); };
class Gen_009D83D0
{
public:
	Gen_009D83D0();
	virtual ~Gen_009D83D0();
	char m_04[0x3c];
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, Gen_009D83D0, "?IsLoading@Xfer@@UBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot02, Gen_009D83D0, "?get@Rva0006B390True@@QBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot03, Gen_009D83D0, "?IsCRC@Xfer@@UBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot04, Gen_009D83D0, "?IsLightCRC@Xfer@@UBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot05, Gen_009D83D0, "?beginBlock@Rva009D8630BlockWriter@@UAEHPBD@Z" )
	BFME_TABLE_SLOT( tableSlot06, Gen_009D83D0, "?endBlock@XferSave@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot07, Gen_009D83D0, "?method@Rva009D6E00@@UAEXI@Z" )
	BFME_TABLE_SLOT( tableSlot08, Gen_009D83D0, "?SkipBadBlock@Xfer@@UAEXAAVSnapshot@@I@Z" )
	BFME_TABLE_SLOT( tableSlot09, Gen_009D83D0, "?XferRawBytes@Xfer@@UAEAAV1@PAXI@Z" )
	BFME_TABLE_SLOT( tableSlot10, Gen_009D83D0, "??8Xfer@@UAEAAV0@AAVVersion@0@@Z" )
	BFME_TABLE_SLOT( tableSlot11, Gen_009D83D0, "?rva009D7DE0@XferSave@@UAEAAV1@AAUXferReservedTag@@@Z" )
	BFME_TABLE_SLOT( tableSlot12, Gen_009D83D0, "?bfmeAttach@Gen009D6E10@@QAEPAV1@PAVBfmePeer@@@Z" )
	BFME_TABLE_SLOT( tableSlot13, Gen_009D83D0, "??8Xfer@@UAEAAV0@AAURGBAColorInt@@@Z" )
	BFME_TABLE_SLOT( tableSlot14, Gen_009D83D0, "??8Xfer@@UAEAAV0@AAURGBAColorReal@@@Z" )
	BFME_TABLE_SLOT( tableSlot15, Gen_009D83D0, "??8Xfer@@UAEAAV0@AAURGBColor@@@Z" )
	BFME_TABLE_SLOT( tableSlot16, Gen_009D83D0, "??8Xfer@@UAEAAV0@AAURealRange@@@Z" )
	BFME_TABLE_SLOT( tableSlot17, Gen_009D83D0, "??8Xfer@@UAEAAV0@AAUIRegion2D@@@Z" )
	BFME_TABLE_SLOT( tableSlot18, Gen_009D83D0, "??8Xfer@@UAEAAV0@AAURegion2D@@@Z" )
	BFME_TABLE_SLOT( tableSlot19, Gen_009D83D0, "??8Xfer@@UAEAAV0@AAUICoord2D@@@Z" )
	BFME_TABLE_SLOT( tableSlot20, Gen_009D83D0, "??8Xfer@@UAEAAV0@AAVCoord2D@@@Z" )
	BFME_TABLE_SLOT( tableSlot21, Gen_009D83D0, "??8Xfer@@UAEAAV0@AAUIRegion3D@@@Z" )
	BFME_TABLE_SLOT( tableSlot22, Gen_009D83D0, "??8Xfer@@UAEAAV0@AAURegion3D@@@Z" )
	BFME_TABLE_SLOT( tableSlot23, Gen_009D83D0, "??8Xfer@@UAEAAV0@AAUICoord3D@@@Z" )
	BFME_TABLE_SLOT( tableSlot24, Gen_009D83D0, "??8Xfer@@UAEAAV0@AAUCoord3DBase@@@Z" )
	BFME_TABLE_SLOT( tableSlot25, Gen_009D83D0, "??8Xfer@@UAEAAV0@AAVUnicodeString@@@Z" )
	BFME_TABLE_SLOT( tableSlot26, Gen_009D83D0, "??8Xfer@@UAEAAV0@AAVAsciiString@@@Z" )
	BFME_TABLE_SLOT( tableSlot27, Gen_009D83D0, "??8Xfer@@UAEAAV0@AAM@Z" )
	BFME_TABLE_SLOT( tableSlot28, Gen_009D83D0, "??8Xfer@@UAEAAV0@AA_J@Z" )
	BFME_TABLE_SLOT( tableSlot29, Gen_009D83D0, "??8Xfer@@UAEAAV0@AAI@Z" )
	BFME_TABLE_SLOT( tableSlot30, Gen_009D83D0, "??8Xfer@@UAEAAV0@AAH@Z" )
	BFME_TABLE_SLOT( tableSlot31, Gen_009D83D0, "??8Xfer@@UAEAAV0@AAG@Z" )
	BFME_TABLE_SLOT( tableSlot32, Gen_009D83D0, "??8Xfer@@UAEAAV0@AAF@Z" )
	BFME_TABLE_SLOT( tableSlot33, Gen_009D83D0, "??8Xfer@@UAEAAV0@AAE@Z" )
	BFME_TABLE_SLOT( tableSlot34, Gen_009D83D0, "??8Xfer@@UAEAAV0@AAD@Z" )
	BFME_TABLE_SLOT( tableSlot35, Gen_009D83D0, "??8Xfer@@UAEAAV0@AA_N@Z" )
	BFME_TABLE_SLOT( tableSlot36, Gen_009D83D0, "?XferEnum@Xfer@@UAEAAV1@PBDPAXI@Z" )
	BFME_TABLE_SLOT( tableSlot37, Gen_009D83D0, "?XferEnum@XferSave@@UAEXPAXPBXI@Z" )
};
class BFMECRCWriter : public Gen_009D83D0
{
public:
	BFMECRCWriter(bool full) : m_full(full), m_crc(0) {}
	bool m_full;
	UnsignedInt m_crc;
	BFME_TABLE_SLOT( tableSlot03, Gen_009D83D0, "?m@Gen_0006b3a0@@QAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot04, Gen_009D83D0, "?getShouldFade@AudioEventRTS@@QBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot37, Gen_009D83D0, "?XferImpl@XferMD5CRC@@QAEXPAXPBXI@Z" )
};
// These subsystem constructors are called here, but the ledger already files
// their bodies under other names.  The calls keep the ledger's names; the
// registered subsystem names below are the evidence for what they build.
class Rva000659C0 { public: Rva000659C0(); char m_data[0x10]; };
class FileSystem { public: FileSystem(); void init(); char m_data[0x14]; };
class Rva001B0BC0Store { public: Rva001B0BC0Store(); char m_data[0x1c]; };
class Gen_000FDA80 { public: Gen_000FDA80(); char m_data[0x14]; };
class Rva00076B60 { public: Rva00076B60(); char m_data[0x10]; };
class Rva00880F00Subsystem { public: Rva00880F00Subsystem(); char m_data[0x10]; };
class BfmeOwnBY { public: BfmeOwnBY(); char m_data[0x2c]; };
class Rva000C3FF0 { public: Rva000C3FF0(); char m_data[0x8]; };
class GameStateMap { public: GameStateMap(); char m_data[0xc]; };

class SubsystemLegend { public: SubsystemLegend(); char m_data[0xc]; };
class GlobalData { public: GlobalData(); char m_data[0x1290]; };
class GlobalLanguage { public: GlobalLanguage(); char m_data[0x138]; };
class Eva { public: Eva(); char m_data[0x6c]; };
class UpgradeCenter { public: UpgradeCenter(); char m_data[0x14]; };
class MultiplayerSettings { public: MultiplayerSettings(); char m_data[0x88]; };
class TerrainTypeCollection { public: TerrainTypeCollection(); char m_data[0xc]; };
class TerrainRoadCollection { public: TerrainRoadCollection(); char m_data[0x10]; };
class GlobalWeatherSystem { public: GlobalWeatherSystem(); char m_data[0x50]; };
class SidesList { public: SidesList(); char m_data[0x9ec]; };
class CaveSystem;
class Gen_00378650 { public: Gen_00378650(); char m_data[0x18]; };	// CaveSystem's constructor
class PlayerTemplateStore { public: PlayerTemplateStore(); char m_data[0x14]; };
class FXListStore { public: FXListStore(); char m_data[0x1c]; };
class WeaponStore { public: WeaponStore(); char m_data[0x14]; };
class ObjectCreationListStore { public: ObjectCreationListStore(); char m_data[0x20]; };
class LocomotorStore;
class SpecialPowerStore { public: SpecialPowerStore(); char m_data[0x18]; };
class DamageFXStore { public: DamageFXStore(); char m_data[0x1c]; };
class ArmorStore;
class BuildAssistant;
class EmotionSystem { public: EmotionSystem(); char m_data[0x20]; };
class LightPointSystem { public: LightPointSystem(); char m_data[0x14]; };
class ExperienceLevelSystem { public: ExperienceLevelSystem(); char m_data[0x30]; };
class LivingWorldManager { public: LivingWorldManager(); char m_data[0x2a4]; };
class AI { public: AI(); char m_data[0x20]; };
class AerialPathfinder;
class LivingWorldLogic { public: LivingWorldLogic(); char m_data[0xdc]; };
class TaintManager;
class ScriptEngine { public: ScriptEngine(); char m_data[0x17660]; };
class LuaScriptEngine { public: LuaScriptEngine(); char m_data[0xbc]; };
class TeamFactory { public: TeamFactory(); char m_data[0x20]; };
class CrateSystem { public: CrateSystem(); char m_data[0x14]; };
class PlayerList { public: PlayerList(); char m_data[0x94]; };
class MetaMap { public: MetaMap(); char m_data[0xc]; };
class LivingWorldCampaignManager;
class VictorySystem { public: VictorySystem(); char m_data[0x10c]; };
class ActionManager;
class GameStateMap;
class GameState { public: GameState(); char m_data[0x58]; };
// Built in place by init below.  Those without a named vtable in the ledger
// carry the address of the vtable they install.
class ScienceStore : public SubsystemInterface
{
public:
	ScienceStore() : m_first(0), m_last(0), m_end(0) {}
	virtual ~ScienceStore();
	virtual void init();
	virtual void reset();
	virtual void update();
private:
	void *m_first, *m_last, *m_end;
};
class RankInfoStore : public SubsystemInterface
{
public:
	RankInfoStore() : m_first(0), m_last(0), m_end(0) {}
	virtual ~RankInfoStore();
	virtual void init();
	virtual void reset();
	virtual void update();
private:
	void *m_first, *m_last, *m_end;
};
class PlayerAITypeSet;
class Rva01075FC4Subsystem : public SubsystemInterface
{
public:
	Rva01075FC4Subsystem() : m_first(0), m_last(0), m_end(0) {}
	virtual ~Rva01075FC4Subsystem();
	virtual void init();
	virtual void reset();
	virtual void update();
private:
	void *m_first, *m_last, *m_end;
};
class AttributeModifierStore;
class Rva01075F6CSubsystem : public SubsystemInterface
{
public:
	Rva01075F6CSubsystem() : m_first(0), m_last(0), m_end(0) {}
	virtual ~Rva01075F6CSubsystem();
	virtual void init();
	virtual void reset();
	virtual void update();
private:
	void *m_first, *m_last, *m_end;
};
class HouseColorSystem : public SubsystemInterface
{
public:
	HouseColorSystem() : m_first(0), m_last(0) {}
	virtual ~HouseColorSystem();
	virtual void init();
	virtual void reset();
	virtual void update();
private:
	void *m_first, *m_last;
};
class SplineService;
class Rva0006B140TailDtor : public SubsystemInterface
{
public:
	Rva0006B140TailDtor() {}
	virtual ~Rva0006B140TailDtor();
	virtual void init();
	virtual void reset();
	virtual void update();
};
class FunctionLexicon;
class ModuleFactory;
class ThingFactory;
class ParticleSystemManager;
class AptPlayer;
class GameClient;
class GameLogic;
class Radar;
class RecorderClass;
class VictoryConditionsInterface;
class GameResultsInterface { public: static GameResultsInterface *_bfme_createNewGameResultsInterface(); };
class CDManagerInterface;
class NetworkInterface;
class GameTextInterface
{
public:
	VSLOTS4(t0) VSLOTS4(t1) virtual void t20();
	virtual UnicodeString fetch(AsciiString label, Bool *exists = 0);
};
class GameMessage { public: void appendIntegerArgument(Int arg); };
class MessageStream { public: VSLOTS4(m0) VSLOTS4(m1) VSLOTS4(m2) virtual void m30(); virtual GameMessage *appendMessage(Int type); };
class AudioManager
{
public:
	VSLOTS16(a0) VSLOTS16(a1) VSLOTS4(a20) VSLOTS4(a21) VSLOTS4(a22) virtual void a230(); virtual void a231(); virtual void a232();
	virtual void setOn(Bool turnOn, Int whichToAffect);
	VSLOTS16(a3) VSLOTS4(a40) VSLOTS4(a41) VSLOTS4(a42) virtual void a430(); virtual void a431();
	virtual Bool isMusicAlreadyLoaded();
};
extern SubsystemLegend *TheSubsystemLegend;
extern GlobalData *TheWritableGlobalData;
extern GlobalLanguage *TheGlobalLanguageData;
extern GameTextInterface *TheGameText;
extern AudioManager *TheAudio;
extern Eva *TheEva;
extern ScienceStore *TheScienceStore;
extern UpgradeCenter *TheUpgradeCenter;
extern MultiplayerSettings *TheMultiplayerSettings;
extern TerrainTypeCollection *TheTerrainTypes;
extern TerrainRoadCollection *TheTerrainRoads;
extern CDManagerInterface *TheCDManager;
extern struct RetailGlobalWeatherSystem *TheGlobalWeatherSystem;
extern FunctionLexicon *TheFunctionLexicon;
extern ModuleFactory *TheModuleFactory;
extern MessageStream *TheMessageStream;
extern SidesList *TheSidesList;
extern CaveSystem *TheCaveSystem;
extern RankInfoStore *TheRankInfoStore;
extern PlayerAITypeSet *ThePlayerAITypeSet;
extern PlayerTemplateStore *ThePlayerTemplateStore;
extern ParticleSystemManager *TheParticleSystemManager;
extern FXListStore *TheFXListStore;
extern WeaponStore *TheWeaponStore;
extern ObjectCreationListStore *TheObjectCreationListStore;
extern LocomotorStore *TheLocomotorStore;
extern SpecialPowerStore *TheSpecialPowerStore;
extern DamageFXStore *TheDamageFXStore;
extern ArmorStore *TheArmorStore;
extern BuildAssistant *TheBuildAssistant;
extern EmotionSystem *TheEmotionSystem;
extern ThingFactory *TheThingFactory;
extern LightPointSystem *TheLightPointSystem;
extern ExperienceLevelSystem *TheExperienceLevelSystem;
extern "C" class WindowManager *__identifier("?g_rva012F19E8WindowManager@@3PAVWindowManager@@A");
#define Rva00579160TheManager __identifier("?g_rva012F19E8WindowManager@@3PAVWindowManager@@A")
extern "C" struct RetailLivingWorldManager *__identifier("?TheLivingWorldManager@@3PAVLivingWorldManager@@A");
#define TheLivingWorldManager __identifier("?TheLivingWorldManager@@3PAVLivingWorldManager@@A")
extern GameClient *TheGameClient;
extern AI *TheAI;
extern AerialPathfinder *TheAerialPathfinder;
extern "C" class Glo012F1028Type *__identifier("?TheLivingWorldLogic@@3PAVLivingWorldLogic@@A");
#define Glo012F1028 __identifier("?TheLivingWorldLogic@@3PAVLivingWorldLogic@@A")
extern class BfmeMgrGK *g_bfmeMgrGK;
extern class AttributeModifierDefinitionStore *TheAttributeModifierDefinitionStore;
extern TaintManager *TheTaintManager;
extern ScriptEngine *TheScriptEngine;
extern LuaScriptEngine *TheLuaScriptEngine;
extern TeamFactory *TheTeamFactory;
extern CrateSystem *TheCrateSystem;
extern PlayerList *ThePlayerList;
extern GameLogic *TheGameLogic;
extern RecorderClass *TheRecorder;
extern Radar *TheRadar;
extern VictoryConditionsInterface *TheVictoryConditions;
extern MetaMap *TheMetaMap;
extern HouseColorSystem *TheHouseColorSystem;
extern "C" class BfmeLivingWorldCampaignManager *__identifier("?TheLivingWorldCampaignManager@@3PAVLivingWorldCampaignManager@@A");
#define TheLivingWorldCampaignManager __identifier("?TheLivingWorldCampaignManager@@3PAVLivingWorldCampaignManager@@A")
extern VictorySystem *TheVictorySystem;
extern ActionManager *TheActionManager;
extern GameStateMap *TheGameStateMap;
extern GameState *TheGameState;
extern GameResultsInterface *TheGameResultsQueue;
extern SubsystemInterfaceList *TheSubsystemList;
class NameKeyGenerator { public: NameKeyGenerator(); virtual void slot0(); virtual void init(); char m_data[0x2bf58]; };
extern NameKeyGenerator *TheNameKeyGenerator;
class CommandList { public: CommandList(); virtual void slot0(); virtual void init(); char m_data[0xc]; };
extern CommandList *TheCommandList;
extern char *CommandsAt012ED5F4;
extern FileSystem *TheFileSystem;
class ArchiveFileSystem { public: AsciiString getArchiveFilenameForFile(const AsciiString &filename) const; };
extern ArchiveFileSystem *TheArchiveFileSystem;
class GameLODManager { public: GameLODManager(); void init(); char m_data[0x173c]; };
extern GameLODManager *TheGameLODManager;
class CRCParameterCheck;
extern CRCParameterCheck *TheCRCParameterCheck;
extern bool g_deepCRC;
extern bool g_liteCRC;

struct StringHeader { Int m_refCount; unsigned short m_length; };
class FileNameString : public AsciiString { public: bool isEmpty() const { const StringHeader *h = *(const StringHeader *const *)this; return h == 0 || h->m_length == 0; } };
class GlobalDataView
{
public:
	char m_000[0x24];
	Int m_framesPerSecondLimit;
	char m_028[0xa6c - 0x28];
	Bool m_audioOn;
	Bool m_musicOn;
	Bool m_soundsOn;
	Bool m_sounds3DOn;
	Bool m_speechOn;
	Bool m_fieldA71;
	char m_a72[0xa7c - 0xa72];
	Bool m_fieldA7C;
	char m_a7d[0xb7d - 0xa7d];
	Bool m_buildMapCache;
	char m_b7e[2];
	FileNameString m_initialFile;
	AsciiString m_pendingFile;
	Bool m_fieldB88;
	char m_b89[0xbb0 - 0xb89];
	AsciiString m_shellMapName;
	Bool m_shellMapOn;
	char m_bb5;
	Bool m_playIntro;
	Bool m_afterIntro;
	char m_bb8[0xbc8 - 0xbb8];
	UnsignedInt m_iniCRC;
	char m_bcc[0xdbf - 0xbcc];
	Bool m_fieldDBF;
};
#define TheGlobalData ((GlobalDataView *)TheWritableGlobalData)

class MapMetaData { public: char m_00[0x24]; Bool m_isMultiplayer; UnsignedInt m_filesize; UnsignedInt m_CRC; };
struct MapCacheNode;
struct MapCacheIterator { MapCacheIterator(MapCacheNode *node) : m_node(node) {} bool operator==(const MapCacheIterator &that) const { return m_node == that.m_node; } MapCacheNode *m_node; };
class MapCache
{
public:
	MapCache();
	void updateCache();
	const MapMetaData *findMap(AsciiString mapName);
	MapCacheNode *bfmeFind(const AsciiString &key);
	MapCacheIterator find(const AsciiString &key) { return MapCacheIterator(bfmeFind(key)); }
	MapCacheIterator end() { return MapCacheIterator(m_header); }
	MapCacheNode *m_header;
	char m_04[0x20];
};
extern MapCache *TheMapCache;
extern NetworkInterface *TheNetwork;

enum SlotState { SLOT_PLAYER = 5 };
struct GameSlotConnectInfo { Int m_ip; unsigned short m_port; };
class GameSlot
{
public:
	GameSlot();
	GameSlot(const GameSlot &that);
	~GameSlot();
	void setName(UnicodeString name);
	void setState(SlotState state, UnicodeString name, const GameSlotConnectInfo *info);
	char m_00[0x30];
	Int m_field30;
	Int m_field34;
	char m_38[0xc];
};
class GameInfo
{
public:
	void leaveGame();
	GameSlot *getSlot(Int index);
	void enterGame();
	void setMap(AsciiString mapName);
	void setMapCRC(UnsignedInt mapCRC);
	void setMapSize(UnsignedInt mapSize);
	void setSlot(Int index, GameSlot slot);
	char m_00[0x34];
	Int m_field34;
	Int m_field38;
	char m_3c[0x10];
	Int m_seed;
	char m_50[0x27c - 0x50];
};
// GameInfo::setSeed (0x0061E9D0) is a body the ledger files under a float
// setter; the union passes the seed's bits unchanged.
class W3DVolumetricShadow
{
	friend class GameEngine;
protected:
	void setOptimalExtrusionPadding(float padding);
};
union SeedBits { Int seed; float real; };
class SkirmishGameInfo : public GameInfo { public: SkirmishGameInfo(); };
extern SkirmishGameInfo *TheSkirmishGameInfo;

class RecorderClass { public: Bool playbackFile(AsciiString filename); };
class Watchdog { public: virtual void slot0(); virtual void start(); };
Watchdog *createWatchdog(Int a, Int b, Int c);
extern Watchdog *Watchdog0040F780;
extern bool g_flag12ED4D9;
extern const bool TheSystemIsUnicode;

class Rva00077E90Receiver { public: void method(unsigned long key); };
class Rva00077ce0 { public: void apply(unsigned long key); };
Int Rva000771C0(Int a, Int b);
Int Rva000772C0(Int a, Int b);
void Rva00104750SetGlobal();
void HideControlBar(Bool immediate);
void InitGameLogicRandom(UnsignedInt seed);
void Rva009C8660Body(const char *dir);
void InitRandom();
AsciiString GetRegistryLanguage();
void parseCommandLine(Int argc, char *argv[]);
GameTextInterface *CreateGameTextInterface();
CDManagerInterface *CreateCDManager();
RecorderClass *createRecorder();
VictoryConditionsInterface *createVictoryConditions();

class DebugStream
{
public:
	VSLOTS4(s0) VSLOTS4(s1) VSLOTS4(s2) virtual void s30(); virtual void s31();
	virtual DebugStream *write(const char *text);
	virtual void s50(); virtual void s51(); virtual void s52(); virtual void s53();
	virtual void finish(Int flag);
};
class Debug
{
public:
	VSLOTS16(d0) VSLOTS4(d10) VSLOTS4(d11)
	virtual void crashBegin();
	virtual void d25(); virtual void d26();
	virtual DebugStream *stream(Int a, Int b);
};
extern "C" class Gen001336E5C *__identifier("?g_Rva00F36E5C@@3PAXA");
#define TheGen001336E5C __identifier("?g_Rva00F36E5C@@3PAXA")
#define theDebug ((Debug *)TheGen001336E5C)
void __cdecl _bfme_debugRecordCallsite(int kind);
extern void *ApplicationHWnd;
extern "C"
{
__declspec(dllimport) int __stdcall MessageBoxA(void *, const char *, const char *, unsigned int);
__declspec(dllimport) int __stdcall MessageBoxW(void *, const wchar_t *, const wchar_t *, unsigned int);
__declspec(dllimport) int __stdcall SetWindowPos(void *, void *, int, int, int, int, unsigned int);
__declspec(dllimport) unsigned long __stdcall timeGetTime(void);
}

class GameEngine : public SubsystemInterface
{
public:
	virtual void init(Int argc, char *argv[]);
	virtual void g28();
	virtual void setFramesPerSecondLimit(Int fps);
	virtual Int getFramesPerSecondLimit();
	virtual void setQuitting(Bool quitting);
	virtual Bool getQuitting();
	virtual void g3c();
	VSLOTS4(g4)
	virtual FileSystem *createFileSystem();
	virtual GameLogic *createGameLogic();
	virtual GameClient *createGameClient();
	virtual MessageStream *createMessageStream();
	virtual ModuleFactory *createModuleFactory();
	virtual ThingFactory *createThingFactory();
	virtual FunctionLexicon *createFunctionLexicon();
	virtual Radar *createRadar();
	virtual ParticleSystemManager *createParticleSystemManager();
	virtual AudioManager *createAudioManager();
	virtual AptPlayer *createAptPlayer();
protected:
	void initTiming();
	Int m_maxFPS;
	Bool m_quitting;
	Bool m_isActive;
	char m_0e[2];
	char m_10[0x20];
	Int m_field30;
	Int m_field34;
	char m_38[8];
	float m_field40;
	float m_field44;
	Int m_field48;
	Int m_field4C;
	Int m_field50;
	float m_field54;
	Int m_field58;
};

__forceinline void GameEngine::initTiming()
{
	Int value = Rva000771C0(0, 0);
	m_field48 = Rva000772C0(value, value);
	m_field54 = (float)Rva000772C0(value, value);
	Rva00077E90Receiver().method(0x82);
	m_field4C = Rva000772C0(value, value);
	m_field58 = Rva000772C0(value, value);
}
inline bool isMissing(MapCache &cache, const AsciiString &key) { MapCacheIterator it = cache.find(key); return it == cache.end(); }
inline bool isMissing(MapCache *cache, const AsciiString &key) { MapCacheIterator it = cache->find(key); return it == cache->end(); }

inline void setFrom(AsciiString &s, const char *p) { ((StringBase<char> &)s).set(p, p ? (int)strlen(p) : 0); }
inline const char *reverseFind(const AsciiString &s, char c)
{
	const char *start = s.str();
	const char *p = start + s.getLength();
	while (p != start)
	{
		--p;
		if (*p == c)
			return p;
	}
	return 0;
}

void GameEngine::init(Int argc, char *argv[])
{
	Int seed = 0;
	setName("GameEngine");
	try
	{
		INI ini;
		m_maxFPS = 45;
		TheSubsystemList = new Rva009A1E10List;
		((Gen_009a16e0 *)TheSubsystemList)->m((int)this);
		InitRandom();
		TheFileSystem = createFileSystem();
		TheFileSystem->init();
		AsciiString language;
		language.format("Lang\\%s", GetRegistryLanguage().str());
		Rva009C8660Body(language.str());
		TheNameKeyGenerator = new NameKeyGenerator;
		TheNameKeyGenerator->init();
		TheCommandList = new CommandList;
		TheCommandList->init();
		(CommandList *&)CommandsAt012ED5F4 = new CommandList;
		((CommandList *)CommandsAt012ED5F4)->init();

		BFMECRCWriter xferCRC(true);
		Xfer *const xfer = (Xfer *)&xferCRC;
		TheSubsystemList->m_xfer = xfer;

		initSubsystem(TheSubsystemLegend, "TheSubsystemLegend", new SubsystemLegend, 0);
		ini.load("Data\\INI\\Default\\SubsystemLegend.ini", INI_LOAD_OVERWRITE, 0);
		initSubsystem(TheWritableGlobalData, "TheWritableGlobalData", new GlobalData, 0);
		parseCommandLine(argc, argv);
		if (g_deepCRC || g_liteCRC)
			TheCRCParameterCheck = (CRCParameterCheck *)new Rva000659C0;
		TheGameLODManager = new GameLODManager;
		TheGameLODManager->init();
		ini.load("Data\\INI\\Default\\Water.ini", INI_LOAD_OVERWRITE, xfer);
		ini.load("Data\\INI\\Water.ini", INI_LOAD_OVERWRITE, xfer);
		ini.load("Data\\INI\\Default\\Environment.ini", INI_LOAD_OVERWRITE, xfer);
		ini.load("Data\\INI\\Environment.ini", INI_LOAD_OVERWRITE, xfer);
		initSubsystem(TheGlobalLanguageData, "TheGlobalLanguageData", new GlobalLanguage, 0);
		initSubsystem(TheGameText, "TheGameText", CreateGameTextInterface(), 0);
		initSubsystem(TheAudio, "TheAudio", createAudioManager(), 0);
		if (!TheAudio->isMusicAlreadyLoaded())
			setQuitting(true);
		initSubsystem(TheEva, "TheEva", new Eva, 0);
		initSubsystem(TheScienceStore, "TheScienceStore", new ScienceStore, xfer);
		initSubsystem(TheUpgradeCenter, "TheUpgradeCenter", new UpgradeCenter, xfer);
		initSubsystem(TheMultiplayerSettings, "TheMultiplayerSettings", new MultiplayerSettings, xfer);
		initSubsystem(TheTerrainTypes, "TheTerrainTypes", new TerrainTypeCollection, xfer);
		initSubsystem(TheTerrainRoads, "TheTerrainRoads", new TerrainRoadCollection, xfer);
		initSubsystem(TheCDManager, "TheCDManager", CreateCDManager(), 0);
		initSubsystem((GlobalWeatherSystem *&)TheGlobalWeatherSystem, "TheGlobalWeatherSystem", new GlobalWeatherSystem, 0);
		initSubsystem(TheFunctionLexicon, "TheFunctionLexicon", createFunctionLexicon(), 0);
		initSubsystem(TheModuleFactory, "TheModuleFactory", createModuleFactory(), 0);
		initSubsystem(TheMessageStream, "TheMessageStream", createMessageStream(), 0);
		initSubsystem(TheSidesList, "TheSidesList", new SidesList, 0);
		initSubsystem(TheCaveSystem, "TheCaveSystem", (CaveSystem *)new Gen_00378650, 0);
		initSubsystem(TheRankInfoStore, "TheRankInfoStore", new RankInfoStore, xfer);
		initSubsystem(ThePlayerAITypeSet, "ThePlayerAITypeSet", (PlayerAITypeSet *)new Rva01075FC4Subsystem, 0);
		initSubsystem(ThePlayerTemplateStore, "ThePlayerTemplateStore", new PlayerTemplateStore, xfer);
		initSubsystem(TheParticleSystemManager, "TheFXParticleSystemManager", createParticleSystemManager(), 0);
		initSubsystem(TheFXListStore, "TheFXListStore", new FXListStore, xfer);
		initSubsystem(TheWeaponStore, "TheWeaponStore", new WeaponStore, xfer);
		initSubsystem(TheObjectCreationListStore, "TheObjectCreationListStore", new ObjectCreationListStore, xfer);
		initSubsystem(TheLocomotorStore, "TheLocomotorStore", (LocomotorStore *)new FileSystem, xfer);
		initSubsystem(TheSpecialPowerStore, "TheSpecialPowerStore", new SpecialPowerStore, xfer);
		initSubsystem(TheDamageFXStore, "TheDamageFXStore", new DamageFXStore, xfer);
		initSubsystem(TheArmorStore, "TheArmorStore", (ArmorStore *)new Rva001B0BC0Store, xfer);
		initSubsystem(TheBuildAssistant, "TheBuildAssistant", (BuildAssistant *)new Gen_000FDA80, 0);
		initSubsystem(TheEmotionSystem, "TheEmotionSystem", new EmotionSystem, 0);
		initSubsystem(TheThingFactory, "TheThingFactory", createThingFactory(), xfer);
		initSubsystem(TheLightPointSystem, "TheLightPointSystem", new LightPointSystem, xfer);
		initSubsystem(TheExperienceLevelSystem, "TheExperienceLevelSystem", new ExperienceLevelSystem, xfer);
		initSubsystem((AptPlayer *&)Rva00579160TheManager, "TheAptPlayer", createAptPlayer(), 0);
		initSubsystem((LivingWorldManager *&)TheLivingWorldManager, "TheLivingWorldManager", new LivingWorldManager, 0);
		initSubsystem(TheGameClient, "TheGameClient", createGameClient(), 0);
		initSubsystem(TheAI, "TheAI", new AI, xfer);
		initSubsystem(TheAerialPathfinder, "TheAerialPathfinder", (AerialPathfinder *)new Rva00076B60, xfer);
		initSubsystem((LivingWorldLogic *&)Glo012F1028, "TheLivingWorldLogic", new LivingWorldLogic, xfer);
		initSubsystem((SplineService *&)g_bfmeMgrGK, "TheSplineService", (SplineService *)new Rva0006B140TailDtor, xfer);
		initSubsystem((AttributeModifierStore *&)TheAttributeModifierDefinitionStore, "TheAttributeModifierStore", (AttributeModifierStore *)new Rva01075F6CSubsystem, xfer);
		initSubsystem(TheTaintManager, "TheTaintManager", (TaintManager *)new Rva00880F00Subsystem, 0);
		initSubsystem(TheScriptEngine, "TheScriptEngine", new ScriptEngine, 0);
		initSubsystem(TheLuaScriptEngine, "TheLuaScriptEngine", new LuaScriptEngine, 0);
		initSubsystem(TheTeamFactory, "TheTeamFactory", new TeamFactory, 0);
		initSubsystem(TheCrateSystem, "TheCrateSystem", new CrateSystem, xfer);
		initSubsystem(ThePlayerList, "ThePlayerList", new PlayerList, 0);
		initSubsystem(TheGameLogic, "TheGameLogic", createGameLogic(), 0);
		initSubsystem(TheRecorder, "TheRecorder", createRecorder(), 0);
		initSubsystem(TheRadar, "TheRadar", createRadar(), 0);
		initSubsystem(TheVictoryConditions, "TheVictoryConditions", createVictoryConditions(), 0);
		initSubsystem(TheMetaMap, "TheMetaMap", new MetaMap, 0);
		initSubsystem(TheHouseColorSystem, "TheHouseColorSystem", new HouseColorSystem, 0);
		initSubsystem((LivingWorldCampaignManager *&)TheLivingWorldCampaignManager, "TheLivingWorldCampaignManager", (LivingWorldCampaignManager *)new BfmeOwnBY, 0);
		initSubsystem(TheVictorySystem, "TheVictorySystem", new VictorySystem, 0);
		AsciiString commandMap;
		commandMap.format("Lang\\%s\\CommandMap.ini", GetRegistryLanguage().str());
		ini.load(commandMap, INI_LOAD_OVERWRITE, 0);
		initSubsystem(TheActionManager, "TheActionManager", (ActionManager *)new Rva000C3FF0, 0);
		initSubsystem(TheGameStateMap, "TheGameStateMap", new GameStateMap, 0);
		initSubsystem(TheGameState, "TheGameState", new GameState, 0);
		initSubsystem(TheGameResultsQueue, "TheGameResultsQueue", GameResultsInterface::_bfme_createNewGameResultsInterface(), 0);
		reinterpret_cast<Gen009D6DD0 *>(&xferCRC)->bfmeClose();
		TheSubsystemList->m_xfer = 0;
		TheGlobalData->m_iniCRC = xferCRC.m_crc;
		TheSubsystemList->postProcessLoadAll();
		setFramesPerSecondLimit(TheGlobalData->m_framesPerSecondLimit);
		TheAudio->setOn(TheGlobalData->m_audioOn && TheGlobalData->m_musicOn, 1);
		TheAudio->setOn(TheGlobalData->m_audioOn && TheGlobalData->m_soundsOn, 2);
		TheAudio->setOn(TheGlobalData->m_audioOn && TheGlobalData->m_sounds3DOn, 4);
		TheAudio->setOn(TheGlobalData->m_audioOn && TheGlobalData->m_speechOn, 8);
		TheAudio->setOn(TheGlobalData->m_audioOn && TheGlobalData->m_fieldA71, 0x10);

		TheNetwork = 0;
		AsciiString archive;
		archive = TheArchiveFileSystem->getArchiveFilenameForFile("lotrb.sec");
		if (archive.compareNoCase("lotrsec.big") != 0)
			m_quitting = true;
		archive = TheArchiveFileSystem->getArchiveFilenameForFile("lotra.sec");
		const char *slash = reverseFind(archive, '\\');
		if (slash)
			setFrom(archive, slash + 1);
		if (archive.compareNoCase("music.big") != 0)
			m_quitting = true;

		TheMapCache = new MapCache;
		TheMapCache->updateCache();
		if (TheGlobalData->m_buildMapCache)
			m_quitting = true;

		if (TheGlobalData->m_initialFile.isEmpty() == false)
		{
			AsciiString fname = TheGlobalData->m_initialFile;
			fname.toLower();
			if (((StringBase<char> &)fname).endsWithNoCase(".map", 4))
			{
				TheGlobalData->m_shellMapOn = false;
				TheGlobalData->m_playIntro = false;
				TheGlobalData->m_pendingFile = TheGlobalData->m_initialFile;
				if (!TheGlobalData->m_fieldB88)
				{
					const MapMetaData *md = 0;
					if (TheMapCache)
						md = TheMapCache->findMap(TheGlobalData->m_initialFile);
					GameMessage *msg = TheMessageStream->appendMessage(0x1e);
					if (md && md->m_isMultiplayer)
					{
						if (!TheSkirmishGameInfo)
							TheSkirmishGameInfo = new SkirmishGameInfo;
						TheSkirmishGameInfo->leaveGame();
						GameSlot *first = TheSkirmishGameInfo->getSlot(0);
						TheSkirmishGameInfo->m_field34 = first->m_field30;
						TheSkirmishGameInfo->m_field38 = first->m_field34;
						TheSkirmishGameInfo->enterGame();
						SeedBits bits;
						bits.seed = time(0);
						((W3DVolumetricShadow *)TheSkirmishGameInfo)->setOptimalExtrusionPadding(bits.real);
						TheSkirmishGameInfo->setMap(TheGlobalData->m_initialFile);
						TheSkirmishGameInfo->setMapCRC(md->m_CRC);
						TheSkirmishGameInfo->setMapSize(md->m_filesize);
						GameSlot slot;
						slot.setName(UnicodeString((const unsigned short *)L"Test"));
						GameSlotConnectInfo info;
						info.m_ip = 0;
						info.m_port = 0;
						slot.setState(SLOT_PLAYER, UnicodeString((const unsigned short *)L"Test"), &info);
						TheSkirmishGameInfo->setSlot(0, slot);
						seed = TheSkirmishGameInfo->m_seed;
						msg->appendIntegerArgument(2);
					}
					else
					{
						msg->appendIntegerArgument(0);
					}
					msg->appendIntegerArgument(1);
					msg->appendIntegerArgument(0);
				}
			}
			else if (((StringBase<char> &)fname).endsWithNoCase(".rep", 4))
			{
				TheRecorder->playbackFile(fname);
			}
		}

		if (getenv("_EA_RTS_HEADLESS"))
		{
			TheGlobalData->m_shellMapOn = false;
			TheGlobalData->m_playIntro = false;
			TheGlobalData->m_fieldDBF = false;
		}

		if (TheMapCache && TheGlobalData->m_shellMapOn)
		{
			AsciiString lowerName = TheGlobalData->m_shellMapName;
			lowerName.toLower();
			MapCache *cache = TheMapCache;
			MapCacheIterator it = cache->find(lowerName);
			if (it == cache->end())
				TheGlobalData->m_shellMapOn = false;
		}

		if (!TheGlobalData->m_playIntro)
			TheGlobalData->m_afterIntro = true;
		Rva00104750SetGlobal();
	}
	catch (ErrorCode ec)
	{
		if (ec == ERROR_INVALID_D3D)
		{
			AsciiString prompt("ERROR:D3DFailurePrompt");
			AsciiString mesg("ERROR:D3DFailureMessage");
			if (TheGameText)
			{
				UnicodeString uprompt = TheGameText->fetch(prompt);
				UnicodeString umesg = TheGameText->fetch(mesg);
				if (TheSystemIsUnicode)
				{
					MessageBoxW(0, umesg.str(), uprompt.str(), 0x1010);
				}
				else
				{
					AsciiString aprompt;
					AsciiString amesg;
					aprompt.translate(uprompt);
					amesg.translate(umesg);
					SetWindowPos(ApplicationHWnd, (void *)-2, 0, 0, 0, 0, 3);
					MessageBoxA(0, amesg.str(), aprompt.str(), 0x2010);
				}
				_exit(1);
			}
			_bfme_debugRecordCallsite(1);
			theDebug->crashBegin();
			theDebug->stream(0, 0)->write(mesg.str())->finish(1);
		}
	}
	catch (INIException &e)
	{
		const char *failure = e.mFailureMessage;
		if (failure)
		{
			_bfme_debugRecordCallsite(1);
			theDebug->crashBegin();
			theDebug->stream(0, 0)->write("\n\n")->write(e.mFailureMessage)->finish(1);
		}
		else
		{
			_bfme_debugRecordCallsite(1);
			theDebug->crashBegin();
			theDebug->stream(0, 0)->write("\n\nUncaught INI exception during initialization.")->finish(1);
		}
	}
	catch (...)
	{
		_bfme_debugRecordCallsite(1);
		theDebug->crashBegin();
		theDebug->stream(0, 0)->write("Uncaught Exception during initialization.")->finish(1);
	}

	if (!TheGlobalData->m_playIntro)
		TheGlobalData->m_afterIntro = true;
	m_field30 = 0;
	m_field34 = 6;
	m_field44 = 0.0f;
	m_field40 = 6.0f;
	Rva00104750SetGlobal();
	InitGameLogicRandom(seed);
	TheSubsystemList->resetAll();
	HideControlBar(true);
	if (TheGlobalData->m_fieldA7C)
		((Rva009A1B70 *)TheSubsystemList)->call();
	if (g_flag12ED4D9)
		Watchdog0040F780 = createWatchdog(300, 10, 10);
	if (Watchdog0040F780)
		Watchdog0040F780->start();
	initTiming();
	m_field50 = timeGetTime();
	Rva00077ce0().apply(0x36);
}

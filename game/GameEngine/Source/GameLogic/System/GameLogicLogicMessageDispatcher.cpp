// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /Iinputs/reference/shims/stringbaseascii /Iinputs/reference/shims/stringbaseunicode /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /Igame/Libraries/Source/WWVegas/WWLib
// stlport
#define Matrix4x4 Matrix4  // BFME renamed it
/*
**	Command & Conquer Generals Zero Hour(tm)
**	Copyright 2025 Electronic Arts Inc.
**
**	This program is free software: you can redistribute it and/or modify
**	it under the terms of the GNU General Public License as published by
**	the Free Software Foundation, either version 3 of the License, or
**	(at your option) any later version.
**
**	This program is distributed in the hope that it will be useful,
**	but WITHOUT ANY WARRANTY; without even the implied warranty of
**	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
**	GNU General Public License for more details.
**
**	You should have received a copy of the GNU General Public License
**	along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

////////////////////////////////////////////////////////////////////////////////
//																																						//
//  (c) 2001-2003 Electronic Arts Inc.																				//
//																																						//
////////////////////////////////////////////////////////////////////////////////

// FILE: GameLogicDispatch.cpp ////////////////////////////////////////////////////////////////////
// Author: Mike Booth, Colin Day
// Description: Message logic to drive the game play
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#define _BFME_RETAIL_TREE_INSERT_LAYOUT
// BFME's sound events take (name, int), retail 0x000B2CC0. Zero Hour's header does not
// declare that constructor, so add it to the class ahead of generateFilename.
// PreRTS.h already includes that header, so this has to come first.
#define generateFilename bfmeUnusedBeforeGenerateFilename( void ); \
	AudioEventRTS( const AsciiString& eventName, int extra ); \
	void generateFilename
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/AudioEventRTS.h"
#undef generateFilename

// Retail releases the four sound names below by calling StringBase<char>::releaseBuffer
// (0x00887940) in place, where the out-of-line destructor would call 0x0005EE90.
inline AsciiString::~AsciiString() { ((StringBase<char> *)this)->releaseBuffer(); }

// The five message cleanups call the wide buffer release at 0x008881D0
// directly. The out-of-line UnicodeString destructor is at 0x0005EEA0.
inline UnicodeString::~UnicodeString() { ((StringBase<unsigned short> *)this)->releaseBuffer(); }

#include "Common/CRCDebug.h"
#include "Common/GameAudio.h"
#include "Common/GameEngine.h"
#include "Common/GlobalData.h"
#include "Common/NameKeyGenerator.h"
#include "Common/ThingFactory.h"
#include "Common/Player.h"
#include "Common/PlayerList.h"
#include "Common/PlayerTemplate.h"
#include "Common/MessageStream.h"
#include "Common/MultiplayerSettings.h"
#include "Common/Recorder.h"
#include "Common/BuildAssistant.h"
#include "Common/SpecialPower.h"
#include "Common/ThingTemplate.h"
#include "Common/Upgrade.h"
#include "Common/StatsCollector.h"
#include "Common/Radar.h"

#include "GameLogic/AIPathfind.h"
#include "GameLogic/GameLogic.h"
#include "GameLogic/Locomotor.h"
#include "GameLogic/Object.h"
#include "GameLogic/ObjectCreationList.h"
#include "GameLogic/ObjectIter.h"
//#include "GameLogic/PartitionManager.h"
#include "GameLogic/AI.h"
#include "GameLogic/Module/AIUpdate.h"
#include "GameLogic/Module/BodyModule.h"
#include "GameLogic/Module/OpenContain.h"
#include "GameLogic/Module/ProductionUpdate.h"
#include "GameLogic/Module/SpecialPowerModule.h"
#include "GameLogic/ScriptActions.h"
#include "GameLogic/ScriptEngine.h"
#include "GameLogic/VictoryConditions.h"
#include "GameLogic/Weapon.h"

#include "GameClient/CommandXlat.h"
#include "GameClient/ControlBar.h"
#include "GameClient/Drawable.h"
#include "GameClient/Eva.h"
#include "GameClient/GameText.h"
#include "GameClient/GameWindowTransitions.h"
#include "GameClient/GameWindowManager.h"
#include "GameClient/GuiCallbacks.h"
#include "GameClient/InGameUI.h"
#include "GameClient/KeyDefs.h"
#include "GameClient/Mouse.h"
#include "GameClient/ParticleSys.h"
#include "GameClient/Shell.h"
#include "GameClient/Module/BeaconClientUpdate.h"
#include "GameClient/LookAtXlat.h"

#include "GameNetwork/NetworkInterface.h"

#ifdef _INTERNAL
// for occasional debugging...
//#pragma optimize("", off)
//#pragma MESSAGE("************************************** WARNING, optimization disabled for debugging purposes")
#endif


static bool theBuildPlan;
static Object *thePlanSubject[64];
static int thePlanSubjectCount;

// GameLogic::logicMessageDispatcher, retail 0x00397540, 12044 bytes with its
// switch tables. It carries out every order in the logic message stream.
// Follows the Zero Hour dispatcher of this name; the Open BFME 2 relative
// supplied the BFME cases (formations, stances, castles, bookends).
//
// What fixed the code: one Coord3D per case filled member by member, the
// movement order passed as an unnamed object, dozer construction placed after
// the castle cases (static flag bits follow source order), the disabled debug
// command name (it owns the first two unwind states), player fields read
// through getters, and a visible findObjectByID.
//
// Dispatch397540Calls names callees by address only: each member is an
// abi-view pin on the body at that RVA, not an identity claim.
class CampaignManager;
extern "C" CampaignManager *__identifier("?TheLivingWorldLogic@@3PAVLivingWorldLogic@@A");
#define TheLivingWorldLogic __identifier("?TheLivingWorldLogic@@3PAVLivingWorldLogic@@A")
extern "C" LookAtTranslator *__identifier("?g_bfmeSingletonVVD@@3PAVBfmeOwnVVD@@A");
#define g_bfmeSingletonVVD __identifier("?g_bfmeSingletonVVD@@3PAVBfmeOwnVVD@@A")
class Rva00150D80Group { public: void dispatch(void*,int,void*); };
class BfmeMgr2B0 { public: void forwardVal(void*); }; // 0x003838E0
class Rva00027D6DMoney { public: void unidentified_00027d6d(unsigned,bool); };
class BfmeX1004;
class BfmeHold1004 { public: BfmeX1004 *bfmeFind1004(); };
struct BfmeObjectReference { Object *resolve(); };
struct Dispatch397540Calls {
    Object *rva0009A510(ObjectID);  // GameLogic::findObjectByID
    bool rva0005C5E0();  // Rva0005C5E0::isEither
    void rva0009B590(unsigned,int,bool,unsigned);  // RecorderClass::handleCRCMessage
    bool rva001506E0();  // AIGroup::isEmpty
    bool rva00151020(int,int);  // AIGroup::setWeaponLockForGroup
    void rva00151130(int);  // BfmeList1005::bfmeGoD1005
    void rva00150BA0(int);  // BfmeThingGV::bfmeTellGV
    void rva00155B90(int);  // AIGroup::groupIdle
    void rva00155490(int);  // AIGroup::groupScatter
    void rva001563E0(Object*,int);  // Rva001563E0Owner::notifyMembers
    void rva00156570(Object*,int);  // Rva00156570Owner::notifyMembers
    void rva00156380(Object*,int);  // Rva00156380Owner::notifyMembers
    void rva001562C0(Object*,int);  // Rva001562C0Owner::notifyMembers
    void rva00156320(Object*,int);  // Rva00156320Owner::notifyMembers
    void rva001565D0(const Coord3D*,int);  // Rva001565D0Owner::notifyMembers
    void rva00156840(const Coord3D*,int,int);  // AIGroup::groupGuardPosition
    void rva0015A130(Object*,int);  // Rva0015A190Owner::rva0015A130
    char rva001518F0(Player*);  // BfmeOwnerZY::bfmeScanZY
    void rva00387A50();  // GameLogic::bfme_appendGameOverDetails
    void rva00396B00(bool,bool);  // U4Sink0060D3B0::push
    void rva003C1AD0(bool);  // Rva003C1A50::start
    void rva003838D0(int);  // Rva003838D0::invoke
    void rva00383980();  // BfmeHost961::bfmeGo961
    void rva003855F0();  // Rva003855F0Owner::reset_003855F0
    void *rva00087A80();  // Overridable::getFinalOverride
    void *rva001BF570();  // Object::getProductionUpdateInterface
    void rva001C9B80(int);  // BfmeThing916D::bfmeGo916D
    void rva00240780(Object*,int);  // AICommandInterface::aiBfmeObjectCommand3E
    void rva00154330(Object*,int);  // AICommandInterface::aiExit
    void rva0015A030(const Coord3D*,int,int);  // AIGroup::groupAttackMoveToPosition
    const UpgradeTemplate *rva0010A950(NameKeyType);  // Rva0010A950UpgradeCenter::findByKey
    const ThingTemplate *rva00137E80(const AsciiString&);  // BfmeThingFactory::findTemplate
    Object *rva00138520(const ThingTemplate*,Team*,const void*,int);  // ThingFactory::newObject
    void rva00603520();  // BeaconClientUpdate::hideBeacon
    void rva00411BB0();  // Rva00411BB0::handOff
    void rva00418880(const UnicodeString&);  // Drawable::setCaptionText
    bool rva004233A0(int,const Coord3D*);  // Eva::setShouldPlay
    void rva0026EE30();  // Rva0026EE30::guardedUpdate
    void rva000D2B70(int,GameMessage*);  // Player::processSelectTeamGameMessage
    void rva000D2A60(int,GameMessage*);  // Player::processAddTeamGameMessage
    Object *rva001AA5B0(const Coord3D*);
    void rva00411F80(bool);  // Drawable::setSelectable
    void rva000CDD50(int,const ThingTemplate**,bool,int*,bool);  // Player::countObjectsByThingTemplate
    bool rva005B53D0();  // Gen_005B53D0::bfmeExpired
    void rva005B5420(const ICoord2D&);  // LinearOffsetTextureMapperClass::Set_Current_UV_Offset
    void rva00156B10();  // AIGroup::groupStealthIdle
    void rva00150B60(int);  // BfmeThingEG::bfmeTellEG
    void rva001510F0(int);  // BfmeList1005::bfmeGoC1005
    void rva001501F0(bool);  // Gen_001501f0::m
    void rva00151560(void*,void*);  // BfmeHostABG::bfmeVisitABG
    bool rva000C99D0(const ThingTemplate*);  // Player::canAffordBuild
    void rva00156A90(Object*,int);  // AIGroup::groupBfmeCommand45
    void rva00150C90(unsigned,const Coord3D*,Object*,unsigned,int);  // Rva00150C90AIGroup::groupDoSpecialPowerAtLocation
    void rva00150BE0(unsigned,unsigned,int);  // AIGroup::groupDoSpecialPower
    void rva00152110(unsigned,Object*,unsigned,int);  // Rva00152110AIGroup::groupDoSpecialPowerAtObject
    void rva00151170(const UpgradeTemplate*,const ThingTemplate*);  // AIGroup::queueUpgrade
    void rva00151230(const UpgradeTemplate*);  // BfmeOwnerGA::bfmeNotifyGA
    void rva00159AD0(void*,int);
    void rva00150ED0(Object*,int);  // Rva00150ED0Host::dispatch
    void rva001C89E0(Player*);  // Object::notifyRva001C89E0
    void rva00382E30(Object*,bool,unsigned,bool);  // GameLogic::selectObject
    void rva00382F50(Object*,unsigned,bool);  // GameLogic::deselectObject
    void rva000D48E0(Player*,bool);  // BfmeLinkedObj::link
    void rva0006C3A0();  // GameEngine::_bfme_terminateChildProcesses
    void *rva000D4490();  // BfmeOwnerXF::bfmeFindXF
    void *rva001BF670();  // Object::getCountermeasuresBehaviorInterface
    bool rva001BE570();  // Object::isLocallyControlled
    void *rva001BEE60(NameKeyType);  // Object::findModule
    void *rva001C39A0();  // Object::getCommandSetString
    void *rva004A0340(void*);  // ControlBar::findCommandSet
    void *rva0049C590(int);  // CommandSet::getCommandButton
    int rva000C4640();  // SpecialPowerTemplate::getSpecialPowerType
    void rva001EDAD0(void*);  // BfmeOwnVSI::bfmeApplyVSI
    bool rva0036E420(bool);  // Rva0036E420Castle::canUnpack
    bool rva0036BA40();  // Rva0036BA40::is
    bool rva00371550(Player*,void*);  // CastleBehavior::isPlayerAllowedToPackOrUnpack
    bool rva0036F8D0(Player*);  // CastleBehavior::canPlayerAffordUnpack
    bool rva0036BA60(Player*,const ThingTemplate*);  // Rva0036BA60PurchaseContext::canAfford
    void rva00376B00(bool,const ThingTemplate*);  // CastleBehavior::initiateUnpack
    void rva00376C70();  // CastleBehavior::initiatePack
    bool rva000C4D40(int);  // BFMEActionObject::testStatus
    bool rva000A2CF0(int);  // Thing::isKindOf
    bool rva000D3F10(int);  // Rva000D3F10::test
    void rva000D3EB0(int,bool);  // Object::setStatusBit
    void rva00162CD0(int);  // Object::clearStatus
    void rva001C30F0(int,int);  // Object::kill
    void rva001CE3F0();  // Rva001CE3F0::apply
    void rva000EA5A0(Object*,int);  // ScoreKeeper::addObjectBuilt
    void *rva001BEF20();  // Rva001BEF20FieldAddress::get
    void *rva001CB020(bool);  // BfmeObjAS::bfmeParentAS
    void rva001CE940(int);  // Rva001CE940Object::rva001CE940
    void rva001C9AC0(int);  // Gen001C9AC0::handle
    void rva001CE830(int);  // Rva001CE830Object::rva001CE830
    void rva001C9A10(int);  // Gen001C9A10::handle
    bool rva00278830();
    bool rva001CC880(int);  // Object::testStatusRva001CC880
    void rva000D87E0(int);  // AICommandInterface::aiIdle
    void rva001CE6F0(unsigned);  // Object::rva001CE6F0
    void rva001B33E0(bool);  // FiringTracker::coolDown
    void rva000F2150(int);  // Object::setSingleModelCondition
    void rva000F20F0(int,bool);  // Object::unidentified_000F20F0
    void rva0038B430(unsigned,int,unsigned,GameMessage*,bool,unsigned);  // GameLogic::bfme_processLogicCRC
    void rva001C7E60(int);  // Object::setEffectivelyDead
    void rva00396830(float,float,float,float,float,float,float);  // Gen_00396830::bfmeSet
};
struct Dispatch397540Move { const Coord3D *position; bool append; void *rva_8; void *rva_c; Dispatch397540Move(const Coord3D *p,bool a):position(p),append(a),rva_8(0),rva_c(0){} Dispatch397540Move *follow(){append=true;return this;} };
void Rva00397350GlobalRallyPointFeedback(Object*,const Coord3D&);
struct BfmeReferenceOwner; struct BfmeReferenceResolveState;
bool bfmeTryResolveReference(BfmeReferenceOwner*,BfmeReferenceResolveState*,int,int); // doSetRallyPoint 0x00396D40 with its two extra arguments
bool isValidBeaconPosition_001A40C0(Coord3D*);
// Only the witnessed slot is callable in each interface view. Distinct
// dummy parameter types append slots without overriding a base virtual.
template<unsigned N> struct DispatchSlotToken {};
template<unsigned N> struct DispatchSlotPadding : DispatchSlotPadding<N-1> {
    virtual void reserved(DispatchSlotToken<N>*);
};
template<> struct DispatchSlotPadding<0> {};
template<unsigned Slot,class R> struct VDispatch0 : DispatchSlotPadding<Slot/4> { virtual R invoke(); };
template<unsigned Slot,class R,class A> struct VDispatch1 : DispatchSlotPadding<Slot/4> { virtual R invoke(A a); };
template<unsigned Slot,class R,class A,class B> struct VDispatch2 : DispatchSlotPadding<Slot/4> { virtual R invoke(A a,B b); };
template<unsigned Slot,class R,class A,class B,class C> struct VDispatch3 : DispatchSlotPadding<Slot/4> { virtual R invoke(A a,B b,C c); };
template<unsigned Slot,class R,class A,class B,class C,class D> struct VDispatch4 : DispatchSlotPadding<Slot/4> { virtual R invoke(A a,B b,C c,D d); };
template<unsigned Slot,class R,class A,class B,class C,class D,class E> struct VDispatch5 : DispatchSlotPadding<Slot/4> { virtual R invoke(A a,B b,C c,D d,E e); };
struct Dispatch397540View {
    bool rva_0; float rva_4,rva_8,rva_c,rva_10,rva_14,rva_18,rva_1c;
    __forceinline Dispatch397540View() { rva_0=false; rva_4=0; rva_8=0; rva_c=0; rva_1c=0; rva_18=0; rva_14=0; rva_10=0; }
};

template<unsigned Slot> struct Rva397540Message : DispatchSlotPadding<Slot/4> { virtual void __cdecl invoke(UnicodeString text,...); };
__forceinline const wchar_t* dispatchUnicodeText(const UnicodeString &s) {
    void *p=*(void *const *)&s; return p?(const wchar_t*)((char*)p+8):L"";
}
#define FIELD(T,p,o) (*(T*)((char*)(p)+(o)))
#define CALLS(p) ((Dispatch397540Calls*)(p))
static const bool dispatchDebugLogging = false;
struct Dispatch397540PlayerTemplate { char rva_0[0xe4]; AsciiString rva_e4; };
struct Dispatch397540Player {
    char rva_0[4]; const Dispatch397540PlayerTemplate *rva_4; char rva_8[0x24-8]; int rva_24; char rva_28[0x230-0x28]; Team *rva_230;
    const Dispatch397540PlayerTemplate *getTemplate() const { return rva_4; }
    int getIndex() const { return rva_24; }
    Team *getTeam() const { return rva_230; }
};
struct Dispatch397540PlayerList { char rva_0[0xc]; Player *rva_c; int rva_10; Player *getLocal() const { return rva_c; } int getCount() const { return rva_10; } };
#define PV(p) ((Dispatch397540Player*)(p))
template<unsigned O,class T> struct Dispatch397540At { char rva_0[O]; T value; T get() const { return value; } };
#define GET(T,p,o) (((Dispatch397540At<o,T>*)(p))->get())
#define PL ((Dispatch397540PlayerList*)ThePlayerList)
// Retail's GameLogic::findObjectByID is the out-of-line hash lookup at 0x0009A510
// (hash_map at this+0xB0). Its body stays visible here so the compiler knows the
// call writes no memory and keeps TheGameLogic in a register over it.
typedef _STL::hash_map<int, Object *, _STL::hash<int>, _STL::equal_to<int> > Dispatch397540ObjectHash;
__declspec(noinline) inline Object *GameLogic::findObjectByID( ObjectID id )
{
	if( id == INVALID_ID )
		return NULL;
	Dispatch397540ObjectHash &hash = *(Dispatch397540ObjectHash *)((char *)this + 0xB0);
	Dispatch397540ObjectHash::iterator it = hash.find( id );
	if( it == hash.end() )
		return NULL;
	return (*it).second;
}

void GameLogic::logicMessageDispatcher( GameMessage *msg, void *userData )
{

	Player *thisPlayer = ThePlayerList->getNthPlayer( msg->getPlayerIndex() );
	DEBUG_ASSERTCRASH( thisPlayer, ("logicMessageDispatcher: Processing message from unknown player (player index '%d')\n", 
																	msg->getPlayerIndex()) );
	AIGroup *currentlySelectedGroup = NULL;
	if (FIELD(int,(this), 0x10c) != 8 && FIELD(int,(this), 0x10c) != 4)
	{
		if (msg->getType() >= GameMessage::MSG_BEGIN_NETWORK_MESSAGES && msg->getType() <= GameMessage::MSG_END_NETWORK_MESSAGES)
		{
			if (msg->getType() != 0x449 && msg->getType() != 0x446)
			{
				currentlySelectedGroup = TheAI->createGroup(); 
				CRCGEN_LOG(( "Creating AIGroup %d in GameLogic::logicMessageDispatcher()\n", (currentlySelectedGroup)?currentlySelectedGroup->getID():0 ));
				thisPlayer->getCurrentSelectionAsAIGroup(currentlySelectedGroup);
				if (CALLS(currentlySelectedGroup)->rva001506E0())
				{
					TheAI->destroyGroup(currentlySelectedGroup);
					currentlySelectedGroup = NULL;
				}
				if (currentlySelectedGroup) {
                    if (msg->getType() == 0x41e) {
                        if (CALLS(currentlySelectedGroup)->rva001518F0(thisPlayer)) currentlySelectedGroup = NULL;
                    } else if (msg->getType() != 0x41c && currentlySelectedGroup->removeAnyObjectsNotOwnedByPlayer(thisPlayer))
                        currentlySelectedGroup = NULL;
                }
				if(TheStatsCollector)
					TheStatsCollector->collectMsgStats(msg);
			}
		}
	}
    if (dispatchDebugLogging) {
        AsciiString commandName;
        commandName = msg->getCommandAsAsciiString();
        if (msg->getType() < 1000 || msg->getType() > 1999)
            ((StringBase<char>*)&commandName)->concat(" (NON-LOGIC-MESSAGE!!!)");
        else if (msg->getType() == 1000)
            commandName = " (CRC message!)";
    }
	int msgType = msg->getType();
	switch( msgType )
	{
case 0x1f: {
    const GameMessageArgumentType *argument=msg->getArgument(0); CALLS(TheLivingWorldLogic)->rva003C1AD0(argument->boolean); break;
}
case 0x1e: {
    int mode=msg->getArgument(0)->integer;
    int rank=0; GameDifficulty difficulty=DIFFICULTY_NORMAL;
    if (mode==4 && FIELD(int,(TheGameLogic),0x10c)==4) break;
    if (FIELD(unsigned char,(msg),0x18)>=2) difficulty=(GameDifficulty)msg->getArgument(1)->integer;
    if (FIELD(unsigned char,(msg),0x18)>=3) rank=msg->getArgument(2)->integer;
    if (FIELD(unsigned char,(msg),0x18)>=4) {
        int fps=msg->getArgument(3)->integer;
        if (fps<1 || fps>1000) fps=PV(TheGlobalData)->getIndex();
        ((VDispatch1<0x2c,void,int>*)(TheGameEngine))->invoke(fps);
        FIELD(bool,(TheGlobalData),0x1e)=true;
    }
    prepareNewGame(mode,difficulty,rank);
    startNewGame(false);
    break;
}
case 0x1d: {
    if (currentlySelectedGroup) TheAI->destroyGroup(currentlySelectedGroup);
    CALLS(this)->rva00387A50();
    GameLogic *logic=TheGameLogic;
    bool shell=false;
    if(FIELD(int,(logic),0x10c)==2 || CALLS(logic)->rva0005C5E0()) shell=true;
    CALLS(logic)->rva00396B00(shell,true);
    return;
}
case 0x70:
		{
			DEBUG_LOG(("META: begin path build\n"));
			DEBUG_ASSERTCRASH(!theBuildPlan, ("mismatched theBuildPlan"));
			if (theBuildPlan == false)
			{
				theBuildPlan = true;
				thePlanSubjectCount = 0;
			}
			break;
		}
case 0x71:
		{
			DEBUG_LOG(("META: end path build\n"));
			DEBUG_ASSERTCRASH(theBuildPlan, ("mismatched theBuildPlan"));
			for( int i=0; i<thePlanSubjectCount; i++ )
			{
				AIUpdateInterface *ai = FIELD(AIUpdateInterface*,(thePlanSubject[i]),0x204);
				if (ai)
					CALLS(ai)->rva0026EE30();
			}
			theBuildPlan = false;
			thePlanSubjectCount = 0;
			break;
		}
case 0x3e9:
case 0x3ea: {
    bool clear=msg->getArgument(0)->boolean;
    if (!thisPlayer) break;
    if (clear) {
        AIGroup *group=TheAI->createGroup();
        thisPlayer->getCurrentSelectionAsAIGroup(group);
        if (group) {
            const VecObjectID& ids=group->getAllIDs();
            for(VecObjectID::const_iterator it=ids.begin();it!=ids.end();++it) {
                Object *object=findObjectByID(*it);
                if (object) CALLS(object)->rva001C89E0(thisPlayer);
            }
            thisPlayer->setCurrentlySelectedAIGroup(NULL);
        }
    }
    bool first=true;
    for (int i=1;i<FIELD(unsigned char,(msg),0x18);++i) {
Object *object=TheGameLogic->findObjectByID(msg->getArgument(i)->objectID); if (object) { CALLS(TheGameLogic)->rva00382E30(object,clear && first,1u<<PV(thisPlayer)->getIndex(),false); first=false; }
    }
    break;
}
case 0x3ec: {
    Player *player=ThePlayerList->getNthPlayer(msg->getPlayerIndex());
    if (player) for (int i=0;i<FIELD(unsigned char,(msg),0x18);++i) {
        ObjectID id=msg->getArgument(i)->objectID;
        GameLogic *logic=TheGameLogic;
        Object *object=logic->findObjectByID(id);
        if (object) CALLS(logic)->rva00382F50(object,1u<<PV(player)->getIndex(),false);
    }
    break;
}
case 0x3eb: {
    if (!thisPlayer) break;
    AIGroup *group=TheAI->createGroup();
    thisPlayer->getCurrentSelectionAsAIGroup(group);
    if (group) {
        const VecObjectID& ids=group->getAllIDs();
        for(VecObjectID::const_iterator it=ids.begin();it!=ids.end();++it) {
            Object *object=findObjectByID(*it);
            if (object) CALLS(object)->rva001C89E0(thisPlayer);
        }
        thisPlayer->setCurrentlySelectedAIGroup(NULL);
    }
    break;
}
case 0x3ed:
case 0x3ee:
case 0x3ef:
case 0x3f0:
case 0x3f1:
case 0x3f2:
case 0x3f3:
case 0x3f4:
case 0x3f5:
case 0x3f6:
		{
			Int playerIndex = msg->getPlayerIndex();
			Player *player = ThePlayerList->getNthPlayer(playerIndex);
			DEBUG_ASSERTCRASH(player != NULL, ("Could not find player for create team message"));
			if (player == NULL)
			{
				break;
			}
			player->processCreateTeamGameMessage(msg->getType() - 0x3ed, msg);
			break;
		}
case 0x3f7:
case 0x3f8:
case 0x3f9:
case 0x3fa:
case 0x3fb:
case 0x3fc:
case 0x3fd:
case 0x3fe:
case 0x3ff:
case 0x400:
		{
			Int playerIndex = msg->getPlayerIndex();
			Player *player = ThePlayerList->getNthPlayer(playerIndex);
			DEBUG_ASSERTCRASH(player != NULL, ("Could not find player for select team message"));
			if (player == NULL)
			{
				break;
			}
			CALLS(player)->rva000D2A60(msg->getType() - 0x3f7, msg);
			break;
		}
case 0x401:
case 0x402:
case 0x403:
case 0x404:
case 0x405:
case 0x406:
case 0x407:
case 0x408:
case 0x409:
case 0x40a:
		{
			Int playerIndex = msg->getPlayerIndex();
			Player *player = ThePlayerList->getNthPlayer(playerIndex);
			DEBUG_ASSERTCRASH(player != NULL, ("Could not find player for add team message"));
			if (player == NULL)
			{
				break;
			}
			CALLS(player)->rva000D2B70(msg->getType() - 0x401, msg);
			break;
		}
case 0x412: {
    Object *object=TheGameLogic->findObjectByID(msg->getArgument(0)->objectID);
    const Coord3D *src=&msg->getArgument(1)->location; Coord3D dispatchPosition; dispatchPosition.x=src->x; dispatchPosition.y=src->y; dispatchPosition.z=src->z;
    bool feedback=msg->getArgument(2)->boolean;
    Object *target=TheGameLogic->findObjectByID(msg->getArgument(3)->objectID);
    if (object) {
        if (feedback && !target) Rva00397350GlobalRallyPointFeedback(object,dispatchPosition);
        else bfmeTryResolveReference((BfmeReferenceOwner*)object,(BfmeReferenceResolveState*)&dispatchPosition,1,0);
    }
    break;
}
case 0x40c:
		{
			WeaponSlotType weaponSlot = (WeaponSlotType)msg->getArgument( 0 )->integer;
			Int maxShotsToFire = msg->getArgument( 1 )->integer;
			if( currentlySelectedGroup && CALLS(currentlySelectedGroup)->rva00151020( weaponSlot, LOCKED_TEMPORARILY ))
			{
				currentlySelectedGroup->groupAttackPosition( NULL, maxShotsToFire, CMD_FROM_PLAYER );
			}
			break;
		}
case 0x40e: {
    int weapon=msg->getArgument(0)->integer;
    Object *target=TheGameLogic->findObjectByID(msg->getArgument(1)->objectID);
    int shots=msg->getArgument(2)->integer;
    if (!target) break;
    if (!currentlySelectedGroup) return;
    if (CALLS(currentlySelectedGroup)->rva00151020(weapon,1)) {
        CALLS(currentlySelectedGroup)->rva00155B90(2);
        CALLS(currentlySelectedGroup)->rva00151020(weapon,1);
        currentlySelectedGroup->groupAttackObject(target,shots,CMD_FROM_PLAYER);
    }
    break;
}
case 0x40d:
		{
			WeaponSlotType weaponSlot = (WeaponSlotType)msg->getArgument( 0 )->integer;
			const Coord3D *src=&msg->getArgument( 1 )->location; Coord3D dispatchPosition; dispatchPosition.x=src->x; dispatchPosition.y=src->y; dispatchPosition.z=src->z;
			Int maxShotsToFire = msg->getArgument( 2 )->integer;
			if (!currentlySelectedGroup) return; 
			{
				if (CALLS(currentlySelectedGroup)->rva00151020( weaponSlot, LOCKED_TEMPORARILY ))
 					currentlySelectedGroup->groupAttackPosition( &dispatchPosition, maxShotsToFire, CMD_FROM_PLAYER );
			}  
			break;
		}
case 0x40f:
		{
			UnsignedInt specialPowerID = msg->getArgument( 0 )->integer;
			UnsignedInt options = msg->getArgument( 1 )->integer;
			ObjectID sourceID = msg->getArgument(2)->objectID;
			Object* source = TheGameLogic->findObjectByID(sourceID);
			if (source != NULL)
			{
				AIGroup* theGroup = TheAI->createGroup();
				theGroup->add(source);
				CALLS(theGroup)->rva00150BE0(specialPowerID,options,2);
				TheAI->destroyGroup(theGroup);
			}
			else
			{
				if (!currentlySelectedGroup) return; 
				{
					CALLS(currentlySelectedGroup)->rva00150BE0(specialPowerID,options,2);
				}
			}
			break;
		}
case 0x410: {
    unsigned power=msg->getArgument(0)->integer;
    const Coord3D *src=&msg->getArgument(1)->location; Coord3D dispatchPosition; dispatchPosition.x=src->x; dispatchPosition.y=src->y; dispatchPosition.z=src->z;
    ObjectID oid=msg->getArgument(2)->objectID; Object *obstacle=TheGameLogic->findObjectByID(oid);
    unsigned options=msg->getArgument(3)->integer;
    ObjectID sid=msg->getArgument(4)->objectID; Object *source=TheGameLogic->findObjectByID(sid);
    if (source) {
        AIGroup *group=TheAI->createGroup(); group->add(source);
        CALLS(group)->rva00150C90(power,&dispatchPosition,(Object*)obstacle,options,2);
        TheAI->destroyGroup(group);
    } else {
        if (!currentlySelectedGroup) return;
        CALLS(currentlySelectedGroup)->rva00150C90(power,&dispatchPosition,(Object*)obstacle,options,0);
    }
    break;
}
case 0x411: {
    unsigned power=msg->getArgument(0)->integer;
    ObjectID oid=msg->getArgument(1)->objectID; Object *target=TheGameLogic->findObjectByID(oid);
    if (!target) break;
    unsigned options=msg->getArgument(2)->integer;
    ObjectID sid=msg->getArgument(3)->objectID; Object *source=TheGameLogic->findObjectByID(sid);
    Coord3D dispatchPosition; dispatchPosition.x=0; dispatchPosition.y=0; dispatchPosition.z=0;
    bool location=false;
    if (FIELD(int,(target),0x74)>=99999996 && FIELD(int,(target),0x74)<=99999999) {
        const Coord3D *src=&msg->getArgument(4)->location; dispatchPosition.x=src->x; dispatchPosition.y=src->y; dispatchPosition.z=src->z; location=true;
    }
    if (source) {
        AIGroup *group=TheAI->createGroup(); group->add(source);
        if (location) CALLS(group)->rva00150C90(power,&dispatchPosition,target,options,0);
        else CALLS(group)->rva00152110(power,target,options,0);
        TheAI->destroyGroup(group);
    } else {
        if (!currentlySelectedGroup) return;
        if (location) CALLS(currentlySelectedGroup)->rva00150C90(power,&dispatchPosition,target,options,0);
        else CALLS(currentlySelectedGroup)->rva00152110(power,target,options,0);
    }
    break;
}
case 0x414: {
    const UpgradeTemplate *upgrade=CALLS(TheUpgradeCenter)->rva0010A950((NameKeyType)msg->getArgument(1)->integer);
    if (!upgrade) break;
    const ThingTemplate *what=0;
    if (msg->getArgument(2)->integer) what=TheThingFactory->findByTemplateID((unsigned short)msg->getArgument(2)->integer);
    if (!currentlySelectedGroup) return;
    CALLS(currentlySelectedGroup)->rva00151170(upgrade,what); break;
}
case 0x415: {
    const UpgradeTemplate *upgrade=CALLS(TheUpgradeCenter)->rva0010A950((NameKeyType)msg->getArgument(0)->integer);
    if (!upgrade) break;
    if (!currentlySelectedGroup) return;
    CALLS(currentlySelectedGroup)->rva00151230(upgrade); break;
}
case 0x413: {
    int index=msg->getArgument(0)->integer;
    ScienceType science=(ScienceType)msg->getArgument(1)->integer;
    if (science == SCIENCE_INVALID || !thisPlayer) break;
    Player *player=ThePlayerList->getNthPlayer(index);
    if (player) player->attemptToPurchaseScience(science);
    break;
}
case 0x416: {
    Object *producer=((BfmeObjectReference*)currentlySelectedGroup)->resolve();
    void *what; int id;
    if (msg->getArgument(0)->boolean) { id=msg->getArgument(1)->integer; what=0; }
    else {
        id=-1;
        const ThingTemplate *t=TheThingFactory->findByTemplateID((unsigned short)msg->getArgument(1)->integer);
        what=t?CALLS(t)->rva00087A80():0;
    }
    int production=msg->getArgument(2)->integer;
    bool flag=msg->getArgument(3)->boolean;
    if (producer && (what || id!=-1)) {
        void *pu=CALLS(producer)->rva001BF570();
        if (pu) {
            void *owner=((VDispatch0<8,void*>*)(pu))->invoke();
            ((VDispatch5<0x1c,void,const void*,int,const void*,int,bool>*)(pu))->invoke(what,id,owner,production,flag);
        }
    }
    break;
}
case 0x422: {
    Object *object=TheGameLogic->findObjectByID(msg->getArgument(0)->objectID);
    if (!currentlySelectedGroup) return;
    if (object) CALLS(currentlySelectedGroup)->rva00156A90(object,0);
    break;
}
case 0x42f: {
    const Coord3D *src=&msg->getArgument(0)->location; Coord3D dispatchPosition; dispatchPosition.x=src->x; dispatchPosition.y=src->y; dispatchPosition.z=src->z;
    if (!currentlySelectedGroup) return;
    CALLS(currentlySelectedGroup)->rva00151130(LOCKED_TEMPORARILY);
    CALLS(currentlySelectedGroup)->rva0015A030(&dispatchPosition,0x7fffffff,0);
    break;
}
case 0x42b:
		{
			Object *enter = TheGameLogic->findObjectByID( msg->getArgument( 1 )->objectID );
			if( enter == NULL )
				break;
			if (!currentlySelectedGroup) return; 
			{
				CALLS(currentlySelectedGroup)->rva00151130(LOCKED_TEMPORARILY);	
				CALLS(currentlySelectedGroup)->rva0015A130( enter, CMD_FROM_PLAYER );
			}
			break;
		}
case 0x41c: {
    Object *exiter=TheGameLogic->findObjectByID(msg->getArgument(0)->objectID);
    Object *container=((BfmeObjectReference*)currentlySelectedGroup)->resolve();
    if (!exiter || !container || exiter->getControllingPlayer()!=thisPlayer) break;
    void *contain=FIELD(void*,(container),0x1fc);
    if (!contain || !((VDispatch1<0xd4,bool,const void*>*)(contain))->invoke(exiter)) break;
    CALLS(exiter)->rva001C9B80(1);
    void *ai=FIELD(void*,(exiter),0x204);
    if (ai) {
        if (CALLS(exiter)->rva000A2CF0(0x6c)) CALLS((char*)ai+0x20)->rva00240780(container,0);
        else CALLS((char*)ai+0x20)->rva00154330(container,0);
    }
    break;
}
case 0x41d:
		{
			if (!currentlySelectedGroup) return; 
			{
				CALLS(currentlySelectedGroup)->rva00151130(LOCKED_TEMPORARILY);	
				currentlySelectedGroup->groupEvacuate( CMD_FROM_PLAYER );
			}  
			break;
		}
case 0x41e: {
    if (!currentlySelectedGroup) return;
    CALLS(currentlySelectedGroup)->rva00151130(1);
    CALLS(currentlySelectedGroup)->rva00150BA0(0);
    break;
}
case 0x427:
		{
			Object *repairDepot = TheGameLogic->findObjectByID( msg->getArgument( 0 )->objectID );
			if( repairDepot == NULL )
				break;
			if (!currentlySelectedGroup) return; 
				CALLS(currentlySelectedGroup)->rva001563E0( repairDepot, CMD_FROM_PLAYER );
			break;
		}
case 0x42c:
		{
			Object *dockBuilding = TheGameLogic->findObjectByID( msg->getArgument( 0 )->objectID );
			if( dockBuilding == NULL )
				break;
			if (!currentlySelectedGroup) return; 
				CALLS(currentlySelectedGroup)->rva00156570( dockBuilding, CMD_FROM_PLAYER );
			break;
		}
case 0x42d: {
    const Coord3D *src=&msg->getArgument(0)->location; Coord3D dispatchPosition; dispatchPosition.x=src->x; dispatchPosition.y=src->y; dispatchPosition.z=src->z;
    if (!currentlySelectedGroup) return;
    CALLS(currentlySelectedGroup)->rva001565D0(&dispatchPosition,0); break;
}
case 0x428:
		{
			Object *healDest = TheGameLogic->findObjectByID( msg->getArgument( 0 )->objectID );
			if( healDest == NULL )
				break;
			if (!currentlySelectedGroup) return; 
				CALLS(currentlySelectedGroup)->rva00156380( healDest, CMD_FROM_PLAYER );
			break;
		}
case 0x429:
		{
			Object *repairTarget = TheGameLogic->findObjectByID( msg->getArgument( 0 )->objectID );
			if( repairTarget == NULL )
				break;
			if (!currentlySelectedGroup) return; 
				CALLS(currentlySelectedGroup)->rva001562C0( repairTarget, CMD_FROM_PLAYER );
			break;
		}
case 0x42a:
		{
			Object *constructTarget = TheGameLogic->findObjectByID( msg->getArgument( 0 )->objectID );
			if( constructTarget == NULL )
				break;
			if (!currentlySelectedGroup) return; 
				CALLS(currentlySelectedGroup)->rva00156320( constructTarget, CMD_FROM_PLAYER );
			break;
		}
case 0x425: {
    Object *enemy=TheGameLogic->findObjectByID(msg->getArgument(0)->objectID);
    const Coord3D *src=&msg->getArgument(1)->location; Coord3D dispatchPosition; dispatchPosition.x=src->x; dispatchPosition.y=src->y; dispatchPosition.z=src->z;
    if (!enemy) break;
    if (FIELD(int,(enemy),0x74)==99999999) {
        if (!FIELD(bool,(FIELD(void*,(TheAI),0x14)),0xb8)) break;
        enemy=CALLS(TheTerrainLogic)->rva001AA5B0(&dispatchPosition);
        if (!enemy) break;
        if (((VDispatch0<0x28,void*>*)(enemy))->invoke()) CALLS(((VDispatch0<0x28,void*>*)(enemy))->invoke())->rva00411F80(true);
    }
    if (!currentlySelectedGroup) return;
    CALLS(currentlySelectedGroup)->rva00151130(LOCKED_TEMPORARILY);
    currentlySelectedGroup->groupForceAttackObject(enemy,NO_MAX_SHOTS_LIMIT,CMD_FROM_PLAYER);
    break;
}
case 0x426: {
    const Coord3D *src=&msg->getArgument(0)->location; Coord3D dispatchPosition; dispatchPosition.x=src->x; dispatchPosition.y=src->y; dispatchPosition.z=src->z;
    if (!currentlySelectedGroup) return;
    if (!currentlySelectedGroup->isIdle()) {
        CALLS(currentlySelectedGroup)->rva00151020(PRIMARY_WEAPON,LOCKED_TEMPORARILY);
        currentlySelectedGroup->groupAttackPosition(&dispatchPosition,NO_MAX_SHOTS_LIMIT,CMD_FROM_PLAYER);
        CALLS(currentlySelectedGroup)->rva00151130(LOCKED_TEMPORARILY);
    } else {
        CALLS(currentlySelectedGroup)->rva00151130(LOCKED_TEMPORARILY);
        currentlySelectedGroup->groupAttackPosition(&dispatchPosition,NO_MAX_SHOTS_LIMIT,CMD_FROM_PLAYER);
    }
    break;
}
case 0x417: {
    Object *producer=((BfmeObjectReference*)currentlySelectedGroup)->resolve();
    if (!producer || producer->getControllingPlayer()!=thisPlayer) break;
    void *pu=CALLS(producer)->rva001BF570();
    if (!pu) return;
    if (msg->getArgument(0)->boolean) {
        int id=msg->getArgument(1)->integer;
        ((VDispatch1<0x2c,void,int>*)(pu))->invoke(id);
    } else {
        const ThingTemplate *what=TheThingFactory->findByTemplateID((unsigned short)msg->getArgument(1)->integer);
        bool flag=msg->getArgument(2)->boolean;
        ((VDispatch2<0x28,void,const void*,bool>*)(pu))->invoke(what,flag);
    }
    break;
}
case 0x418: goto dozerConstruct;
case 0x41a: {
    Object *building=((BfmeObjectReference*)currentlySelectedGroup)->resolve();
    if (!building || (FIELD(unsigned char,(building),0x344)&1) || building->getControllingPlayer()!=thisPlayer) break;
    bool kind=CALLS(building)->rva000A2CF0(0x95);
    if (kind) { if (CALLS(building)->rva000D3F10(0x67)) break; }
    else if (!CALLS(building)->rva000C4D40(2)) break;
    void *module=CALLS(building)->rva001BF670();
    float refund;
    if (module && ((VDispatch0<0x14,bool>*)(module))->invoke() && !((VDispatch0<0x28,bool>*)(module))->invoke()) refund=((VDispatch0<0x30,float>*)(module))->invoke();
    else refund=FIELD(float,(building),0x258);
    unsigned amount=(unsigned)refund;
    if (amount > 0 && !CALLS(building)->rva000C4D40(0x15)) {
        if (!thisPlayer) break;
        ((Rva00027D6DMoney*)((char*)thisPlayer+0x48))->unidentified_00027d6d(amount,true);
    }
    if (kind) CALLS(building)->rva001CE3F0();
    else {
        CALLS(building)->rva000D3EB0(0x55,true);
        CALLS(building)->rva001C30F0(8,0);
        CALLS(building)->rva00162CD0(0x55);
    }
    if (thisPlayer) CALLS((char*)thisPlayer+0x348)->rva000EA5A0(building,-1);
    break;
}
case 0x41b:
		{
			if (!currentlySelectedGroup) return; 
				currentlySelectedGroup->groupSell( CMD_FROM_PLAYER );
			break;
		}
case 0x41f: {
    Object *object=TheGameLogic->findObjectByID(msg->getArgument(0)->objectID);
    if (object) {
        if (!currentlySelectedGroup) return;
        CALLS(currentlySelectedGroup)->rva00150ED0(object,0);
    }
    break;
}
case 0x430: {
    const Coord3D *src=&msg->getArgument(0)->location; Coord3D dispatchPosition; dispatchPosition.x=src->x; dispatchPosition.y=src->y; dispatchPosition.z=src->z;
    if (!currentlySelectedGroup) return;
    CALLS(currentlySelectedGroup)->rva00151130(LOCKED_TEMPORARILY);
    
    CALLS(currentlySelectedGroup)->rva00159AD0(&Dispatch397540Move(&dispatchPosition,false),0);
    break;
}
case 0x439: {
    int weapon=msg->getArgument(0)->integer;
    AIGroup *group=currentlySelectedGroup; if (!group) return;
    CALLS(currentlySelectedGroup)->rva00151130(2);
    CALLS(currentlySelectedGroup)->rva00151020(weapon,2);
    break;
}
case 0x45b: {
    int value=msg->getArgument(0)->integer;
    if (!currentlySelectedGroup) return;
    CALLS(currentlySelectedGroup)->rva001510F0(value); break;
}
case 0x456: {
    ObjectID referenceID=msg->getArgument(0)->objectID;
    Object *reference=TheGameLogic->findObjectByID(referenceID);
    bool each=true;
    bool enabled;
    if(referenceID && reference) {
        each=false;
        enabled=!(FIELD(unsigned char,(CALLS(reference)->rva001BEF20()),3)&1);
    }
    if (!currentlySelectedGroup) return;
    const VecObjectID& ids=currentlySelectedGroup->getAllIDs();
    for (VecObjectID::const_iterator it=ids.begin();it!=ids.end();++it) {
        Object *object=findObjectByID(*it);
        if (!object) continue;
        if (reference && !object->getTemplate()->isEquivalentTo(reference->getTemplate()) &&
            (!CALLS(object)->rva000A2CF0(0x80) || !CALLS(reference)->rva000A2CF0(0x80))) continue;
        if (each) enabled=!(FIELD(unsigned char,(CALLS(object)->rva001BEF20()),3)&1);
        else if ((FIELD(unsigned char,(CALLS(object)->rva001BEF20()),3)&1)==enabled) continue;
        void *parent=CALLS(object)->rva001CB020(false);
        if (!enabled) {
            if (parent) CALLS(object)->rva001CE940(0x18); else CALLS(object)->rva001C9AC0(0x18);
        } else {
            if (parent) CALLS(object)->rva001CE830(0x18); else CALLS(object)->rva001C9A10(0x18);
        }
        void *ai=FIELD(void*,(object),0x204);
        if (ai && !CALLS(ai)->rva00278830()) {
            if (CALLS(object)->rva001CC880(0x25)) {
                CALLS((char*)FIELD(void*,(object),0x204)+0x20)->rva000D87E0(2);
                CALLS(object)->rva001CE6F0(FIELD(unsigned,(TheGameLogic),0x3c)+5);
            }
            void *drawable=FIELD(void*,(object),0x1ec);
            if (drawable) CALLS(drawable)->rva001B33E0(true);
        }
    }
    break;
}
case 0x45a: {
    ObjectID referenceID=msg->getArgument(0)->objectID;
    bool each=referenceID==0;
    bool enabled;
    if (!each) {
        Object *reference=TheGameLogic->findObjectByID(referenceID);
        enabled=reference && !CALLS(reference)->rva000C4D40(0x17);
    }
    if (!currentlySelectedGroup) return;
    const VecObjectID& ids=currentlySelectedGroup->getAllIDs();
    for (VecObjectID::const_iterator it=ids.begin();it!=ids.end();++it) {
        Object *object=findObjectByID(*it);
        if (!object) continue;
        if (each) enabled=!CALLS(object)->rva000C4D40(0x17);
        else if (CALLS(object)->rva000C4D40(0x17)==enabled) continue;
        
        if (!enabled) {
            if (CALLS(object)->rva000A2CF0(0x6c)) CALLS(object)->rva000F2150(0x17); else CALLS(object)->rva00162CD0(0x17);
        } else {
            if (CALLS(object)->rva000A2CF0(0x6c)) CALLS(object)->rva000F20F0(0x17,true); else CALLS(object)->rva000D3EB0(0x17,true);
        }
    }
    break;
}
case 0x44a: {
    if (!currentlySelectedGroup) return;
    CALLS(currentlySelectedGroup)->rva001501F0(true); break;
}
case 0x461: {
    int index=msg->getArgument(0)->integer;
    bool enabled=msg->getArgument(1)->boolean;
    Player *player=ThePlayerList->getNthPlayer(index);
    if (player) FIELD(bool,(player),0x29e)=enabled;
    break;
}
case 0x455: {
    unsigned power=msg->getArgument(0)->integer;
    unsigned options=msg->getArgument(1)->integer;
    if (thisPlayer) {
        Object *object=(Object*)CALLS(thisPlayer)->rva000D4490();
        if (object) {
            AIGroup *group=TheAI->createGroup(); group->add(object);
            CALLS(group)->rva00150BE0(power,options,2);
            TheAI->destroyGroup(group);
        }
    }
    break;
}
case 0x458: {
    static NameKeyType key=TheNameKeyGenerator->nameToKey("AutoAbilityBehavior");
    int selected=msg->getArgument(0)->integer;
    Object *object=TheGameLogic->findObjectByID(msg->getArgument(1)->objectID);
    if (!object) break;
    void *set=CALLS(TheControlBar)->rva004A0340(CALLS(object)->rva001C39A0());
    if (!set) break;
    for (int i=0;i<20;++i) {
        void *button=CALLS(set)->rva0049C590(i);
        if (button && FIELD(int,(button),0x10)==0x16 && selected==FIELD(int,(button),0x6c)) {
            void *module=CALLS(object)->rva001BEE60(key);
            if (module) CALLS(module)->rva001EDAD0(button);
            break;
        }
    }
    break;
}
case 0x457: {
    static NameKeyType key=TheNameKeyGenerator->nameToKey("AutoAbilityBehavior");
    int selected=msg->getArgument(0)->integer;
    Object *object=TheGameLogic->findObjectByID(msg->getArgument(1)->objectID);
    if (!object) break;
    void *set=CALLS(TheControlBar)->rva004A0340(CALLS(object)->rva001C39A0());
    if (!set) break;
    for (int i=0;i<20;++i) {
        void *button=CALLS(set)->rva0049C590(i);
        if (button && FIELD(int,(button),0x10)==0x17 && CALLS(FIELD(void*,(button),0x34))->rva000C4640()==selected) {
            void *module=CALLS(object)->rva001BEE60(key);
            if (module) CALLS(module)->rva001EDAD0(button);
            break;
        }
    }
    break;
}
case 0x42e:
case 0x441: {
    const Coord3D *src=&msg->getArgument(0)->location; Coord3D dispatchPosition; dispatchPosition.x=src->x; dispatchPosition.y=src->y; dispatchPosition.z=src->z;
    if (!currentlySelectedGroup) return;
    CALLS(currentlySelectedGroup)->rva00151130(LOCKED_TEMPORARILY);
    
    CALLS(currentlySelectedGroup)->rva00159AD0(&Dispatch397540Move(&dispatchPosition,false),0);
    break;
}
case 0x431: {
    const Coord3D *src=&msg->getArgument(0)->location; Coord3D dispatchPosition; dispatchPosition.x=src->x; dispatchPosition.y=src->y; dispatchPosition.z=src->z;
    if (!currentlySelectedGroup) return;
    CALLS(currentlySelectedGroup)->rva00151130(LOCKED_TEMPORARILY);
    
    CALLS(currentlySelectedGroup)->rva00159AD0(Dispatch397540Move(&dispatchPosition,false).follow(),0);
    break;
}
case 0x432:
		{
			const Coord3D *src=&msg->getArgument( 0 )->location; Coord3D dispatchPosition; dispatchPosition.x=src->x; dispatchPosition.y=src->y; dispatchPosition.z=src->z;
			GuardMode gm = (GuardMode)msg->getArgument( 1 )->integer;
			if (!currentlySelectedGroup) return; 
			{
				CALLS(currentlySelectedGroup)->rva00156840(&dispatchPosition, gm, CMD_FROM_PLAYER);
			}
			break;
		}
case 0x433:
		{
			Object* obj = TheGameLogic->findObjectByID( msg->getArgument( 0 )->objectID );
			if (!obj)
				break;
			GuardMode gm = (GuardMode)msg->getArgument( 1 )->integer;
			if (!currentlySelectedGroup) return; 
			{
				currentlySelectedGroup->groupGuardObject(obj, gm, CMD_FROM_PLAYER);
			}
			break;
		}
case 0x434:
		{
			if (!currentlySelectedGroup) return; 
			{
				CALLS(currentlySelectedGroup)->rva00155B90(CMD_FROM_PLAYER);
			}
			break;
		}
case 0x435:
		{
			if (!currentlySelectedGroup) return; 
			{
				CALLS(currentlySelectedGroup)->rva00155490(CMD_FROM_PLAYER);
			}
			break;
		}
case 0x448:
case 0x442: {
    if (TheInGameUI) TheInGameUI->clearPopupMessageData();
    break;
}
case 0x453:
    if (!currentlySelectedGroup) return;
    CALLS(currentlySelectedGroup)->rva00156B10();
case 0x437:
case 0x44b:
case 0x44c:
case 0x44d:
case 0x44e:
    if (!currentlySelectedGroup) return;
    ((Rva00150D80Group*)currentlySelectedGroup)->dispatch(0,msgType,(void*)15); break;
case 0x452: {
    Object *object=TheGameLogic->findObjectByID(msg->getArgument(0)->objectID);
    if (!object) break;
    void *module=((BfmeHold1004*)object)->bfmeFind1004();
    if (!module || !((VDispatch0<0x58,bool>*)(module))->invoke()) break;
    ((VDispatch0<0x5c,void>*)(module))->invoke();
    if (CALLS(object)->rva001BE570()) FIELD(bool,(TheControlBar),0x24)=true;
    break;
}
case 0x45f: {
    const ThingTemplate *what=TheThingFactory->findByTemplateID((unsigned short)msg->getArgument(1)->integer);
    if (!what) break;
    Object *object=TheGameLogic->findObjectByID(msg->getArgument(0)->objectID);
    if (!object) break;
    void *module=((BfmeHold1004*)object)->bfmeFind1004();
    if (!module || !((VDispatch1<0x60,bool,const void*>*)(module))->invoke(what)) break;
    ((VDispatch1<0x64,void,const void*>*)(module))->invoke(what);
    if (CALLS(object)->rva001BE570()) FIELD(bool,(TheControlBar),0x24)=true;
    break;
}
case 0x454: {
    if (!currentlySelectedGroup) return;
    CALLS(currentlySelectedGroup)->rva00151130(LOCKED_TEMPORARILY);
    CALLS(currentlySelectedGroup)->rva00150B60(0); break;
}
case 0x436: {
    Object *object=TheGameLogic->findObjectByID(msg->getArgument(0)->objectID);
    if (!object) break;
    static NameKeyType key=TheNameKeyGenerator->nameToKey("GateOpenAndCloseBehavior");
    void *module=CALLS(object)->rva001BEE60(key);
    void *base=module?(char*)module-4:0;
    if (!base) {
        module=CALLS(object)->rva001BEE60(TheNameKeyGenerator->nameToKey("GateProxyBehavior"));
        base=module?(char*)module-4:0;
        if (!base) break;
    }
    if (!((VDispatch0<0x18,bool>*)(base))->invoke() && ((VDispatch0<0x28,bool>*)(base))->invoke()) ((VDispatch0<0x1c,void>*)(base))->invoke();
    break;
}
case 0x438: {
    Object *object=TheGameLogic->findObjectByID(msg->getArgument(0)->objectID);
    if (!object) break;
    static NameKeyType key=TheNameKeyGenerator->nameToKey("GateOpenAndCloseBehavior");
    void *module=CALLS(object)->rva001BEE60(key);
    void *base=module?(char*)module-4:0;
    if (!base) {
        module=CALLS(object)->rva001BEE60(TheNameKeyGenerator->nameToKey("GateProxyBehavior"));
        base=module?(char*)module-4:0;
        if (!base) break;
    }
    if (((VDispatch0<0x18,bool>*)(base))->invoke() && ((VDispatch0<0x28,bool>*)(base))->invoke()) ((VDispatch0<0x20,void>*)(base))->invoke();
    break;
}
case 0x440:
		{
			const Coord3D *loc = &msg->getArgument( 0 )->location;
			SpecialPowerType spType = (SpecialPowerType)msg->getArgument( 1 )->integer;
			ObjectID sourceID = msg->getArgument(2)->objectID;
			Object* source = TheGameLogic->findObjectByID(sourceID);
			if (source != NULL)
			{
				AIGroup* theGroup = TheAI->createGroup();
				theGroup->add(source);
				theGroup->groupOverrideSpecialPowerDestination( spType, loc, CMD_FROM_PLAYER );
				TheAI->destroyGroup(theGroup);
			}
			else
			{
				if( currentlySelectedGroup )
				{
					currentlySelectedGroup->groupOverrideSpecialPowerDestination( spType, loc, CMD_FROM_PLAYER );
				}
			}
		}
case 0x424: {
    Object *enemy=TheGameLogic->findObjectByID(msg->getArgument(0)->objectID);
    const Coord3D *src=&msg->getArgument(1)->location; Coord3D dispatchPosition; dispatchPosition.x=src->x; dispatchPosition.y=src->y; dispatchPosition.z=src->z;
    if (!enemy) break;
    if (FIELD(int,(enemy),0x74)==99999999) {
        if (!FIELD(bool,(FIELD(void*,(TheAI),0x14)),0xb8)) break;
        enemy=CALLS(TheTerrainLogic)->rva001AA5B0(&dispatchPosition);
        if (!enemy) break;
        if (((VDispatch0<0x28,void*>*)(enemy))->invoke()) CALLS(((VDispatch0<0x28,void*>*)(enemy))->invoke())->rva00411F80(true);
    }
    if (!currentlySelectedGroup) return;
    CALLS(currentlySelectedGroup)->rva00151130(LOCKED_TEMPORARILY);
    currentlySelectedGroup->groupAttackObject(enemy,NO_MAX_SHOTS_LIMIT,CMD_FROM_PLAYER);
    break;
}
case 0x43d: {
    Object *object=((BfmeObjectReference*)currentlySelectedGroup)->resolve();
    if (!object) return;
    static NameKeyType key=TheNameKeyGenerator->nameToKey("CastleBehavior");
    void *module=CALLS(object)->rva001BEE60(key);
    if (module && CALLS(module)->rva0036BA40() && CALLS(module)->rva00371550(object->getControllingPlayer(),0))
        CALLS(module)->rva00376C70();
    break;
}
case 0x43c: {
    Object *object=((BfmeObjectReference*)currentlySelectedGroup)->resolve();
    if (!object) return;
    static NameKeyType key=TheNameKeyGenerator->nameToKey("CastleBehavior");
    void *module=CALLS(object)->rva001BEE60(key);
    if (module && CALLS(module)->rva0036E420(true) && CALLS(module)->rva00371550(object->getControllingPlayer(),0)
        && CALLS(module)->rva0036F8D0(object->getControllingPlayer())) CALLS(module)->rva00376B00(false,0);
    break;
}
case 0x43e: {
    Object *object=((BfmeObjectReference*)currentlySelectedGroup)->resolve();
    if (!object) return;
    const ThingTemplate *what=TheThingFactory->findByTemplateID((unsigned short)msg->getArgument(0)->integer);
    static NameKeyType key=TheNameKeyGenerator->nameToKey("CastleBehavior");
    void *module=CALLS(object)->rva001BEE60(key);
    if (what && module && CALLS(module)->rva0036E420(true) && CALLS(module)->rva00371550(object->getControllingPlayer(),0)
        && CALLS(module)->rva0036BA60(object->getControllingPlayer(),what)) CALLS(module)->rva00376B00(false,what);
    break;
}
dozerConstruct: {
    Object *object=((BfmeObjectReference*)currentlySelectedGroup)->resolve();
    const ThingTemplate *what=TheThingFactory->findByTemplateID((unsigned short)msg->getArgument(0)->integer);
    Player *owner=object?object->getControllingPlayer():0;
    if (!what || !object || !owner || !CALLS(owner)->rva000C99D0(what)) break;
    const Coord3D *src=&msg->getArgument(1)->location; Coord3D dispatchPosition; dispatchPosition.x=src->x; dispatchPosition.y=src->y; dispatchPosition.z=src->z;
    float angle=msg->getArgument(2)->real;
    ((VDispatch5<0x24,void,const void*,const void*,const void*,float,const void*>*)(TheBuildAssistant))->invoke(object,what,&dispatchPosition,angle,owner);
    static AudioEventRTS placeBuilding(AsciiString("PlaceBuilding"),0);
    placeBuilding.setObjectID((ObjectID)FIELD(unsigned,(object),0x74));
    ((VDispatch1<0x44,void,const void*>*)(TheAudio))->invoke(&placeBuilding);
    break;
}
case 0x45c: {
    Object *object=((BfmeObjectReference*)currentlySelectedGroup)->resolve();
    if (!object) return;
    void *module=CALLS(object)->rva001BF670();
    if (module && ((VDispatch0<0x1c,bool>*)(module))->invoke() && ((VDispatch1<0x18,bool,const void*>*)(module))->invoke(object->getControllingPlayer())) {
        float value=((VDispatch0<0x10,float>*)(FIELD(void*,(object),0x200)))->invoke();
        ((VDispatch1<0x10,void,int>*)(module))->invoke(0);
        object->updateUpgradeModules();
        ((VDispatch1<0xa8,void,float>*)(FIELD(void*,(object),0x200)))->invoke(value);
        CALLS(object)->rva001C7E60(0);
        FIELD(bool,(TheControlBar),0x24)=true;
    }
    break;
}
case 0x460: { ((VDispatch2<0xec,void,bool,const void*>*)(TheInGameUI))->invoke(true,thisPlayer); break; }
case 0x443:
		{
			const Coord3D *src=&msg->getArgument( 0 )->location; Coord3D dispatchPosition; dispatchPosition.x=src->x; dispatchPosition.y=src->y; dispatchPosition.z=src->z;
			if (!isValidBeaconPosition_001A40C0(&dispatchPosition) || !thisPlayer) break;
			const ThingTemplate *thing = CALLS(TheThingFactory)->rva00137E80(PV(thisPlayer)->getTemplate()->rva_e4);
			if (thing && !((VDispatch1<0x2c,bool,const void*>*)(TheVictoryConditions))->invoke(thisPlayer))
			{
				Int count;
				CALLS(thisPlayer)->rva000CDD50(1,&thing,false,&count,true);
				DEBUG_LOG(("Player already has %d beacons active\n", count));
				if (count >= GET(int,TheMultiplayerSettings,0x14))
				{
					if (thisPlayer == PL->getLocal())
					{
						((Rva397540Message<0x34>*)TheInGameUI)->invoke( ((VDispatch2<0x28,UnicodeString,const char*,bool*>*)TheGameText)->invoke("GUI:TooManyBeacons",0) );
						static AudioEventRTS aSound("BeaconPlacementFailed",0);
						aSound.setPosition(&dispatchPosition);
						aSound.setPlayerIndex(PV(thisPlayer)->getIndex());
						((VDispatch1<0x44,unsigned,const AudioEventRTS*>*)(TheAudio))->invoke((const AudioEventRTS*)&aSound);
					}
					break;
				}
				BitFlags<86> flags;
Object *object=CALLS(TheThingFactory)->rva00138520(thing,PV(thisPlayer)->getTeam(),&flags,0);
				object->setPosition( &dispatchPosition );
				object->setProducer(NULL);
				if (thisPlayer->getRelationship( PV(PL->getLocal())->getTeam() ) == ALLIES || PL->getLocal()->isPlayerObserver())
				{
					UnicodeString s;
					s.format(((VDispatch2<0x28,UnicodeString,const char*,bool*>*)TheGameText)->invoke("GUI:BeaconPlaced",0), dispatchUnicodeText(thisPlayer->getPlayerDisplayName()));
					((Rva397540Message<0x40>*)TheInGameUI)->invoke(s);
					static AudioEventRTS aSound("Gui_BeaconPlaced",0);
					aSound.setPlayerIndex(PV(thisPlayer)->getIndex());
					aSound.setPosition(&dispatchPosition);
					((VDispatch1<0x44,unsigned,const AudioEventRTS*>*)(TheAudio))->invoke((const AudioEventRTS*)&aSound);
					TheRadar->createEvent((const Coord3D*)((char*)object+0x38),(RadarEventType)0,4.0f);
					if (PL->getLocal()->getRelationship(PV(thisPlayer)->getTeam()) == ALLIES)
						CALLS(TheEva)->rva004233A0(3,0);
					FIELD(bool,(TheControlBar),0x24)=true; 
				}
				else
				{
					Int updateCount = 0;
					static NameKeyType nameKeyClientUpdate = TheNameKeyGenerator->nameToKey("BeaconClientUpdate");
					ClientUpdateModule ** clientModules = FIELD(ClientUpdateModule**,(((VDispatch0<0x28,void*>*)(object))->invoke()),0x154);
					if (clientModules)
					{
						while (*clientModules)
						{
							if (((VDispatch0<0x10,NameKeyType>*)(*clientModules))->invoke() == nameKeyClientUpdate)
							{
								CALLS(*clientModules)->rva00603520();
								++updateCount;
							}
							++clientModules;
						}
					}
					DEBUG_ASSERTCRASH(updateCount == 1, ("Saw %d update modules for the beacon!", updateCount));
				}
			}
			else
			{
				((Rva397540Message<0x34>*)TheInGameUI)->invoke( ((VDispatch2<0x28,UnicodeString,const char*,bool*>*)TheGameText)->invoke("GUI:BeaconPlacementFailed",0) );
				static AudioEventRTS aSound("BeaconPlacementFailed",0);
				aSound.setPosition(&dispatchPosition);
				aSound.setPlayerIndex(PV(thisPlayer)->getIndex());
				((VDispatch1<0x44,unsigned,const AudioEventRTS*>*)(TheAudio))->invoke((const AudioEventRTS*)&aSound);
			}
			break;
		}
case 0x444:
		{
			AIGroup *allSelectedObjects = NULL;
			allSelectedObjects = TheAI->createGroup();
            if (!thisPlayer) break;
			thisPlayer->getCurrentSelectionAsAIGroup(allSelectedObjects); 
			if( allSelectedObjects )
			{
				const VecObjectID& selectedObjects = allSelectedObjects->getAllIDs();
				for (VecObjectID::const_iterator it = selectedObjects.begin(); it != selectedObjects.end(); ++it)
				{
					Object *beacon = findObjectByID(*it);
					if (beacon)
					{
						const ThingTemplate *thing = CALLS(TheThingFactory)->rva00137E80(PV(beacon->getControllingPlayer())->getTemplate()->rva_e4);
						if (thing->isEquivalentTo(beacon->getTemplate()))
						{
							if (beacon->getControllingPlayer() == thisPlayer)
							{
								TheGameLogic->destroyObject(beacon); 
								FIELD(bool,(TheControlBar),0x24)=true; 
							}
							else if (thisPlayer == PL->getLocal())
							{
								Drawable *beaconDrawable = (Drawable*)((VDispatch0<0x28,void*>*)(beacon))->invoke();
								if (beaconDrawable)
								{
									static NameKeyType nameKeyClientUpdate = TheNameKeyGenerator->nameToKey("BeaconClientUpdate");
									ClientUpdateModule ** clientModules = FIELD(ClientUpdateModule**,(beaconDrawable),0x154);
									if (clientModules)
									{
										while (*clientModules)
										{
											if (((VDispatch0<0x10,NameKeyType>*)(*clientModules))->invoke() == nameKeyClientUpdate)
												CALLS(*clientModules)->rva00603520();
											++clientModules;
										}
									}
								}
							}
						}
					}
				}
				if (CALLS(allSelectedObjects)->rva001506E0())
				{
					TheAI->destroyGroup(allSelectedObjects);
					allSelectedObjects = NULL;
				}
			}
			break;
		}
case 0x445:
		{
			if (!currentlySelectedGroup) return; 
			{
				const VecObjectID& selectedObjects = currentlySelectedGroup->getAllIDs();
				for (VecObjectID::const_iterator it = selectedObjects.begin(); it != selectedObjects.end(); ++it)
				{
					Object *beacon = findObjectByID(*it);
					if (beacon)
					{
						Drawable *beaconDrawable = (Drawable*)((VDispatch0<0x28,void*>*)(beacon))->invoke();
						if (beaconDrawable)
						{
							UnicodeString s;
							for( int i=0; i<FIELD(unsigned char,(msg),0x18); i++ )
							{
								wchar_t ch=msg->getArgument(i)->wChar; ((StringBase<wchar_t>*)&s)->concat(&ch,1);
							}
							if (s.isEmpty())
								CALLS(beaconDrawable)->rva00411BB0();
							else
								CALLS(beaconDrawable)->rva00418880(s);
						}
					}
				}
			}
			break;
		}
case 0x447:
		{
			if (!thisPlayer) break;
			if (msg->getArgument(0)->boolean)
			{
				for (Int i=0; i<PL->getCount(); ++i)
				{
					if (i != msg->getPlayerIndex())
					{
						Player *otherPlayer = ThePlayerList->getNthPlayer(i);
						if (otherPlayer && thisPlayer->getRelationship(PV(otherPlayer)->getTeam()) == ALLIES &&
							otherPlayer->getRelationship(PV(thisPlayer)->getTeam()) == ALLIES)
						{
							if (((VDispatch1<0x2c,bool,const void*>*)(TheVictoryConditions))->invoke(otherPlayer))
								continue;
							CALLS(otherPlayer)->rva000D48E0(thisPlayer,true);
							thisPlayer->killPlayer(); 
							break;
						}
					}
				}
				if (i == PL->getCount()) { thisPlayer->killPlayer(); }
 CALLS(TheGameEngine)->rva0006C3A0();
			}
			else
			{
				thisPlayer->killPlayer();
			}
			break;
		}
case 0x446: {
    bool observe=FIELD(Player*,(TheControlBar),0x274)==thisPlayer;
    if (PL->getLocal()==thisPlayer) observe=true;
    if (TheRecorder->getMode()==RECORDERMODETYPE_PLAYBACK && FIELD(bool,(TheGlobalData),0xc0d) && observe && ((VDispatch0<0x74,bool>*)(TheTacticalView))->invoke()) {
        Dispatch397540View loc;
        const Coord3D *src=&msg->getArgument(0)->location; Coord3D dispatchPosition; dispatchPosition.x=src->x; dispatchPosition.y=src->y; dispatchPosition.z=src->z;
        float angle=msg->getArgument(1)->real;
        float pitch=msg->getArgument(2)->real;
        float zoom=msg->getArgument(3)->real;
        CALLS(&loc)->rva00396830(dispatchPosition.x,dispatchPosition.y,dispatchPosition.z,angle,pitch,zoom,msg->getArgument(4)->real);
        ((VDispatch1<0x170,void,const void*>*)(TheTacticalView))->invoke(&loc);
        if (!CALLS(g_bfmeSingletonVVD)->rva005B53D0()) {
            ((VDispatch1<0x38,void,int>*)(TheMouse))->invoke(msg->getArgument(5)->integer);
            ICoord2D mousePos=msg->getArgument(6)->pixel;
            ((VDispatch2<0x30,void,int,int>*)(TheMouse))->invoke(mousePos.x,mousePos.y);
            CALLS(g_bfmeSingletonVVD)->rva005B5420(mousePos);
        }
    }
    break;
}
case 0x449: {
    if (!thisPlayer) break;
    unsigned crc=msg->getArgument(0)->integer;
    unsigned frame=msg->getArgument(1)->integer;
    msg->getArgument(2);
    bool flag=msg->getArgument(3)->boolean;
    if (TheNetwork) {
        for (int i=0;i<8;++i) {
            if (FIELD(int,(thisPlayer),0x2c)==0 &&
                thisPlayer->getPlayerDisplayName()==((VDispatch1<0x9c,UnicodeString,int>*)TheNetwork)->invoke(i) &&
                ((VDispatch1<0xac,bool,int>*)(TheNetwork))->invoke(i))
                CALLS(this)->rva0038B430(crc,msg->getPlayerIndex(),frame,msg,flag,0);
        }
    } else if (TheRecorder && TheRecorder->getMode()==RECORDERMODETYPE_PLAYBACK) {
        int playerIndex=PV(thisPlayer)->getIndex(); CALLS(TheRecorder)->rva0009B590(crc,playerIndex,msg->getArgument(2)->boolean,frame);
    }
    break;
}
case 0x459: {
    if (!currentlySelectedGroup) return;
    void *arg=(void*)msg->getArgument(0)->integer;
    CALLS(currentlySelectedGroup)->rva00151560(arg,0); break;
}
case 0x45d: { CALLS(TheGameLogic)->rva003838D0(msg->getArgument(0)->integer); break; }
case 0x45e: { ((BfmeMgr2B0*)TheGameLogic)->forwardVal((void*)msg->getArgument(0)->integer); break; }
case 0x7d9: { CALLS(TheGameLogic)->rva003855F0(); break; }
case 0x7ea: { CALLS(TheGameLogic)->rva00383980(); break; }
}  
	if (currentlySelectedGroup && TheRecorder->getMode() == RECORDERMODETYPE_PLAYBACK && FIELD(bool,(TheGlobalData),0xc0d) && GET(Player*,TheControlBar,0x274) == thisPlayer )
	{
		const VecObjectID& selectedObjects = currentlySelectedGroup->getAllIDs();
		((VDispatch0<0xe8,void>*)(TheInGameUI))->invoke();
		for (VecObjectID::const_iterator it = selectedObjects.begin(); it != selectedObjects.end(); ++it)
		{
			const Object *obj = CALLS(this)->rva0009A510(*it);
			if (obj)
			{
				Drawable *draw = (Drawable*)((VDispatch0<0x28,void*>*)((void*)obj))->invoke();
				if (draw)
					((VDispatch1<0xe0,void,const void*>*)(TheInGameUI))->invoke(draw);
			}
		}
	}
	if( currentlySelectedGroup != NULL )
	{
		TheAI->destroyGroup(currentlySelectedGroup);
	}
}  


// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:?bfmeTryResolveReference@@YA_NPAUBfmeReferenceOwner@@PAUBfmeReferenceResolveState@@HH@Z=?doSetRallyPoint@@YA_NPAVObject@@ABVCoord3D@@_NPBV1@@Z")
#pragma comment(linker, "/alternatename:?rva0005C5E0@Dispatch397540Calls@@QAE_NXZ=?isEither@Rva0005C5E0@@QBEHXZ")
#pragma comment(linker, "/alternatename:?rva0006C3A0@Dispatch397540Calls@@QAEXXZ=?_bfme_terminateChildProcesses@GameEngine@@AAEXXZ")
#pragma comment(linker, "/alternatename:?rva00087A80@Dispatch397540Calls@@QAEPAXXZ=?getFinalOverride@Overridable@@QBEPBV1@XZ")
#pragma comment(linker, "/alternatename:?rva0009A510@Dispatch397540Calls@@QAEPAVObject@@W4ObjectID@@@Z=?findObjectByID@GameLogic@@QAEPAVObject@@H@Z")
#pragma comment(linker, "/alternatename:?rva0009B590@Dispatch397540Calls@@QAEXIH_NI@Z=?handleCRCMessage@RecorderClass@@QAEXIH_NI@Z")
#pragma comment(linker, "/alternatename:?rva000A2CF0@Dispatch397540Calls@@QAE_NH@Z=?isKindOf@Thing@@QBE_NW4KindOfType@@@Z")
#pragma comment(linker, "/alternatename:?rva000C4640@Dispatch397540Calls@@QAEHXZ=?getSpecialPowerType@SpecialPowerTemplate@@QBE?AW4SpecialPowerType@@XZ")
#pragma comment(linker, "/alternatename:?rva000C4D40@Dispatch397540Calls@@QAE_NH@Z=?testStatus@BFMEActionObject@@QBE_NH@Z")
#pragma comment(linker, "/alternatename:?rva000C99D0@Dispatch397540Calls@@QAE_NPBVThingTemplate@@@Z=?canAffordBuild@Player@@QBE_NPBVThingTemplate@@@Z")
#pragma comment(linker, "/alternatename:?rva000CDD50@Dispatch397540Calls@@QAEXHPAPBVThingTemplate@@_NPAH1@Z=?countObjectsByThingTemplate@Player@@QBEXHPBQBVThingTemplate@@_NPAH1@Z")
#pragma comment(linker, "/alternatename:?rva000D2A60@Dispatch397540Calls@@QAEXHPAVGameMessage@@@Z=?processAddTeamGameMessage@Player@@QAEXHPAVGameMessage@@@Z")
#pragma comment(linker, "/alternatename:?rva000D2B70@Dispatch397540Calls@@QAEXHPAVGameMessage@@@Z=?processSelectTeamGameMessage@Player@@QAEXHPAVGameMessage@@@Z")
#pragma comment(linker, "/alternatename:?rva000D3EB0@Dispatch397540Calls@@QAEXH_N@Z=?setStatusBit@Object@@QAEXH_N@Z")
#pragma comment(linker, "/alternatename:?rva000D3F10@Dispatch397540Calls@@QAE_NH@Z=?test@Rva000D3F10@@QAEHI@Z")
#pragma comment(linker, "/alternatename:?rva000D4490@Dispatch397540Calls@@QAEPAXXZ=?bfmeFindXF@BfmeOwnerXF@@QAEPAVObject@@XZ")
#pragma comment(linker, "/alternatename:?rva000D48E0@Dispatch397540Calls@@QAEXPAVPlayer@@_N@Z=?link@BfmeLinkedObj@@QAEXPAV1@H@Z")
#pragma comment(linker, "/alternatename:?rva000D87E0@Dispatch397540Calls@@QAEXH@Z=?aiIdle@AICommandInterface@@QAEXW4CommandSourceType@@@Z")
#pragma comment(linker, "/alternatename:?rva000EA5A0@Dispatch397540Calls@@QAEXPAVObject@@H@Z=?addObjectBuilt@ScoreKeeper@@QAEXPAVObject@@H@Z")
#pragma comment(linker, "/alternatename:?rva000F20F0@Dispatch397540Calls@@QAEXH_N@Z=?unidentified_000F20F0@Object@@QAEXHH@Z")
#pragma comment(linker, "/alternatename:?rva000F2150@Dispatch397540Calls@@QAEXH@Z=?setSingleModelCondition@Object@@QAEXH@Z")
#pragma comment(linker, "/alternatename:?rva0010A950@Dispatch397540Calls@@QAEPBVUpgradeTemplate@@W4NameKeyType@@@Z=?findByKey@Rva0010A950UpgradeCenter@@QBEPBVRva0010A950UpgradeTemplate@@W4NameKeyType@@@Z")
#pragma comment(linker, "/alternatename:?rva00137E80@Dispatch397540Calls@@QAEPBVThingTemplate@@ABVAsciiString@@@Z=?findTemplate@BfmeThingFactory@@QAEPBVThingTemplate@@ABVAsciiString@@@Z")
#pragma comment(linker, "/alternatename:?rva00138520@Dispatch397540Calls@@QAEPAVObject@@PBVThingTemplate@@PAVTeam@@PBXH@Z=?newObject@ThingFactory@@QAEPAVObject@@PBVThingTemplate@@PAVTeam@@ABV?$BitFlags@$0FG@@@I@Z")
#pragma comment(linker, "/alternatename:?rva001501F0@Dispatch397540Calls@@QAEX_N@Z=?m@Gen_001501f0@@QAEXH@Z")
#pragma comment(linker, "/alternatename:?rva001506E0@Dispatch397540Calls@@QAE_NXZ=?isEmpty@AIGroup@@QBE_NXZ")
#pragma comment(linker, "/alternatename:?rva00150B60@Dispatch397540Calls@@QAEXH@Z=?bfmeTellEG@BfmeThingEG@@QAEXPAX@Z")
#pragma comment(linker, "/alternatename:?rva00150BA0@Dispatch397540Calls@@QAEXH@Z=?bfmeTellGV@BfmeThingGV@@QAEXPAX@Z")
#pragma comment(linker, "/alternatename:?rva00150BE0@Dispatch397540Calls@@QAEXIIH@Z=?groupDoSpecialPower@AIGroup@@QAEXIIW4CommandSourceType@@@Z")
#pragma comment(linker, "/alternatename:?rva00150C90@Dispatch397540Calls@@QAEXIPBUCoord3D@@PAVObject@@IH@Z=?groupDoSpecialPowerAtLocation@Rva00150C90AIGroup@@QAEXIPBUCoord3D@@MPBVObject@@I@Z")
#pragma comment(linker, "/alternatename:?rva00150ED0@Dispatch397540Calls@@QAEXPAVObject@@H@Z=?dispatch@Rva00150ED0Host@@QAEXHH@Z")
#pragma comment(linker, "/alternatename:?rva00151020@Dispatch397540Calls@@QAE_NHH@Z=?setWeaponLockForGroup@AIGroup@@QAE_NHH@Z")
#pragma comment(linker, "/alternatename:?rva001510F0@Dispatch397540Calls@@QAEXH@Z=?bfmeGoC1005@BfmeList1005@@QAEXH@Z")
#pragma comment(linker, "/alternatename:?rva00151130@Dispatch397540Calls@@QAEXH@Z=?bfmeGoD1005@BfmeList1005@@QAEXH@Z")
#pragma comment(linker, "/alternatename:?rva00151170@Dispatch397540Calls@@QAEXPBVUpgradeTemplate@@PBVThingTemplate@@@Z=?queueUpgrade@AIGroup@@QAEXPBVUpgradeTemplate@@_N@Z")
#pragma comment(linker, "/alternatename:?rva00151230@Dispatch397540Calls@@QAEXPBVUpgradeTemplate@@@Z=?bfmeNotifyGA@BfmeOwnerGA@@QAEXPAX@Z")
#pragma comment(linker, "/alternatename:?rva00151560@Dispatch397540Calls@@QAEXPAX0@Z=?bfmeVisitABG@BfmeHostABG@@QAEXPAX0@Z")
#pragma comment(linker, "/alternatename:?rva001518F0@Dispatch397540Calls@@QAEDPAVPlayer@@@Z=?bfmeScanZY@BfmeOwnerZY@@QAEDPAX@Z")
#pragma comment(linker, "/alternatename:?rva00152110@Dispatch397540Calls@@QAEXIPAVObject@@IH@Z=?groupDoSpecialPowerAtObject@Rva00152110AIGroup@@QAEXIPAVObject@@IW4CommandSourceType@@@Z")
#pragma comment(linker, "/alternatename:?rva00154330@Dispatch397540Calls@@QAEXPAVObject@@H@Z=?aiExit@AICommandInterface@@QAEXPAVObject@@W4CommandSourceType@@@Z")
#pragma comment(linker, "/alternatename:?rva00155490@Dispatch397540Calls@@QAEXH@Z=?groupScatter@AIGroup@@QAEXW4CommandSourceType@@@Z")
#pragma comment(linker, "/alternatename:?rva00155B90@Dispatch397540Calls@@QAEXH@Z=?groupIdle@AIGroup@@QAEXH@Z")
#pragma comment(linker, "/alternatename:?rva001562C0@Dispatch397540Calls@@QAEXPAVObject@@H@Z=?notifyMembers@Rva001562C0Owner@@QAEXHH@Z")
#pragma comment(linker, "/alternatename:?rva00156320@Dispatch397540Calls@@QAEXPAVObject@@H@Z=?notifyMembers@Rva00156320Owner@@QAEXHH@Z")
#pragma comment(linker, "/alternatename:?rva00156380@Dispatch397540Calls@@QAEXPAVObject@@H@Z=?notifyMembers@Rva00156380Owner@@QAEXHH@Z")
#pragma comment(linker, "/alternatename:?rva001563E0@Dispatch397540Calls@@QAEXPAVObject@@H@Z=?notifyMembers@Rva001563E0Owner@@QAEXHH@Z")
#pragma comment(linker, "/alternatename:?rva00156570@Dispatch397540Calls@@QAEXPAVObject@@H@Z=?notifyMembers@Rva00156570Owner@@QAEXHH@Z")
#pragma comment(linker, "/alternatename:?rva001565D0@Dispatch397540Calls@@QAEXPBUCoord3D@@H@Z=?notifyMembers@Rva001565D0Owner@@QAEXHH@Z")
#pragma comment(linker, "/alternatename:?rva00156840@Dispatch397540Calls@@QAEXPBUCoord3D@@HH@Z=?groupGuardPosition@AIGroup@@QAEXPBUCoord3D@@W4GuardMode@1@W4CommandSourceType@1@@Z")
#pragma comment(linker, "/alternatename:?rva00156A90@Dispatch397540Calls@@QAEXPAVObject@@H@Z=?groupBfmeCommand45@AIGroup@@QAEXPAVObject@@W4CommandSourceType@@@Z")
#pragma comment(linker, "/alternatename:?rva00156B10@Dispatch397540Calls@@QAEXXZ=?groupStealthIdle@AIGroup@@QAEXXZ")
#pragma comment(linker, "/alternatename:?rva00159AD0@Dispatch397540Calls@@QAEXPAXH@Z=?applyPacket@Rva0015A190Owner@@QAEXPAURva0015A190Packet@@H@Z")
#pragma comment(linker, "/alternatename:?rva0015A030@Dispatch397540Calls@@QAEXPBUCoord3D@@HH@Z=?groupAttackMoveToPosition@AIGroup@@QAEXPBUCoord3D@@HW4CommandSourceType@@@Z")
#pragma comment(linker, "/alternatename:?rva0015A130@Dispatch397540Calls@@QAEXPAVObject@@H@Z=?rva0015A130@Rva0015A190Owner@@QAEXPAVRva0015A130Source@@PAX@Z")
#pragma comment(linker, "/alternatename:?rva00162CD0@Dispatch397540Calls@@QAEXH@Z=?clearStatus@Object@@QAEXW4ObjectStatusTypes@@@Z")
#pragma comment(linker, "/alternatename:?rva001AA5B0@Dispatch397540Calls@@QAEPAVObject@@PBUCoord3D@@@Z=?invoke@Rva001AA5B0Receiver@@QAEPAVObject@@PBUCoord3D@@@Z")
#pragma comment(linker, "/alternatename:?rva001B33E0@Dispatch397540Calls@@QAEX_N@Z=?coolDown@FiringTracker@@AAEX_N@Z")
#pragma comment(linker, "/alternatename:?rva001BE570@Dispatch397540Calls@@QAE_NXZ=?isLocallyControlled@Object@@QBE_NXZ")
#pragma comment(linker, "/alternatename:?rva001BEE60@Dispatch397540Calls@@QAEPAXW4NameKeyType@@@Z=?findModule@Object@@IBEPAVModule@@W4NameKeyType@@@Z")
#pragma comment(linker, "/alternatename:?rva001BEF20@Dispatch397540Calls@@QAEPAXXZ=?get@Rva001BEF20FieldAddress@@QAEPADXZ")
#pragma comment(linker, "/alternatename:?rva001BF570@Dispatch397540Calls@@QAEPAXXZ=?getProductionUpdateInterface@Object@@QAEPAVProductionUpdateInterface@@XZ")
#pragma comment(linker, "/alternatename:?rva001BF670@Dispatch397540Calls@@QAEPAXXZ=?getCountermeasuresBehaviorInterface@Object@@QBEPBVCountermeasuresBehaviorInterface@@XZ")
#pragma comment(linker, "/alternatename:?rva001C30F0@Dispatch397540Calls@@QAEXHH@Z=?kill@Object@@QAEXW4DamageType@@W4DeathType@@@Z")
#pragma comment(linker, "/alternatename:?rva001C39A0@Dispatch397540Calls@@QAEPAXXZ=?getCommandSetString@Object@@QBEABVAsciiString@@XZ")
#pragma comment(linker, "/alternatename:?rva001C7E60@Dispatch397540Calls@@QAEXH@Z=?setEffectivelyDead@Object@@QAEX_N@Z")
#pragma comment(linker, "/alternatename:?rva001C89E0@Dispatch397540Calls@@QAEXPAVPlayer@@@Z=?notifyRva001C89E0@Object@@QAEXPAVPlayer@@@Z")
#pragma comment(linker, "/alternatename:?rva001C9A10@Dispatch397540Calls@@QAEXH@Z=?handle@Gen001C9A10@@QAEXH@Z")
#pragma comment(linker, "/alternatename:?rva001C9AC0@Dispatch397540Calls@@QAEXH@Z=?handle@Gen001C9AC0@@QAEXH@Z")
#pragma comment(linker, "/alternatename:?rva001C9B80@Dispatch397540Calls@@QAEXH@Z=?bfmeGo916D@BfmeThing916D@@QAEXPAX@Z")
#pragma comment(linker, "/alternatename:?rva001CB020@Dispatch397540Calls@@QAEPAX_N@Z=?bfmeParentAS@BfmeObjAS@@QAEPAV1@H@Z")
#pragma comment(linker, "/alternatename:?rva001CC880@Dispatch397540Calls@@QAE_NH@Z=?testStatusRva001CC880@Object@@QBE_NW4ObjectStatusTypes@@@Z")
#pragma comment(linker, "/alternatename:?rva001CE3F0@Dispatch397540Calls@@QAEXXZ=?apply@Rva001CE3F0@@QAEXXZ")
#pragma comment(linker, "/alternatename:?rva001CE6F0@Dispatch397540Calls@@QAEXI@Z=?rva001CE6F0@Object@@QAEXH@Z")
#pragma comment(linker, "/alternatename:?rva001CE830@Dispatch397540Calls@@QAEXH@Z=?rva001CE830@Rva001CE830Object@@QAEXH@Z")
#pragma comment(linker, "/alternatename:?rva001CE940@Dispatch397540Calls@@QAEXH@Z=?rva001CE940@Rva001CE940Object@@QAEXH@Z")
#pragma comment(linker, "/alternatename:?rva001EDAD0@Dispatch397540Calls@@QAEXPAX@Z=?bfmeApplyVSI@BfmeOwnVSI@@QAEXPAVBfmeArgVSI@@@Z")
#pragma comment(linker, "/alternatename:?rva00240780@Dispatch397540Calls@@QAEXPAVObject@@H@Z=?aiBfmeObjectCommand3E@AICommandInterface@@QAEXPAVObject@@W4CommandSourceType@@@Z")
#pragma comment(linker, "/alternatename:?rva0026EE30@Dispatch397540Calls@@QAEXXZ=?guardedUpdate@Rva0026EE30@@QAEXXZ")
#pragma comment(linker, "/alternatename:?rva00278830@Dispatch397540Calls@@QAE_NXZ=?isMoving@AIUpdateInterface@@QBE_NXZ")
#pragma comment(linker, "/alternatename:?rva0036BA40@Dispatch397540Calls@@QAE_NXZ=?is@Rva0036BA40@@QAE_NXZ")
#pragma comment(linker, "/alternatename:?rva0036BA60@Dispatch397540Calls@@QAE_NPAVPlayer@@PBVThingTemplate@@@Z=?canAfford@Rva0036BA60PurchaseContext@@QBE_NPAVPlayer@@PBVRva0036BA60Cost@@@Z")
#pragma comment(linker, "/alternatename:?rva0036E420@Dispatch397540Calls@@QAE_N_N@Z=?canUnpack@Rva0036E420Castle@@QAE_N_N@Z")
#pragma comment(linker, "/alternatename:?rva0036F8D0@Dispatch397540Calls@@QAE_NPAVPlayer@@@Z=?canPlayerAffordUnpack@CastleBehavior@@QBE_NPAVPlayer@@@Z")
#pragma comment(linker, "/alternatename:?rva00371550@Dispatch397540Calls@@QAE_NPAVPlayer@@PAX@Z=?isPlayerAllowedToPackOrUnpack@CastleBehavior@@QAE_NPAVPlayer@@_N@Z")
#pragma comment(linker, "/alternatename:?rva00376B00@Dispatch397540Calls@@QAEX_NPBVThingTemplate@@@Z=?initiateUnpack@CastleBehavior@@QAEX_NPBVThingTemplate@@@Z")
#pragma comment(linker, "/alternatename:?rva00376C70@Dispatch397540Calls@@QAEXXZ=?initiatePack@CastleBehavior@@QAEXXZ")
#pragma comment(linker, "/alternatename:?rva00382E30@Dispatch397540Calls@@QAEXPAVObject@@_NI1@Z=?selectObject@GameLogic@@QAEXPAVObject@@_NG1@Z")
#pragma comment(linker, "/alternatename:?rva00382F50@Dispatch397540Calls@@QAEXPAVObject@@I_N@Z=?deselectObject@GameLogic@@QAEXPAVObject@@G_N@Z")
#pragma comment(linker, "/alternatename:?rva003838D0@Dispatch397540Calls@@QAEXH@Z=?invoke@Rva003838D0@@QAEXXZ")
#pragma comment(linker, "/alternatename:?rva00383980@Dispatch397540Calls@@QAEXXZ=?bfmeGo961@BfmeHost961@@QAEXXZ")
#pragma comment(linker, "/alternatename:?rva003855F0@Dispatch397540Calls@@QAEXXZ=?reset_003855F0@Rva003855F0Owner@@QAEXXZ")
#pragma comment(linker, "/alternatename:?rva00387A50@Dispatch397540Calls@@QAEXXZ=?bfme_appendGameOverDetails@GameLogic@@QAEXXZ")
#pragma comment(linker, "/alternatename:?rva0038B430@Dispatch397540Calls@@QAEXIHIPAVGameMessage@@_NI@Z=?bfme_processLogicCRC@GameLogic@@QAEXIHIPAVGameMessage@@_NPAVBfmeByteStream@@@Z")
#pragma comment(linker, "/alternatename:?rva00396830@Dispatch397540Calls@@QAEXMMMMMMM@Z=?bfmeSet@Gen_00396830@@QAEXHHHHHHH@Z")
#pragma comment(linker, "/alternatename:?rva00396B00@Dispatch397540Calls@@QAEX_N0@Z=?push@U4Sink0060D3B0@@QAEX_N0@Z")
#pragma comment(linker, "/alternatename:?rva003C1AD0@Dispatch397540Calls@@QAEX_N@Z=?start@Rva003C1A50@@QAEXE@Z")
#pragma comment(linker, "/alternatename:?rva00411BB0@Dispatch397540Calls@@QAEXXZ=?handOff@Rva00411BB0@@QAEXXZ")
#pragma comment(linker, "/alternatename:?rva00411F80@Dispatch397540Calls@@QAEX_N@Z=?setSelectable@Drawable@@QAEX_N@Z")
#pragma comment(linker, "/alternatename:?rva00418880@Dispatch397540Calls@@QAEXABVUnicodeString@@@Z=?setCaptionText@Drawable@@QAEXABVUnicodeString@@@Z")
#pragma comment(linker, "/alternatename:?rva004233A0@Dispatch397540Calls@@QAE_NHPBUCoord3D@@@Z=?setShouldPlay@Eva@@QAE_NW4EvaMessage@@PBUCoord3D@@@Z")
#pragma comment(linker, "/alternatename:?rva0049C590@Dispatch397540Calls@@QAEPAXH@Z=?getCommandButton@CommandSet@@QBEPBVCommandButton@@H@Z")
#pragma comment(linker, "/alternatename:?rva004A0340@Dispatch397540Calls@@QAEPAXPAX@Z=?findCommandSet@ControlBar@@QAEPBVCommandSet@@ABVAsciiString@@@Z")
#pragma comment(linker, "/alternatename:?rva005B53D0@Dispatch397540Calls@@QAE_NXZ=?bfmeExpired@Gen_005B53D0@@QAEEXZ")
#pragma comment(linker, "/alternatename:?rva005B5420@Dispatch397540Calls@@QAEXABUICoord2D@@@Z=?setCurrentPos@LookAtTranslator@@QAEXABUICoord2D@@@Z")
#pragma comment(linker, "/alternatename:?rva00603520@Dispatch397540Calls@@QAEXXZ=?hideBeacon@BeaconClientUpdate@@QAEXXZ")

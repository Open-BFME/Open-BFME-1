// cl: /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Ob1 /DBFME_STLP_NODE_ALLOC /Iinputs/reference/shims/stlp_nodealloc /Iinputs/reference/shims/ini /Iinputs/reference/shims/xfer /Iinputs/reference/shims/ini_parser /Iinputs/reference/shims/gameaudio /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad
// stlport
// readable body of ?load@INI@@: game/GameEngine/Source/Common/INI/INI_stl.cpp
// readable body of ?parseAccelerationReal@INI@@: game/GameEngine/Source/Common/INI/INI_stl.cpp
// readable body of ?parseAndTranslateLabel@INI@@: game/GameEngine/Source/Common/INI/INI_stl.cpp
// readable body of ?parseAngularVelocityReal@INI@@: game/GameEngine/Source/Common/INI/INI_stl.cpp
// readable body of ?parseAsciiString@INI@@: game/GameEngine/Source/Common/INI/INI_stl.cpp
// readable body of ?parseCoord2D@INI@@: game/GameEngine/Source/Common/INI/INI_stl.cpp
// readable body of ?parseCoord3D@INI@@: game/GameEngine/Source/Common/INI/INI_stl.cpp
// readable body of ?parseDamageTypeFlags@INI@@: game/GameEngine/Source/Common/INI/INI_stl.cpp
// readable body of ?parseDeathTypeFlags@INI@@: game/GameEngine/Source/Common/INI/INI_stl.cpp
// readable body of ?parseDurationUnsignedShort@INI@@: game/GameEngine/Source/Common/INI/INI_stl.cpp
// readable body of ?parseICoord2D@INI@@: game/GameEngine/Source/Common/INI/INI_stl.cpp
// readable body of ?parseMappedImage@INI@@: game/GameEngine/Source/Common/INI/INI_stl.cpp
// readable body of ?parseQuotedAsciiString@INI@@: game/GameEngine/Source/Common/INI/INI_stl.cpp
// These copies are not the retail bodies; keep them off the retail names.
#define INILineBuffer TextFile	// the header's old name for it
#define parseScienceVector parseScienceVector_LocalView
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

// FILE: INI.cpp //////////////////////////////////////////////////////////////////////////////////
// Author: Colin Day, November 2001
// Desc:   INI Reader
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
// BFME's pooled allocator glue for DynamicAudioEventRTS is not ZH's: the
// MagicEnum operator new is one `push s; call malloc` body reaching the CRT
// import thunk at 0x009F6FAC, and the matching operator delete calls the free
// thunk at 0x009F6C3A -- neither goes through ::operator new / ::operator
// delete, which are different functions. Declaring malloc and free here (not
// via <stdlib.h>, which marks them __declspec(dllimport) under /MD) is what
// emits `e8` into the linker thunk instead of `ff 15` through the IAT.
//
// The override has to be in force before PreRTS.h pulls AudioEventRTS.h in, so
// open GameMemory.h (which defines the macro) by hand first, the way
// Common/RTS/RtsPoolGlueDeletes.cpp does; PreRTS.h re-includes these as no-ops.
#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <new>
#include "Lib/Basetype.h"
#include "Common/STLTypedefs.h"
#include "Common/Errors.h"
#include "Common/Debug.h"
#include "Common/AsciiString.h"
#include "Common/SubsystemInterface.h"
#include "Common/GameCommon.h"
#include "Common/GameMemory.h"
#pragma push_macro("MEMORY_POOL_GLUE_WITHOUT_GCMP")
#undef MEMORY_POOL_GLUE_WITHOUT_GCMP
extern "C" void *malloc(size_t s);
extern "C" void free(void *p);
#define MEMORY_POOL_GLUE_WITHOUT_GCMP(ARGCLASS) \
protected: \
	virtual ~ARGCLASS(); \
public: \
	enum ARGCLASS##MagicEnum { ARGCLASS##_GLUE_NOT_IMPLEMENTED = 0 }; \
public: \
	inline void *operator new(size_t s, ARGCLASS##MagicEnum e DECLARE_LITERALSTRING_ARG2) \
	{ \
		return malloc(s); \
	} \
public: \
	inline void operator delete(void *p, ARGCLASS##MagicEnum e DECLARE_LITERALSTRING_ARG2) \
	{ \
		free(p); \
	} \
protected: \
	inline void *operator new(size_t s) \
	{ \
		DEBUG_ASSERTCRASH(s == sizeof(ARGCLASS), ("The wrong operator new is being called; ensure all objects in the hierarchy have MemoryPoolGlue set up correctly")); \
		return ::operator new(s); \
	} \
	inline void operator delete(void *p) \
	{ \
		::operator delete(p); \
	} \
private: \
	virtual MemoryPool *getObjectMemoryPool() \
	{ \
		return ARGCLASS::getClassMemoryPool(); \
	} \
public:
#include "Common/AudioEventRTS.h"
#pragma pop_macro("MEMORY_POOL_GLUE_WITHOUT_GCMP")

#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine

#include "Common/INI.h"
#include "Common/INIException.h"

#include "Common/DamageFX.h"
#include "Common/File.h"
#include "Common/FileSystem.h"
#include "Common/GameAudio.h"
#include "Common/Science.h"
#include "Common/SpecialPower.h"
#include "Common/ThingFactory.h"
#include "Common/ThingTemplate.h"
#include "Common/Upgrade.h"
#include "Common/Xfer.h"
#include "Common/XferCRC.h"

#include "GameClient/Anim2D.h"
#include "GameClient/Color.h"
#include "GameClient/FXList.h"
#include "GameClient/GameText.h"
#include "GameClient/Image.h"
#include "GameClient/ParticleSys.h"
#include "GameLogic/Armor.h"
#include "GameLogic/ExperienceTracker.h"
#include "GameLogic/FPUControl.h"
#include "GameLogic/ObjectCreationList.h"
#include "GameLogic/ScriptEngine.h"
#include "GameLogic/Weapon.h"

// Retail INI conversions use a fifth of a second per logic frame.
static Real iniSecondsPerLogicFrame = 0.2f;

// BFME death names; retail table 0x012A8648 (ZH ends at POISONED_GAMMA).
static const char *TheDeathNames[] = 
{
	"NORMAL",
	"NONE",
	"CRUSHED",
	"BURNED",
	"EXPLODED",
	"POISONED",
	"TOPPLED",
	"FLOODED",
	"SUICIDED",
	"LASERED",
	"DETONATED",
	"SPLATTED",
	"POISONED_BETA",
	"EXTRA_2",
	"EXTRA_3",
	"EXTRA_4",
	"EXTRA_5",
	"EXTRA_6",
	"EXTRA_7",
	"EXTRA_8",
	"KNOCKBACK",
	"SUPERNATURAL",
	"FADED",

	NULL
};

class BfmeThingFactory
{
public:
	const ThingTemplate *findTemplate(const AsciiString &name);
};

#ifdef _INTERNAL
// for occasional debugging...
//#pragma optimize("", off)
//#pragma MESSAGE("************************************** WARNING, optimization disabled for debugging purposes")
#endif

///////////////////////////////////////////////////////////////////////////////////////////////////
// PRIVATE DATA ///////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

static Xfer *s_xfer = NULL;

//-------------------------------------------------------------------------------------------------
/** This is the table of data types we can have in INI files.  To add a new data type
	* block make a new entry in this table and add an appropriate parsing function */
//-------------------------------------------------------------------------------------------------
extern void parseReallyLowMHz( INI* ini);		// yeah, so sue me (srj)
// BFME turns Zero Hour's flat lookup table into a self-registering singly-linked
// list: each node's constructor runs at static-init time and pushes it onto a
// global head, and findBlockParse walks that list instead of indexing an array.
// The nodes are 12 bytes and contiguous in .data (0x012A7460, 0x012A746C, ...),
// so they are still consecutive file-scope objects.
struct BlockParse
{
	BlockParse *next;
	const char *token;
	INIBlockParse parse;

	BlockParse( const char *token, INIBlockParse parse );
};

// Head of the registration list -- 0x0130CE50. External linkage, not static:
// with internal linkage MSVC hoists the load of it above findBlockParse's
// prologue (the compiler can see every writer), and retail loads it after all
// four pushes. That is also what the list is for -- registrations outside this
// TU have to reach the same head.
extern BlockParse *theBlockParseList;	// Libraries/Source/ini/INI.cpp

// ??0BlockParse@@QAE@PBDP6AXPAVINI@@@Z@Z
BlockParse::BlockParse( const char *token, INIBlockParse parse ) :
	next(theBlockParseList), token(token), parse(parse)
{
	theBlockParseList = this;
}

// Declared one at a time rather than as an array with an initializer list: MSVC
// 7.1 rejects that for a type with a user-declared constructor ("non-aggregates
// cannot be initialized with initializer list"), so retail cannot have written
// it that way either, and consecutive file-scope statics lay out the same.
#define REGISTER_BLOCK(tag, token, fn) static BlockParse theBlockParse_##tag( token, fn )
REGISTER_BLOCK( AIData, "AIData", INI::parseAIDataDefinition );
REGISTER_BLOCK( Animation, "Animation", INI::parseAnim2DDefinition );
REGISTER_BLOCK( Armor, "Armor", INI::parseArmorDefinition );
REGISTER_BLOCK( AudioEvent, "AudioEvent", INI::parseAudioEventDefinition );
REGISTER_BLOCK( AudioSettings, "AudioSettings", INI::parseAudioSettingsDefinition );
REGISTER_BLOCK( Bridge, "Bridge", INI::parseTerrainBridgeDefinition );
REGISTER_BLOCK( Campaign, "Campaign", INI::parseCampaignDefinition );
REGISTER_BLOCK( ChallengeGenerals, "ChallengeGenerals", INI::parseChallengeModeDefinition );
REGISTER_BLOCK( CommandButton, "CommandButton", INI::parseCommandButtonDefinition );
REGISTER_BLOCK( CommandMap, "CommandMap", INI::parseMetaMapDefinition );
REGISTER_BLOCK( CommandSet, "CommandSet", INI::parseCommandSetDefinition );
REGISTER_BLOCK( ControlBarScheme, "ControlBarScheme", INI::parseControlBarSchemeDefinition );
REGISTER_BLOCK( ControlBarResizer, "ControlBarResizer", INI::parseControlBarResizerDefinition );
REGISTER_BLOCK( CrateData, "CrateData", INI::parseCrateTemplateDefinition );
REGISTER_BLOCK( Credits, "Credits", INI::parseCredits );
REGISTER_BLOCK( WindowTransition, "WindowTransition", INI::parseWindowTransitions );
REGISTER_BLOCK( DamageFX, "DamageFX", INI::parseDamageFXDefinition );
REGISTER_BLOCK( DialogEvent, "DialogEvent", INI::parseDialogDefinition );
REGISTER_BLOCK( DrawGroupInfo, "DrawGroupInfo", INI::parseDrawGroupNumberDefinition );
REGISTER_BLOCK( EvaEvent, "EvaEvent", INI::parseEvaEvent );
REGISTER_BLOCK( FXList, "FXList", INI::parseFXListDefinition );
REGISTER_BLOCK( GameData, "GameData", INI::parseGameDataDefinition );
REGISTER_BLOCK( InGameUI, "InGameUI", INI::parseInGameUIDefinition );
REGISTER_BLOCK( Locomotor, "Locomotor", INI::parseLocomotorTemplateDefinition );
REGISTER_BLOCK( Language, "Language", INI::parseLanguageDefinition );
REGISTER_BLOCK( MapCache, "MapCache", INI::parseMapCacheDefinition );
REGISTER_BLOCK( MapData, "MapData", INI::parseMapDataDefinition );
REGISTER_BLOCK( MappedImage, "MappedImage", INI::parseMappedImageDefinition );
REGISTER_BLOCK( MiscAudio, "MiscAudio", INI::parseMiscAudio );
REGISTER_BLOCK( MiscEvaData, "MiscEvaData", INI::parseMiscEvaData );
REGISTER_BLOCK( Mouse, "Mouse", INI::parseMouseDefinition );
REGISTER_BLOCK( MouseCursor, "MouseCursor", INI::parseMouseCursorDefinition );
REGISTER_BLOCK( MultiplayerColor, "MultiplayerColor", INI::parseMultiplayerColorDefinition );
REGISTER_BLOCK( MultiplayerStartingMoneyChoice, "MultiplayerStartingMoneyChoice", INI::parseMultiplayerStartingMoneyChoiceDefinition );
REGISTER_BLOCK( OnlineChatColors, "OnlineChatColors", INI::parseOnlineChatColorDefinition );
REGISTER_BLOCK( MultiplayerSettings, "MultiplayerSettings", INI::parseMultiplayerSettingsDefinition );
REGISTER_BLOCK( MusicTrack, "MusicTrack", INI::parseMusicTrackDefinition );
REGISTER_BLOCK( Object, "Object", INI::parseObjectDefinition );
REGISTER_BLOCK( ObjectCreationList, "ObjectCreationList", INI::parseObjectCreationListDefinition );
REGISTER_BLOCK( ObjectReskin, "ObjectReskin", INI::parseObjectReskinDefinition );
REGISTER_BLOCK( ParticleSystem, "ParticleSystem", INI::parseParticleSystemDefinition );
REGISTER_BLOCK( PlayerTemplate, "PlayerTemplate", INI::parsePlayerTemplateDefinition );
REGISTER_BLOCK( Road, "Road", INI::parseTerrainRoadDefinition );
REGISTER_BLOCK( Science, "Science", INI::parseScienceDefinition );
REGISTER_BLOCK( Rank, "Rank", INI::parseRankDefinition );
REGISTER_BLOCK( SpecialPower, "SpecialPower", INI::parseSpecialPowerDefinition );
REGISTER_BLOCK( ShellMenuScheme, "ShellMenuScheme", INI::parseShellMenuSchemeDefinition );
REGISTER_BLOCK( Terrain, "Terrain", INI::parseTerrainDefinition );
REGISTER_BLOCK( Upgrade, "Upgrade", INI::parseUpgradeDefinition );
REGISTER_BLOCK( Video, "Video", INI::parseVideoDefinition );
REGISTER_BLOCK( WaterSet, "WaterSet", INI::parseWaterSettingDefinition );
REGISTER_BLOCK( WaterTransparency, "WaterTransparency", INI::parseWaterTransparencyDefinition );
REGISTER_BLOCK( Weather, "Weather", INI::parseWeatherDefinition );
REGISTER_BLOCK( Weapon, "Weapon", INI::parseWeaponTemplateDefinition );
REGISTER_BLOCK( WebpageURL, "WebpageURL", INI::parseWebpageURLDefinition );
REGISTER_BLOCK( HeaderTemplate, "HeaderTemplate", INI::parseHeaderTemplateDefinition );
REGISTER_BLOCK( StaticGameLOD, "StaticGameLOD", INI::parseStaticGameLODDefinition );
REGISTER_BLOCK( DynamicGameLOD, "DynamicGameLOD", INI::parseDynamicGameLODDefinition );
REGISTER_BLOCK( LODPreset, "LODPreset", INI::parseLODPreset );
REGISTER_BLOCK( BenchProfile, "BenchProfile", INI::parseBenchProfile );
REGISTER_BLOCK( ReallyLowMHz, "ReallyLowMHz", parseReallyLowMHz );
REGISTER_BLOCK( ScriptAction, "ScriptAction", ScriptEngine::parseScriptAction );
REGISTER_BLOCK( ScriptCondition, "ScriptCondition", ScriptEngine::parseScriptCondition );



///////////////////////////////////////////////////////////////////////////////////////////////////
// PUBLIC FUNCTIONS ///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

// INI::INI lives in ini_parsers.cpp (retail's other INI TU)
  // end INI

// INI::~INI lives in ini_parsers.cpp (retail's other INI TU)
  // end ~INI

//-------------------------------------------------------------------------------------------------
/** Load all INI files in the specified directory (and subdirectories if indicated).
	* If we are to load subdirectories, we will load them *after* we load all the
	* files in the current directory */
//-------------------------------------------------------------------------------------------------
// ?loadDirectory@INI@@QAEXVAsciiString@@_NW4INILoadType@@PAVXfer@@@Z
// Body in game/masm_dumps/loadDirectory_INI_QAEXVAsciiString_NW4INILoadType_PAVXfer_Z_853F10.asm (exact 700B retail @ 0x00853F10).
//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
// byte-exact reconstruction: game/GameEngine/Source/Common/INI/INIPrepFile.cpp
// ?prepFile@INI@@IAEXVAsciiString@@W4INILoadType@@@Z present-unmatched
#if 0 // non-retail Zero Hour copy; retail 0x00853610 is INIPrepFile.cpp
#endif



// findFieldParse lives in ini_parsers.cpp (used by initFromINIMulti)





//-------------------------------------------------------------------------------------------------
/** Parse UnsignedByte from buffer and assign at location 'store' */
// INI::parseUnsignedByte lives in ini_parsers.cpp (retail's other INI TU)
 

//-------------------------------------------------------------------------------------------------
/** Parse signed short from buffer and assign at location 'store' */
// INI::parseShort lives in ini_parsers.cpp (retail's other INI TU)
 

//-------------------------------------------------------------------------------------------------
/** Parse unsigned short from buffer and assign at location 'store' */
// INI::parseUnsignedShort lives in ini_parsers.cpp (retail's other INI TU)
 

//-------------------------------------------------------------------------------------------------
/** Parse integer from buffer and assign at location 'store' */
// INI::parseInt lives in ini_parsers.cpp (retail's other INI TU), as C++
 

//-------------------------------------------------------------------------------------------------
/** Parse unsigned integer from buffer and assign at location 'store' */
// INI::parseUnsignedInt lives in ini_parsers.cpp (retail's other INI TU)


//-------------------------------------------------------------------------------------------------
/** Parse real from buffer and assign at location 'store' */
// INI::parseReal lives in ini_parsers.cpp (retail's other INI TU)
 

//-------------------------------------------------------------------------------------------------
/** Parse real from buffer and assign at location 'store' */
// INI::parsePositiveNonZeroReal lives in ini_parsers.cpp (retail's other INI TU)


//-------------------------------------------------------------------------------------------------
/** Parse a degree value (0 to 360) and store the radian value of that degree
	* in a Real */
// INI::parseAngleReal lives in ini_parsers.cpp (retail's other INI TU)


//-------------------------------------------------------------------------------------------------
/** Parse an angular velocity in degrees-per-sec and store the rads-per-frame value of that degree
	* in a Real */
//-------------------------------------------------------------------------------------------------
void INI::parseAngularVelocityReal( INI *ini, void * /*instance*/, 
																			void *store, const void *userData )
{
	const char *token = ini->getNextToken();

	// scan the int and convert to radian and store as a real
	Real val = scanReal( token );
	*(Real *)store = (val * (iniSecondsPerLogicFrame * (PI / 180.0f)));

}

//-------------------------------------------------------------------------------------------------
/** Parse Bool from buffer and assign at location 'store'.  The buffer token must
	* be in the form of a string "Yes" or "No" (case is ignored) */
// INI::parseBool lives in ini_parsers.cpp (retail's other INI TU)


//-------------------------------------------------------------------------------------------------
/** Parse Bool from buffer; if true, or in MASK, otherwise and out MASK. The buffer token must
	* be in the form of a string "Yes" or "No" (case is ignored) */
// INI::parseBitInInt32 lives in ini_parsers.cpp (retail's other INI TU)


// INI::scanBool lives in ini_parsers.cpp (retail's other INI TU)



//-------------------------------------------------------------------------------------------------
/** Parse an *ASCII* string from buffer and assign at location 'store'. Has better support for quoted strings.
We don't really need this function, but parseString() is broken and we want to leave it broken to
maintain existing code.
 */

// INI::parseAsciiStringVector lives in ini_parsers.cpp (retail's other INI TU)


// INI::parseAsciiStringVectorAppend lives in ini_parsers.cpp (retail's other INI TU)


//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
/* static */void INI::parseScienceVector( INI *ini, void * /*instance*/, void *store, const void *userData )
{
	ScienceVec* asv = (ScienceVec*)store;
	asv->clear();
	for (const char *token = ini->getNextTokenOrNull(); token != NULL; token = ini->getNextTokenOrNull())
	{
		if (stricmp(token, "None") == 0)
		{
			asv->clear();
			return;
		}
		asv->push_back(INI::scanScience( token ));
	}
}

// INI::getNextQuotedAsciiString lives in ini_parsers.cpp (retail's other INI TU)


//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
// INI::getNextAsciiString: retail's body (0x008516E0) is
// INI_getNextAsciiString_Thunk.cpp; Zero Hour's version is not defined here.

//-------------------------------------------------------------------------------------------------
/** Parse a string label, get the *translated* actual text from the label and store
	* into a *UNICODE* string. */
//-------------------------------------------------------------------------------------------------
void INI::parseAndTranslateLabel(INI *ini, void *, void *store, const void *)
{
	struct BFMEUnicodeData
	{
		int refCount;
		unsigned short length;
		unsigned short capacity;
		WideChar text[1];
	};

	const char *token = ini->getNextToken();
	UnicodeString translated = TheGameText->fetch(token);
	BFMEUnicodeData *data = *(BFMEUnicodeData **)&translated;
	if (translated.isEmpty())
		throw INIException(3, "Label '%s' not found in game text", token);
	const WideChar *text = data->text;
	((StringBase<WideChar> *)store)->set(text, text ? (int)wcslen(text) : 0);
}

//-------------------------------------------------------------------------------------------------
/** Parse a string label assumed as an image as part of the image collection.  Translate
	* to an image pointer for storage */
//-------------------------------------------------------------------------------------------------
void INI::parseMappedImage( INI *ini, void * /*instance*/, void *store, const void *userData )
{
	const char *token = ini->getNextToken();

	if( TheMappedImageCollection )
	{
		typedef const Image* ConstImagePtr;
		*(ConstImagePtr*)store = TheMappedImageCollection->findImageByName( AsciiString( token ) );
	}
	
	//KM: If we are in the worldbuilder, we want to parse commandbuttons for informational purposes,
	//but we don't care about the images -- because we never access them. In RTS/GUIEdit, they always
	//exist -- and in those cases, it will never call this code anyways because it'll throw long before.
	//else
	//	throw INI_UNKNOWN_ERROR;

}  // end parseMappedImage

// ------------------------------------------------------------------------------------------------
/** Parse a string label assumed as a Anim2D template name.  Translate that name to an 
	* actual template pointer for storage */
// ------------------------------------------------------------------------------------------------
/*static*/ void INI::parseAnim2DTemplate( INI *ini, void *instance, void *store, const void *userData )
{
	const char *token = ini->getNextToken();

	if( TheAnim2DCollection )
	{
		Anim2DTemplate **anim2DTemplate = (Anim2DTemplate **)store;
		*anim2DTemplate = TheAnim2DCollection->findTemplate( AsciiString( token ) );
	}  // end if
	else
	{

		DEBUG_CRASH(( "INI::parseAnim2DTemplate - TheAnim2DCollection is NULL\n" ));
		throw INI_UNKNOWN_ERROR;

	}  // end else

}  // end parseAnim2DTemplate

//-------------------------------------------------------------------------------------------------
/** Parse a percent in int or real form such as "23%" or "95.4%" and assign
	* to location 'store' as a number from 0.0 to 1.0 */
// INI::parsePercentToReal lives in ini_parsers.cpp (retail's other INI TU)
  // end parsePercentToReal

//-------------------------------------------------------------------------------------------------
/** 'store' points to an 32 bit unsigned integer.  We will zero that integer, parse each token
	* in the buffer, if the token is in the userData table of strings, we will set the
	* according bit flag for it */
// INI::parseBitString8 lives in ini_parsers.cpp (retail's other INI TU)


//-------------------------------------------------------------------------------------------------
/** 'store' points to an 32 bit unsigned integer.  We will zero that integer, parse each token
	* in the buffer, if the token is in the userData table of strings, we will set the
	* according bit flag for it */
// INI::parseBitString32 lives in ini_parsers.cpp (retail's other INI TU)


//-------------------------------------------------------------------------------------------------
/** Parse a color in the form of
	*
	* RGB_COLOR = R:100 G:114 B:245
	* and store in "RGBColor" structure pointed to by 'store' */
// INI::parseRGBColor lives in ini_parsers.cpp (retail's other INI TU)


//-------------------------------------------------------------------------------------------------
/** Parse a color in the form of
	*
	* RGB_COLOR = R:100 G:114 B:245 [A:233]
	* and store in "RGBAColorInt" structure pointed to by 'store' */
// INI::parseRGBAColorInt lives in ini_parsers.cpp (retail's other INI TU)
  // end parseRGBAColorInt

//-------------------------------------------------------------------------------------------------
/** Parse a color in the form of
	*
	* RGB_COLOR = R:100 G:114 B:245 [A:233]
	* and store in "Color" structure pointed to by 'store' */
// INI::parseColorInt lives in ini_parsers.cpp (retail's other INI TU)
  // end parseColorInt




//-------------------------------------------------------------------------------------------------
/** Parse an audio event and assign to the 'AudioEventRTS*' at store */
//-------------------------------------------------------------------------------------------------
// ?parseDynamicAudioEventRTS@INI@@SAXPAV1@PAX1PBX@Z: retail body 0x0002E2DA lives in game/GameEngine/Source/Common/INI/INIParseDynamicAudioEventRTSThunk.cpp; the Zero Hour body here was a second strong definition.
// The removed body was the only emitter of these inline rows; keep them emitted.
// ?forceIniDynamicAudioEventRTSPoolNew@@YAPAXXZ absent-from-retail
void *forceIniDynamicAudioEventRTSPoolNew() { void *(*f)(size_t, DynamicAudioEventRTS::DynamicAudioEventRTSMagicEnum) = &DynamicAudioEventRTS::operator new; return *(void **)&f; }
// ?forceIniDynamicAudioEventRTSPoolDelete@@YAPAXXZ absent-from-retail
void *forceIniDynamicAudioEventRTSPoolDelete() { void (*f)(void *, DynamicAudioEventRTS::DynamicAudioEventRTSMagicEnum) = &DynamicAudioEventRTS::operator delete; return *(void **)&f; }

//-------------------------------------------------------------------------------------------------
/** Parse an audio event and assign to the 'AudioEventRTS*' at store */
//-------------------------------------------------------------------------------------------------
// 0x000BBB60, 181 bytes -- the most-referenced field parser in the game, bound
// to 45 tokens across 5 INI blocks. Zero Hour's version ends at
// getInfoForAudioEvent; BFME adds the validation tail below, so an event the
// audio manager could not resolve is a hard error instead of silence.
// Matching it needed three things: a REL32 pin for AudioEventRTS::setEventName
// (retail calls thunk 0x25266), AsciiString::isEmpty inlined the way retail
// emits it, and inputs/reference/shims/gameaudio for the AudioManager vtable, whose
// slots BFME reordered -- getInfoForAudioEvent is at +0xac here against +0x68
// from the stock header, and isValidAudioEvent at +0x5c against +0x40.
void INI::parseAudioEventRTS( INI *ini, void * /*instance*/, void *store, const void* userData )
{
	const char *token = ini->getNextToken();

	AudioEventRTS *theSound = (AudioEventRTS*)store;
	
	// translate the string into a sound
	if (stricmp(token, "NoSound") != 0) {
		theSound->setEventName(AsciiString(token));
	}

	TheAudio->getInfoForAudioEvent(theSound);

	// BFME addition: a named event that the audio manager could not resolve is a
	// hard error rather than a silent miss. "NoSound" is exempt because it is the
	// sentinel for "deliberately nothing", and an empty name means the field was
	// never set.
	if (!theSound->getEventName().isEmpty() &&
			theSound->getEventName().compareNoCase("NoSound") != 0 &&
			!TheAudio->isValidAudioEvent(theSound))
	{
		throw INIException(3, "Invalid Sound '%s'", theSound->getEventName().str());
	}
}

//-------------------------------------------------------------------------------------------------
/** Parse an ThingTemplate and assign to the 'ThingTemplate *' at store */
//-------------------------------------------------------------------------------------------------
void INI::parseThingTemplate(INI *ini, void *, void *store, const void *)
{
	const char *token = ini->getNextToken();
	if (!TheThingFactory)
		throw ERROR_BUG;
	if (stricmp(token, "None") == 0)
	{
		*(const ThingTemplate **)store = NULL;
	}
	else
	{
		const ThingTemplate *thing = ((BfmeThingFactory *)TheThingFactory)->findTemplate(AsciiString(token));
		*(const ThingTemplate **)store = thing;
	}
}

//-------------------------------------------------------------------------------------------------
/** Parse an ArmorTemplate and assign to the 'ArmorTemplate *' at store */
//-------------------------------------------------------------------------------------------------
void INI::parseArmorTemplate( INI* ini, void * /*instance*/, void *store, const void* /*userData*/ )
{
	const char *token = ini->getNextToken();

	typedef const ArmorTemplate *ConstArmorTemplatePtr;
	ConstArmorTemplatePtr* theArmorTemplate = (ConstArmorTemplatePtr*)store;		

	if (stricmp(token, "None") == 0)
	{
		*theArmorTemplate = NULL;
	}
	else
	{
		const ArmorTemplate *tt = TheArmorStore->findArmorTemplate(token);	// could be null!
		DEBUG_ASSERTCRASH(tt, ("ArmorTemplate %s not found!\n",token));
		// assign it, even if null!
		*theArmorTemplate = tt;
	}

} 

//-------------------------------------------------------------------------------------------------
/** Parse an WeaponTemplate and assign to the 'WeaponTemplate *' at store */
//-------------------------------------------------------------------------------------------------
void INI::parseWeaponTemplate( INI* ini, void * /*instance*/, void *store, const void* /*userData*/ )
{
	const char *token = ini->getNextToken();

	typedef const WeaponTemplate *ConstWeaponTemplatePtr;
	ConstWeaponTemplatePtr* theWeaponTemplate = (ConstWeaponTemplatePtr*)store;		

	const WeaponTemplate *tt = TheWeaponStore->findWeaponTemplate(token);	// could be null!
	DEBUG_ASSERTCRASH(tt || stricmp(token, "None") == 0, ("WeaponTemplate %s not found!\n",token));
	// assign it, even if null!
	*theWeaponTemplate = tt;

} 

//-------------------------------------------------------------------------------------------------
/** Parse an FXList and assign to the 'FXList *' at store */
//-------------------------------------------------------------------------------------------------
void INI::parseFXList(INI *ini, void *, void *store, const void *)
{
	const char *token = ini->getNextToken();
	const FXList *fxl = TheFXListStore->findFXList(token);
	if (fxl == NULL && token != NULL && stricmp(token, "none") != 0)
		throw INIException(3, "iniParseFXList -- FXList %s not found! Either add the FXList or remove the reference to it.", token);
	*(const FXList **)store = fxl;
}

//-------------------------------------------------------------------------------------------------
/** Parse a particle system and assign to 'ParticleSystemTemplate *' at store */
//-------------------------------------------------------------------------------------------------
void INI::parseParticleSystemTemplate(INI *ini, void *, void *store, const void *)
{
	const char *token = ini->getNextToken();
	const ParticleSystemTemplate *particle = TheParticleSystemManager->findTemplate(AsciiString(token));
	if (particle != NULL && stricmp(token, "None") != 0)
		*(const ParticleSystemTemplate **)store = particle;
	else
		*(const ParticleSystemTemplate **)store = NULL;
}

//-------------------------------------------------------------------------------------------------
/** Parse an DamageFX and assign to the 'DamageFX *' at store */
//-------------------------------------------------------------------------------------------------
void INI::parseDamageFX( INI* ini, void * /*instance*/, void *store, const void* /*userData*/ )
{
	const char *token = ini->getNextToken();

	typedef const DamageFX *ConstDamageFXPtr;
	ConstDamageFXPtr* theDamageFX = (ConstDamageFXPtr*)store;		

	if (stricmp(token, "None") == 0)
	{
		*theDamageFX = NULL;
	}
	else
	{
		const DamageFX *fxl = TheDamageFXStore->findDamageFX(token);	// could be null!
		DEBUG_ASSERTCRASH(fxl, ("DamageFX %s not found!\n",token));
		// assign it, even if null!
		*theDamageFX = fxl;
	}

} 

//-------------------------------------------------------------------------------------------------
/** Parse an ObjectCreationList and assign to the 'ObjectCreationList *' at store */
//-------------------------------------------------------------------------------------------------
void INI::parseObjectCreationList( INI* ini, void * /*instance*/, void *store, const void* /*userData*/ )
{
	const char *token = ini->getNextToken();

	typedef const ObjectCreationList *ConstObjectCreationListPtr;
	ConstObjectCreationListPtr* theObjectCreationList = (ConstObjectCreationListPtr*)store;		

	const ObjectCreationList *ocl = TheObjectCreationListStore->findObjectCreationList(token);	// could be null!
	DEBUG_ASSERTCRASH(ocl || stricmp(token, "None") == 0, ("ObjectCreationList %s not found!\n",token));
	// assign it, even if null!
	*theObjectCreationList = ocl;

} 

//-------------------------------------------------------------------------------------------------
/** Parse a upgrade template string and store as template pointer */
//-------------------------------------------------------------------------------------------------
void INI::parseUpgradeTemplate(INI *ini, void *, void *store, const void *)
{
	const char *token = ini->getNextToken();
	if (!TheUpgradeCenter)
		return;
	const UpgradeTemplate *upgrade = TheUpgradeCenter->findUpgrade(AsciiString(token));
	*(const UpgradeTemplate **)store = upgrade;
}

//-------------------------------------------------------------------------------------------------
/** Parse a special power template string and store as template pointer */
//-------------------------------------------------------------------------------------------------
void INI::parseSpecialPowerTemplate( INI* ini, void * /*instance*/, void *store, const void* /*userData*/ )
{
	const char *token = ini->getNextToken();

	if (!TheSpecialPowerStore)
	{
		DEBUG_CRASH(("TheSpecialPowerStore not inited yet"));
		throw ERROR_BUG;
	}

	const SpecialPowerTemplate *sPowerT = TheSpecialPowerStore->findSpecialPowerTemplate( AsciiString( token ) );

	// Zero Hour follows the lookup with a DEBUG_CRASH guarded by
	// !sPowerT && stricmp(token, "None"). Retail has no trace of it -- not even
	// the stricmp, which a release build would still have had to call -- so the
	// check is not merely compiled out here, it is absent.

	typedef const SpecialPowerTemplate* ConstSpecialPowerTemplatePtr;
	ConstSpecialPowerTemplatePtr* theSpecialPowerTemplate = (ConstSpecialPowerTemplatePtr *)store;		
	*theSpecialPowerTemplate = sPowerT;
} 

//-------------------------------------------------------------------------------------------------
/** Parse a science string and store as science type */
//-------------------------------------------------------------------------------------------------
void INI::parseScience(INI *ini, void *, void *store, const void *)
{
	const char *token = ini->getNextToken();
	if (!TheScienceStore)
		throw ERROR_BUG;
	*((ScienceType *)store) = TheScienceStore->friend_lookupScience(token);
}

//-------------------------------------------------------------------------------------------------
/** Parse a single string token, check for that token in the index list
	* of names provided and store the index into that list.
	*
	* NOTE: Is is assumed that we are going to store the index into
	*				a 4 byte integer.  This works well for INT and ENUM definitions */
// INI::parseIndexList lives in ini_parsers.cpp (retail's other INI TU)
 

//-------------------------------------------------------------------------------------------------
/** Parse a single string token, check for that token in the index list
	* of names provided and store the index into that list.
	*
	* NOTE: Is is assumed that we are going to store the index into
	*				a 4 byte integer.  This works well for INT and ENUM definitions */
// INI::parseByteSizedIndexList lives in ini_parsers.cpp (retail's other INI TU)
 

//-------------------------------------------------------------------------------------------------
/** Parse a single string token, check for that token in the index list
	* of names provided and store the associated value into that list.
	*
	* NOTE: Is is assumed that we are going to store the index into
	*				a 4 byte integer.  This works well for INT and ENUM definitions */
// INI::parseLookupList lives in ini_parsers.cpp (retail's other INI TU)


///////////////////////////////////////////////////////////////////////////////////////////////////
// PRIVATE FUNCTIONS //////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

	
// MultiIniFieldParse::add lives in ini_parsers.cpp (retail's other INI TU)


// INI::initFromINI lives in ini_parsers.cpp (retail's other INI TU)


// INI::initFromINIMultiProc lives in ini_parsers.cpp (retail's other INI TU)


// INI::initFromINIMulti lives in ini_parsers.cpp (retail's other INI TU)




//-------------------------------------------------------------------------------------------------
/*static*/ ScienceType INI::scanScience(const char* token)
{
	return TheScienceStore->friend_lookupScience( token );
}

// INI::scanInt lives in ini_parsers.cpp (retail's other INI TU)


// INI::scanUnsignedInt lives in ini_parsers.cpp (retail's other INI TU)


// INI::scanReal lives in ini_parsers.cpp (retail's other INI TU)



// INI::scanIndexList lives in ini_parsers.cpp (retail's other INI TU)

// INI::scanLookupList lives in ini_parsers.cpp (retail's other INI TU)


// INI::getNextSubToken lives in ini_parsers.cpp (retail's other INI TU)


//-------------------------------------------------------------------------------------------------
/**
 * Parse a "random variable".
 * The format is "FIELD = low high [distribution]".
 */
void INI::parseGameClientRandomVariable( INI* ini, void * /*instance*/, void *store, const void* /*userData*/ )
{
	GameClientRandomVariable *var = static_cast<GameClientRandomVariable *>(store);

	const char* token;

	token = ini->getNextToken();
	Real low = INI::scanReal(token);

	token = ini->getNextToken();
	Real high = INI::scanReal(token);

	// if omitted, assume uniform
	GameClientRandomVariable::DistributionType type = GameClientRandomVariable::UNIFORM;
	token = ini->getNextTokenOrNull();
	if (token)
		type = (GameClientRandomVariable::DistributionType)INI::scanIndexList(token, GameClientRandomVariable::DistributionTypeNames);

	// set the range of the random variable
	var->setRange( low, high, type );
}

//-------------------------------------------------------------------------------------------------
// Retail at the three duration parser operands loads binary32 0.005f.
// Keep this local: the shared Zero Hour timing constants serve other callers.
namespace Rva000B9C30Arithmetic {
    inline Real ConvertDurationFromMsecsToFrames(Real value) { return value * 0.005f; }
}
// parse a duration in msec and convert to duration in frames
void INI::parseDurationReal( INI *ini, void * /*instance*/, void *store, const void* /*userData*/ )
{
	Real val = scanReal(ini->getNextToken());
	*(Real *)store = Rva000B9C30Arithmetic::ConvertDurationFromMsecsToFrames(val);
}

//-------------------------------------------------------------------------------------------------
// parse a duration in msec and convert to duration in integral number of frames, (unsignedint) rounding UP
void INI::parseDurationUnsignedInt( INI *ini, void * /*instance*/, void *store, const void* /*userData*/ )
{
	UnsignedInt val = scanUnsignedInt(ini->getNextToken());
	*(UnsignedInt *)store = (UnsignedInt)ceilf(Rva000B9C30Arithmetic::ConvertDurationFromMsecsToFrames((Real)val));
}

// ------------------------------------------------------------------------------------------------
// parse a duration in msec and convert to duration in integral number of frames, (unsignedshort) rounding UP
void INI::parseDurationUnsignedShort( INI *ini, void * /*instance*/, void *store, const void* /*userData*/ )
{
	UnsignedInt val = scanUnsignedInt(ini->getNextToken());
	*(UnsignedShort *)store = (UnsignedShort)ceilf(Rva000B9C30Arithmetic::ConvertDurationFromMsecsToFrames((Real)val));
}

//-------------------------------------------------------------------------------------------------
// parse acceleration in (dist/sec) and convert to (dist/frame)
void INI::parseVelocityReal( INI *ini, void * /*instance*/, void *store, const void* /*userData*/ )
{
	const char *token = ini->getNextToken();
	Real val = scanReal(token);
	*(Real *)store = (val * iniSecondsPerLogicFrame);
}

//-------------------------------------------------------------------------------------------------
// parse acceleration in (dist/sec^2) and convert to (dist/frame^2)
void INI::parseAccelerationReal( INI *ini, void * /*instance*/, void *store, const void* /*userData*/ )
{
	const char *token = ini->getNextToken();
	Real val = scanReal(token);
	*(Real *)store = (val * (iniSecondsPerLogicFrame * iniSecondsPerLogicFrame));
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void INI::parseVeterancyLevelFlags(INI *ini, void *, void *store, const void *)
{
	VeterancyLevelFlags flags = VETERANCY_LEVEL_FLAGS_ALL;
	for (const char *token = ini->getNextToken(); token; token = ini->getNextTokenOrNull())
	{
		if (stricmp(token, "ALL") == 0) { flags = VETERANCY_LEVEL_FLAGS_ALL; continue; }
		if (stricmp(token, "NONE") == 0) { flags = VETERANCY_LEVEL_FLAGS_NONE; continue; }
		if (token[0] == '+')
		{
			VeterancyLevel dt = (VeterancyLevel)INI::scanIndexList(token + 1, TheVeterancyNames);
			flags = setVeterancyLevelFlag(flags, dt);
			continue;
		}
		if (token[0] == '-')
		{
			VeterancyLevel dt = (VeterancyLevel)INI::scanIndexList(token + 1, TheVeterancyNames);
			flags = clearVeterancyLevelFlag(flags, dt);
			continue;
		}
		throw INIException(5, "ALL, NONE, + or - expected");
	}
	*(VeterancyLevelFlags *)store = flags;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
// ?parseSoundsList@INI@@SAXPAV1@PAX1PBX@Z: retail body 0x0002E9C4 lives in game/GameEngine/Source/Common/INI/INIParseSoundsListThunk.cpp; the Zero Hour body here was a second strong definition.
// The removed body was the only emitter of these inline rows; keep them emitted.
// ?forceIniAsciiStringVectorClear@@YAPAXXZ absent-from-retail
void *forceIniAsciiStringVectorClear() { void (std::vector<AsciiString>::*f)(void) = &std::vector<AsciiString>::clear; return *(void **)&f; }

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void INI::parseDamageTypeFlags(INI *ini, void *, void *store, const void *)
{
	UnsignedInt flags = 0xFFFFFFFF;
	for (const char *token = ini->getNextToken(); token; token = ini->getNextTokenOrNull())
	{
		if (stricmp(token, "ALL") == 0) { flags = 0xFFFFFFFF; continue; }
		if (stricmp(token, "NONE") == 0) { flags = 0; continue; }
		if (token[0] == '+')
		{
			Int dt = INI::scanIndexList(token + 1, DamageTypeFlags::getBitNames());
			flags |= 1 << (dt - 1);
			continue;
		}
		if (token[0] == '-')
		{
			Int dt = INI::scanIndexList(token + 1, DamageTypeFlags::getBitNames());
			flags &= ~(1 << (dt - 1));
			continue;
		}
		throw INIException(5, "ALL, NONE, + or - expected");
	}
	*(UnsignedInt *)store = flags;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void INI::parseDeathTypeFlags(INI *ini, void *, void *store, const void *)
{
	DeathTypeFlags flags = DEATH_TYPE_FLAGS_ALL;
	for (const char *token = ini->getNextToken(); token; token = ini->getNextTokenOrNull())
	{
		if (stricmp(token, "ALL") == 0) { flags = DEATH_TYPE_FLAGS_ALL; continue; }
		if (stricmp(token, "NONE") == 0) { flags = DEATH_TYPE_FLAGS_NONE; continue; }
		if (token[0] == '+')
		{
			DeathType dt = (DeathType)INI::scanIndexList(token + 1, TheDeathNames);
			flags = setDeathTypeFlag(flags, dt);
			continue;
		}
		if (token[0] == '-')
		{
			DeathType dt = (DeathType)INI::scanIndexList(token + 1, TheDeathNames);
			flags = clearDeathTypeFlag(flags, dt);
			continue;
		}
		throw INIException(5, "ALL, NONE, +, or - expected");
	}
	*(DeathTypeFlags *)store = flags;
}

//-------------------------------------------------------------------------------------------------
// parse the line and return whether the given line is a Block declaration of the form
// [whitespace] blockType [whitespace] blockName [EOL]
// both blockType and blockName are case insensitive
// ?isDeclarationOfType@INI@@SA_NVAsciiString@@0PAD@Z present-unmatched
#if 0 // non-retail Zero Hour copy; retail 0x00851BF0 is Rva00851BF0LineFilter.cpp
#endif


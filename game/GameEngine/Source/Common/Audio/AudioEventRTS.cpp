// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/asciistring_outofline /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main
// stlport
#define Matrix4x4 Matrix4  // BFME renamed it
#define __PLACEMENT_VEC_NEW_INLINE  // always.h/GameMemory.h define array placement-new themselves
// stlport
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

// FILE: AudioEventRTS.cpp 
/*---------------------------------------------------------------------------*/
/* EA Pacific                                                                */
/* Confidential Information	                                                 */
/* Copyright (C) 2001 - All Rights Reserved                                  */
/* DO NOT DISTRIBUTE                                                         */
/*---------------------------------------------------------------------------*/
/* Project:    RTS3                                                          */
/* File name:  AudioEventRTS.cpp                                             */
/* Created:    John K. McDonald, Jr., 3/21/2002                              */
/* Desc:       AudioEventRTS constructors and assignment operator, etc.      */
/* Revision History:                                                         */
/*		3/21/2002 : Initial creation                                           */
/*---------------------------------------------------------------------------*/
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine

#include "Common/AudioEventRTS.h"

#include "Common/AudioEventInfo.h"
#include "Common/AudioRandomValue.h"
#include "Common/AudioSettings.h"
#include "Common/File.h"
#include "Common/FileSystem.h"
#include "Common/GameSounds.h"
#include "Common/GlobalData.h"
#include "Common/Player.h"
#include "Common/Registry.h"

#include "GameLogic/GameLogic.h"	// For getObjectByID
#include "GameLogic/LogicRandomValue.h"
#include "GameLogic/Object.h"

#include "GameClient/Drawable.h"	// For getPosition
#include "GameClient/GameClient.h"	// For getDrawableByID

#ifdef _INTERNAL
//#pragma optimize("", off)
//#pragma MESSAGE("************************************** WARNING, optimization disabled for debugging purposes")
#endif

// BFME copy/owner constructors, assignment and destruction are supplied by
// AudioEventRTSCopyAndLifetime.cpp; the upstream bodies used the ZH layout.

//-------------------------------------------------------------------------------------------------
// ??0AudioEventRTS@@ present-unmatched
AudioEventRTS::AudioEventRTS()
									: m_eventName(AsciiString::TheEmptyString), 
										m_priority(AP_NORMAL), 
										m_volume(-1.0),
										m_timeOfDay(TIME_OF_DAY_AFTERNOON),
										m_ownerType(OT_INVALID),
										m_shouldFade(false),
										m_isLogicalAudio(false),
										m_filenameToLoad(AsciiString::TheEmptyString),
										m_eventInfo(NULL),
										m_playingHandle(0),
										m_killThisHandle(0),
										m_pitchShift(1.0),
										m_volumeShift(0.0),
										m_loopCount(1),
										m_playingAudioIndex(-1),
										m_allCount(0),
										m_playerIndex(-1),
										m_delay(0.0f),
										m_uninterruptable(FALSE)
{
	m_attackName.clear();
	m_decayName.clear();
	m_positionOfAudio.zero();
}

//-------------------------------------------------------------------------------------------------
// ??0AudioEventRTS@@ present-unmatched
AudioEventRTS::AudioEventRTS( const AsciiString& eventName )
									: m_eventName(eventName), 
										m_priority(AP_NORMAL), 
										m_volume(-1.0),
										m_timeOfDay(TIME_OF_DAY_AFTERNOON),
										m_ownerType(OT_INVALID),
										m_shouldFade(false),
										m_isLogicalAudio(false),
										m_filenameToLoad(AsciiString::TheEmptyString),
										m_eventInfo(NULL),
										m_playingHandle(0),
										m_killThisHandle(0),
										m_pitchShift(1.0),
										m_volumeShift(0.0),
										m_loopCount(1),
										m_playingAudioIndex(-1),
										m_allCount(0),
										m_playerIndex(-1),
										m_delay(0.0f),
										m_uninterruptable(FALSE)
{
	m_attackName.clear();
	m_decayName.clear();
	m_positionOfAudio.zero();
}

//-------------------------------------------------------------------------------------------------
// ??0AudioEventRTS@@ present-unmatched
AudioEventRTS::AudioEventRTS( const AsciiString& eventName, const Coord3D *positionOfAudio )
									: m_eventName(eventName), 
										m_priority(AP_NORMAL), 
										m_volume(-1.0),
										m_timeOfDay(TIME_OF_DAY_AFTERNOON),
										m_ownerType(OT_Positional),
										m_shouldFade(false),
										m_isLogicalAudio(false),
										m_filenameToLoad(AsciiString::TheEmptyString),
										m_eventInfo(NULL),
										m_playingHandle(0),
										m_killThisHandle(0),
										m_pitchShift(1.0),
										m_volumeShift(0.0),
										m_loopCount(1),
										m_playingAudioIndex(-1),
										m_allCount(0),
										m_playerIndex(-1),
										m_delay(0.0f),
										m_uninterruptable(FALSE)
{
	m_positionOfAudio.set( positionOfAudio );
	m_attackName.clear();
	m_decayName.clear();
}

//-------------------------------------------------------------------------------------------------
// Retail's AudioEventRTS::setEventName is the 140-byte body at 0x000B38C0 (ledgered as
// AudioEventTQ::bfmeSetNameTQ), reached through ILT 0x00025266. The Zero Hour body that
// stood here is not retail's and the link kept it; bind the name to the ILT.
#pragma comment(linker, "/alternatename:?setEventName@AudioEventRTS@@QAEXVAsciiString@@@Z=?bfmeSetNameTQ@AudioEventTQ@@QAEXVBfmeStrTQ@@@Z")

//-------------------------------------------------------------------------------------------------
// ?generateFilename@AudioEventRTS@@ present-unmatched
void AudioEventRTS::generateFilename( void )
{
	// A Logic Random Value is used because we may ask "How long will it take to play this sound?"
	// In that case, we need the same answer across all pcs.

	if (!m_eventInfo) {
		return;
	}
	
	m_filenameToLoad = generateFilenamePrefix(m_eventInfo->m_soundType, false);
	
	Int which = 0;

	if (m_eventInfo->m_soundType == AT_Music || m_eventInfo->m_soundType == AT_Streaming) {
		m_filenameToLoad.concat(m_eventInfo->m_filename);
		adjustForLocalization(m_filenameToLoad);
		return;
	} else {
		if (m_eventInfo->m_sounds.size() == 0) {
			m_filenameToLoad = AsciiString::TheEmptyString;
			return;
		}


		
		if (BitTest(m_eventInfo->m_control, AC_RANDOM)) 
		{ 
			if (m_isLogicalAudio) 
			{
				which = GameLogicRandomValue(0, m_eventInfo->m_sounds.size() - 1);
			} 
			else 
			{
				which = GameAudioRandomValue(0, m_eventInfo->m_sounds.size() - 1);
			}

			if (which == m_playingAudioIndex && m_eventInfo->m_sounds.size() > 2)
				which = ( which + 1 ) % m_eventInfo->m_sounds.size();

			m_playingAudioIndex = which;//caching random choice to compare next call

		}
		else
			which = (++m_playingAudioIndex) % m_eventInfo->m_sounds.size();
 

	}
	
	m_filenameToLoad.concat(m_eventInfo->m_sounds[which]);
	m_filenameToLoad.concat(generateFilenameExtension(m_eventInfo->m_soundType));
	adjustForLocalization(m_filenameToLoad);

	// Note: Also generate Delay when generating a filename, cause 
	// we want delay to apply between every loop of a sound.
	m_delay = GameAudioRandomValueReal(m_eventInfo->m_delayMin, m_eventInfo->m_delayMax);
}

//-------------------------------------------------------------------------------------------------
// BFME getFilename is owned by AudioEventRTSGetFilenameThunk.cpp at
// RVA 0x000B3B70. It regenerates a dirty filename before returning the copy.

//-------------------------------------------------------------------------------------------------
// BFME generatePlayInfo is owned by AudioEventRTSWeightedChoice.cpp at
// RVA 0x000B3C60. Its attack and decay sounds use retail weighted selection.

//-------------------------------------------------------------------------------------------------
// getPitchShift lives in AudioEventRTSGetPitchShiftThunk.cpp (retail 0x000B48D0).

//-------------------------------------------------------------------------------------------------
Real AudioEventRTS::getVolumeShift( void ) const
{
	return *(const Real *)((const char *)this + 0x50);
}

//-------------------------------------------------------------------------------------------------
// ?getAttackFilename@AudioEventRTS@@QBE?AVAsciiString@@XZ: retail body 0xb32c0 lives in game/GameEngine/Source/Common/System/CDManager.cpp;
// the Zero Hour body here was a second strong definition.
#pragma comment(linker, "/alternatename:?getAttackFilename@AudioEventRTS@@QBE?AVAsciiString@@XZ=?j_00019beb@@YAXXZ")

//-------------------------------------------------------------------------------------------------
// ?getDecayFilename@AudioEventRTS@@QBE?AVAsciiString@@XZ: retail body 0xb32f0 lives in game/GameEngine/Source/GameNetwork/NetCommandMsg_text.cpp;
// the Zero Hour body here was a second strong definition.
#pragma comment(linker, "/alternatename:?getDecayFilename@AudioEventRTS@@QBE?AVAsciiString@@XZ=?j_00049553@@YAXXZ")

//-------------------------------------------------------------------------------------------------
// ?getDelay@AudioEventRTS@@ present-unmatched
Real AudioEventRTS::getDelay( void ) const
{
	return m_delay;
}

//-------------------------------------------------------------------------------------------------
void AudioEventRTS::decrementDelay( Real timeToDecrement )
{
	char *bfmeThis = (char *)this;
	Real *bfmeDelay = (Real *)(bfmeThis + 0x54);
	*bfmeDelay -= timeToDecrement;
}

//-------------------------------------------------------------------------------------------------
// Pick-any like the copy that BufferedStreamFill006B5A80.cpp compiles for its own use.
inline __declspec(noinline) PortionToPlay AudioEventRTS::getNextPlayPortion( void ) const
{
	return m_portionToPlayNext;
}

//-------------------------------------------------------------------------------------------------
void AudioEventRTS::advanceNextPlayPortion( void )
{
	char *bfmeThis = (char *)this;
	PortionToPlay *portionToPlayNext = (PortionToPlay *)(bfmeThis + 0x60);

	switch (*portionToPlayNext)
	{
		case PP_Attack:
			*portionToPlayNext = PP_Sound;
			break;
		case PP_Sound:
			if (*(Byte *)(bfmeThis + 0x45) == 0)
			{
				const char *eventInfo = *(const char **)(bfmeThis + 0x08);
				if (eventInfo == NULL) {
					return;
				}

				Int soundType = *(const Int *)(eventInfo + 0x84);
				if (soundType == 0 || soundType == 3 || (*(const Byte *)(eventInfo + 0x3C) & 1) != 0) {
					return;
				}
			}

			{
				const char *decayName = *(const char **)(bfmeThis + 0x1C);
				if (decayName != NULL && *(const Short *)(decayName + 4) != 0) {
					*portionToPlayNext = PP_Decay;
					return;
				}
			}
			// fall through
		case PP_Decay:
			*portionToPlayNext = PP_Done;
			break;
	}
}

//-------------------------------------------------------------------------------------------------
void AudioEventRTS::setNextPlayPortion( PortionToPlay nextPortion )
{
	m_portionToPlayNext = nextPortion;
}

//-------------------------------------------------------------------------------------------------
// ?decreaseLoopCount@AudioEventRTS@@ present-unmatched
void AudioEventRTS::decreaseLoopCount( void )
{
	if (m_loopCount == 1) {
		m_loopCount = -1;
	} else if (m_loopCount > 1) {
		--m_loopCount;
	}
}

//-------------------------------------------------------------------------------------------------
Bool AudioEventRTS::hasMoreLoops( void ) const
{
	const char *bfmeThis = (const char *)this;
	if (*(const Byte *)(bfmeThis + 0x45) != 0) {
		return FALSE;
	}

	const char *eventInfo = *(const char * const *)(bfmeThis + 0x08);
	if (eventInfo == NULL) {
		return TRUE;
	}

	Int soundType = *(const Int *)(eventInfo + 0x84);
	if (soundType == 0 || soundType == 3 || (*(const Byte *)(eventInfo + 0x3C) & 1) != 0) {
		return TRUE;
	}

	return FALSE;
}

//-------------------------------------------------------------------------------------------------
void AudioEventRTS::setAudioEventInfo( const AudioEventInfo *eventInfo ) const
{
	m_eventInfo = eventInfo;
}

//-------------------------------------------------------------------------------------------------
// BFME's matched MilesAudioManagerStopChain.cpp uses the +0x08 event-info
// pointer directly. This unverified ZH getter also checked the event name and
// cleared the pointer; do not emit it over the BFME inline definition.

//-------------------------------------------------------------------------------------------------
void AudioEventRTS::setPlayingHandle( AudioHandle handle )
{
	m_playingHandle = handle;
}

//-------------------------------------------------------------------------------------------------
AudioHandle AudioEventRTS::getPlayingHandle( void )
{
	return m_playingHandle;
}

//-------------------------------------------------------------------------------------------------
void AudioEventRTS::setPosition( const Coord3D *pos )
{
	if (!pos) {
		return;
	}

	unsigned char *self = reinterpret_cast<unsigned char *>(this);
	Int ownerType = *reinterpret_cast<Int *>(self + 0x30);
	if (!(ownerType == OT_Positional || ownerType == OT_INVALID)) {
		return;
	}

	*reinterpret_cast<Coord3D *>(self + 0x34) = *pos;
	*reinterpret_cast<Int *>(self + 0x30) = OT_Positional;
}

//-------------------------------------------------------------------------------------------------
// ?getPosition@AudioEventRTS@@ present-unmatched
const Coord3D* AudioEventRTS::getPosition( void )
{
	if( m_ownerType != OT_INVALID ) 
	{
		return &m_positionOfAudio;
	}

	return NULL;
}

//-------------------------------------------------------------------------------------------------
void AudioEventRTS::setObjectID( ObjectID objID )
{
	unsigned char *self = reinterpret_cast<unsigned char *>(this);
	Int ownerType = *reinterpret_cast<Int *>(self + 0x30);
	if (!(ownerType == OT_Object || ownerType == OT_INVALID)) {
		return;
	}

	*reinterpret_cast<ObjectID *>(self + 0x2C) = objID;
	*reinterpret_cast<Int *>(self + 0x30) = OT_Object;
}

//-------------------------------------------------------------------------------------------------
ObjectID AudioEventRTS::getObjectID( void )
{
	const char *bfmeThis = (const char *)this;
	if (*(const OwnerType *)(bfmeThis + 0x30) == OT_Object) {
		return *(const ObjectID *)(bfmeThis + 0x2c);
	}

	return INVALID_ID;
}

//-------------------------------------------------------------------------------------------------
void AudioEventRTS::setDrawableID( DrawableID drawID )
{
	unsigned char *self = reinterpret_cast<unsigned char *>(this);
	Int ownerType = *reinterpret_cast<Int *>(self + 0x30);
	if (!(ownerType == OT_Drawable || ownerType == OT_INVALID)) {
		return;
	}

	*reinterpret_cast<DrawableID *>(self + 0x2C) = drawID;
	*reinterpret_cast<Int *>(self + 0x30) = OT_Drawable;
}

//-------------------------------------------------------------------------------------------------
DrawableID AudioEventRTS::getDrawableID( void )
{
	const unsigned char *self = reinterpret_cast<const unsigned char *>(this);
	if (*reinterpret_cast<const Int *>(self + 0x30) == OT_Drawable) {
		return *reinterpret_cast<const DrawableID *>(self + 0x2C);
	}

	return INVALID_DRAWABLE_ID;
}

//-------------------------------------------------------------------------------------------------
void AudioEventRTS::setTimeOfDay( TimeOfDay timeOfDay )
{
	m_timeOfDay = timeOfDay;
}

//-------------------------------------------------------------------------------------------------
TimeOfDay AudioEventRTS::getTimeOfDay( void ) const
{
	return m_timeOfDay;
}


//-------------------------------------------------------------------------------------------------
void AudioEventRTS::setHandleToKill( AudioHandle handleToKill )
{
	m_killThisHandle = handleToKill;
}

//-------------------------------------------------------------------------------------------------
AudioHandle AudioEventRTS::getHandleToKill( void ) const
{
	return m_killThisHandle;
}

//-------------------------------------------------------------------------------------------------
void AudioEventRTS::setShouldFade( Bool shouldFade )
{
	m_shouldFade = shouldFade;
}

//-------------------------------------------------------------------------------------------------
Bool AudioEventRTS::getShouldFade( void ) const
{
	return m_shouldFade;
}

//-------------------------------------------------------------------------------------------------
void AudioEventRTS::setIsLogicalAudio( Bool isLogicalAudio )
{
	m_isLogicalAudio = isLogicalAudio;
}

//-------------------------------------------------------------------------------------------------
Bool AudioEventRTS::getIsLogicalAudio( void ) const
{
	return m_isLogicalAudio;
}

//-------------------------------------------------------------------------------------------------
// Retail positional-audio predicate: AudioEventRTSClassification.cpp.

//-------------------------------------------------------------------------------------------------
Bool AudioEventRTS::isCurrentlyPlaying( void ) const
{
	if( TheAudio == NULL )
		return FALSE;

	typedef Bool (AudioManager::*IsCurrentlyPlayingProc)( AudioHandle );
	return (TheAudio->**(IsCurrentlyPlayingProc *)(*(char **)TheAudio + 0xB0))( m_playingHandle );
}

//-------------------------------------------------------------------------------------------------
AudioPriority AudioEventRTS::getAudioPriority( void ) const
{
	return m_priority;
}

//-------------------------------------------------------------------------------------------------
void AudioEventRTS::setAudioPriority( AudioPriority newPriority )
{
	m_priority = newPriority;

}


//-------------------------------------------------------------------------------------------------
// BFME getVolume is owned by AudioEventRTSGetPitchShiftThunk.cpp at
// RVA 0x000B4960. Its owner audibility checks and zero fallback differ from
// the unverified ZH getter previously emitted here.

//-------------------------------------------------------------------------------------------------
void AudioEventRTS::setVolume( Real vol )
{
	m_volume = vol;
}

//-------------------------------------------------------------------------------------------------
// ?getCurrentPosition@AudioEventRTS@@ present-unmatched
const Coord3D *AudioEventRTS::getCurrentPosition( void )
{
	if (m_ownerType == OT_Positional) 
	{
		return &m_positionOfAudio;
	} 
	else if (m_ownerType == OT_Object) 
	{
		Object *obj = TheGameLogic->findObjectByID(m_objectID);
		if (obj)
		{
			m_positionOfAudio.set( obj->getPosition() );
		}
		else
		{
			m_ownerType = OT_Dead;
		}
		return &m_positionOfAudio;
	} 
	else if (m_ownerType == OT_Drawable) 
	{
		Drawable *draw = TheGameClient->findDrawableByID(m_drawableID);
		if( draw )
		{
			m_positionOfAudio.set( draw->getPosition() );
		}
		else
		{
			m_ownerType = OT_Dead;
		}
		return &m_positionOfAudio;
	}
	else if( m_ownerType == OT_Dead )
	{
		return &m_positionOfAudio;
	}

	return NULL;
}

//-------------------------------------------------------------------------------------------------
// BFME generateFilenamePrefix is owned by
// AudioEventRTSGenerateFilenamePrefix.cpp at RVA 0x000B33F0. It prepends
// the localized language directory and handles BFME ambient-stream folders.

//-------------------------------------------------------------------------------------------------
// BFME generateFilenameExtension is owned by
// AudioEventRTSGenerateFilenameExtension.cpp at RVA 0x000B3630.

//-------------------------------------------------------------------------------------------------
// BFME adjustForLocalization is owned by AudioEventRTSAdjustForLocalization.cpp
// at RVA 0x000B3730. Retail keeps an existing path before trying localization.

//-------------------------------------------------------------------------------------------------
// BFME getPlayerIndex is owned by AudioEventRTSGetPlayerIndexThunk.cpp at
// RVA 0x000B4290. Preserve the original header helpers that the upstream
// getter used to emit: five 7-byte Drawable::getObject rows and the 4-byte
// Player::getPlayerIndex row at 0x002C7D30 still belong to this TU.
// Typed member pointers request emission without altering either helper.
namespace {
typedef Object *(Drawable::*Rva000C3DC0GetObjectPointer)();
Rva000C3DC0GetObjectPointer Rva000C3DC0GetObject = &Drawable::getObject;
typedef PlayerIndex (Player::*Rva002C7D30GetPlayerIndexPointer)() const;
Rva002C7D30GetPlayerIndexPointer Rva002C7D30GetPlayerIndex = &Player::getPlayerIndex;
}

//-------------------------------------------------------------------------------------------------
void AudioEventRTS::setPlayerIndex( Int playerNdx )
{
	m_playerIndex = playerNdx;
}

// The ledger rows this TU owns for vector<Object *> size/begin/operator[] were
// emitted through the ZH GameLogic.h inline findObjectByID body (m_objVector).
// The sweep GameLogic.h now declares that lookup out of line, as retail has it,
// so request the same member bodies directly.
template Object *&_STL::vector<Object *, _STL::allocator<Object *> >::operator[](size_t);
template Object **_STL::vector<Object *, _STL::allocator<Object *> >::begin();
template size_t _STL::vector<Object *, _STL::allocator<Object *> >::size() const;

// ?forceAudioEventGetNextPlayPortion@@YAPAXXZ absent-from-retail
// Emits the pick-any body above for the link.
void *forceAudioEventGetNextPlayPortion() { PortionToPlay (AudioEventRTS::*f)(void) const = &AudioEventRTS::getNextPlayPortion; return *(void **)&f; }

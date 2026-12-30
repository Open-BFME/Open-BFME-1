// cl: /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /DNDEBUG /MD /EHsc /DBFME_STLP_NODE_ALLOC /Iinputs/reference/shims/stlp_nodealloc /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/shims/campaignmanagerascii /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWLib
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

// FILE: CampaignManager.cpp /////////////////////////////////////////////////
//-----------------------------------------------------------------------------
//                                                                          
//                       Electronic Arts Pacific.                          
//                                                                          
//                       Confidential Information                           
//                Copyright (C) 2002 - All Rights Reserved                  
//                                                                          
//-----------------------------------------------------------------------------
//
//	created:	Jul 2002
//
//	Filename: 	CampaignManager.cpp
//
//	author:		Chris Huybregts
//	
//	purpose:	The flow of the campaigns are stored up in here!
//
//-----------------------------------------------------------------------------
///////////////////////////////////////////////////////////////////////////////

//-----------------------------------------------------------------------------
// SYSTEM INCLUDES ////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// USER INCLUDES //////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "../../../Include/Common/bfme_unpooled_delete.h"

// BFME de-pooled this glue: retail's per-class `operator delete(void*, MagicEnum)`
// is one 12-byte body (0x007EFFF0) that calls the CRT free IMPORT THUNK -- a
// `call rel32` into `jmp [__imp__free]` -- where ::operator delete (0x00881EB0)
// is a different function. <stdlib.h> declares free __declspec(dllimport) under
// /MD, which compiles to the `ff 15` indirect form instead, so the C-linkage
// redeclaration below is what names `_free` for the linker's thunk; it is
// namespaced so every other free() call in this TU keeps the indirect form
// retail also uses. Same TU-scoped override Team.cpp already carries.
namespace BfmePoolGlue { extern "C" void __cdecl free(void *); }
#undef MEMORY_POOL_GLUE_WITHOUT_GCMP
#define MEMORY_POOL_GLUE_WITHOUT_GCMP(ARGCLASS) \
protected: \
	virtual ~ARGCLASS(); \
public: \
	enum ARGCLASS##MagicEnum { ARGCLASS##_GLUE_NOT_IMPLEMENTED = 0 }; \
public: \
	inline void *operator new(size_t s, ARGCLASS##MagicEnum e DECLARE_LITERALSTRING_ARG2) \
	{ return MP_GLUE_ALLOCATE(ARGCLASS); } \
public: \
	inline void operator delete(void *p, ARGCLASS##MagicEnum e DECLARE_LITERALSTRING_ARG2) \
	{ BfmePoolGlue::free(p); } \
protected: \
	inline void *operator new(size_t s) { return ::operator new(s); } \
	inline void operator delete(void *p) { ::operator delete(p); } \
private: \
	virtual MemoryPool *getObjectMemoryPool() { return ARGCLASS::getClassMemoryPool(); } \
public:

#include "GameClient/CampaignManager.h"

#include "Common/INI.h"
#include "Common/Xfer.h"
#include "GameClient/ChallengeGenerals.h"//For TheChallengeGenerals, so I can save it too.
#include "GameClient/GameClient.h"
#include "GameNetwork/GameInfo.h" //For Challenge Info.  It and Skirmish info are in the wrong place it seems.

//-----------------------------------------------------------------------------
// DEFINES ////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------
CampaignManager *TheCampaignManager = NULL;


#ifdef _INTERNAL
// for occasional debugging...
//#pragma optimize("", off)
//#pragma MESSAGE("************************************** WARNING, optimization disabled for debugging purposes")
#endif


// 0x0110F590, retail's fields. The offsets are written out because the class here still has
// Zero Hour's layout.
const FieldParse CampaignManager::m_campaignFieldParseTable[] = {
	{ "Mission", CampaignManager::parseMissionPart, NULL, 0x0 },
	{ "FirstMission", INI::parseAsciiString, NULL, 0x8 },
	{ "CampaignNameLabel", INI::parseAsciiString, NULL, 0xc },
	{ "FinalVictoryMovie", INI::parseAsciiString, NULL, 0x14 },
	{ NULL, NULL, NULL, 0 }
};

//-----------------------------------------------------------------------------
// PUBLIC FUNCTIONS ///////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// ?parseCampaignDefinition@INI@@SAXPAV1@@Z body in
// game/masm_dumps/INI_parseCampaignDefinition_5BCF20.asm (0x005BCF20/172).
// Drift 0x005EE360 was a 7B vtable-store stub, not this function.

//-----------------------------------------------------------------------------
// ??0Campaign@@QAE@XZ: retail body 0x005BBF40 lives in game/GameEngine/Source/GameClient/System/CampaignConstructor.cpp; the Zero Hour body here was a second strong definition.

//-----------------------------------------------------------------------------
// ??1Campaign@@UAE@XZ: retail body 0x005BC020 lives in game/GameEngine/Source/GameClient/System/CampaignDestructor.cpp; the Zero Hour body here was a second strong definition.

// ?getFinalVictoryMovie@Campaign@@QAE?AVAsciiString@@XZ present-unmatched
AsciiString Campaign::getFinalVictoryMovie( void )
{
	return m_finalMovieName;
}

//-----------------------------------------------------------------------------
// ?newMission@Campaign@@QAEPAVMission@@VAsciiString@@@Z: retail body 0x005BC7C0 lives in game/GameEngine/Source/GameClient/System/Campaign_newMission.cpp; the Zero Hour body here was a second strong definition.
// The removed body was the only emitter of the inline rows below; keep them emitted.
// ?forceMissionPoolDelete@@YAPAXXZ absent-from-retail
void *forceMissionPoolDelete() { void (*f)(void *, Mission::MissionMagicEnum) = &Mission::operator delete; return *(void **)&f; }

//-----------------------------------------------------------------------------
// Retail Campaign::getMission and getNextMission are emitted by
// Campaign_getNextMission.cpp.

//-----------------------------------------------------------------------------
// ??0CampaignManager@@QAE@XZ: retail body 0x005BC400 lives in game/GameEngine/Source/GameClient/System/CampaignManagerConstructorAndVtable.cpp; the Zero Hour body here was a second strong definition.

//-----------------------------------------------------------------------------
// CampaignManager::init: retail body in CampaignManager_init.cpp.


//-----------------------------------------------------------------------------
Campaign *CampaignManager::getCurrentCampaign( void )
{
	return m_currentCampaign;
}

//-----------------------------------------------------------------------------
Mission *CampaignManager::getCurrentMission( void )
{
	return m_currentMission;
}

//-----------------------------------------------------------------------------
Mission *CampaignManager::gotoNextMission( void )
{
	if (!m_currentCampaign || !m_currentMission)
		return NULL;
	m_currentMission = m_currentCampaign->getNextMission(m_currentMission);
	return m_currentMission;
	
}

//-----------------------------------------------------------------------------
// ?setCampaignAndMission@CampaignManager@@QAEXVAsciiString@@0@Z present-unmatched
#if 0 // non-retail copy; retail 0x005BC9A0 is CampaignManager_setCampaignAndMissionThunk.cpp
void CampaignManager::setCampaignAndMission( AsciiString campaign, AsciiString mission )
{
	if(mission.StringBase<char>::isEmpty())
	{
		setCampaign(campaign);
		return;
	}
	CampaignListIt it;
	it = m_campaignList.begin();
	campaign.StringBase<char>::toLower();
	while	( it != m_campaignList.end())
	{
		Campaign *camp = *it;
		if(camp->m_name.compare(campaign) == 0)
		{
			m_currentCampaign = camp;
			m_currentMission = camp->getMission( mission );
			return;
		}
		++it;
	}
}	
#endif

//-----------------------------------------------------------------------------
void CampaignManager::setCampaign( AsciiString campaign )
{
	CampaignListIt it;
	it = m_campaignList.begin();
	campaign.StringBase<char>::toLower();
	while	( it != m_campaignList.end())
	{
		Campaign *camp = *it;
		if(camp->m_name.compare(campaign) == 0)
		{
			m_currentCampaign = camp;
			m_currentMission = camp->getNextMission( NULL );
			return;
		}
		++it;
	}
	// could not find the mission. we are resetting the missions to nothing.
	m_currentCampaign = NULL;
	m_currentMission = NULL;
	m_currentRankPoints = 0;
	m_difficulty = DIFFICULTY_NORMAL;
}

//-----------------------------------------------------------------------------
AsciiString CampaignManager::getCurrentMap( void )
{
	if(!m_currentMission)
		return AsciiString::TheEmptyString;
	
	return m_currentMission->m_mapName;
}

// ------------------------------------------------------------------------------------------------
/** Return the 0 based mission number */
// ------------------------------------------------------------------------------------------------
Int CampaignManager::getCurrentMissionNumber( void )
{
	Int number = INVALID_MISSION_NUMBER;

	if( m_currentCampaign )
	{
		Campaign::MissionListIt it;

		for( it = m_currentCampaign->m_missions.begin(); 
				 it != m_currentCampaign->m_missions.end(); 
				 ++it )
		{

			number++;
			if( *it == m_currentMission )
				return number;
		}
		
	}
	
	return number;

}

//-----------------------------------------------------------------------------
// ?parseMissionPart@CampaignManager@@SAXPAVINI@@PAX1PBX@Z body in
// game/masm_dumps/CampaignManager_parseMissionPart_5BCB20.asm (0x005BCB20/161).
// Drift 0x009A15B3 was int3 pad before unrelated InitFile/InitPath parse body.
// BFME Mission FieldParse omits GeneralName (retail table @ 0x110F778).
	

//-----------------------------------------------------------------------------
// ?newCampaign@CampaignManager@@QAEPAVCampaign@@VAsciiString@@@Z present-unmatched
Campaign *CampaignManager::newCampaign(AsciiString name)
{
	CampaignListIt it;
	it = m_campaignList.begin();
	name.StringBase<char>::toLower();
	while(it != m_campaignList.end())
	{
		Campaign *campaign = *it;
		if(campaign->m_name.compare(name) == 0)
		{
			m_campaignList.erase( it );
			deleteUnpooled( campaign );
			break;
		}
		else
			++it;
	}
	Campaign *newCampaign = newInstance(Campaign);
	newCampaign->m_name.StringBase<char>::set(name);
	m_campaignList.push_back(newCampaign);
	return newCampaign;
}

// ------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info
	* 1: Initial version 
	* 2: Added RankPoints Saving
	* 4: Need to have Challenge info in Mission saves as well as normal saves
*/
// ------------------------------------------------------------------------------------------------
// ?xfer@CampaignManager@@UAEXPAVXfer@@@Z: retail body 0x005BCDA0 lives in game/GameEngine/Source/GameClient/System/CampaignManager_xfer_Bfme.cpp; the Zero Hour body here was a second strong definition.
// The removed body was the only emitter of the inline rows below; keep them emitted.
// ?forceCampaignManagerChallengeTemplateNum@@YAPAXXZ absent-from-retail
void *forceCampaignManagerChallengeTemplateNum() { Int (ChallengeGenerals::*f)( void ) = &ChallengeGenerals::getCurrentPlayerTemplateNum; return *(void **)&f; }

// ?loadPostProcess@CampaignManager@@UAEXXZ present-unmatched
void CampaignManager::loadPostProcess( void )
{
	if(TheChallengeGenerals == NULL)
	{
		DEBUG_CRASH(("TheChallengeGenerals singleton does not exist. This loaded game will not have a working Continue button for GC mode."));
		return;
	}

	TheChallengeGenerals->setCurrentPlayerTemplateNum(m_xferChallengeGeneralsPlayerTemplateNum);
}

//-----------------------------------------------------------------------------
// PRIVATE FUNCTIONS //////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------



//-----------------------------------------------------------------------------

// Callers name these bodies from outside this file differently. A member wrapper would
// call the body and return, so the jump is written on the symbol itself.
extern "C" void __cdecl __identifier( "?getCurrentMap@CampaignManager@@QAE?AVAsciiString@@XZ" )();
// ?getCurrentMap@ScoreScreenRvaCampaignManagerView@@QAE?AVBFMERetailAsciiString@@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "?getCurrentMap@ScoreScreenRvaCampaignManagerView@@QAE?AVBFMERetailAsciiString@@XZ" )()
{
	__identifier( "?getCurrentMap@CampaignManager@@QAE?AVAsciiString@@XZ" )();
}
extern "C" void __cdecl __identifier( "?setCampaign@CampaignManager@@QAEXVAsciiString@@@Z" )();
// ?setCampaign@ScoreScreenRvaCampaignManagerView@@QAEXVBFMERetailAsciiString@@@Z absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "?setCampaign@ScoreScreenRvaCampaignManagerView@@QAEXVBFMERetailAsciiString@@@Z" )()
{
	__identifier( "?setCampaign@CampaignManager@@QAEXVAsciiString@@@Z" )();
}

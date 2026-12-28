// cl: /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /DNDEBUG /MD /EHsc /DBFME_STLP_NODE_ALLOC /Iinputs/reference/shims/stlp_nodealloc /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib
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

// FILE: Squad.cpp 
/*---------------------------------------------------------------------------*/
/* EA Pacific                                                                */
/* Confidential Information	                                                 */
/* Copyright (C) 2001 - All Rights Reserved                                  */
/* DO NOT DISTRIBUTE                                                         */
/*---------------------------------------------------------------------------*/
/* Project:    RTS3                                                          */
/* File name:  Squad.cpp                                                      */
/* Created:    John K. McDonald, Jr., 4/19/2002                               */
/* Desc:       // @todo                                                      */
/* Revision History:                                                         */
/*		4/19/2002 : Initial creation                                          */
/*---------------------------------------------------------------------------*/
// These copies are not the retail bodies; keep them off the retail names.
#define dlink_next_TeamMemberList dlink_next_TeamMemberList_LocalView
#define isOnSquad isOnSquad_LocalView
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine

#include "GameLogic/Squad.h"
#include <hash_map>

#include "Common/GameState.h"
#include "Common/Team.h"
#include "Common/Xfer.h"

#include "GameLogic/AI.h"
#include "GameLogic/GameLogic.h"
#include "GameLogic/Object.h"
// BFME's object table has its STLport bucket vector at GameLogic+0xb4.
typedef _STL::hash_map<unsigned int, Object *, _STL::hash<unsigned int>,
	_STL::equal_to<unsigned int> > BFMESquadObjectHash;

struct BFMESquadGameLogicHash
{
	char padding[0xb0];
	BFMESquadObjectHash objects;
};

static __forceinline Object *findSquadObject(ObjectID id)
{
	if (id == 0)
		return 0;
	BFMESquadObjectHash &hash = ((BFMESquadGameLogicHash *)TheGameLogic)->objects;
	BFMESquadObjectHash::iterator found = hash.find(id);
	return found == hash.end() ? 0 : (*found).second;
}



#ifdef _INTERNAL
// for occasional debugging...
//#pragma optimize("", off)
//#pragma MESSAGE("************************************** WARNING, optimization disabled for debugging purposes")
#endif

// addObject (0x0018B950) and addObjectID (0x0018B9A0) are in
// Rva0018B9A0AddObjectID.cpp: BFME's ID vector is at Squad+0x04 and this unit's
// Zero Hour header has it at +0x08.

// removeObject ///////////////////////////////////////////////////////////////////////////////////
// Retail 0x0018B620; ilt_oracle.py confirms the name. The view gives the BFME
// offset of the ID vector.
void Squad::removeObject(Object *objectToRemove)
{
	if (objectToRemove) {
		ObjectID objID;
		objID = objectToRemove->getID();
		// m_objectIDs starts at Squad+0x04 in BFME; this tree lands it at +0x08 --
		// one base vtable pointer fewer, the pattern ObjectTypes and
		// PlayerRelationMap also show. Object::m_id at +0x74 was already right.
		struct BFMESquad { char pad[0x04]; VecObjectID m_objectIDs; };
		BFMESquad *self = (BFMESquad *)this;
		VecObjectIDIt it = std::find(self->m_objectIDs.begin(), self->m_objectIDs.end(), objID);
		if (it != self->m_objectIDs.end()) {
			self->m_objectIDs.erase(it);
		}
	}
}

// clearSquad /////////////////////////////////////////////////////////////////////////////////////
// ?clearSquad@Squad@@QAEXXZ present-unmatched
void Squad::clearSquad() {
	m_objectIDs.clear();
	m_objectsCached.clear();
}

// getAllObjects //////////////////////////////////////////////////////////////////////////////////
const VecObjectPtr& Squad::getAllObjects(void)
{
	// BFME's Squad omits the Zero Hour vtable and begins m_objectIDs at +4,
	// followed by m_objectsCached at +0x10.
	struct BFMESquad {
		char pad[0x04];
		VecObjectID m_objectIDs;
		VecObjectPtr m_objectsCached;
	};
	BFMESquad *self = (BFMESquad *)this;
	self->m_objectsCached.clear();
	for (VecObjectIDIt it = self->m_objectIDs.begin(); it != self->m_objectIDs.end(); ) {
		Object *obj = findSquadObject(*it);
		if (obj) {
			self->m_objectsCached.push_back(obj);
			++it;
		} else {
			it = self->m_objectIDs.erase(it);
		}
	}
	return self->m_objectsCached;
}

// getLiveObjects /////////////////////////////////////////////////////////////////////////////////
// ?getLiveObjects@Squad@@QAEABV?$vector@PAVObject@@V?$allocator@PAVObject@@@_STL@@@_STL@@XZ present-unmatched
const VecObjectPtr& Squad::getLiveObjects(void) 
{
	// first get all the objects.
	// cheat, since we are a member function, and just use m_objectsCached
	getAllObjects();
	for (VecObjectPtrIt it = m_objectsCached.begin(); it != m_objectsCached.end(); ) {
		if (!(*it)->isSelectable()) {
			it = m_objectsCached.erase(it);		
		} else {
			++it;
		}
	}
	
	return m_objectsCached;
}

// getSizeOfGroup /////////////////////////////////////////////////////////////////////////////////
Int Squad::getSizeOfGroup(void) const
{
	return m_objectIDs.size();
}

// Retail's body is 0x0018B520 (Squad_isOnSquad.cpp), which reads the ID vector at
// Squad+0x04; see identity_evidence/001523d0-objectid-vector.md.
// ?isOnSquad_LocalView@Squad@@QBE_NPBVObject@@@Z present-unmatched
Bool Squad::isOnSquad(const Object *objToTest) const
{
	// @todo need a faster way to do this. Perhaps a more efficient data structure?
	ObjectID objID = objToTest->getID();
	for (VecObjectID::const_iterator cit = m_objectIDs.begin(); cit != m_objectIDs.end(); ++cit) {
		if (objID == (*cit)) {
			return true;
		}
	}

	return false;
}

/**
 * There should never be a TeamFromSqaud as Teams are entirely a construct to work with the AI. 
 * Since things can only be on one Team at a time, creating a Team from an arbitrary Squad will 
 * cause weird, difficult to reproduce bugs. Please don't do it.
 */

// squadFromTeam //////////////////////////////////////////////////////////////////////////////////
// ?squadFromTeam@Squad@@QAEXPBVTeam@@_N@Z present-unmatched
void Squad::squadFromTeam(const Team* fromTeam, Bool clearSquadFirst)
{
	if (!fromTeam) {
		return;
	}

	if (clearSquadFirst) {
		m_objectIDs.clear();
	}

	for (DLINK_ITERATOR<Object> iter = fromTeam->iterate_TeamMemberList(); !iter.done(); iter.advance()) {
		Object *obj = iter.cur();
		m_objectIDs.push_back(obj->getID());
	}
}

// squadFromAIGroup ///////////////////////////////////////////////////////////////////////////////
// ?squadFromAIGroup@Squad@@QAEXPBVAIGroup@@_N@Z present-unmatched
void Squad::squadFromAIGroup(const AIGroup* fromAIGroup, Bool clearSquadFirst)
{
	if (!fromAIGroup) {
		return;
	}

	if (clearSquadFirst) {
		m_objectIDs.clear();
	}

	m_objectIDs = fromAIGroup->getAllIDs();
}

// aiGroupFromSquad ///////////////////////////////////////////////////////////////////////////////
// ?aiGroupFromSquad@Squad@@QAEXPAVAIGroup@@@Z present-unmatched
void Squad::aiGroupFromSquad(AIGroup* aiGroupToFill)
{
	if (!aiGroupToFill) {
		return;
	}
	
	// cheat, since we are a member function, and just use m_objectsCached
	getLiveObjects();
	for (VecObjectPtr::iterator it = m_objectsCached.begin(); it != m_objectsCached.end(); ++it) {
		aiGroupToFill->add((*it));
	}
}

// ------------------------------------------------------------------------------------------------
/** CRC */
// ------------------------------------------------------------------------------------------------
// ?crc@Squad@@MAEXPAVXfer@@@Z present-unmatched
void Squad::crc( Xfer *xfer )
{

}  // end crc

// ------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
// ------------------------------------------------------------------------------------------------
// ?xfer@Squad@@MAEXPAVXfer@@@Z: retail body is in Squad_xfer.cpp

// ------------------------------------------------------------------------------------------------
/** Load post process */
// ------------------------------------------------------------------------------------------------
void Squad::loadPostProcess( void )
{

}  // end loadPostProcess

// Retail bodies of the names above, matched under another name.

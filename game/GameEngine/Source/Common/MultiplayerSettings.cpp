// cl: /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /DNDEBUG /MD /EHsc /DBFME_STLP_NODE_ALLOC /Iinputs/reference/shims/subsystem_nine_slots /Iinputs/reference/shims/stlp_nodealloc /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib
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

// FILE: MultiplayerSettings.cpp ///////////////////////////////////////////////////////////////////////////
// The MultiplayerSettings object
// Author: Matthew D. Campbell, January 2002
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "subsystem_nine_slots.h"	// Ahead of the headers that would supply the six-slot base
#include "../../Include/Common/bfme_money.h"	// Ahead of PreRTS.h, which brings in the reference Money
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine

#define DEFINE_TERRAIN_LOD_NAMES
#define DEFINE_TIME_OF_DAY_NAMES

#include "Common/MultiplayerSettings.h"
#include "Common/INI.h"
#include "GameNetwork/GameInfo.h" // for PLAYERTEMPLATE_*

// PUBLIC DATA ////////////////////////////////////////////////////////////////////////////////////
MultiplayerSettings *TheMultiplayerSettings = NULL;				///< The MultiplayerSettings singleton

///////////////////////////////////////////////////////////////////////////////////////////////////
// PRIVATE DATA ///////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////
const FieldParse MultiplayerColorDefinition::m_colorFieldParseTable[] = 
{

	{ "TooltipName",	INI::parseAsciiString,	NULL,	offsetof( MultiplayerColorDefinition, m_tooltipName ) },
	{ "RGBColor",			INI::parseRGBColor,			NULL,	offsetof( MultiplayerColorDefinition, m_rgbValue ) },
	{ "RGBNightColor",			INI::parseRGBColor,		NULL,	offsetof( MultiplayerColorDefinition, m_rgbValueNight ) },
	{ NULL,					NULL,						NULL,						0 }  // keep this last

};

// 0x0107F718, retail's fields. The offsets are written out because the class here still has
// Zero Hour's layout.
const FieldParse MultiplayerSettings::m_multiplayerSettingsFieldParseTable[] = {
	{ "InitialCreditsVeryLow", INI::parseInt, NULL, 0x1c },
	{ "InitialCreditsLow", INI::parseInt, NULL, 0x20 },
	{ "InitialCreditsMedium", INI::parseInt, NULL, 0x24 },
	{ "InitialCreditsHigh", INI::parseInt, NULL, 0x28 },
	{ "InitialCreditsVeryHigh", INI::parseInt, NULL, 0x2c },
	{ "StartCountdownTimer", INI::parseInt, NULL, 0x10 },
	{ "MaxBeaconsPerPlayer", INI::parseInt, NULL, 0x14 },
	{ "UseShroud", INI::parseBool, NULL, 0x18 },
	{ "ShowRandomPlayerTemplate", INI::parseBool, NULL, 0x19 },
	{ "ShowRandomStartPos", INI::parseBool, NULL, 0x1a },
	{ "ShowRandomColor", INI::parseBool, NULL, 0x1b },
	{ NULL, NULL, NULL, 0 }
};

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
// byte-exact reconstruction: game/GameEngine/Source/Common/INI/INIMultiplayer.cpp
// ??0MultiplayerSettings@@ present-unmatched
MultiplayerSettings::MultiplayerSettings()
{
	m_maxBeaconsPerPlayer = 3;
	//

	m_startCountdownTimerSeconds = 0;
	m_numColors = 0;
	m_isShroudInMultiplayer = TRUE;
	m_showRandomPlayerTemplate = TRUE;
	m_showRandomStartPos = TRUE;
	m_showRandomColor = TRUE;
	
	m_observerColor;
	m_randomColor;

  m_gotDefaultStartingMoney = false;
}  // end MultiplayerSettings

// ??0MultiplayerColorDefinition@@ present-unmatched
MultiplayerColorDefinition::MultiplayerColorDefinition()
{
	m_tooltipName.clear();
	m_rgbValue.setFromInt(0xFFFFFFFF);
	m_rgbValueNight=m_rgbValue;
	m_color = 0xFFFFFFFF;
	m_colorNight = m_color;
}

MultiplayerColorDefinition * MultiplayerSettings::getColor(Int which)
{
	if (which == PLAYERTEMPLATE_RANDOM)
	{
		return reinterpret_cast<MultiplayerColorDefinition *>(reinterpret_cast<unsigned char *>(this) + 0x64);
	}
	else if (which == PLAYERTEMPLATE_OBSERVER)
	{
		return reinterpret_cast<MultiplayerColorDefinition *>(reinterpret_cast<unsigned char *>(this) + 0x40);
	}
	else if (which < 0)
	{
		return NULL;
	}
	else
	{
		unsigned char *retailLayout = reinterpret_cast<unsigned char *>(this);
		Int *numColors = reinterpret_cast<Int *>(retailLayout + 0x3c);
		if (*numColors == 0)
			*numColors = *reinterpret_cast<Int *>(retailLayout + 0x34);
		if (which < *numColors)
			return &(*reinterpret_cast<MultiplayerColorList *>(retailLayout + 0x30))[which];
	}

	return NULL;
}

// byte-exact reconstruction: game/GameEngine/Source/Common/MultiplayerSettings_findMultiplayerColorDefinitionByName.cpp
// ?findMultiplayerColorDefinitionByName@MultiplayerSettings@@ present-unmatched
// The retail-matched implementation lives in its dedicated translation unit.


// ?newMultiplayerColorDefinition@MultiplayerSettings@@QAEPAVMultiplayerColorDefinition@@VAsciiString@@@Z: retail body 0x0008F2B0 lives in game/GameEngine/Source/Common/INI/INIMultiplayer.cpp; the Zero Hour body here was a second strong definition.

// ?addStartingMoneyChoice@MultiplayerSettings@@ present-unmatched
void MultiplayerSettings::addStartingMoneyChoice( const Money & money, Bool isDefault )
{
  m_startingMoneyList.push_back( money );
  if ( isDefault )
  {
    DEBUG_ASSERTCRASH( !m_gotDefaultStartingMoney, ("Cannot have more than one default MultiplayerStartingMoneyChoice") );
    m_defaultStartingMoney = money;
    m_gotDefaultStartingMoney = true;
  }
}

// Keep the RGB accessor COMDAT emitters required by existing rows; the
// tooltip copy accesses its member directly to avoid a second getter body.
MultiplayerColorDefinition * MultiplayerColorDefinition::operator =(const MultiplayerColorDefinition& other)
{
	m_tooltipName = other.m_tooltipName;
	m_rgbValue = other.getRGBValue();
	m_color = other.getColor();
	m_rgbValueNight = other.getRGBNightValue();
	m_colorNight = other.m_colorNight;

	return this;
}


void MultiplayerColorDefinition::setColor( RGBColor rgb )
{
	m_color = rgb.getAsInt() | 0xFF << 24;
}

void MultiplayerColorDefinition::setNightColor( RGBColor rgb )
{
	m_colorNight = rgb.getAsInt() | 0xFF << 24;
}

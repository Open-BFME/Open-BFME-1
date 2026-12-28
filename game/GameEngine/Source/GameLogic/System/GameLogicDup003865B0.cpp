// cl: /D_STLP_USE_STATIC_LIB /Iinputs/reference/shims/stringbaseascii /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/multiplayer /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /Igame/Libraries/Source/WWVegas/WWLib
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

// The "always add in an observer player" block of GameLogic::startNewGame.
// BFME1 outlines it into its own __cdecl body at retail 0x003865B0 (655 bytes)
// and calls it from startNewGame; the Zero Hour twin keeps the same statements
// inline. The helper's observable name is not recovered -- it is file-scope, has
// no vtable slot, and its only xref is the one call in startNewGame -- so the
// body is parked under its address as ?dup_003865b0@@YAXXZ.

#include "PreRTS.h"	// This must go first in EVERY cpp file in the GameEngine

#include "Common/MultiplayerSettings.h"
#include "Common/PlayerTemplate.h"
#include "Common/WellKnownKeys.h"
#include "GameLogic/GameLogic.h"
#include "GameLogic/SidesList.h"
// Retail records this key non-const (?TheKey_multiplayerIsLocal@@3VStaticNameKey@@A
// at 0x012A7978); the Zero Hour header declares it const (@@B). Spell the recorded
// name exactly; the address is identical so the emitted bytes match.
extern "C" StaticNameKey __identifier("?TheKey_multiplayerIsLocal@@3VStaticNameKey@@A");

// Retail inlines ~AsciiString at every scope exit and calls
// StringBase<char>::releaseBuffer (0x00887940) directly, never the
// 0x0005EE90 jmp body the out-of-line declaration would bind to.
inline AsciiString::~AsciiString() { ((StringBase<char> *)this)->releaseBuffer(); }
// Likewise the wide text goes straight to StringBase<unsigned short>'s constructor
// (0x00888DE0), not to the UnicodeString one at 0x00065410.
inline UnicodeString::UnicodeString(const WideChar *s) { ((StringBase<unsigned short> *)this)->StringBase<unsigned short>::StringBase(s); }

// The addSide call goes through the ILT thunk at 0x0001CA12 in retail
// (body 0x0019A780), and that body is not the one the ledger currently
// places ?addSide@SidesList@@QAEXPBVDict@@@Z at, so the call site names that
// body by its own ledger name rather than the SidesList member.
extern "C" void __identifier("?bfmeAddCMC@BfmeThingCMC@@QAEHPAX@Z")() throw(...);

struct BfmeSidesListObserverShim
{
	void rva0001CA12(const Dict *d)
	{
		union { void (*entry)(); void (BfmeSidesListObserverShim::*method)(const Dict *); } fn;
		fn.entry = &__identifier("?bfmeAddCMC@BfmeThingCMC@@QAEHPAX@Z");
		(this->*fn.method)(d);
	}
};

// The ledger already owns the 331-byte body retail reaches at 0x0019BA40
// (through the 0x00045DC7 thunk) under the address-derived name
// ?append@Rva0019BE80TeamRec@@QAEHPBVDict@@@Z, and that is what this call
// site targets. The Zero Hour spelling of the same statement is
// TheSidesList->m_teamrec.addTeam(&d); retail's +0x258 receiver adjustment
// by 0x630 is the &m_teamrec subobject of SidesList, so the call is made
// through the owner the ledger already uses. The competing
// ?addTeam@TeamsInfoRec@@QAEXPBVDict@@@Z pin sits on 0x0000D828, which the
// image shows to be an AsciiString releaseBuffer thunk (0x0000D828 jumps to
// 0x0005EE90 -> 0x00C87940), and one symbol can only carry one address, so
// this site takes the body the ledger actually matched rather than a pin.
struct Rva0019BE80TeamRec
{
	int append(const Dict *d);
};

// MultiplayerSettings.h declares MultiplayerColorDefinition::getNightColor as
// an inline accessor, so calling it here emits this TU's own COMDAT copy of
// ?getNightColor@MultiplayerColorDefinition@@QBEHXZ, which collides at link with
// retail's only copy of that body (the 4-byte accessor at 0x0008DE80, owned by
// game/GameEngine/Source/Common/MultiplayerColorDefinitionGetNightColor.cpp).
// Retail inlines the load here, so read m_colorNight at the same +0x20 through a
// TU-local view: same bytes, no colliding symbol.
struct Rva008DE80ColorNight
{
	unsigned char m_beforeColorNight[0x20];
	Color m_colorNight;
	Color getNightColor(void) const { return m_colorNight; }
};



void dup_003865b0( void )
{
	// Always add in an observer Player
	Dict d;
	d.setAsciiString(TheKey_playerName, "ReplayObserver");
	d.setBool(TheKey_playerIsHuman, TRUE);
	{
		UnicodeString observerDisplayName(L"Observer");
		d.setUnicodeString(TheKey_playerDisplayName, observerDisplayName);
	}
	const PlayerTemplate* pt;
	pt = ThePlayerTemplateStore->findPlayerTemplate( TheNameKeyGenerator->nameToKey("FactionObserver") );
	if (pt)
	{
		d.setAsciiString(TheKey_playerFaction, KEYNAME(pt->getNameKey()));
	}
	d.setAsciiString(TheKey_playerAllies, AsciiString::TheEmptyString);
	d.setAsciiString(TheKey_playerEnemies, AsciiString::TheEmptyString);
	d.setInt(TheKey_playerColor, TheMultiplayerSettings->getColor(0)->getColor());
	d.setInt(TheKey_playerNightColor,
		((const Rva008DE80ColorNight *)TheMultiplayerSettings->getColor(0))->getNightColor());
	d.setInt(TheKey_multiplayerStartIndex, 0);
	d.setBool(__identifier("?TheKey_multiplayerIsLocal@@3VStaticNameKey@@A"), FALSE);

	((BfmeSidesListObserverShim *)TheSidesList)->rva0001CA12(&d);
	d.clear();
	d.setAsciiString(TheKey_teamName, "teamReplayObserver");
	d.setAsciiString(TheKey_teamOwner, "ReplayObserver");
	d.setBool(TheKey_teamIsSingleton, true);
	// Retail 0x003865B0 +0x258 adjusts the receiver by 0x630, which is
	// &TheSidesList->m_teamrec, and calls the 0x00045DC7 thunk there.
	((Rva0019BE80TeamRec *)((char *)TheSidesList + 0x630))->append(&d);
	TheSidesList->validateSides();
}

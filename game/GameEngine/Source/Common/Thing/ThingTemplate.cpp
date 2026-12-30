// cl: /DNDEBUG /DWIN32 /MD /EHsc /Iinputs/reference/shims/iniexception /Iinputs/reference/shims/asciistring8outofline /Iinputs/reference/shims/ini_bfme /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS
// stlport
#pragma comment(linker, "/alternatename:?canPossiblyHaveAnyWeapon@ThingTemplate@@QBE_NXZ=?bfmeAny@Gen_0013E340@@QAEEXZ")
// These copies are not the retail bodies; keep them off the retail names.
#define canPossiblyHaveAnyWeapon canPossiblyHaveAnyWeapon_LocalView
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

// FILE: ThingTemplate.cpp ////////////////////////////////////////////////////////////////////////
// Created: Colin Day, April 2001
// Desc:    Thing templates
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
// Zero Hour's Geometry.h lacks the BFME members matched in
// game/Libraries/Source/geometry/Geometry.cpp (0x0087DC20, 0x0087DC30, 0x0087E8D0);
// declare them in the class through its five-argument constructor.
#define GeometryInfo(a, b, c, d, e) float boxMajorRadius() const; float boxMinorRadius() const; bool usePluralShadowName() const; GeometryInfo(a, b, c, d, e)
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Geometry.h"
#undef GeometryInfo

#define DEFINE_POWER_NAMES								// for PowerNames[]
#define DEFINE_SHADOW_NAMES								// for TheShadowNames[]
#define DEFINE_GEOMETRY_NAMES							// for GeometryNames[]
#define DEFINE_BUILD_COMPLETION_NAMES			// for BuildCompletionNames[]
#define DEFINE_EDITOR_SORTING_NAMES				// for EditorSortingNames[]
#define DEFINE_RADAR_PRIORITY_NAMES				// for RadarPriorityNames[]
#define DEFINE_BUILDABLE_STATUS_NAMES			// for BuildableStatusNames[]

#include "Common/DamageFX.h"
#include "Common/GameAudio.h"
#include "Common/GameCommon.h"
#include "Common/GlobalData.h"
#include "Common/INI.h"
#include "Common/INIException.h"
#include "Common/MessageStream.h"
#include "Common/Module.h"
#include "Common/ModuleFactory.h"
#include "Common/Player.h"
#include "Common/PlayerList.h"
#include "Common/ProductionPrerequisite.h"
#include "Common/Radar.h"
#include "Common/RandomValue.h"
#include "Common/Science.h"
#include "Common/ThingTemplate.h"
#include "Common/ThingFactory.h"
#include "Common/ThingSort.h"
#include "Common/BitFlagsIO.h"

#include "GameClient/Drawable.h"
#include "GameClient/FXList.h"
#include "GameClient/GameText.h"
#include "GameClient/Image.h"
#include "GameClient/Shadow.h"

#include "GameLogic/Armor.h"
#include "GameLogic/Module/AIUpdate.h"
#include "GameLogic/Module/SpecialPowerModule.h"
#include "GameLogic/Object.h"
#include "GameLogic/Powers.h"
#include "GameLogic/Weapon.h"

// Retail takes the nodes of the two best-match maps from the node allocator;
// the other containers of this file keep operator new.
namespace _STL
{
#define NODE_ALLOC_TREE(SET, FLAGS) \
	template <> inline _Rb_tree_node<pair<const FLAGS, const SET*> >* \
	allocator<_Rb_tree_node<pair<const FLAGS, const SET*> > >::allocate(size_type n, const void*) \
	{ return n != 0 ? (pointer)_Node_alloc::allocate(n * sizeof(value_type)) : 0; } \
	template <> inline void \
	allocator<_Rb_tree_node<pair<const FLAGS, const SET*> > >::deallocate(pointer p, size_type n) \
	{ if (p != 0) _Node_alloc::deallocate((void*)p, n * sizeof(value_type)); }
NODE_ALLOC_TREE(WeaponTemplateSet, WeaponSetFlags)
NODE_ALLOC_TREE(ArmorTemplateSet, ArmorSetFlags)
#undef NODE_ALLOC_TREE
}

#include "Common/UnitTimings.h" //Contains the DO_UNIT_TIMINGS define jba.	

// The retail body at 0x002E7AA0, as WeaponTemplateSetVectorInsertOverflowBody.cpp has it: node
// allocator and no exception cleanup. push_back has to see a body, otherwise it stores the
// unused tag byte, and the stock template would put a different copy on the retail name.
// Retail copies the element as 21 plain words.
struct WeaponTemplateSetWords { Int m_words[21]; };
static __forceinline WeaponTemplateSetWords *copyWeaponTemplateSetWords(
	WeaponTemplateSetWords *first, WeaponTemplateSetWords *last, WeaponTemplateSetWords *result )
{
	if( first != last )
	{
		do
		{
			new ( result ) WeaponTemplateSetWords( *first );
			++first;
			++result;
		}
		while( first != last );
	}
	return result;
}
static __forceinline WeaponTemplateSetWords *fillWeaponTemplateSetWords(
	WeaponTemplateSetWords *result, unsigned int count, const WeaponTemplateSetWords &value )
{
	for( ; count > 0; --count )
	{
		new ( result ) WeaponTemplateSetWords( value );
		++result;
	}
	return result;
}
template <> inline __declspec(noinline) void std::vector<WeaponTemplateSet>::_M_insert_overflow(
	WeaponTemplateSet *position, const WeaponTemplateSet &value, const _STL::__false_type &,
	size_type fillLength, bool atEnd )
{
	unsigned int oldSize = (unsigned int)( _M_finish - _M_start );
	const unsigned int &growth = oldSize < fillLength ? fillLength : oldSize;
	unsigned int length = growth + oldSize;

	WeaponTemplateSetWords *newStart;
	if( length )
		newStart = (WeaponTemplateSetWords *)_STL::__node_alloc<true, 0>::allocate( length * sizeof( WeaponTemplateSet ) );
	else
		newStart = 0;

	WeaponTemplateSetWords *newFinish = copyWeaponTemplateSetWords(
		(WeaponTemplateSetWords *)_M_start, (WeaponTemplateSetWords *)position, newStart );
	if( fillLength == 1 )
	{
		new ( newFinish ) WeaponTemplateSetWords( (const WeaponTemplateSetWords &)value );
		++newFinish;
	}
	else
		newFinish = fillWeaponTemplateSetWords( newFinish, fillLength, (const WeaponTemplateSetWords &)value );
	if( !atEnd )
		newFinish = (WeaponTemplateSetWords *)_STL::__uninitialized_copy( position, _M_finish,
			(WeaponTemplateSet *)newFinish, reinterpret_cast<const _STL::__false_type &>( atEnd ) );
	if( _M_start )
		_STL::__node_alloc<true, 0>::deallocate( _M_start,
			(unsigned int)( _M_end_of_storage._M_data - _M_start ) * sizeof( WeaponTemplateSet ) );
	_M_finish = (WeaponTemplateSet *)newFinish;
	_M_start = (WeaponTemplateSet *)newStart;
	_M_end_of_storage._M_data = (WeaponTemplateSet *)( newStart + length );
}
namespace _STL
{
template void vector<WeaponTemplateSet, allocator<WeaponTemplateSet> >::_M_set( WeaponTemplateSet *, WeaponTemplateSet *, WeaponTemplateSet * );
template WeaponTemplateSet *__uninitialized_copy( WeaponTemplateSet *, WeaponTemplateSet *, WeaponTemplateSet *, const __false_type & );
template WeaponTemplateSet *__uninitialized_fill_n( WeaponTemplateSet *, size_t, const WeaponTemplateSet &, const __false_type & );
}

// vector<ArmorTemplateSet>::_M_insert_overflow is retail 0x00144170, a body
// without an EH frame (ArmorTemplateSetVectorInsertOverflowBody.cpp).  The
// push_back in parseArmorTemplateSet would instantiate it under /EHsc as a
// different COMDAT copy (link_census RetailTruth: "wrong") that the link keeps
// ahead of retail's, so this TU only declares it.
template <>
void std::vector<ArmorTemplateSet, std::allocator<ArmorTemplateSet> >::_M_insert_overflow(
	ArmorTemplateSet *, const ArmorTemplateSet &, const std::__false_type &, size_type, bool );

#ifdef _INTERNAL
// for occasional debugging...
//#pragma optimize("", off)
//#pragma MESSAGE("************************************** WARNING, optimization disabled for debugging purposes")
#endif

// Retail compares through StringBase<char>::compare (0x0005FEB0); the header's
// inline AsciiString::compare would put a non-retail copy first in the link.
class BfmeThingTemplateCopyString;

template <typename T> class StringBase
{
	friend class BfmeThingTemplateCopyString;

	private:
	StringBase(const StringBase<T> &other);
	~StringBase() { releaseBuffer(); }
private:
	void releaseBuffer();

	public:
	int compare(const StringBase<T> &other) const;
	void set(const StringBase<T> &other);

	void *m_data;
};

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
const Int USE_EXP_VALUE_FOR_SKILL_VALUE = -999;


///////////////////////////////////////////////////////////////////////////////////////////////////
// PRIVATE DATA ///////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

AudioEventRTS ThingTemplate::s_audioEventNoSound;

// Retail parsePerUnitSounds clears the AudioEventRTS map through a scalar
// destructor ILT (0x00026F35 -> 0x000B31F0).  This TU's reference AudioEventRTS
// is 0x64 bytes, but BFME's map value is 0x70 bytes: MiscAudioConstructor's
// repeated embedded values are vptr + 0x6c.  Keep the real PerUnitSoundMap for
// insertion; this TU-local, layout-only view is used solely for the retail
// clear shape, following the proven BfmePlayerAudioEvent/MiscAudio pattern.
// The UAE spelling resolves through the pre-existing 77B pin at 0x000CFA40;
// the virtual declaration itself is not evidence that it emits that body.
class BfmePerUnitSoundAudioEvent
{
public:
	~BfmePerUnitSoundAudioEvent();

private:
	void *m_vptr;
	UnsignedByte m_body[0x70 - sizeof(void *)];
};

typedef std::map<AsciiString, BfmePerUnitSoundAudioEvent> BfmePerUnitSoundMap;

/* 
	NOTE NOTE NOTE -- s_objectFieldParseTable and s_objectReskinFieldParseTable must be updated in tandem!

	"s_objectReskinFieldParseTable" is intended to be used for parsing the "ObjectReskin" keyword, and 
	should only allow you to specify things that affect the appearance of a template. 
	
	The idea is that some units are functionally the same, but different visually; rather than replicate
	all the settings, you can specify it as "this one is like that one, but looks different".

	Thus, currently, the only things in the reskin table are:
		
		-- DrawModules
		-- DrawModuleData
		-- Geometry
	
	So: if you add/remove/modify any settings that deal with visual appearance, you *may* want to 
	add 'em to the reskin table... but do so VERY CAUTIOUSLY and with careful deliberation (and
	after checking around for other opinions).

*/

// NOTE NOTE NOTE -- s_objectFieldParseTable and s_objectReskinFieldParseTable must be updated in tandem -- see comment above
// BFME entries, offsets and callback routes are verified in identity_evidence/010910a0-ThingTemplateFieldParse.md.
extern "C" void __identifier("?Rva000BDAF0IndexVectorParse@@YAXPAVINI@@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?bfmeMakeCF@@YAXPAX0@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseGeometryName@GeometryInfo@@SAXPAVINI@@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?rva00880180@GeometryInfo@@SAXPAVINI@@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseAdditionalGeometry@GeometryInfo@@SAXPAVINI@@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseGeometryOther@GeometryInfo@@SAXPAVINI@@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parse@EvaParseMessageFromIniShim@@SAXPAVINI@@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseAddModule@ThingTemplate@@KAXPAVINI@@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseAndTranslateLabel@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseAngleReal@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseArmorTemplateSet@ThingTemplate@@KAXPAVINI@@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseAsciiStringVector@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseBitString16@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseByte@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseByteSizedIndexList@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseColorInt@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseCoord3D@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseDurationUnsignedInt@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseFrictionPerSec@@YAXPAVINI@@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseFromINI@?$BitFlags@$0HE@@@SAXPAVINI@@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseGeometryActive@GeometryInfo@@SAXPAVINI@@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseGeometryHeight@GeometryInfo@@SAXPAVINI@@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseGeometryIsSmall@GeometryInfo@@SAXPAVINI@@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseGeometryMajorRadius@GeometryInfo@@SAXPAVINI@@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseGeometryMinorRadius@GeometryInfo@@SAXPAVINI@@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseGeometryOffset@GeometryInfo@@SAXPAVINI@@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseGeometryRotationAnchorOffset@GeometryInfo@@SAXPAVINI@@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseGeometryType@GeometryInfo@@SAXPAVINI@@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseInheritableModule@ThingTemplate@@KAXPAVINI@@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseInt@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseModuleName@ThingTemplate@@KAXPAVINI@@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parsePerUnitFX@ThingTemplate@@KAXPAVINI@@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parsePerUnitSounds@ThingTemplate@@KAXPAVINI@@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parsePercentToReal@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parsePrerequisites@ThingTemplate@@KAXPAVINI@@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseRemoveModule@ThingTemplate@@KAXPAVINI@@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseReplaceModule@ThingTemplate@@KAXPAVINI@@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseUnsignedByte@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseUnsignedInt@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseUnsignedShort@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseWeaponTemplate@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseWeaponTemplateSet@ThingTemplate@@KAXPAVINI@@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern const char *const ThingTemplateBrowserNames012AC410[];
extern const char *const ThingClassNames012AC510[];
const char *const ThingClassNames012AC510[] =
{
	"UNSPECIFIED",
	"HORDE_UNIT",
	"CHARACTER_UNIT",
	"CAVALRY_UNIT",
	"MEDIUM_MONSTER",
	"LARGE_MONSTER",
	"PROP",
	"CIV_BUILDING",
	"WALL_PIECE",
	"FACTION_BUILDING",
	"LANDMARK_BUILDING",
	"GROUND_COVER",
	"BUSH",
	"TREE",
	"MACHINE",
	"BUFF",
	0
};
extern const char *const ThingTemplateDeadCollideSizeNames012AC4FC[];

extern "C" const char *__identifier("?RadarPriorityNames@@3PAPBDA")[];
extern "C" const char *__identifier("?BuildableStatusNames@@3PAPBDA")[];
extern "C" const char *__identifier("?BuildCompletionNames@@3PAPBDA")[];
extern "C" const char *__identifier("?EditorSortingNames@@3PAPBDA")[];
extern "C" const char *const __identifier("?ThingTemplateBrowserNames012AC410@@3QBQBDB")[];
extern "C" const char *const __identifier("?ThingClassNames012AC510@@3QBQBDB")[];
extern "C" const char *const __identifier("?ThingTemplateDeadCollideSizeNames012AC4FC@@3QBQBDB")[];
extern "C" const char *__identifier("?TheShadowNames@@3PAPBDA")[];

const FieldParse ThingTemplate::s_objectFieldParseTable[] =
{
	{ "Hotkey", __identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x1C },
	{ "ReviveText", __identifier("?parseAndTranslateLabel@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x14 },
	{ "RecruitText", __identifier("?parseAndTranslateLabel@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x18 },
	{ "DisplayName", __identifier("?parseAndTranslateLabel@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0xC },
	{ "Description", __identifier("?parseAndTranslateLabel@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x10 },
	{ "RadarPriority", __identifier("?parseByteSizedIndexList@INI@@SAXPAV1@PAX1PBX@Z"), __identifier("?RadarPriorityNames@@3PAPBDA"), 0x490 },
	{ "TransportSlotCount", __identifier("?parseUnsignedByte@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x491 },
	{ "FenceWidth", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x398 },
	{ "FenceXOffset", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x39C },
	{ "RemoveTerrainRadius", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x3A0 },
	{ "IsBridge", __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x485 },
	{ "ArmorSet", __identifier("?parseArmorTemplateSet@ThingTemplate@@KAXPAVINI@@PAX1PBX@Z"), 0, 0x0 },
	{ "WeaponSet", __identifier("?parseWeaponTemplateSet@ThingTemplate@@KAXPAVINI@@PAX1PBX@Z"), 0, 0x0 },
	{ "LocomotorSet", __identifier("?bfmeMakeCF@@YAXPAX0@Z"), 0, 0x0 },
	{ "VisionRange", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x3A4 },
	{ "ShroudClearingRange", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x3A8 },
	{ "EmotionRange", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x3AC },
	{ "PlacementViewAngle", __identifier("?parseAngleReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x3B0 },
	{ "FactoryExitWidth", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x3B4 },
	{ "FactoryExtraBibWidth", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x3B8 },
	{ "IsTrainable", __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x487 },
	{ "Side", __identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x28 },
	{ "EditorName", __identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x24 },
	{ "Prerequisites", __identifier("?parsePrerequisites@ThingTemplate@@KAXPAVINI@@PAX1PBX@Z"), 0, 0x0 },
	{ "Buildable", __identifier("?parseByteSizedIndexList@INI@@SAXPAV1@PAX1PBX@Z"), __identifier("?BuildableStatusNames@@3PAPBDA"), 0x492 },
	{ "BuildCost", __identifier("?parseUnsignedShort@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x47A },
	{ "BountyValue", __identifier("?parseInt@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x448 },
	{ "BuildTime", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x3BC },
	{ "BuildFadeInOnCreateList", __identifier("?parseAsciiStringVector@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x2E8 },
	{ "BuildFadeInOnCreateTime", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x2F4 },
	{ "RefundValue", __identifier("?parseUnsignedShort@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x47C },
	{ "BuildCompletion", __identifier("?parseByteSizedIndexList@INI@@SAXPAV1@PAX1PBX@Z"), __identifier("?BuildCompletionNames@@3PAPBDA"), 0x493 },
	{ "EnergyProduction", __identifier("?parseInt@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x418 },
	{ "EnergyBonus", __identifier("?parseInt@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x41C },
	{ "IsForbidden", __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x488 },
	{ "IsPrerequisite", __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x484 },
	{ "IsGrabbable", __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x48B },
	{ "IsHarvestable", __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x48C },
	{ "DisplayColor", __identifier("?parseColorInt@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x420 },
	{ "EditorSorting", __identifier("?parseByteSizedIndexList@INI@@SAXPAV1@PAX1PBX@Z"), __identifier("?EditorSortingNames@@3PAPBDA"), 0x494 },
	{ "Browser", __identifier("?Rva000BDAF0IndexVectorParse@@YAXPAVINI@@PAX1PBX@Z"), __identifier("?ThingTemplateBrowserNames012AC410@@3QBQBDB"), 0x358 },
	{ "ThingClass", __identifier("?parseByteSizedIndexList@INI@@SAXPAV1@PAX1PBX@Z"), __identifier("?ThingClassNames012AC510@@3QBQBDB"), 0x496 },
	{ "DeadCollideSize", __identifier("?parseByteSizedIndexList@INI@@SAXPAV1@PAX1PBX@Z"), __identifier("?ThingTemplateDeadCollideSizeNames012AC4FC@@3QBQBDB"), 0x495 },
	{ "KindOf", __identifier("?parseFromINI@?$BitFlags@$0HE@@@SAXPAVINI@@PAX1PBX@Z"), 0, 0xC8 },
	{ "CommandSet", __identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x2C },
	{ "BuildVariations", __identifier("?parseAsciiStringVector@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x2D0 },
	{ "EquivalentTo", __identifier("?parseAsciiStringVector@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x2DC },
	{ "Behavior", __identifier("?parseModuleName@ThingTemplate@@KAXPAVINI@@PAX1PBX@Z"), 0, 0x294 },
	{ "Body", __identifier("?parseModuleName@ThingTemplate@@KAXPAVINI@@PAX1PBX@Z"), reinterpret_cast<const void *>(0x3E7), 0x294 },
	{ "Draw", __identifier("?parseModuleName@ThingTemplate@@KAXPAVINI@@PAX1PBX@Z"), reinterpret_cast<const void *>(0x1), 0x2A0 },
	{ "ClientUpdate", __identifier("?parseModuleName@ThingTemplate@@KAXPAVINI@@PAX1PBX@Z"), reinterpret_cast<const void *>(0x2), 0x2AC },
	{ "ClientBehavior", __identifier("?parseModuleName@ThingTemplate@@KAXPAVINI@@PAX1PBX@Z"), reinterpret_cast<const void *>(0x3), 0x2B8 },
	{ "SelectPortrait", __identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x30 },
	{ "ButtonImage", __identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x34 },
	{ "UpgradeCameo1", __identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x38 },
	{ "UpgradeCameo2", __identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x3C },
	{ "UpgradeCameo3", __identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x40 },
	{ "UpgradeCameo4", __identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x44 },
	{ "UpgradeCameo5", __identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x48 },
	{ "VoicePriority", __identifier("?parseInt@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x430 },
	{ "GroupVoiceThreshold", __identifier("?parseInt@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x434 },
	{ "VoiceAmbushTimeout", __identifier("?parseDurationUnsignedInt@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x438 },
	{ "VoiceAmbushBlockingRadius", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x400 },
	{ "EvaEventDieOwner", __identifier("?parse@EvaParseMessageFromIniShim@@SAXPAVINI@@PAX1PBX@Z"), 0, 0x44C },
	{ "EvaEventDieAlly", __identifier("?parse@EvaParseMessageFromIniShim@@SAXPAVINI@@PAX1PBX@Z"), 0, 0x450 },
	{ "EvaEventDieEnemy", __identifier("?parse@EvaParseMessageFromIniShim@@SAXPAVINI@@PAX1PBX@Z"), 0, 0x454 },
	{ "EvaEventDamagedOwner", __identifier("?parse@EvaParseMessageFromIniShim@@SAXPAVINI@@PAX1PBX@Z"), 0, 0x458 },
	{ "EvaEnemyUnitSightedEvent", __identifier("?parse@EvaParseMessageFromIniShim@@SAXPAVINI@@PAX1PBX@Z"), 0, 0x45C },
	{ "UnitSpecificSounds", __identifier("?parsePerUnitSounds@ThingTemplate@@KAXPAVINI@@PAX1PBX@Z"), 0, 0x328 },
	{ "UnitSpecificFX", __identifier("?parsePerUnitFX@ThingTemplate@@KAXPAVINI@@PAX1PBX@Z"), 0, 0x334 },
	{ "Scale", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x3C0 },
	{ "Geometry", __identifier("?parseGeometryType@GeometryInfo@@SAXPAVINI@@PAX1PBX@Z"), 0, 0x60 },
	{ "AdditionalGeometry", __identifier("?parseAdditionalGeometry@GeometryInfo@@SAXPAVINI@@PAX1PBX@Z"), 0, 0x60 },
	{ "GeometryMajorRadius", __identifier("?parseGeometryMajorRadius@GeometryInfo@@SAXPAVINI@@PAX1PBX@Z"), 0, 0x60 },
	{ "GeometryMinorRadius", __identifier("?parseGeometryMinorRadius@GeometryInfo@@SAXPAVINI@@PAX1PBX@Z"), 0, 0x60 },
	{ "GeometryRotationAnchorOffset", __identifier("?parseGeometryRotationAnchorOffset@GeometryInfo@@SAXPAVINI@@PAX1PBX@Z"), 0, 0x60 },
	{ "HealthBoxScale", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x410 },
	{ "HealthBoxHeightOffset", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x414 },
	{ "GeometryOffset", __identifier("?parseGeometryOffset@GeometryInfo@@SAXPAVINI@@PAX1PBX@Z"), 0, 0x60 },
	{ "GeometryIsSmall", __identifier("?parseGeometryIsSmall@GeometryInfo@@SAXPAVINI@@PAX1PBX@Z"), 0, 0x60 },
	{ "GeometryOther", __identifier("?parseGeometryOther@GeometryInfo@@SAXPAVINI@@PAX1PBX@Z"), 0, 0xBC },
	{ "GeometryHeight", __identifier("?parseGeometryHeight@GeometryInfo@@SAXPAVINI@@PAX1PBX@Z"), 0, 0x60 },
	{ "GeometryContactPoint", __identifier("?rva00880180@GeometryInfo@@SAXPAVINI@@PAX1PBX@Z"), 0, 0x60 },
	{ "GeometryName", __identifier("?parseGeometryName@GeometryInfo@@SAXPAVINI@@PAX1PBX@Z"), 0, 0x60 },
	{ "GeometryActive", __identifier("?parseGeometryActive@GeometryInfo@@SAXPAVINI@@PAX1PBX@Z"), 0, 0x60 },
	{ "AttackContactPoint", __identifier("?rva00880180@GeometryInfo@@SAXPAVINI@@PAX1PBX@Z"), 0, 0x60 },
	{ "SwoopContactPoint", __identifier("?rva00880180@GeometryInfo@@SAXPAVINI@@PAX1PBX@Z"), 0, 0x60 },
	{ "Shadow", __identifier("?parseBitString16@INI@@SAXPAV1@PAX1PBX@Z"), __identifier("?TheShadowNames@@3PAPBDA"), 0x482 },
	{ "ShadowSizeX", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x3C8 },
	{ "ShadowSizeY", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x3CC },
	{ "ShadowOffsetX", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x3D0 },
	{ "ShadowOffsetY", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x3D4 },
	{ "ShadowSunAngle", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x3E0 },
	{ "ShadowTexture", __identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x4C },
	{ "ShadowOpacityStart", __identifier("?parseUnsignedInt@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x460 },
	{ "ShadowOpacityFadeInTime", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x3D8 },
	{ "ShadowOpacityPeak", __identifier("?parseUnsignedInt@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x464 },
	{ "ShadowOpacityFadeOutTime", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x3DC },
	{ "ShadowOpacityEnd", __identifier("?parseUnsignedInt@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x468 },
	{ "ShadowMaxHeight", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x3E4 },
	{ "ShadowOverrideLODVisibility", __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x48D },
	{ "ShadowUseHouseColor", __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x48E },
	{ "ShadowIsRotatingWithObject", __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x48F },
	{ "OcclusionDelay", __identifier("?parseDurationUnsignedInt@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x424 },
	{ "AddModule", __identifier("?parseAddModule@ThingTemplate@@KAXPAVINI@@PAX1PBX@Z"), 0, 0x0 },
	{ "RemoveModule", __identifier("?parseRemoveModule@ThingTemplate@@KAXPAVINI@@PAX1PBX@Z"), 0, 0x0 },
	{ "ReplaceModule", __identifier("?parseReplaceModule@ThingTemplate@@KAXPAVINI@@PAX1PBX@Z"), 0, 0x0 },
	{ "InheritableModule", __identifier("?parseInheritableModule@ThingTemplate@@KAXPAVINI@@PAX1PBX@Z"), 0, 0x0 },
	{ "LiveCameraOffset", __identifier("?parseCoord3D@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x4B8 },
	{ "LiveCameraPitch", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x4C4 },
	{ "FormationWidth", __identifier("?parseInt@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x440 },
	{ "FormationDepth", __identifier("?parseInt@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x43C },
	{ "InstanceScaleFuzziness", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x3C4 },
	{ "StructureRubbleHeight", __identifier("?parseUnsignedByte@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x497 },
	{ "ThreatValue", __identifier("?parseUnsignedShort@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x47E },
	{ "ThreatRadius", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x40C },
	{ "MaxSimultaneousOfType", __identifier("?parseUnsignedShort@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x480 },
	{ "CrusherLevel", __identifier("?parseByte@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x499 },
	{ "CrushableLevel", __identifier("?parseByte@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x49A },
	{ "MountedCrusherLevel", __identifier("?parseByte@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x49B },
	{ "MountedCrushableLevel", __identifier("?parseByte@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x49C },
	{ "CrushKnockback", __identifier("?parseFrictionPerSec@@YAXPAVINI@@PAX1PBX@Z"), 0, 0x3F4 },
	{ "CrushZFactor", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x3F8 },
	{ "UseCrushAttack", __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x49D },
	{ "CrushWeapon", __identifier("?parseWeaponTemplate@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x4A0 },
	{ "CrushRevengeWeapon", __identifier("?parseWeaponTemplate@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x4A4 },
	{ "MinCrushVelocityPercent", __identifier("?parsePercentToReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x3EC },
	{ "CrushDecelerationPercent", __identifier("?parsePercentToReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x3F0 },
	{ "RamPower", __identifier("?parseFrictionPerSec@@YAXPAVINI@@PAX1PBX@Z"), 0, 0x4A8 },
	{ "RamZMult", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x4AC },
	{ "ImmuneToShockwave", __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x4B0 },
	{ "CrushAllies", __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x4B1 },
	{ "CommandPoints", __identifier("?parseInt@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x4B4 },
	{ "VoiceAttackChargeTimeout", __identifier("?parseDurationUnsignedInt@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x428 },
	{ "MaxDistanceForEngaged", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x3E8 },
	{ "EngagedStateTimeout", __identifier("?parseDurationUnsignedInt@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x42C },
	{ "ThreatLevel", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x3FC },
	{ "ForceLuaRegistration", __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x4C8 },
	{ "ShowHealthInSelectionDecal", __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x4C9 },
	{ "KeepSelectableWhenDead", __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x4CA },
	{ "IsAutoBuilt", __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x4CB },
	{ "CanPathThroughGates", __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x4CC },
	{ "ShouldClearShotsOnIdle", __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x4CD },
	{ "SlopeLimitIndex", __identifier("?parseUnsignedInt@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x444 },
	{ "GeometryFrontAngle", __identifier("?parseAngleReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x404 },
	{ "PathfindDiameter", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x408 },
	{ "SupplyOverride", __identifier("?parseInt@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x46C },
	{ "DisplayMeleeDamage", __identifier("?parseInt@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x470 },
	{ "DisplayRangedDamage", __identifier("?parseInt@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x474 },
	{ "HeroSortOrder", __identifier("?parseInt@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x4D0 },
	{ "ExperienceScalarTable", __identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x58 },
	{ 0, 0, 0, 0 }
};
// NOTE NOTE NOTE -- s_objectFieldParseTable and s_objectReskinFieldParseTable must be updated in tandem -- see comment above

// NOTE NOTE NOTE -- s_objectFieldParseTable and s_objectReskinFieldParseTable must be updated in tandem -- see comment above
const FieldParse ThingTemplate::s_objectReskinFieldParseTable[] = 
{
	{ "Draw",									ThingTemplate::parseModuleName,		(const void*)MODULETYPE_DRAW, offsetof(ThingTemplate, m_drawModuleInfo) },

	{ "Geometry",							GeometryInfo::parseGeometryType,				NULL,  offsetof( ThingTemplate, m_geometryInfo ) },
	{ "GeometryMajorRadius",	GeometryInfo::parseGeometryMajorRadius,	NULL,		offsetof( ThingTemplate, m_geometryInfo ) },
	{ "GeometryMinorRadius",	GeometryInfo::parseGeometryMinorRadius,	NULL,		offsetof( ThingTemplate, m_geometryInfo ) },
	{ "GeometryHeight",				GeometryInfo::parseGeometryHeight,			NULL,		offsetof( ThingTemplate, m_geometryInfo ) },
	{ "GeometryIsSmall",			GeometryInfo::parseGeometryIsSmall,			NULL,		offsetof( ThingTemplate, m_geometryInfo ) },
	{ "FenceWidth",						INI::parseReal,													NULL,		offsetof( ThingTemplate, m_fenceWidth ) },
	{ "FenceXOffset",					INI::parseReal,													NULL,		offsetof( ThingTemplate, m_fenceXOffset ) },

  // Needed to avoid some cheats with the scud storm rebuild hole
  { "MaxSimultaneousOfType",	ThingTemplate::parseMaxSimultaneous,		NULL, offsetof(ThingTemplate, m_maxSimultaneousOfType ) }, 
  { "MaxSimultaneousLinkKey",	NameKeyGenerator::parseStringAsNameKeyType,		NULL, offsetof(ThingTemplate, m_maxSimultaneousLinkKey ) }, 

	{ 0, 0, 0, 0 }  // keep this last

};
// NOTE NOTE NOTE -- s_objectFieldParseTable and s_objectReskinFieldParseTable must be updated in tandem -- see comment above

// ------------------------------------------------------------------------------------------------
/** See if the tag string is present in any of the module info entries here */
// ------------------------------------------------------------------------------------------------
// ?getNuggetWithTag@ModuleInfo@@QBEPBUNugget@1@ABVAsciiString@@@Z present-unmatched
const ModuleInfo::Nugget *ModuleInfo::getNuggetWithTag( const AsciiString& tag ) const
{

	std::vector< Nugget >::const_iterator it;
	for( it = m_info.begin(); it != m_info.end(); ++it )
		if( (*it).m_moduleTag == tag )
			return &(*it);

	// no match
	return NULL;

}  // end isTagPresent

// ------------------------------------------------------------------------------------------------
/** Add this module info to the thing template */
// ------------------------------------------------------------------------------------------------
struct Entry
{
	AsciiString first;
	AsciiString m_moduleTag;
	const ModuleData *second;
	Int interfaceMask;
	Bool copiedFromDefault;
	Bool inheritable;
};

struct Rva0013E5D0Nugget
{
	AsciiString first;
	AsciiString m_moduleTag;
	const ModuleData *second;
	Int interfaceMask;
	Bool copiedFromDefault;
	Bool inheritable;

	Rva0013E5D0Nugget(const AsciiString &n, const AsciiString &moduleTag,
		const ModuleData *d, Int i, Bool inh)
		: first(n), m_moduleTag(moduleTag), second(d), interfaceMask(i),
		  copiedFromDefault(false), inheritable(inh)
	{
	}
};

struct BfmeModuleInfoLayout
{
	std::vector<Rva0013E5D0Nugget> m_info;
};

class Container
{
public:
	Entry *find(const AsciiString &name) const;
};

class ThingTemplateAccess : public ThingTemplate
{
public:
	using ThingTemplate::removeModuleInfo;
};

void ModuleInfo::addModuleInfo(ThingTemplate *thingTemplate, 
																	 const AsciiString& name,
															 const AsciiString& moduleTag, 
															 const ModuleData* data, 
															 Int interfaceMask, 
															 Bool inheritable,
                               Bool overrideableByLikeKind)
{
	const UnsignedByte overrideable = reinterpret_cast<const UnsignedByte &>(overrideableByLikeKind);
	Entry *nugget = reinterpret_cast<Container *>((char *)thingTemplate + 0x294)->find(moduleTag);
	if (nugget != NULL)
	{
		if (overrideable)
		{
			{
				AsciiString clearedModuleName;
            static_cast<ThingTemplateAccess *>(thingTemplate)->removeModuleInfo(moduleTag, clearedModuleName);
			}
		}
		else
		{
			throw INIException(3,
				"addModuleInfo - ERROR defining module '%s' on thing template '%s'. The module '%s' has the tag '%s' which must be unique among all modules for this object, but the tag '%s' is also already on behavior module '%s' within this object.\n\nPlease make unique tag names within an object definition.",
				name.str(), reinterpret_cast<const AsciiString *>((const char *)thingTemplate + 0x20)->str(), name.str(),
				moduleTag.str(), moduleTag.str(), nugget->first.str());
		}
	}

	nugget = reinterpret_cast<Container *>((char *)thingTemplate + 0x2a0)->find(moduleTag);
	if (nugget != NULL)
	{
		if (!overrideable || ((const StringBase<char> &)nugget->first).compare((const StringBase<char> &)name) != 0)
		{
			throw INIException(3,
				"addModuleInfo - ERROR defining module '%s' on thing template '%s'. The module '%s' has the tag '%s' which must be unique among all modules for this object, but the tag '%s' is also already on draw module '%s' within this object.\n\nPlease make unique tag names within an object definition.",
				name.str(), reinterpret_cast<const AsciiString *>((const char *)thingTemplate + 0x20)->str(), name.str(),
				moduleTag.str(), moduleTag.str(), nugget->first.str());
		}
		{
			AsciiString clearedModuleName;
        static_cast<ThingTemplateAccess *>(thingTemplate)->removeModuleInfo(moduleTag, clearedModuleName);
		}
	}

	nugget = reinterpret_cast<Container *>((char *)thingTemplate + 0x2ac)->find(moduleTag);
	if (nugget != NULL)
	{
		if (overrideable)
		{
			{
				AsciiString clearedModuleName;
            static_cast<ThingTemplateAccess *>(thingTemplate)->removeModuleInfo(moduleTag, clearedModuleName);
			}
		}
		else
		{
			throw INIException(3,
				"addModuleInfo - ERROR defining module '%s' on thing template '%s'. The module '%s' has the tag '%s' which must be unique among all modules for this object, but the tag '%s' is also already on update module '%s' within this object.\n\nPlease make unique tag names within an object definition.",
				name.str(), reinterpret_cast<const AsciiString *>((const char *)thingTemplate + 0x20)->str(), name.str(),
				moduleTag.str(), moduleTag.str(), nugget->first.str());
		}
	}

	nugget = reinterpret_cast<Container *>((char *)thingTemplate + 0x2b8)->find(moduleTag);
	if (nugget != NULL)
	{
		if (overrideable)
		{
			{
				AsciiString clearedModuleName;
            static_cast<ThingTemplateAccess *>(thingTemplate)->removeModuleInfo(moduleTag, clearedModuleName);
			}
		}
		else
		{
			throw INIException(3,
				"addModuleInfo - ERROR defining module '%s' on thing template '%s'. The module '%s' has the tag '%s' which must be unique among all modules for this object, but the tag '%s' is also already on client behavior module '%s' within this object.\n\nPlease make unique tag names within an object definition.",
				name.str(), reinterpret_cast<const AsciiString *>((const char *)thingTemplate + 0x20)->str(), name.str(),
				moduleTag.str(), moduleTag.str(), nugget->first.str());
		}
	}

	reinterpret_cast<BfmeModuleInfoLayout *>(this)->m_info.push_back(
		Rva0013E5D0Nugget(name, moduleTag, data, interfaceMask, inheritable));
	if (0)
		m_info.push_back(Nugget(name, moduleTag, data, interfaceMask,
			inheritable, overrideableByLikeKind));

}

//-------------------------------------------------------------------------------------------------





//-------------------------------------------------------------------------------------------------
// ?clearCopiedFromDefaultEntries@ModuleInfo@@ present-unmatched
Bool ModuleInfo::clearCopiedFromDefaultEntries(Int interfaceMask, const AsciiString &newName, const ThingTemplate *fullTemplate ) 
{ 
  static KindOfMaskType ImmuneToGPSScramblerMask;
  KindOfMaskType &m = ImmuneToGPSScramblerMask;
  m.set(KINDOF_AIRCRAFT);// NO PLANES or helicopters
  m.set(KINDOF_SHRUBBERY);// NO trees or bushes
  m.set(KINDOF_OPTIMIZED_TREE);
  m.set(KINDOF_STRUCTURE);// NO buildings
  m.set(KINDOF_DRAWABLE_ONLY);
  m.set(KINDOF_MOB_NEXUS);
  m.set(KINDOF_IGNORED_IN_GUI);
  m.set(KINDOF_CLEARED_BY_BUILD);
  m.set(KINDOF_DEFENSIVE_WALL);
  m.set(KINDOF_BALLISTIC_MISSILE);
  m.set(KINDOF_SUPPLY_SOURCE);
  m.set(KINDOF_BOAT);
  m.set(KINDOF_INERT);
  m.set(KINDOF_BRIDGE);
  m.set(KINDOF_LANDMARK_BRIDGE);
  m.set(KINDOF_BRIDGE_TOWER);
  Bool disallowed =  fullTemplate->isAnyKindOf( ImmuneToGPSScramblerMask );

  static KindOfMaskType CandidateForGPSScramblerMask;
  CandidateForGPSScramblerMask.set(KINDOF_SCORE);
  CandidateForGPSScramblerMask.set(KINDOF_VEHICLE);
  CandidateForGPSScramblerMask.set(KINDOF_INFANTRY);
  CandidateForGPSScramblerMask.set(KINDOF_PORTABLE_STRUCTURE);
  Bool candidate =  fullTemplate->isAnyKindOf( CandidateForGPSScramblerMask );

  Bool ret = false;

	std::vector<Nugget>::iterator it = m_info.begin();
	while( it != m_info.end() )
	{
		if( (it->interfaceMask & interfaceMask) != 0 && it->copiedFromDefault )
		{
      if ( it->inheritable )
			{
				if( it->m_moduleTag.compare("ModuleTag_DefaultAutoHealBehavior") == 0  && !fullTemplate->isTrainable() )
				{
					// Don't inherit this module if it is entirely useless to us.
          it = m_info.erase( it );
			    ret = true;
				}
				else
				{
					++it;//skip to the next nugget, 'cause we inherit this one
				}
			}
      else if ( it->overrideableByLikeKind)
      {
        
        AsciiString oldName = it->first;
        if ( oldName == newName  //we will dump this instance, since the INI author requested a specific one of the same class
             || disallowed  // or, we just do not Add these special overrideables to these kinds of templates, so just dump it
             || candidate == FALSE )
        {
          it = m_info.erase( it );
			    ret = true;
        }
        else
			    ++it;//no match, preserve the default instnace of this Module for now
      }
      else // just dump this instance of this Module, since one of the same interface mask has been added by caller
      {
        it = m_info.erase( it );
			  ret = true;
      }
    }
    else
			++it;
	}
	return ret;
}








//-------------------------------------------------------------------------------------------------
// ?parseModuleName@ThingTemplate@@KAXPAVINI@@PAX1PBX@Z
// Body in game/masm_dumps/_sa__parseModuleName_ThingTemplate__KAXPAVINI__PAX1PBX_1458A0.asm (exact 772B retail @ 0x001458A0).
//-------------------------------------------------------------------------------------------------
// ?parseIntList@ThingTemplate@@KAXPAVINI@@PAX1PBX@Z present-unmatched
void ThingTemplate::parseIntList(INI* ini, void *instance, void* store, const void* userData)
{
	Int numberEntries = (Int)userData;
	Int *intList = (Int*)store;

	for( Int intIndex = 0; intIndex < numberEntries; intIndex ++ )
	{
		const char *token = ini->getNextToken();
		intList[intIndex] = ini->scanInt(token);
	}
}

//-------------------------------------------------------------------------------------------------
static void parsePrerequisiteUnit( INI* ini, void *instance, void * /*store*/, const void* /*userData*/ )
{
	std::vector<ProductionPrerequisite>* v = (std::vector<ProductionPrerequisite>*)instance;

	ProductionPrerequisite prereq;
	Bool orUnitWithPrevious = FALSE;
	for (const char *token = ini->getNextToken(); token != NULL; token = ini->getNextTokenOrNull())
	{
		prereq.addUnitPrereq( AsciiString( token ), orUnitWithPrevious );
		orUnitWithPrevious = TRUE;
	}

	v->push_back(prereq);
}

//-------------------------------------------------------------------------------------------------
static void parsePrerequisiteScience( INI* ini, void *instance, void * /*store*/, const void* /*userData*/ )
{
	std::vector<ProductionPrerequisite>* v = (std::vector<ProductionPrerequisite>*)instance;

	ProductionPrerequisite prereq;
	prereq.addSciencePrereq(INI::scanScience(ini->getNextToken()));

	v->push_back(prereq);
}

//-------------------------------------------------------------------------------------------------
// byte-exact reconstruction: game/GameEngine/Source/Common/ThingTemplate_parsePrerequisites_Thunk.cpp
// ?parsePrerequisites@ThingTemplate@@KAXPAVINI@@PAX1PBX@Z: retail body 0x001485B0 lives in game/GameEngine/Source/Common/Thing/ThingTemplate_parsePrerequisites_Thunk.cpp; the Zero Hour body here was a second strong definition.
// The removed body was the only emitter of the ProductionPrerequisite rows; keep them emitted.
// ?forceThingTemplatePrerequisites@@YAXAAV?$vector@VProductionPrerequisite@@V?$allocator@VProductionPrerequisite@@@_STL@@@_STL@@PAPAX@Z absent-from-retail
void forceThingTemplatePrerequisites(std::vector<ProductionPrerequisite> &v, void **out) { v.clear(); out[0] = (void *)parsePrerequisiteUnit; out[1] = (void *)parsePrerequisiteScience; }

//-------------------------------------------------------------------------------------------Static
static void parseArbitraryFXIntoMap( INI* ini, void *instance, void* /* store */, const void* userData )
{
	PerUnitFXMap* mapFX = (PerUnitFXMap*)instance;
	const char* name = (const char*)userData;
	const char* token = ini->getNextToken();
	const FXList* fxl = TheFXListStore->findFXList(token);	// could be null!
	DEBUG_ASSERTCRASH(fxl != NULL || stricmp(token, "None") == 0, ("FXList %s not found!\n",token));
	mapFX->insert(std::make_pair(AsciiString(name), fxl));	
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void ThingTemplate::parsePerUnitFX( INI* ini, void *instance, void *store, const void *userData )
{
	PerUnitFXMap* fxmap = (PerUnitFXMap*)store;

	fxmap->clear();

	static const FieldParse myFieldParse[] = 
	{
		{ 0, parseArbitraryFXIntoMap, NULL, 0 },
		{ 0, 0, 0, 0 }
	};

	ini->initFromINI(fxmap, myFieldParse);
}

//-------------------------------------------------------------------------------------------Static
static void parseArbitrarySoundsIntoMap( INI* ini, void *instance, void* /* store */, const void* userData )
{
	PerUnitSoundMap *mapSounds = (PerUnitSoundMap*) instance;
	const char* name = (const char*)userData;
	const char* token = ini->getNextToken();
	
	AudioEventRTS a;
	if (token)
		a.setEventName(token);
	mapSounds->insert(std::make_pair(AsciiString(name), a));	
}

//-------------------------------------------------------------------------------------------------
/** Parse Additional per unit sounds such as TankTurretMove and TankTurretMoveLoop. */
//-------------------------------------------------------------------------------------------------
void ThingTemplate::parsePerUnitSounds( INI* ini, void *instance, void *store, const void *userData )
{
	PerUnitSoundMap *mapSounds = (PerUnitSoundMap*)store;
	((BfmePerUnitSoundMap *)store)->clear();

	static const FieldParse myFieldParse[] = 
	{
		{ 0, parseArbitrarySoundsIntoMap, NULL, 0 },
		{ 0, 0, 0, 0 }
	};

	ini->initFromINI(mapSounds, myFieldParse);
}

//-------------------------------------------------------------------------------------------------
/** Parse modules to add to the existing set of modules. */
//-------------------------------------------------------------------------------------------------
// byte-exact reconstruction: game/GameEngine/Source/Common/ThingTemplate_parseAddModule_Thunk.cpp

//-------------------------------------------------------------------------------------------------
/** Parse modules to remove from the existing set of modules. */
//-------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------
/** Replace the existing tagged modules with the new modules. */
//-------------------------------------------------------------------------------------------------
// byte-exact reconstruction: game/GameEngine/Source/Common/ThingTemplate_parseReplaceModule_Thunk.cpp

//-------------------------------------------------------------------------------------------------
/** mark the module(s) as being "Inheritable". */
//-------------------------------------------------------------------------------------------------


//-------------------------------------------------------------------------------------------------
/** mark the module(s) as being "VverrideableByLikeKind". default module will be replaced by any of the exact same class */
//-------------------------------------------------------------------------------------------------
// ?OverrideableByLikeKind@ThingTemplate@@KAXPAVINI@@PAX1PBX@Z present-unmatched
void ThingTemplate::OverrideableByLikeKind(INI *ini, void *instance, void *store, const void *userData)
{
	ThingTemplate* self = (ThingTemplate*)instance;	

	ModuleParseMode oldMode = (ModuleParseMode)self->m_moduleParsingMode;
	if (oldMode != MODULEPARSE_NORMAL)
		throw INI_INVALID_DATA;

	self->m_moduleParsingMode = MODULEPARSE_OVERRIDEABLE_BY_LIKE_KIND;

	ini->initFromINI(self, self->getFieldParse());

	self->m_moduleParsingMode = oldMode;
}






//-------------------------------------------------------------------------------------------------
/** Remove the module whose tag matches moduleToRemove. */
//-------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------
/// @todo srj -- move this to another file
void ArmorTemplateSet::parseArmorTemplateSet( INI* ini )
{
	static const FieldParse myFieldParse[] = 
	{
		{ "Conditions", ArmorSetFlags::parseFromINI, NULL, offsetof( ArmorTemplateSet, m_types ) },
		{ "Armor", INI::parseArmorTemplate,	NULL, offsetof( ArmorTemplateSet, m_template ) },
		{ "DamageFX",	INI::parseDamageFX,	NULL, offsetof( ArmorTemplateSet, m_fx ) },
		{ 0, 0, 0, 0 }
	};

	ini->initFromINI(this, myFieldParse);
}

//-------------------------------------------------------------------------------------------------
// ?parseArmorTemplateSet@ThingTemplate@@KAXPAVINI@@PAX1PBX@Z: retail body 0x00146020 lives in game/GameEngine/Source/Common/Thing/ThingTemplate_parseArmorTemplateSet_Thunk.cpp; the Zero Hour body here was a second strong definition.
// The removed body was the only emitter of the inline rows below; keep them emitted.
// ?forceThingTemplateArmorTemplateSetVectorClear@@YAPAXXZ absent-from-retail
void *forceThingTemplateArmorTemplateSetVectorClear() { void (ArmorTemplateSetVector::*f)() = &ArmorTemplateSetVector::clear; return *(void **)&f; }
// ?forceThingTemplateArmorTemplateSetCtor@@YAXAAV?$vector@VArmorTemplateSet@@V?$allocator@VArmorTemplateSet@@@_STL@@@_STL@@@Z absent-from-retail
void forceThingTemplateArmorTemplateSetCtor(ArmorTemplateSetVector &v) { ArmorTemplateSet s; v.push_back(s); }

//-------------------------------------------------------------------------------------------------
// The removed body was the only emitter of the WeaponTemplateSet vector rows; keep them emitted.
// The element comes in by reference: building one here emitted the Zero Hour
// ??0WeaponTemplateSet@@QAE@XZ beside retail's 0x00141E70.
// ?forceThingTemplateWeaponTemplateSetVector@@YAXAAV?$vector@VWeaponTemplateSet@@V?$allocator@VWeaponTemplateSet@@@_STL@@@_STL@@ABVWeaponTemplateSet@@@Z absent-from-retail
void forceThingTemplateWeaponTemplateSetVector(WeaponTemplateSetVector &v, const WeaponTemplateSet &s) { v.clear(); v.push_back(s); }
// ?parseWeaponTemplateSet@ThingTemplate@@KAXPAVINI@@PAX1PBX@Z: retail body 0x00146130 lives in game/GameEngine/Source/Common/Thing/ThingTemplate_parseWeaponTemplateSet_Thunk.cpp; the Zero Hour body here was a second strong definition.

//-------------------------------------------------------------------------------------------------
// Parse the "maxSimultaneousOfType" keyword
// ?parseMaxSimultaneous@ThingTemplate@@KAXPAVINI@@PAX1PBX@Z present-unmatched
void ThingTemplate::parseMaxSimultaneous(INI *ini, void *instance, void *store, const void *userData)
{
  // Most of the time, this is an UnsignedShort, but sometimes this is the keyword
  // "DeterminedBySuperweaponRestriction"
  const char DETERMINED_BY_SUPERWEAPON_KEYWORD[] = "DeterminedBySuperweaponRestriction";

  ThingTemplate *myTemplate = (ThingTemplate *)instance;
  DEBUG_ASSERTCRASH ( &myTemplate->m_maxSimultaneousOfType == store, ("Bad store passed to parseMaxSimultaneous" ) );

  const char * token = ini->getNextToken();
  if ( stricmp( token, DETERMINED_BY_SUPERWEAPON_KEYWORD ) == 0 )
  {
    myTemplate->m_maxSimultaneousDeterminedBySuperweaponRestriction = true;
    *(UnsignedShort *)store = 0;
  }
  else
  {
    // Copied from parseUnsignedShort
    Int value = INI::scanInt(token);
    if (value < 0 || value > 65535)
    {
      DEBUG_CRASH(("Bad value parseMaxSimultaneous"));
      throw ERROR_BUG;
    }
    *(UnsignedShort *)store = (UnsignedShort)value;
    myTemplate->m_maxSimultaneousDeterminedBySuperweaponRestriction = false;
  }
}


//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
// ??0ThingTemplate@@QAE@XZ present-unmatched
#if 0 // non-retail Zero Hour copy; retail 0x00147600 is ThingTemplateConstructor.cpp
ThingTemplate::ThingTemplate() :
	m_geometryInfo(GEOMETRY_SPHERE, FALSE, 1, 1, 1)
{
	m_moduleParsingMode = MODULEPARSE_NORMAL;
	m_reskinnedFrom = NULL;
	m_radarPriority = RADAR_PRIORITY_INVALID;

	m_nextThingTemplate = NULL;
	m_transportSlotCount = 0;
	m_fenceWidth = 0;
	m_fenceXOffset = 0;
	m_visionRange = 0.0f;
	m_shroudClearingRange = -1.0f;
	m_shroudRevealToAllRange = -1.0f;

	m_buildCost = 0;
	m_buildTime = 1;
	m_refundValue = 0;
	m_energyProduction = 0;
	m_energyBonus = 0;
	m_buildCompletion = BC_APPEARS_AT_RALLY_POINT;

	for( Int levelIndex = 0; levelIndex < LEVEL_COUNT; levelIndex++ )
	{
		m_experienceValues[levelIndex] = 0;
		m_experienceRequired[levelIndex] = 0;
		// -1 means "same value as experienceValues for that level"
		m_skillPointValues[levelIndex] = USE_EXP_VALUE_FOR_SKILL_VALUE;
	}
	m_isTrainable = FALSE;
	m_enterGuard = FALSE;
	m_hijackGuard = FALSE;

	m_templateID = 0;
	m_kindof = KINDOFMASK_NONE;
	//m_defaultOwningSide = "";	// unnecessary
	m_isBuildFacility = FALSE;
	m_isPrerequisite = FALSE;
	m_placementViewAngle = 0.0f;
	m_factoryExitWidth = 0.0f;
	m_factoryExtraBibWidth = 0.0f;

	m_selectedPortraitImage = NULL;
	m_buttonImage = NULL;

	m_shadowType = SHADOW_NONE;
	m_shadowSizeX = 0.0f;
	m_shadowSizeY = 0.0f;
	m_shadowOffsetX = 0.0f;
	m_shadowOffsetY = 0.0f;
	m_occlusionDelay = TheGlobalData->m_defaultOcclusionDelay;

	m_structureRubbleHeight = 0;
	m_instanceScaleFuzziness = 0;
	m_threatValue = 0;
	m_maxSimultaneousOfType = 0;	// unlimited
  m_maxSimultaneousLinkKey = NAMEKEY_INVALID; // Not linked
  m_maxSimultaneousDeterminedBySuperweaponRestriction = false;
	m_crusherLevel = 0;			//Unspecified, this object is unable to crush anything!
	m_crushableLevel = 255; //Unspecified, this object is unable to be crushed by anything!

}
#endif

//-------------------------------------------------------------------------------------------------
AIUpdateModuleData *ThingTemplate::friend_getAIModuleInfo(void)
{
	// BFME places m_behaviorModuleInfo at +0x294; the reference header uses +0x108.
	// Matched caller 0x001BD0D0 and the retail vector scan establish this owner.
	Int numModInfos = (*reinterpret_cast<ModuleInfo *>(reinterpret_cast<char *>(this) + 0x294)).getCount();
	for (int j = 0; j < numModInfos; ++j) 
	{
		if ((*reinterpret_cast<ModuleInfo *>(reinterpret_cast<char *>(this) + 0x294)).getNthData(j) && (*reinterpret_cast<ModuleInfo *>(reinterpret_cast<char *>(this) + 0x294)).getNthData(j)->isAiModuleData()) 
		{
			return (AIUpdateModuleData *)(*reinterpret_cast<ModuleInfo *>(reinterpret_cast<char *>(this) + 0x294)).friend_getNthData(j);
		}
	}

	return NULL;
}

// The retail body at 0x0013FC80 scans the same BFME behavior module vector as
// friend_getAIModuleInfo. Its caller has not established a semantic method name.
class Rva0013FC80ThingTemplateView
{
public:
	Int rva0013FC80GetModuleValue(void);
};

Int Rva0013FC80ThingTemplateView::rva0013FC80GetModuleValue(void)
{
	Int numModInfos = (*reinterpret_cast<ModuleInfo *>(reinterpret_cast<char *>(this) + 0x294)).getCount();
	for (int j = 0; j < numModInfos; ++j)
	{
		if ((*reinterpret_cast<ModuleInfo *>(reinterpret_cast<char *>(this) + 0x294)).getNthData(j) &&
			static_cast<unsigned char>((*reinterpret_cast<ModuleInfo *>(reinterpret_cast<char *>(this) + 0x294)).getNthData(j)->getMinimumRequiredGameLOD()))
		{
			ModuleData *data = (*reinterpret_cast<ModuleInfo *>(reinterpret_cast<char *>(this) + 0x294)).friend_getNthData(j);
			return *reinterpret_cast<Int *>(reinterpret_cast<char *>(data) + 8);
		}
	}

	return 1;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
// ?validateAudio@ThingTemplate@@IAEXXZ
struct BfmeThingTemplateStringData
{
	Int m_refs;
	UnsignedShort m_length;
};

class BfmeThingTemplateString
{
public:
	Bool isEmpty() const { return m_data == NULL || m_data->m_length == 0; }
	void set( const char *text, Int length );

private:
	BfmeThingTemplateStringData *m_data;
};

struct BfmeThingTemplateShadowLayout
{
	char m_prefix[ 0x4c ];
	BfmeThingTemplateString m_shadowTextureName;
	char m_between[ 0x10 ];
	GeometryInfo m_selector;
};

void ThingTemplate::validateAudio()
{
	BfmeThingTemplateShadowLayout *layout =
		reinterpret_cast<BfmeThingTemplateShadowLayout *>( this );

	if (layout->m_shadowTextureName.isEmpty())
	{
		if (layout->m_selector.usePluralShadowName())
			layout->m_shadowTextureName.set( "shadows", 7 );
		else
			layout->m_shadowTextureName.set( "shadow", 6 );
	}
}

//-------------------------------------------------------------------------------------------------
// byte-exact reconstruction: game/GameEngine/Source/Common/ThingTemplate_validateMethodThunk.cpp
// ?validate@ThingTemplate@@QAEXXZ present-unmatched
void ThingTemplate::validate()
{
	if (m_shadowTextureName.isEmpty())
	{	
		// no texture given, pick a default
		switch (getTemplateGeometryInfo().getGeomType())
		{
			case GEOMETRY_SPHERE:
			case GEOMETRY_CYLINDER:
				m_shadowTextureName = "shadow";
				break;
			case GEOMETRY_BOX:
				m_shadowTextureName = "shadows";
				break;
		}
	}

	validateAudio();

#if defined(_DEBUG) || defined(_INTERNAL)
	
	if (getName() == "DefaultThingTemplate")
		return;

	// neutron missile is an old special case....
	if (getName() == "NeutronMissile")
		return;

	// another cheesy special case....
	if (getName() == "FlamethrowerProjectileStream")
		return;

	// drawable-only templates are exempt from further checks.
	if (isKindOf(KINDOF_DRAWABLE_ONLY))
		return;

	// build-variation templates are exempt from further checks.
	if (!m_buildVariations.empty())
		return;

	Bool isImmobile = isKindOf(KINDOF_IMMOBILE);
	
	if (isKindOf(KINDOF_SHRUBBERY) && !isImmobile)
	{
		DEBUG_CRASH(("SHRUBBERY %s must be marked IMMOBILE!",getName().str()));
	}

	if (isKindOf(KINDOF_STRUCTURE) && !isImmobile)
	{
		DEBUG_CRASH(("Structure %s is not marked immobile, but probably should be -- please fix it. (If we ever add mobile structures, this debug sniffer will need to be revised.)\n",getName().str()));
	}

	if (isKindOf(KINDOF_STICK_TO_TERRAIN_SLOPE) && !isImmobile)
	{
		DEBUG_CRASH(("item %s is marked STICK_TO_TERRAIN_SLOPE but not IMMOBILE -- please fix it.\n",getName().str()));
	}

	if (isKindOf(KINDOF_STRUCTURE))
	{
		if (m_armorTemplateSets.empty() || (m_armorTemplateSets.size() == 1 && m_armorTemplateSets[0].getArmorTemplate() == NULL))
		{
			DEBUG_CRASH(("Structure %s has no armor, but probably should (StructureArmor) -- please fix it.)\n",getName().str()));
		}
		for (ArmorTemplateSetVector::const_iterator it = m_armorTemplateSets.begin(); it != m_armorTemplateSets.end(); ++it)
		{
			if (it->getDamageFX() == NULL)
			{
				DEBUG_CRASH(("Structure %s has no ArmorDamageFX, and really should.\n",getName().str()));
			}
		}
	}

#endif
}

//-------------------------------------------------------------------------------------------------
class BfmeThingTemplateCopyString : private StringBase<char>
{
public:
	BfmeThingTemplateCopyString(
		const BfmeThingTemplateCopyString &other) : StringBase<char>(other) {}
	~BfmeThingTemplateCopyString() {}
	void set(const BfmeThingTemplateCopyString &other)
	{
		((StringBase<char> *)this)->set(
			*(const StringBase<char> *)&other);
	}
};

struct BfmeThingTemplateCopyLayout
{
	char m_beforeName[ 0x20 ];
	BfmeThingTemplateCopyString m_name;
	char m_beforeNext[ 0x38c - 0x24 ];
	ThingTemplate *m_next;
	char m_beforeId[ 0x478 - 0x390 ];
	UnsignedShort m_id;
};

extern Bool TheBfmeOverrideCopyInProgress;			// 0x012ED611

// copy the guts of that into this, but preserve this' name, id, and list-links.
// These keep the out-of-line copies this file has rows for without emitting the Zero
// Hour ThingTemplate::operator=.
// ?forceThingTemplateMemberAssign@@YAXAAV?$vector@VArmorTemplateSet@@V?$allocator@VArmorTemplateSet@@@_STL@@@_STL@@AAV?$vector@VWeaponTemplateSet@@V?$allocator@VWeaponTemplateSet@@@_STL@@@2@AAV?$vector@VProductionPrerequisite@@V?$allocator@VProductionPrerequisite@@@_STL@@@2@AAV?$vector@VAsciiString@@V?$allocator@VAsciiString@@@_STL@@@2@AAVModuleInfo@@AAVAudioArray@@AAV?$map@VAsciiString@@VAudioEventRTS@@U?$less@VAsciiString@@@_STL@@V?$allocator@U?$pair@$$CBVAsciiString@@VAudioEventRTS@@@_STL@@@4@@2@AAV?$map@VAsciiString@@PBVFXList@@U?$less@VAsciiString@@@_STL@@V?$allocator@U?$pair@$$CBVAsciiString@@PBVFXList@@@_STL@@@4@@2@AAV?$SparseMatchFinder@VWeaponTemplateSet@@V?$BitFlags@$0BB@@@@@AAV?$SparseMatchFinder@VArmorTemplateSet@@V?$BitFlags@$0L@@@@@AAVUnicodeString@@@Z absent-from-retail
void forceThingTemplateMemberAssign(ArmorTemplateSetVector &armor, WeaponTemplateSetVector &weapons,
	std::vector<ProductionPrerequisite> &prereqs, std::vector<AsciiString> &names, ModuleInfo &modules, AudioArray &audio,
	PerUnitSoundMap &sounds, PerUnitFXMap &fx,
	SparseMatchFinder<WeaponTemplateSet, WeaponSetFlags> &weaponFinder,
	SparseMatchFinder<ArmorTemplateSet, ArmorSetFlags> &armorFinder, UnicodeString &text)
{
	armor = *(const ArmorTemplateSetVector *)(&armor + 1);
	weapons = *(const WeaponTemplateSetVector *)(&weapons + 1);
	prereqs = *(const std::vector<ProductionPrerequisite> *)(&prereqs + 1);
	names = *(const std::vector<AsciiString> *)(&names + 1);
	modules = *(const ModuleInfo *)(&modules + 1);
	audio = *(const AudioArray *)(&audio + 1);
	sounds = *(const PerUnitSoundMap *)(&sounds + 1);
	fx = *(const PerUnitFXMap *)(&fx + 1);
	weaponFinder = *(const SparseMatchFinder<WeaponTemplateSet, WeaponSetFlags> *)(&weaponFinder + 1);
	armorFinder = *(const SparseMatchFinder<ArmorTemplateSet, ArmorSetFlags> *)(&armorFinder + 1);
	text = *(const UnicodeString *)(&text + 1);
}

// Retail copies through the ILT 0x000136AB of ThingTemplate::operator= (0x00139070);
// spelling the assignment here would emit the Zero Hour copy of that operator.
extern "C" void __identifier("??4ThingTemplate@@QAEAAV0@ABV0@@Z")();

static __forceinline void assignBfmeTemplate(ThingTemplate *target, const ThingTemplate *source)
{
	typedef void (ThingTemplate::*Assign)(const ThingTemplate *);
	union { void (*raw)(void); Assign member; } call;
	call.raw = __identifier("??4ThingTemplate@@QAEAAV0@ABV0@@Z");
	(target->*call.member)(source);
}

void ThingTemplate::copyFrom(const ThingTemplate* that)
{
	const void *sourceAddress = that;
	if (sourceAddress == 0)
		return;
	if ((const void *)this == sourceAddress)
		return;

	BfmeThingTemplateCopyLayout *self =
		(BfmeThingTemplateCopyLayout *)this;
	ThingTemplate* next = self->m_next;
	UnsignedShort id = self->m_id;
	BfmeThingTemplateCopyString name = self->m_name;

	TheBfmeOverrideCopyInProgress = true;
	assignBfmeTemplate(this, that);
	TheBfmeOverrideCopyInProgress = false;

	self->m_next = next;
	self->m_id = id;
	self->m_name.set(name);
}

//-------------------------------------------------------------------------------------------------
// ?setCopiedFromDefault@ThingTemplate@@QAEXXZ: retail body 0x0013FDB0 lives in game/GameEngine/Source/Common/Thing/ThingTemplate_setCopiedFromDefault.cpp; the Zero Hour body here was a second strong definition.
// The removed body was the only emitter of the inline rows below; keep them emitted.
// ?forceThingTemplateModuleInfoSetCopiedFromDefault@@YAPAXXZ absent-from-retail
void *forceThingTemplateModuleInfoSetCopiedFromDefault() { void (ModuleInfo::*f)(Bool) = &ModuleInfo::setCopiedFromDefault; return *(void **)&f; }

//-------------------------------------------------------------------------------------------------
// ??1ThingTemplate@@MAE@XZ present-unmatched
#if 0 // non-retail Zero Hour copy; retail 0x00146BA0 is ThingTemplateBFMERetailDestructor.cpp
ThingTemplate::~ThingTemplate()
{
	// note, we don't need to take any special action for Armor/WeaponSets...
	// though it is just a list of 'raw' pointers, we don't have ownership of 'em,
	// and so we MUST NOT delete them
} 
#endif

//=============================================================================
// The retail resolveNames body is owned by ThingTemplateResolveNames.cpp.
// Keep the existing native indexing body (0x001DE690) in its original TU.
template ProductionPrerequisite &
    _STL::vector<ProductionPrerequisite>::operator[](unsigned int);

//=============================================================================
// The Zero Hour initForLTA body was the only emitter of the ModuleInfo::Nugget vector erase row; keep it emitted.
// ?forceThingTemplateModuleInfoClear@@YAXAAVModuleInfo@@@Z absent-from-retail
void forceThingTemplateModuleInfoClear(ModuleInfo &info) { info.clear(); }
#ifdef LOAD_TEST_ASSETS
// byte-exact reconstruction: game/GameEngine/Source/Common/Thing/ThingTemplateInitForLTA.cpp
// ?initForLTA@ThingTemplate@@QAEXABVAsciiString@@@Z: retail body 0x00147F10 lives in game/GameEngine/Source/Common/Thing/ThingTemplateInitForLTA.cpp; the Zero Hour body here was a second strong definition.
#endif


//=============================================================================
// Retail's cache helpers are ILT-bound: the generic map-family rows have
// disputed identities. These calls preserve the target ABI without assigning
// another template name to a body. See 20261110-armor-finder-provider.md.
extern "C" void __identifier("??$_M_find@V?$BitFlags@$0BB@@@@?$_Rb_tree@$$CBV?$BitFlags@$0BB@@@U?$pair@$$CBV?$BitFlags@$0BB@@@PBVWeaponTemplateSet@@@_STL@@U?$_Select1st@U?$pair@$$CBV?$BitFlags@$0BB@@@PBVWeaponTemplateSet@@@_STL@@@3@UMapHelper@?$SparseMatchFinder@VWeaponTemplateSet@@V?$BitFlags@$0BB@@@@@V?$allocator@U?$pair@$$CBV?$BitFlags@$0BB@@@PBVWeaponTemplateSet@@@_STL@@@3@@_STL@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBV?$BitFlags@$0BB@@@PBVWeaponTemplateSet@@@_STL@@@1@ABV?$BitFlags@$0BB@@@@Z")();
extern "C" void __identifier("?findBestInfoSlow@?$SparseMatchFinder@VArmorTemplateSet@@V?$BitFlags@$0L@@@@@ABEPBVArmorTemplateSet@@ABV?$vector@VArmorTemplateSet@@V?$allocator@VArmorTemplateSet@@@_STL@@@_STL@@ABV?$BitFlags@$0L@@@@Z")();
extern "C" void __identifier("??A?$map@$$CBV?$BitFlags@$0BB@@@PBVWeaponTemplateSet@@UMapHelper@?$SparseMatchFinder@VWeaponTemplateSet@@V?$BitFlags@$0BB@@@@@V?$allocator@U?$pair@$$CBV?$BitFlags@$0BB@@@PBVWeaponTemplateSet@@@_STL@@@_STL@@@_STL@@QAEAAPBVWeaponTemplateSet@@ABV?$BitFlags@$0BB@@@@Z")();

const ArmorTemplateSet* ThingTemplate::findArmorTemplateSet(const ArmorSetFlags& t) const
{
    struct Rva00146780Node { char opaque[0x14]; const ArmorTemplateSet *value; };
    struct Rva00146780Cache { Rva00146780Node *end; };
    Rva00146780Cache *cache = (Rva00146780Cache *)((char *)this + 0x31c);
    typedef Rva00146780Node *(Rva00146780Cache::*Find)(const ArmorSetFlags &) const;
    typedef const ArmorTemplateSet *(Rva00146780Cache::*Slow)(const ArmorTemplateSetVector &, const ArmorSetFlags &) const;
    typedef const ArmorTemplateSet *&(Rva00146780Cache::*Slot)(const ArmorSetFlags &);
    union { void (*raw)(); Find member; } find;
    union { void (*raw)(); Slow member; } slow;
    union { void (*raw)(); Slot member; } slot;
    find.raw = __identifier("??$_M_find@V?$BitFlags@$0BB@@@@?$_Rb_tree@$$CBV?$BitFlags@$0BB@@@U?$pair@$$CBV?$BitFlags@$0BB@@@PBVWeaponTemplateSet@@@_STL@@U?$_Select1st@U?$pair@$$CBV?$BitFlags@$0BB@@@PBVWeaponTemplateSet@@@_STL@@@3@UMapHelper@?$SparseMatchFinder@VWeaponTemplateSet@@V?$BitFlags@$0BB@@@@@V?$allocator@U?$pair@$$CBV?$BitFlags@$0BB@@@PBVWeaponTemplateSet@@@_STL@@@3@@_STL@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBV?$BitFlags@$0BB@@@PBVWeaponTemplateSet@@@_STL@@@1@ABV?$BitFlags@$0BB@@@@Z");
    slow.raw = __identifier("?findBestInfoSlow@?$SparseMatchFinder@VArmorTemplateSet@@V?$BitFlags@$0L@@@@@ABEPBVArmorTemplateSet@@ABV?$vector@VArmorTemplateSet@@V?$allocator@VArmorTemplateSet@@@_STL@@@_STL@@ABV?$BitFlags@$0L@@@@Z");
    slot.raw = __identifier("??A?$map@$$CBV?$BitFlags@$0BB@@@PBVWeaponTemplateSet@@UMapHelper@?$SparseMatchFinder@VWeaponTemplateSet@@V?$BitFlags@$0BB@@@@@V?$allocator@U?$pair@$$CBV?$BitFlags@$0BB@@@PBVWeaponTemplateSet@@@_STL@@@_STL@@@_STL@@QAEAAPBVWeaponTemplateSet@@ABV?$BitFlags@$0BB@@@@Z");
    Rva00146780Node *it = (cache->*find.member)(t);
    const ArmorTemplateSet *first = NULL;
    if (it != cache->end) first = it->value;
    if (first != NULL) return first;
    const ArmorTemplateSet *info = (cache->*slow.member)(*(const ArmorTemplateSetVector *)((char *)this + 0x310), t);
    if (info != NULL) (cache->*slot.member)(t) = info;
    return info;
}

//=============================================================================
// Mirror of the armor finder repair: retail's weapon-side finder (0x00146310,
// inlined into 0x001467E0) stores the slow result through ILT 0x00019155
// (-> 0x00145100), which the ledger spells as the ARMOR map operator[]; the
// generic template would call the weapon-spelled 0x001451E0 instead.  The
// ILT is bound by member-pointer union; see 20261110-armor-finder-provider.md.
extern "C" void __identifier("??A?$map@$$CBV?$BitFlags@$0L@@@PBVArmorTemplateSet@@UMapHelper@?$SparseMatchFinder@VArmorTemplateSet@@V?$BitFlags@$0L@@@@@V?$allocator@U?$pair@$$CBV?$BitFlags@$0L@@@PBVArmorTemplateSet@@@_STL@@@_STL@@@_STL@@QAEAAPBVArmorTemplateSet@@ABV?$BitFlags@$0L@@@@Z")();

template<>
const WeaponTemplateSet* SparseMatchFinder<WeaponTemplateSet, WeaponSetFlags>::findBestInfo(const std::vector<WeaponTemplateSet>& v, const WeaponSetFlags& bits) const
{
	MatchMap::const_iterator it = m_bestMatches.find(bits);

	const WeaponTemplateSet *first = NULL;
	if (it != m_bestMatches.end())
	{
		first = (*it).second;
	}
	if (first != NULL) {
		return first;
	}

	const WeaponTemplateSet* info = findBestInfoSlow(v, bits);
	if (info != NULL) {
		typedef const WeaponTemplateSet *&(MatchMap::*Slot)(const WeaponSetFlags &);
		union { void (*raw)(); Slot member; } slot;
		slot.raw = __identifier("??A?$map@$$CBV?$BitFlags@$0L@@@PBVArmorTemplateSet@@UMapHelper@?$SparseMatchFinder@VArmorTemplateSet@@V?$BitFlags@$0L@@@@@V?$allocator@U?$pair@$$CBV?$BitFlags@$0L@@@PBVArmorTemplateSet@@@_STL@@@_STL@@@_STL@@QAEAAPBVArmorTemplateSet@@ABV?$BitFlags@$0L@@@@Z");
		(m_bestMatches.*slot.member)(bits) = info;
	}

	return info;
}

//=============================================================================
const WeaponTemplateSet* ThingTemplate::findWeaponTemplateSet(const WeaponSetFlags& t) const
{
  struct BFMEThingTemplateWeaponView
  {
    char m_padding[0x2F8];
    WeaponTemplateSetVector m_sets;
    WeaponTemplateSetFinder m_finder;
  };
  const BFMEThingTemplateWeaponView *bfme = reinterpret_cast<const BFMEThingTemplateWeaponView *>(this);
  return bfme->m_finder.findBestInfo(bfme->m_sets, t);
}

//-----------------------------------------------------------------------------
// returns true iff we have at least one weaponset that contains a weapon.
// returns false if we have no weaponsets, or they are all empty.
// ?canPossiblyHaveAnyWeapon_LocalView@ThingTemplate@@QBE_NXZ present-unmatched
Bool ThingTemplate::canPossiblyHaveAnyWeapon() const
{
	for (WeaponTemplateSetVector::const_iterator it = m_weaponTemplateSets.begin(); 
					it != m_weaponTemplateSets.end();
					++it)
	{
		if (it->hasAnyWeapons())
			return true;
	}
	return false;
}

//-----------------------------------------------------------------------------
// ?getSkillPointValue@ThingTemplate@@QBEHH@Z present-unmatched
Int ThingTemplate::getSkillPointValue(Int level) const 
{ 
	Int value = m_skillPointValues[level]; 
	
	if (value == USE_EXP_VALUE_FOR_SKILL_VALUE)
		value = getExperienceValue(level);
	
	return value;
}

//-----------------------------------------------------------------------------
// ?getBuildFacilityTemplate@ThingTemplate@@QBEPBV1@PBVPlayer@@@Z present-unmatched
const ThingTemplate *ThingTemplate::getBuildFacilityTemplate( const Player *player ) const
{
	if (getPrereqCount() > 0)
	{
		return m_prereqInfo[0].getExistingBuildFacilityTemplate(player);	// might return null
	}
	else
	{
		return NULL;
	}
}

//-------------------------------------------------------------------------------------------------
BuildableStatus ThingTemplate::getBuildable() const 
{ 
	BuildableStatus bs;
	if (TheGameLogic && TheGameLogic->findBuildableStatusOverride(this, bs))
		return bs;

	// m_buildable is at ThingTemplate+0x492 in BFME; this tree lands it at
	// +0x232. Read as a signed byte, which is what retail's movsx does.
	return (BuildableStatus)*(const signed char *)((const char *)this + 0x492);
}

//-------------------------------------------------------------------------------------------------
// ?getPerUnitFX@ThingTemplate@@QBEPBVFXList@@ABVAsciiString@@@Z present-unmatched
const FXList *ThingTemplate::getPerUnitFX(const AsciiString& fxName) const
{
	if (fxName.isEmpty()) 
	{
		return NULL;
	}
	
	PerUnitFXMap::const_iterator it = m_perUnitFX.find(fxName);
	if (it == m_perUnitFX.end()) 
	{
		DEBUG_CRASH(("Unknown FX name (%s) asked for in ThingTemplate (%s). ", fxName.str(), m_nameString.str()));
		return NULL;
	}

	return (it->second);
}

//-------------------------------------------------------------------------------------------------
// ?getPerUnitSound@ThingTemplate@@QBEPBVAudioEventRTS@@ABVAsciiString@@@Z present-unmatched
const AudioEventRTS *ThingTemplate::getPerUnitSound(const AsciiString& soundName) const
{
	if (soundName.isEmpty()) 
	{
		return &s_audioEventNoSound;
	}
	
	PerUnitSoundMap::const_iterator it = m_perUnitSounds.find(soundName);
	if (it == m_perUnitSounds.end()) 
	{
#ifndef DO_UNIT_TIMINGS
    DEBUG_LOG(("Unknown Audio name (%s) asked for in ThingTemplate (%s).\n", soundName.str(), m_nameString.str()));
#endif
    return &s_audioEventNoSound;
	}

	return &(it->second);
}

//-------------------------------------------------------------------------------------------------
// ?getMaxSimultaneousOfType@ThingTemplate@@QBEIXZ present-unmatched
UnsignedInt ThingTemplate::getMaxSimultaneousOfType() const
{
  if ( m_maxSimultaneousDeterminedBySuperweaponRestriction && TheGameLogic )
  {
    return TheGameLogic->getSuperweaponRestriction();
  }

  return m_maxSimultaneousOfType;
}




//-------------------------------------------------------------------------------------------------
// ?isBuildableItem@ThingTemplate@@QBE_NXZ present-unmatched
Bool ThingTemplate::isBuildableItem(void) const
{
	return (getBuildCost() != 0);
}

//-------------------------------------------------------------------------------------------------
/** NOTE that we're not paying attention to m_override here, instead the portions
	* that retrieve template data values use the get() wrappers, which *DO* pay
	* attention to the override values */
//-------------------------------------------------------------------------------------------------
// ?calcCostToBuild@ThingTemplate@@QBEHPBVPlayer@@@Z present-unmatched
Int ThingTemplate::calcCostToBuild( const Player* player) const
{
	if (!player)
		return 0;

	// changePercent format is "-.2 equals 20% cheaper"
	Real factionModifier = 1 + player->getProductionCostChangePercent( getName() );
	factionModifier *= player->getProductionCostChangeBasedOnKindOf( m_kindof );
	return getBuildCost() * factionModifier * player->getHandicap()->getHandicap(Handicap::BUILDCOST, this);
}

//-------------------------------------------------------------------------------------------------
/** NOTE that we're not paying attention to m_override here, instead the portions
	* that retrieve template data values use the get() wrappers, which *DO* pay
	* attention to the override values */
//-------------------------------------------------------------------------------------------------
// Matched via game/masm_dumps/ThingTemplate_calcTimeToBuild.asm @ 0x00144AB0 (619B).
// BFME body is ret-8 (Player* + Int override); ZH 1-arg shape below is not retail.
Int ThingTemplate::calcTimeToBuild( const Player* player) const
{
	Int buildTime = getBuildTime() * LOGICFRAMES_PER_SECOND;
	buildTime *= player->getHandicap()->getHandicap(Handicap::BUILDTIME, this);

	Real factionModifier = 1 + player->getProductionTimeChangePercent( getName() );
	buildTime *= factionModifier;

#if defined (_DEBUG) || defined (_INTERNAL) || defined(_ALLOW_DEBUG_CHEATS_IN_RELEASE)
	if( player->buildsInstantly() )
	{
		buildTime = 1;
	}
#endif

	// Adjust build time based on energy supply.

	Real EnergyPercent = player->getEnergy()->getEnergySupplyRatio();	//I'm at 80% Energy
	if (EnergyPercent > 1.0f)
		EnergyPercent = 1.0f;	// getEnergySupplyRatio() returns a true ratio, but we don't care about excess.
	Real EnergyShort = 1.0f - EnergyPercent;					//so I am 20% short
	EnergyShort *= TheGlobalData->m_LowEnergyPenaltyModifier;	//which is a 40% penalty, or a 10% penalty
	Real penaltyRate = 1.0f - EnergyShort;
	penaltyRate = max(penaltyRate, TheGlobalData->m_MinLowEnergyProductionSpeed);	//bind so 0% does not dead stop you

	if( EnergyPercent < 1.0f )	//and make 99% look like 80% (eg) since most of the time you are down only a little
		penaltyRate = min(penaltyRate, TheGlobalData->m_MaxLowEnergyProductionSpeed);

	if (penaltyRate <= 0.0f)
		penaltyRate = 0.01f;	// Design won't make the minimum 0, they promise

	buildTime /= penaltyRate;//and voila.  Makes sense, designers have control, all is happy.

	//	Multiple build facilities can have an added production bonus.

	if (getBuildCompletion() == BC_APPEARS_AT_RALLY_POINT)
	{
		const ThingTemplate *tmpl = getBuildFacilityTemplate(player);	// could be null if none exist
		Int count = 0;
		if (tmpl)
		{
			player->countObjectsByThingTemplate(1, &tmpl, false, &count);
			Real factoryMult = TheGlobalData->m_MultipleFactory;
			if (factoryMult > 0.0f)
			{
				for(int i=0; i < count - 1; i++)
					buildTime *= factoryMult;
			}
		}
	}

	return(buildTime);
}

//---------------------------------------------------------------------------------------ModuleInfo
//-------------------------------------------------------------------------------------------------
ModuleData* ModuleInfo::friend_getNthData(Int i)
{
	if (i >= 0 && i < m_info.size())
	{
		// This is kinda naughty, but its necessary.
		return const_cast<ModuleData*>(m_info[i].second);
	}
	return NULL;
}

// The vector<ArmorTemplateSet> helpers this TU's rows hold were emitted as a
// side effect of instantiating _M_insert_overflow, which it now only declares;
// they are instantiated explicitly so this TU still supplies them.
template ArmorTemplateSet *std::__uninitialized_copy<ArmorTemplateSet *, ArmorTemplateSet *>(
	ArmorTemplateSet *, ArmorTemplateSet *, ArmorTemplateSet *, const std::__false_type & );
template ArmorTemplateSet *std::__uninitialized_fill_n<ArmorTemplateSet *, unsigned int, ArmorTemplateSet>(
	ArmorTemplateSet *, unsigned int, const ArmorTemplateSet &, const std::__false_type & );
template void std::vector<ArmorTemplateSet, std::allocator<ArmorTemplateSet> >::_M_set(
	ArmorTemplateSet *, ArmorTemplateSet *, ArmorTemplateSet * );

// Keep the independently ledgered template bodies emitted.
template const ArmorTemplateSet* SparseMatchFinder<ArmorTemplateSet, ArmorSetFlags>::findBestInfo(const std::vector<ArmorTemplateSet>&, const ArmorSetFlags&) const;

// The weapon finder above no longer calls the map's operator[] by name; keep
// the independently ledgered template bodies emitted (as for the armor finder).
template const WeaponTemplateSet*& std::map<const WeaponSetFlags, const WeaponTemplateSet*, SparseMatchFinder<WeaponTemplateSet, WeaponSetFlags>::MapHelper>::operator[](const WeaponSetFlags&);

// Retail bodies of the names above, matched under another name.

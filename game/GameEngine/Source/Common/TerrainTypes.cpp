// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main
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

// FILE: TerrainTypes.cpp /////////////////////////////////////////////////////////////////////////
// Author: Colin Day, December 2001
// Desc:   Terrain type descriptions and collection
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
// retail spells the parse table as a PUBLIC static member (`@@2`); the ZH header
// declares it in a protected section, so the out-of-class definition mangles as
// `@@1` and no consumer (INITerrain.cpp, Rva000C29F0Get.cpp) resolves. TU-local
// access flip held across the include chain; no header or shim is touched.
#define protected public
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "../../Include/Common/bfme_unpooled_delete.h"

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

#define DEFINE_TERRAIN_TYPE_NAMES

#include "Common/INI.h"
#include "Common/TerrainTypes.h"
#undef protected

// PUBLIC DATA ////////////////////////////////////////////////////////////////////////////////////
TerrainTypeCollection *TheTerrainTypes = NULL;

// PRIVATE DATA ///////////////////////////////////////////////////////////////////////////////////
extern "C" void __identifier("?Rva000BD9F0IndexVectorParse@@YAXPAVINI@@PAX1PBX@Z")();
extern "C" void __identifier("?parseNameRealVectorEntry@Rva000A8820@@SAXPAVINI@@PAX1PBX@Z")();
// 0x012A80A8
const char *TheTerrainClassNames[] = {
	"NONE",
	"NEXT",
	"Region",
	"Minas_Tirith",
	"Osgiliath",
	"Dead_Marshes",
	"Edoras",
	"Helm's_Deep",
	"Paths_of_Dead",
	"Fangorn_Forest",
	"Misty_Mountains",
	"Rivendell",
	"Moria",
	"The_Shire",
	"Isengard",
	"Mordor",
	"Misc_Village",
	"Misc_Grassland",
	"Misc_Town",
	"Misc_Woodland",
	"Misc_Water",
	"Type",
	"Grass",
	"Rock",
	"Dirt",
	"Snow",
	"Cliff",
	"Misc",
	"DESERT_1",
	"DESERT_2",
	"DESERT_3",
	"EASTERN_EUROPE_1",
	"EASTERN_EUROPE_2",
	"EASTERN_EUROPE_3",
	"SWISS_1",
	"SWISS_2",
	"SWISS_3",
	"SNOW_1",
	"SNOW_2",
	"SNOW_3",
	"ASPHALT",
	"CONCRETE",
	"TRANSITION",
	"SAND",
	"WOOD",
	"BLEND_EDGE",
	"LOTR_NEW",
	NULL
};
// 0x01080BF8, retail's fields. The offsets are written out because the class here still has
// Zero Hour's layout.
const FieldParse TerrainType::m_terrainTypeFieldParseTable[] = {
	{ "Texture", INI::parseAsciiString, NULL, 0x8 },
	{ "BlendEdges", INI::parseBool, NULL, 0xc },
	{ "Class", (INIFieldParseProc)&__identifier("?Rva000BD9F0IndexVectorParse@@YAXPAVINI@@PAX1PBX@Z"), TheTerrainClassNames, 0x10 },
	{ "RestrictConstruction", INI::parseBool, NULL, 0x1c },
	{ "TerrainObject", (INIFieldParseProc)&__identifier("?parseNameRealVectorEntry@Rva000A8820@@SAXPAVINI@@PAX1PBX@Z"), NULL, 0x0 },
	{ NULL, NULL, NULL, 0 }
};

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
// Retail's constructor, including BFME's terrain-class vector and tail member,
// is defined in TerrainTypeCtor.cpp (RVA 0x000A82F0).

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
// ??1TerrainType@@ present-unmatched
TerrainType::~TerrainType( void )
{

}  // end ~TerrainType

///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
// Retail's constructor is 0x000A71C0 (GameEngine::init calls it; see
// targets/game/reverse/identity_evidence/subsystem-lifecycle-slots.md).
// ??0TerrainTypeCollection@@ present-unmatched
TerrainTypeCollection::TerrainTypeCollection( void )
{

	m_terrainList = NULL;

}  // end TerrainTypeCollection

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
// ??1TerrainTypeCollection@@ present-unmatched
TerrainTypeCollection::~TerrainTypeCollection( void )
{
	TerrainType *temp;

	// delete all the type instances
	while( m_terrainList )
	{

		// get the next element
		temp = m_terrainList->friend_getNext();

		// delete the head of the type list
		deleteUnpooled( m_terrainList );

		// set the new head of the type list
		m_terrainList = temp;

	}  // end while

}  // end ~TerrainTypeCollection

//-------------------------------------------------------------------------------------------------
/** Find a terrain type given the name */
//-------------------------------------------------------------------------------------------------
// TerrainTypeCollection::findTerrain is defined once, by its retail body (0x000A7AF0) in
// game/GameEngine/Source/Common/TerrainTypes_findTerrain.cpp.

//-------------------------------------------------------------------------------------------------
/** Allocate a new type, assign the name, and tie to type list */
//-------------------------------------------------------------------------------------------------
// TerrainTypeCollection::newTerrain is defined once, by its retail body (0x000A8680) in
// game/GameEngine/Source/Common/TerrainTypeCollectionNewTerrain.cpp; the Zero Hour copy that
// stood here was a second strong definition the link kept ahead of it.
//
// That copy was also the only user of the pooled allocation's placement delete
// (??3TerrainType, row 0x007EFFF0, emitted for the constructor's unwind) and of the
// header's inline friend_setNext, whose out-of-line COMDAT ten gen-alias rows
// (?dup_00063e40 ... ?dup_007b7f50) read. This helper keeps both emitted.
// ?keepTerrainTypeCompanions@@ present-unmatched
TerrainType *keepTerrainTypeCompanions( TerrainType *next )
{
	TerrainType *terrain = newInstance(TerrainType);
	terrain->friend_setNext( next );
	return terrain;
}

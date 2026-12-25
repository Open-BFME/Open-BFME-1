// cl: /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /DBFME_STLP_NODE_ALLOC /Iinputs/reference/shims/stlp_nodealloc /Iinputs/reference/shims/terrainlogic /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad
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

// Pathfinder::adjustCoordToCell, retail 0x003D6040. Moved unchanged from
// ../AI/AIPathfind.cpp.
#define getAI getAI_ZHLayout
#define getLegalSurfaces getLegalSurfaces_LocalView
#include "PreRTS.h"

#include "GameLogic/AIPathfind.h"
#include "GameLogic/TerrainLogic.h"

// Select-any COMDAT: a strong definition would collide in the link with the
// inline copy in PathfinderSnapClosestGoalPosition.cpp.
inline __declspec(noinline) void Pathfinder::adjustCoordToCell(Int cellX, Int cellY, Bool centerInCell, Coord3D &position, PathfindLayerEnum layer)
{
	if (centerInCell) {
		position.x = ((Real)cellX + 0.5f) * PATHFIND_CELL_SIZE_F;
		position.y = ((Real)cellY + 0.5f) * PATHFIND_CELL_SIZE_F;
	} else {
		position.x = ((Real)cellX+0.05) * PATHFIND_CELL_SIZE_F;
		position.y = ((Real)cellY+0.05) * PATHFIND_CELL_SIZE_F;
	}
	position.z = TheTerrainLogic->getLayerHeight( position.x, position.y, layer );
}

struct ForcePathfinderAdjustCoordToCell : public Pathfinder
{
	void call(Int cellX, Int cellY, Bool centerInCell, Coord3D &position, PathfindLayerEnum layer) { adjustCoordToCell(cellX, cellY, centerInCell, position, layer); }
};

// ?forcePathfinderAdjustCoordToCell@@YAXPAUForcePathfinderAdjustCoordToCell@@HH_NAAUCoord3D@@W4PathfindLayerEnum@@@Z absent-from-retail
void forcePathfinderAdjustCoordToCell(ForcePathfinderAdjustCoordToCell *object, Int cellX, Int cellY, Bool centerInCell, Coord3D &position, PathfindLayerEnum layer)
{
	object->call(cellX, cellY, centerInCell, position, layer);
}

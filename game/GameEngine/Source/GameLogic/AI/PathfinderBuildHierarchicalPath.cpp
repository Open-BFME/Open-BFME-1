// cl: /DNDEBUG /DWIN32 /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS
// stlport
// The 12-byte element's copy and fill helpers carry these names in the ledger;
// the vector templates below pick the overloads declared after Rva003DDF00Element.
#define __uninitialized_copy BfmeRva003DDF00Copy
#define __uninitialized_fill_n BfmeRva003DDF00FillN
#include <vector>
#undef __uninitialized_copy
#undef __uninitialized_fill_n

// Pathfinder::buildHierachicalPath, retail 0x003E7A30.
// BFME records the parent chain in a 12-byte vector before it builds the Path.

#include "../../../Include/Common/ScalarTypes.h"

#include "../../../../Libraries/Include/Lib/Coord3D.h"

struct Rva003DDF00Element
{
	unsigned int m_value[3];
};



namespace _STL
{
inline __declspec(noinline) Rva003DDF00Element *BfmeRva003DDF00Copy( Rva003DDF00Element *first,
	Rva003DDF00Element *last, Rva003DDF00Element *result, const __false_type & )
{
	for( ; first != last; ++first, ++result )
		_Construct( result, *first );
	return result;
}

inline __declspec(noinline) Rva003DDF00Element *BfmeRva003DDF00FillN( Rva003DDF00Element *result,
	unsigned int count, const Rva003DDF00Element &value, const __false_type & )
{
	Rva003DDF00Element *current = result;
	for( ; count > 0; --count, ++current )
		_Construct( current, value );
	return current;
}
}

struct PathfindCellInfo
{
	int m_pos[2];
	PathfindCellInfo *m_pathParent;
	PathfindCellInfo *m_prevOpen;
	unsigned short m_totalCost;
	unsigned short m_costSoFar;
	char m_mid[0x14];
	class PathfindCell *m_cell;
};

class PathfindCell
{
public:
	PathfindCellInfo *m_info;

	unsigned short getXIndex(void) const
	{
		return (unsigned short)m_info->m_pos[0];
	}

	unsigned short getYIndex(void) const
	{
		return (unsigned short)m_info->m_pos[1];
	}

	PathfindCell *getParentCell(void) const
	{
		return m_info ? m_info->m_pathParent ? m_info->m_pathParent->m_cell : 0 : 0;
	}
};

class Path
{
public:
	Path();

	int m_data[9];
};

class Pathfinder
{
protected:
	Path *buildHierachicalPath(const Coord3D *fromPos, PathfindCell *goalCell);

public:
	void prependCells(Path *path, const Coord3D *fromPos,
		PathfindCell *goalCell, Bool center);

private:
	char m_beforePathCellVector[0x2470c];
	std::vector<Rva003DDF00Element> m_pathCells;
};

Path *Pathfinder::buildHierachicalPath(const Coord3D *fromPos,
	PathfindCell *goalCell)
{
	Path *hierarchicalPath;
	PathfindCellInfo *currentCellInfo;
	PathfindCell *currentCell = goalCell;
	PathfindCell *parentCell;
	Rva003DDF00Element element;
	for (;;)
	{
		if (currentCell->getParentCell() == 0)
			break;
		currentCellInfo = currentCell->m_info;

		if (currentCellInfo->m_prevOpen != 0)
		{
			element.m_value[0] = (unsigned int)currentCellInfo->m_prevOpen->m_pos[1];
			element.m_value[1] = currentCell->getParentCell()->getXIndex();
			element.m_value[2] = currentCell->getParentCell()->getYIndex();
			m_pathCells.push_back(element);
		}
		parentCell = currentCell->getParentCell();
		currentCell = parentCell;
	}

	hierarchicalPath = new Path;
	prependCells(hierarchicalPath, fromPos, goalCell, true);
	return hierarchicalPath;
}

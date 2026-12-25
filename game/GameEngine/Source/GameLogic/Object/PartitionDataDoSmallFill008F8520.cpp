// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib /Iinputs/reference/shims/stringinline
//
// PartitionData::DoSmallFill, retail 0x008F8520, 734 bytes. It links the
// object into every partition cell that its square of the given radius touches.
// updateCellsTouched (0x008F8800) calls it for small geometry, where Zero Hour
// calls PartitionData::doSmallFill, and the warning text is that function's.
//
// The ledger already uses the spelling doSmallFill for 0x008F83F0, the circle
// fill. This body uses DoSmallFill, the spelling of its Open BFME 2 twin
// (ShroudManagerDataDoSmallFill.cpp), which that project has from WorldBuilder.
// The shape of the warning and the float-to-int idiom follow that twin;
// offsets, cell size and clipping are BFME 1's own.
#include "ascii_string.h"

typedef int Int;
typedef bool Bool;
typedef float Real;

extern "C" __declspec(dllimport) double __cdecl floor(double);

__forceinline long smallFillRound(Real value)
{
	long result;
	__asm
	{
		fld [value]
		fistp [result]
	}
	return result;
}

__forceinline Int smallFillFloor(Real value)
{
	return smallFillRound((Real)floor((double)value));
}

class BfmeAwakenLog
{
public:
	virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
	virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
	virtual BfmeAwakenLog *v20(Real value); virtual void v24(); virtual void v28(); virtual void v2c();
	virtual void v30(); virtual void v34(); virtual BfmeAwakenLog *v38(const char *message);
	virtual void v3c(); virtual void v40(); virtual void v44(); virtual void v48();
	virtual void v4c(int value);
};

class BfmeAwakenDebug
{
public:
	virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
	virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
	virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
	virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
	virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
	virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c();
	virtual void v60();
	virtual void v64(); virtual void v68();
	virtual BfmeAwakenLog *v6c(int first, int second);
};

extern void *g_Rva00F36E5C;
#define TheBfmeAwakenDebug (*(BfmeAwakenDebug **)&g_Rva00F36E5C)
extern bool _bfme_debugReportingEnabled(void);
extern void _bfme_debugRecordCallsite(int kind);

class PartitionCell
{
public:
	class CellAndObjectIntersection *m_firstCoiInCell;
	Int m_data[25];						// 0x68 bytes per cell
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/PartitionManager.h
class CellAndObjectIntersection
{
public:
	PartitionCell *m_cell;
	void *m_module;
	PartitionCell *m_prev;
	CellAndObjectIntersection *m_next;

	__forceinline void addCoverage(PartitionCell *cell)
	{
		m_cell = cell;
		m_next = cell->m_firstCoiInCell;
		if (m_next)
			m_next->m_prev = (PartitionCell *)&m_next;
		m_prev = cell;
		cell->m_firstCoiInCell = this;
	}
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/PartitionManager.h
class PartitionManager
{
public:
	// Cells x1 to x2 of row y, clipped to the grid; first == last when none.
	__forceinline void getCellRange(PartitionCell **first, PartitionCell **last, int x1, int x2, int y)
	{
		if (x2 >= 0 && x1 < m_cellCountX && y >= 0 && y < m_cellCountY)
		{
			*first = *last = m_cells + y * m_cellCountX;
			if (x1 > 0)
				*first += x1;
			*last += x2 < m_cellCountX ? x2 + 1 : m_cellCountX;
		}
		else
			*first = *last = 0;
	}

	char m_head[4];
	Real m_worldOriginX;
	Real m_worldOriginY;
	char m_middle[0x10];
	Real m_cellSize;
	Real m_cellSizeInv;
	Int m_cellCountX;
	Int m_cellCountY;
	PartitionCell *m_cells;
};

class Object
{
public:
	virtual AsciiString getName() const;
};

class PartitionData
{
private:
	Bool DoSmallFill(Real centerX, Real centerY, Real radius);

	PartitionManager *m_grid;
	Object *m_object;
	char m_prefix[0x1c - 0x08];
	CellAndObjectIntersection *m_coiArray;
};

// Writes the object's name and returns the same stream.
__forceinline BfmeAwakenLog &smallFillName(BfmeAwakenLog &stream, const AsciiString &name)
{
	stream.v38(name.str());
	return stream;
}

// ?DoSmallFill@PartitionData@@AAE_NMMM@Z
Bool PartitionData::DoSmallFill(Real centerX, Real centerY, Real radius)
{
	Real cellSize = m_grid->m_cellSize;
	if (radius > cellSize * 0.5f)
	{
		_bfme_debugReportingEnabled() && (_bfme_debugRecordCallsite(1), TheBfmeAwakenDebug->v60(),
			smallFillName(*TheBfmeAwakenDebug->v6c(0, 0)->v38("Object "),
				m_object ? m_object->getName() : AsciiString("*unknown*"))
				.v38(" is too large for 'small' geometry.\nRadius given is ")->v20(radius)
				->v38(" but maximum radius for small geometry is ")->v20(m_grid->m_cellSize * 0.5f)
				->v38("; truncating.\n\nIn order to fix this problem either set the geometry of the given object\nto non-small or reduce the geometry major radius.\n")
				->v4c(2), true);
		radius = m_grid->m_cellSize * 0.5f;
	}

	CellAndObjectIntersection *coi = m_coiArray;
	Int cx1 = smallFillFloor((centerX - radius - m_grid->m_worldOriginX) * m_grid->m_cellSizeInv);
	Int cx2 = smallFillFloor((centerX + radius - m_grid->m_worldOriginX) * m_grid->m_cellSizeInv);
	Int cy1 = smallFillFloor((centerY - radius - m_grid->m_worldOriginY) * m_grid->m_cellSizeInv);
	Int cy2 = smallFillFloor((centerY + radius - m_grid->m_worldOriginY) * m_grid->m_cellSizeInv);
	while (cy1 <= cy2)
	{
		PartitionManager *grid = m_grid;
		PartitionCell *last, *first;
		grid->getCellRange(&first, &last, cx1, cx2, cy1++);
		while (first != last)
		{
			PartitionCell *cell = first;
			CellAndObjectIntersection *current = coi++;
			++first;
			current->addCoverage(cell);
		}
	}
	return true;
}

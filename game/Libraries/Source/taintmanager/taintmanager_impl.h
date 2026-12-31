#pragma once

#include "../../../GameEngine/Include/Common/ScalarTypes.h"
#include "../../Include/Lib/Coord3D.h"

class Xfer;
class BfmeFlagTarget;

// WorldBuilder's math.h checks hi and lo in the Region3D accessors.
// Each endpoint uses the three floats from MathCoord3D.h.
struct Region3D
{
	__forceinline Region3D() {}

	__forceinline Region3D(const Region3D &other)
	{
		lo.x = other.lo.x;
		lo.y = other.lo.y;
		lo.z = other.lo.z;
		hi.x = other.hi.x;
		hi.y = other.hi.y;
		hi.z = other.hi.z;
	}

	__forceinline ~Region3D() {}

	Real width() const { return hi.x - lo.x; }
	Real height() const { return hi.y - lo.y; }

	Coord3D lo;
	Coord3D hi;
};

class BfmeCellFC
{
public:
	BfmeCellFC();
	// Retail 0x00881210. Both array owners inline the scalar path.
	~BfmeCellFC() {}
	__declspec(noinline) void bfmeSeed(Xfer &xfer);
	void update(int amount, bool absolute);

	unsigned char m_bfmeKind;
	unsigned char m_bfmeGap[3];
	int m_bfmeValue;
};

typedef void (__cdecl *BfmeCellVisitorFC)(int x, int y,
	unsigned char kind);

struct BfmePointFC
{
	Real x;
	Real y;
};

// WorldBuilder's taintmanager_impl.cpp checks m_cellSize in _ReallocCells
// and the dimensions of extents in SetExtents.
class TaintManagerImpl
{
public:
	TaintManagerImpl();
	~TaintManagerImpl();
	void bfmeReset();
	__declspec(noinline) void ChangeTaintLevel(int x, int y, int radius, int amount, bool absolute);
	__declspec(noinline) int get() const;
	int bfmeKindAt(int x, int y) const;
	int bfmeValueAt(int x, int y) const;
	__declspec(noinline) void rva008811B0(BfmeCellVisitorFC visitor);
	void update();
	void _ReallocCells(Region3D region, Real cellSize);
	__declspec(noinline) void SetExtents(const Region3D *region, Real cellSize);
	BfmeCellFC *bfmeAt(int x, int y) const;
	void bfmeGetCellRange(BfmeCellFC **first, BfmeCellFC **last,
		int x1, int x2, int y);
	BfmeCellFC *bfmeCellAtWorld(Real x, Real y) const;
	__declspec(noinline) void bfmeVisitCells(void);
	__declspec(noinline) int bfmeValueAtWorld(const BfmePointFC *point) const;
	int rva00880E70(Real worldX) const;
	int rva00880EA0(Real worldY) const;
	int rva00880ED0(Real distance) const;
	int rva00881500(const BfmePointFC *point) const;

	friend class BfmeRangeUpdaterFC;
	friend class BfmeTaintManager;
	friend class BfmeSinkA;

private:
	Region3D m_region;					// +0x00
	Real m_cellSize;					// +0x18
	Real m_cellSizeInv;				// +0x1C
	int m_width;					// +0x20
	int m_height;					// +0x24
	BfmeCellFC *m_cells;				// +0x28
	BfmeCellVisitorFC m_bfmeVisitor;			// +0x2C
};

typedef char CheckTaintRegionSize[sizeof(Region3D) == 0x18 ? 1 : -1];
typedef char CheckTaintCellSize[sizeof(BfmeCellFC) == 8 ? 1 : -1];
typedef char CheckTaintGridSize[sizeof(TaintManagerImpl) == 0x30 ? 1 : -1];

class BfmeSinkA
{
public:
	void bfmeAccept(BfmeFlagTarget *target);		// retail 0x008815A0
};

class BfmeTaintManager
{
public:
	int forward() const;
	void rva00880E10(BfmeCellVisitorFC visitor);
	void rva00880E20(const Region3D *region, Real cellSize);
	void rva00880E30();
	unsigned char getTaintLevelByte006e(int x, int y);
	int queryAt00880E60(const Coord3D *position);
	void bfmeApplyCircleWorld(const BfmePointFC *point, Real radius,
		int amount, bool absolute);

private:
	unsigned char m_bfmeHead[0x0C];				// +0x00
	TaintManagerImpl *m_bfmeGrid;				// +0x0C
};

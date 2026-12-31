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

// WorldBuilder identifies this grid as TaintManagerImpl. The matched
// symbols still have several scopes. Only this one owns the storage.
// See targets/game/reverse/identity_evidence/taintmanager-grid.md.
class Gen_008812D0
{
public:
	Gen_008812D0();
	~Gen_008812D0();
	void bfmeReset();
	__declspec(noinline) void rva008811B0(BfmeCellVisitorFC visitor);
	void update();
	void bfmeConfigure(Region3D region, Real cellSize);
	__declspec(noinline) void bfmeSetRegion(const Region3D *region, Real cellSize);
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
	friend class Gen_00881460;
	friend class Gen_008814C0;
	friend class Rva008811C0DwordField;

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
typedef char CheckTaintGridSize[sizeof(Gen_008812D0) == 0x30 ? 1 : -1];

class BfmeSinkA
{
public:
	void bfmeAccept(BfmeFlagTarget *target);		// retail 0x008815A0
};

// The cell byte lookup is emitted by TaintGridUpdate.cpp.
class Gen_008814C0
{
public:
	int bfmeKindAt(int x, int y) const;
};

class Rva00881BE0Class					// 0x00881BE0, 68 bytes
{
public:
	void update(int amount, bool absolute);
};

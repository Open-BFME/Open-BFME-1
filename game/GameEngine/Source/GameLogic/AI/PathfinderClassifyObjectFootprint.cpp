// cl: /DNDEBUG /MD /EHsc
// Retail 0x003FA5B0 (3964 bytes, ret 0xC): Pathfinder::ClassifyObjectFootprint.
// The member name and its private access are confirmed exact by
// tools/ilt_oracle.py for the thunk at 0x0000BF28. It marks or clears the cells
// under an object's geometry shapes, then closes pinched cells and widens the
// building bounds by one cell. Structure from Open-BFME-2 0x00530212 and Zero
// Hour's internal_classifyObjectFootprint. Names marked rva are address-derived.

#include "../../../Include/Common/ScalarTypes.h"
#include "../../../../Libraries/Include/Lib/Coord2D.h"
#include "../../../../Libraries/Include/Lib/Coord3D.h"
#include "../../../../Libraries/Include/Lib/ICoord2D.h"

extern "C" float __cdecl cosf(float);
extern "C" float __cdecl sinf(float);
extern "C" __declspec(dllimport) double floor(double x);
extern "C" __declspec(dllimport) double ceil(double x);
extern float floor(float);
extern float ceil(float);

#define PATHFIND_CELL_SIZE_F 10.0f

struct IRegion2D
{
	Int loX, loY, hiX, hiY;
};

struct Region2D
{
	Coord2D lo, hi;
};

class Overridable
{
public:
	const Overridable *getFinalOverride() const;

	char m_pad00[4];
	Overridable *m_override;
};

class FootprintTemplate : public Overridable
{
public:
	const FootprintTemplate *getFinal() const
	{
		if (m_override)
			return (const FootprintTemplate *)m_override->getFinalOverride();
		return this;
	}

	char m_pad08[0xc8 - 8];
	unsigned m_kindOf[6];
	char m_padE0[0x398 - 0xe0];
	float m_fenceWidth;
};

class BridgeInfo
{
public:
	BridgeInfo();

	char m_data[0x6c];
};

// The drawable is only passed on to these helpers.
class Drawable
{
public:
	void createEmbeddedPortals();
};
class Gen_00419DC0
{
public:
	void bfmeClear();
};
class Rva004141F0
{
public:
	Bool rva004141F0();
};
class BfmeArg1158;
class BfmeOwner1158
{
public:
	int bfmeSubHAny1158(BfmeArg1158 *height);
};
class Rva00413770
{
public:
	char anyAccepts(void *info, void *poly, void *unused);
};
class Rva004137E0
{
public:
	char anyAccepts(void *info, void *poly, void *unused);
};

struct BfmeShapeE15
{
	Int m_type;
	Int m_field04;
	Real m_majorRadius;
	Real m_minorRadius;
	Real m_offsetX;
	Real m_offsetY;
	Real m_offsetZ;
	Int m_field1C;
	Bool m_enabled;
};


// Matched in game/Libraries/Source/geometry/Geometry.cpp (0x0087DB10).
class GeometryShape
{
public:
	void rva0087DB10(Coord3D *point, float angle) const;
};

class GeometryShape;
class AsciiString;
class GeometryInfo
{
public:
	GeometryShape *rva0087E150(int index);	// Geometry.cpp, 0x0087E150
	void get2DBounds(const Coord3D &position, float angle, Region2D &bounds) const;
};

class BfmeObjE15
{
public:
	BfmeShapeE15 *bfmeAtE15(int index) { return (BfmeShapeE15 *)((GeometryInfo *)this)->rva0087E150(index); }
};

// The views below forward to the GeometryInfo members matched in
// game/Libraries/Source/geometry/Geometry.cpp.

struct FootprintGeometry
{
	char m_pad00[4];
	Bool m_isSmall;
	char m_pad05[0x27];
	BfmeShapeE15 *m_shapesBegin;
	BfmeShapeE15 *m_shapesEnd;
};

class BFMEActionThing
{
public:
	Bool isKindOf(Int kind) const;
};
class BFMESelectionStatusBits
{
public:
	Bool test(unsigned bit) const;
};
class Thing
{
public:
	Real getHeightAboveTerrain() const;
};

class Object
{
public:
	virtual void slot00();
	virtual void slot01();
	virtual void slot02();
	virtual void slot03();
	virtual void slot04();
	virtual void slot05();
	virtual void slot06();
	virtual void slot07();
	virtual void slot08();
	virtual void slot09();
	virtual Drawable *getDrawable();

	Bool isMobile() const;
	Bool testStatus(Int status) const;
	const FootprintTemplate *getTemplate() const
	{
		if (!m_template)
			return 0;
		return m_template->getFinal();
	}
	const Coord3D *getPosition() const { return &m_position; }

	FootprintTemplate *m_template;
	char m_pad08[0x38 - 8];
	Coord3D m_position;
	Real m_orientation;
	char m_pad48[0xac - 0x48];
	FootprintGeometry m_geometry;
};

struct Rva003F7380Argument;
class Rva003F7380State
{
public:
	void resetIfMatching(const Rva003F7380Argument *argument);
};
class Gen_003F68B0
{
public:
	void bfmeSetMode(unsigned int mode);
};

class PathfindCell
{
public:
	enum CellType
	{
		CELL_CLEAR = 0,
		CELL_CLIFF = 2,
		CELL_RUBBLE = 3,
		CELL_OBSTACLE = 4,
		CELL_IMPASSABLE = 5
	};
	enum
	{
		LAYER_GROUND = 1
	};

	void setTypeAsObstacle(Object *obstacle, Bool isFence, const ICoord2D &cellPosition);
	Int getType() const { return m_type; }
	Int getLayer() const { return m_layer; }
	Bool getPinched() const { return m_pinched; }
	void setPinched(Bool pinched) { m_pinched = pinched; }
	void setGate(Bool gate) { m_gate = gate; }

	char m_pad00[0x0c];
	unsigned int m_type : 3;
	unsigned int m_bits3 : 3;
	unsigned int m_layer : 6;
	unsigned int m_bits12 : 6;
	unsigned int m_pinched : 1;
	unsigned int m_bit19 : 1;
	unsigned int m_gate : 1;
	unsigned int m_bits21 : 11;
};

class PathfindZoneManager
{
public:
	void markZonesDirty(const IRegion2D *bounds, Bool force);

private:
	Bool m_dirty;
};

static __forceinline int roundToInt(float value)
{
	int i;
	__asm { fld value }
	__asm
	{
		fistp i
	}
	return i;
}

static __forceinline int RealToIntFloor(float v)
{
	float t = (float)floor((double)v);
	int i;
	__asm { fld t }
	__asm
	{
		fistp i
	}
	return i;
}

static __forceinline int RealToIntCeil(float v)
{
	float t = (float)ceil((double)v);
	int i;
	__asm { fld t }
	__asm
	{
		fistp i
	}
	return i;
}

static __forceinline int FastCeil(float v)
{
	float t = ceil(v);
	int i;
	__asm { fld t }
	__asm
	{
		fistp i
	}
	return i;
}

class Pathfinder
{
public:
	void classifyFence(Object *object, Bool insert);
	void rva003E3F70(Object *object);
	void removeGoal(Object *object);

private:
	void ClassifyObjectFootprint(Object *obj, Bool insert, Bool keepGate);
	void ClassifyWall(Object *object, Bool insert);
	__forceinline PathfindCell *getCell(Int x, Int y)
	{
		if (x >= m_extent.loX && x <= m_extent.hiX && y >= m_extent.loY && y <= m_extent.hiY)
			return &m_map[x][y];
		return 0;
	}

	char m_pad00[0x10];
	PathfindCell **m_map;
	IRegion2D m_extent;
	char m_pad24[0xc9c - 0x24];
	PathfindZoneManager m_zoneManager;
	char m_padC9D[0x243f4 - 0xc9d];
	Bool m_wallsChanged;
	Bool m_gatesChanged;
};

// The function-scope loop counters and step variables are Zero Hour style; their
// place in the declaration order decides the order of two spilled reloads.
void Pathfinder::ClassifyObjectFootprint(Object *obj, Bool insert, Bool keepGate)
{
	Int i, j;
	Real ydx = 0.0f, ydy = 0.0f, xdx = 0.0f, xdy = 0.0f;
	const Coord3D *objPos = obj->getPosition();
	Drawable *drawable = obj->getDrawable();
	if (drawable)
	{
		if (insert)
			drawable->createEmbeddedPortals();
		else
			((Gen_00419DC0 *)drawable)->bfmeClear();
	}
	if (obj->getTemplate()->m_kindOf[0] & 0x2000000) // kind 25
		return;
	if (obj->getTemplate()->m_kindOf[0] & 0x1000000) // kind 24
		return;
	if (((BFMEActionThing *)obj)->isKindOf(0x94))
		return;
	if (obj->getTemplate()->m_fenceWidth > 0.0f)
	{
		if (!((BFMEActionThing *)obj)->isKindOf(0x3c))
		{
			classifyFence(obj, insert);
			return;
		}
	}
	if (!insert)
	{
		rva003E3F70(obj);
		removeGoal(obj);
	}
	if (!((BFMEActionThing *)obj)->isKindOf(7))
		return;
	if (obj->isMobile())
		return;
	if (obj->m_geometry.m_isSmall)
		return;
	Bool wall = ((BFMEActionThing *)obj)->isKindOf(0x3b);
	if (wall)
	{
		if (((BFMEActionThing *)obj)->isKindOf(0x95))
			wall = ((Rva004141F0 *)obj->getDrawable())->rva004141F0();
		else if (obj->testStatus(0x4c))
			wall = false;
	}
	if (((Thing *)obj)->getHeightAboveTerrain() > 10.0f && !wall)
		return;
	if (wall && drawable)
	{
		Real z;
		if (!((BfmeOwner1158 *)drawable)->bfmeSubHAny1158((BfmeArg1158 *)&z))
		{
			m_wallsChanged = true;
			ClassifyWall(obj, insert);
			return;
		}
	}
	Bool gate = ((BFMEActionThing *)obj)->isKindOf(0x88) || wall;
	if (gate && !insert)
		m_gatesChanged = true;
	if (insert && ((BFMEActionThing *)obj)->isKindOf(0x77) && ((BFMESelectionStatusBits *)obj)->test(0x5d))
	{
		Int x = (Int)(obj->getPosition()->x * 0.1f), y = (Int)(obj->getPosition()->y * 0.1f);
		for (Int i = -60; i <= 60; ++i)
			for (Int j = -60; j <= 60; ++j)
			{
				PathfindCell *cell = getCell(x + i, y + j);
				if (cell)
					cell->setGate(false);
			}
	}
	BridgeInfo info;
	void *poly;
	if (drawable)
	{
		if (((Rva00413770 *)drawable)->anyAccepts(&info, &poly, 0) ||
		    ((Rva004137E0 *)drawable)->anyAccepts(&info, &poly, 0))
			gate = true;
	}
	Real angle = obj->m_orientation;
	for (Int k = 0; k < (int)(obj->m_geometry.m_shapesEnd - obj->m_geometry.m_shapesBegin); ++k)
	{
		BfmeShapeE15 *shape = ((BfmeObjE15 *)&obj->m_geometry)->bfmeAtE15(k);
		if (!shape->m_enabled || shape->m_offsetZ > 10.0f)
			continue;
		Coord3D pos;
		pos.x = objPos->x;
		pos.y = objPos->y;
		pos.z = objPos->z;
		Real c = cosf(angle), s = sinf(angle);
		((GeometryShape *)shape)->rva0087DB10((Coord3D *)&pos, angle);
		switch (shape->m_type)
		{
		case 2:
		{
			Real halfX = shape->m_majorRadius, halfY = shape->m_minorRadius;
			ydx = s * 5.0f;
			ydy = -(c * 5.0f);
			xdx = c * 5.0f;
			xdy = s * 5.0f;
			Int nx = FastCeil(2.0f * halfX / 5.0f), ny = FastCeil(2.0f * halfY / 5.0f);
			Real tlx = pos.x - halfX * c - halfY * s, tly = pos.y + halfY * c - halfX * s;
			IRegion2D b;
			b.loY = 0x7fffffff;
			b.loX = 0x7fffffff;
			b.hiY = -1;
			b.hiX = -1;
			for (Int iy = 0; iy < ny; ++iy, tlx += ydx, tly += ydy)
			{
				Real x = tlx, y = tly;
				for (Int ix = 0; ix < nx; ++ix, x += xdx, y += xdy)
				{
					Int cx = RealToIntFloor((x + 0.5f) / PATHFIND_CELL_SIZE_F);
					Int cy = RealToIntFloor((y + 0.5f) / PATHFIND_CELL_SIZE_F);
					if (cx >= 0 && cy >= 0 && cx < m_extent.hiX && cy < m_extent.hiY)
					{
						Bool accept = false;
						if (m_map[cx][cy].getLayer() != PathfindCell::LAYER_GROUND)
						{
							if (!gate)
								continue;
							if ((m_map[cx][cy].getType() == PathfindCell::CELL_CLEAR ||
							     m_map[cx][cy].getType() == PathfindCell::CELL_RUBBLE) &&
							    insert)
								accept = true;
							if ((m_map[cx][cy].getType() == PathfindCell::CELL_OBSTACLE ||
							     m_map[cx][cy].getType() == PathfindCell::CELL_RUBBLE) &&
							    !insert)
								accept = true;
							if (!accept)
								continue;
						}
						if (insert)
						{
							if (gate)
							{
								if (m_map[cx][cy].getType() == PathfindCell::CELL_CLIFF ||
								    m_map[cx][cy].getType() == PathfindCell::CELL_RUBBLE)
									((Gen_003F68B0 *)&m_map[cx][cy])->bfmeSetMode(PathfindCell::CELL_CLEAR);
							}
							ICoord2D p;
							p.x = cx;
							p.y = cy;
							m_map[cx][cy].setTypeAsObstacle(obj, false, p);
						}
						else
							((Rva003F7380State *)&m_map[cx][cy])
							    ->resetIfMatching((const Rva003F7380Argument *)obj);
						if (gate && !keepGate)
							m_map[cx][cy].setGate(insert);
						if (cx < b.loX)
							b.loX = cx;
						if (cy < b.loY)
							b.loY = cy;
						b.hiX = (cx > b.hiX) ? cx : b.hiX;
						b.hiY = (cy > b.hiX) ? cy : b.hiY;
					}
				}
			}
			if (b.hiX != -1)
				m_zoneManager.markZonesDirty(&b, false);
			break;
		}
		case 0:
		case 1:
		{
			ICoord2D topLeft, bottomRight;
			Coord2D center, delta;
			Real radius = shape->m_majorRadius, radiusSquared, size;
			IRegion2D b;
			b.loY = 0x7fffffff;
			b.loX = 0x7fffffff;
			b.hiY = -1;
			b.hiX = -1;
			topLeft.x = roundToInt(floor((float)((pos.x - radius) / PATHFIND_CELL_SIZE_F + 0.5f))) - 1;
			topLeft.y = roundToInt(floor((float)((pos.y - radius) / PATHFIND_CELL_SIZE_F + 0.5f))) - 1;
			center.x = pos.x / PATHFIND_CELL_SIZE_F;
			center.y = pos.y / PATHFIND_CELL_SIZE_F;
			size = radius / PATHFIND_CELL_SIZE_F + 0.4f;
			radiusSquared = size * size;
			bottomRight.x = (Int)(topLeft.x + 2 * size + 2);
			bottomRight.y = (Int)(topLeft.y + 2 * size + 2);
			for (j = topLeft.y; j < bottomRight.y; ++j)
				for (i = topLeft.x; i < bottomRight.x; ++i)
				{
					delta.y = j + 0.5f - center.y;
					delta.x = i + 0.5f - center.x;
					if (delta.x * delta.x + delta.y * delta.y <= radiusSquared)
					{
						if (i >= 0 && j >= 0 && i < m_extent.hiX && j < m_extent.hiY)
						{
							if (m_map[i][j].getLayer() != PathfindCell::LAYER_GROUND)
								continue;
							if (insert)
							{
								ICoord2D p;
								p.x = i;
								p.y = j;
								m_map[i][j].setTypeAsObstacle(obj, false, p);
							}
							else
								((Rva003F7380State *)&m_map[i][j])
								    ->resetIfMatching((const Rva003F7380Argument *)obj);
							if (gate)
								m_map[i][j].setGate(insert);
							if (i < b.loX)
								b.loX = i;
							if (j < b.loY)
								b.loY = j;
							b.hiX = (i > b.hiX) ? i : b.hiX;
							b.hiY = (j > b.hiX) ? j : b.hiY;
						}
					}
				}
			if (b.hiX != -1)
				m_zoneManager.markZonesDirty(&b, false);
			break;
		}
		}
	}
	Region2D world;
	((GeometryInfo *)&obj->m_geometry)->get2DBounds(*objPos, obj->m_orientation, world);
	IRegion2D b;
	b.loX = RealToIntFloor(world.lo.x / PATHFIND_CELL_SIZE_F) - 1;
	b.loY = RealToIntFloor(world.lo.y / PATHFIND_CELL_SIZE_F) - 1;
	b.hiX = RealToIntCeil(world.hi.x / PATHFIND_CELL_SIZE_F) + 1;
	b.hiY = RealToIntCeil(world.hi.y / PATHFIND_CELL_SIZE_F) + 1;
	if (b.loX < m_extent.loX)
		b.loX = m_extent.loX;
	if (b.loY < m_extent.loY)
		b.loY = m_extent.loY;
	if (b.loY < m_extent.loY)
		b.loY = m_extent.loY;
	if (b.hiX > m_extent.hiX)
		b.hiX = m_extent.hiX;
	if (b.hiY > m_extent.hiY)
		b.hiY = m_extent.hiY;
	if (!insert)
		for (j = b.loY; j <= b.hiY; ++j)
			for (Int i = b.loX; i <= b.hiX; ++i)
				if (m_map[i][j].m_type == PathfindCell::CELL_IMPASSABLE &&
				    m_map[i][j].getLayer() == PathfindCell::LAYER_GROUND)
					((Gen_003F68B0 *)&m_map[i][j])->bfmeSetMode(PathfindCell::CELL_CLEAR);
	for (j = b.loY; j <= b.hiY; ++j)
		for (Int i = b.loX; i <= b.hiX; ++i)
		{
			if (m_map[i][j].getLayer() != PathfindCell::LAYER_GROUND)
				continue;
			m_map[i][j].setPinched(false);
			if (m_map[i][j].m_type == PathfindCell::CELL_CLEAR)
			{
				Int total = 0, ortho = 0;
				for (Int k = i - 1; k < i + 2; ++k)
				{
					if (k < m_extent.loX || k > m_extent.hiX)
						continue;
					for (Int l = j - 1; l < j + 2; ++l)
					{
						if (l < m_extent.loY || l > m_extent.hiY)
							continue;
						if (k == i && j == l)
							continue;
						if (m_map[k][l].m_type == PathfindCell::CELL_CLEAR)
						{
							++total;
							if (k == i || l == j)
								++ortho;
						}
					}
				}
				if (ortho < 2 || total < 4)
					m_map[i][j].setPinched(true);
			}
		}
	for (Int j = b.loY; j <= b.hiY; ++j)
		for (Int i = b.loX; i <= b.hiX; ++i)
			if (m_map[i][j].getLayer() == PathfindCell::LAYER_GROUND && m_map[i][j].getPinched() &&
			    m_map[i][j].m_type == PathfindCell::CELL_CLEAR)
			{
				((Gen_003F68B0 *)&m_map[i][j])->bfmeSetMode(PathfindCell::CELL_IMPASSABLE);
				m_map[i][j].setPinched(false);
			}
	for (j = b.loY; j <= b.hiY; ++j)
		for (Int i = b.loX; i <= b.hiX; ++i)
		{
			if (m_map[i][j].getLayer() != PathfindCell::LAYER_GROUND)
				continue;
			if (m_map[i][j].m_type == PathfindCell::CELL_CLEAR)
			{
				Bool adjacent = false;
				for (Int k = i - 1; k < i + 2; ++k)
				{
					if (k < m_extent.loX || k > m_extent.hiX)
						continue;
					for (Int l = j - 1; l < j + 2; ++l)
					{
						if (l < m_extent.loY || l > m_extent.hiY)
							continue;
						if (k == i && l == j)
							continue;
						if (k != i && l != j)
							continue;
						if (m_map[k][l].m_type == PathfindCell::CELL_OBSTACLE)
						{
							adjacent = true;
							break;
						}
					}
				}
				if (adjacent)
					m_map[i][j].setPinched(true);
			}
		}
	if (wall && drawable)
	{
		Real z;
		if (((BfmeOwner1158 *)drawable)->bfmeSubHAny1158((BfmeArg1158 *)&z))
			ClassifyWall(obj, insert);
	}
}

// Retail reaches these callees at the addresses below, where the matched bodies
// carry the names on the right.
// 0x004030D0
#pragma comment(linker, "/alternatename:?markZonesDirty@PathfindZoneManager@@QAEXPBUIRegion2D@@_N@Z=?markZonesDirty@PathfindZoneManager@@QAEX_N0@Z")
// 0x004141F0
#pragma comment(linker, "/alternatename:?rva004141F0@Rva004141F0@@QAE_NXZ=?bfmeItemAskAll1158@BfmeOwner1158@@QAEDXZ")

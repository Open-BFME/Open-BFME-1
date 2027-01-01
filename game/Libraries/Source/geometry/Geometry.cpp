// cl: /Igame/GameEngine/Source/Common/System /DNDEBUG /MD /EHs-c- /D_STLP_USE_STATIC_LIB /Igame/GameEngine/Include/Precompiled /Igame/GameEngine/Include/Common/INI /Igame/GameEngine/Include/Common /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWLib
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

// FILE: Geometry.cpp /////////////////////////////////////////////////////////////////////////////
// Author: Steven Johnson, Aug 2002
// Desc:   
///////////////////////////////////////////////////////////////////////////////////////////////////
#include "prerts.h"
#include "ascii_string.h"
#include "coord.h"	// This must go first in EVERY cpp file int the GameEngine

#define DEFINE_GEOMETRY_NAMES

// USER INCLUDES //////////////////////////////////////////////////////////////////////////////////
#include "Geometry.h"
#include "ini.h"
#include "random_value.h"
#include "logic_random_value.h"
#include "../xfer/xfer.h"

#ifdef _INTERNAL
// for occasional debugging...
//#pragma optimize("", off)
//#pragma MESSAGE("************************************** WARNING, optimization disabled for debugging purposes")
#endif

///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

// Trig.cpp's float sine and cosine (retail 0x00873910, 0x00873920).
Real Sin(Real angle);
Real Cos(Real angle);

//=============================================================================
// Reference-returning, so the compiler selects the address of the winner and
// reloads through it, as retail does.
template <class T>
inline const T &bfmeMin(const T &a, const T &b)
{
	return (a < b) ? a : b;
}

template <class T>
inline const T &bfmeMax(const T &a, const T &b)
{
	return (a > b) ? a : b;
}

//=============================================================================
class CRCParameterCheck;
extern CRCParameterCheck *TheCRCParameterCheck;
extern bool g_bfmeDockingTraceActive;
extern "C" void __cdecl bfmeRetailCritterDesyncLog(CRCParameterCheck *sink, const char *format, ...);

// Every collision test below runs against one static geometry placed at a zero
// point (retail 0x0130E918 and 0x0130E908).  Both are still defined by the files
// their data rows name.
extern const Coord3D g_Va0130E908;
struct BfmeStaticAAO;
extern BfmeStaticAAO g_bfmeStaticAAO;

//=============================================================================
// A shape placed in the world: the shape, where it sits and how its owner is
// turned (0x34 bytes).  The collision test builds one for each side of a pair.
// Its EA name is not established.
struct Rva0087F0F0PlacedShape
{
	GeometryShape m_shape;			// +0x00
	GeometryOffset m_position;	// +0x24
	Real m_angle;								// +0x30

	Rva0087F0F0PlacedShape(const Coord3D &position, const GeometryShape &shape, Real angle);
};

//=============================================================================
// The footprint tests for one pair of placed shapes; they follow the parsers.
Bool rva00880C30(const Rva0087F0F0PlacedShape *box, const Rva0087F0F0PlacedShape *otherBox);
Bool rva00880D10(const Rva0087F0F0PlacedShape *round, const Rva0087F0F0PlacedShape *box);
Bool rva00880D90(const Rva0087F0F0PlacedShape *round, const Rva0087F0F0PlacedShape *otherRound);

//=============================================================================
// A rectangle on the ground turned about its centre (0x20 bytes): the footprint
// of a box shape.  Its EA name is not established.
struct Rva008809E0Box2D
{
	Coord2D m_center;						// +0x00
	Coord2D m_axisX;						// +0x08 the box's own x direction
	Coord2D m_axisY;						// +0x10 and its y direction
	Real m_extentX;							// +0x18 half sizes along the two
	Real m_extentY;							// +0x1C

	Rva008809E0Box2D(const Coord2D *center, Real angle, Real extentX, Real extentY);

	Bool contains(const Coord2D *point, Real radius) const;
	Bool rva00880AF0(const Rva008809E0Box2D *other) const;
};

//=============================================================================
static inline Real dot2D(Real ax, Real ay, Real bx, Real by)
{
	return ax * bx + ay * by;
}

static inline Real abs2D(Real x)
{
	return (Real)fabs((double)x);
}

//=============================================================================
inline void vecDiff2D(const Coord3D *a, const Coord3D *b, Coord3D *result)
{
	result->x = a->x - b->x;
	result->y = a->y - b->y;
	result->z = 0.0f;
}

inline Real calcSqrDist2D(const Coord3D *v)
{
	return v->x * v->x + v->y * v->y;
}

//=============================================================================
// (retail 0x0087DAE0)
/*static*/ void GeometryInfo::parseGeometryRotationAnchorOffset( INI* ini, void *instance, void *store, const void* userData )
{
	INI::parseCoord2D(ini, instance, &((GeometryInfo *)store)->m_rotationAnchorOffset, userData);
}

//=============================================================================
static Real calcDotProduct(const Coord3D& a, const Coord3D& b)
{
	return a.x*b.x + a.y*b.y + a.z*b.z;
}

//=============================================================================
// (retail 0x0087DB10)
void GeometryShape::rva0087DB10(Coord3D *pos, Real angle) const
{
	if (m_offset.x == 0.0f && m_offset.y == 0.0f)
	{
		pos->z += m_offset.z;
		return;
	}

	Real c = Cos(angle);
	Real s = Sin(angle);
	pos->x += c * m_offset.x - s * m_offset.y;
	pos->y += s * m_offset.x + c * m_offset.y;
	pos->z += m_offset.z;
}

//=============================================================================
// given an object with this geom, located at 'pos', where is the "center" of the geometry?
// BFME keeps the answer: calcBoundingStuff stores the middle of the shapes' bounds
// at +0x18 and this returns its z (retail 0x0087DBF0).
Real GeometryInfo::getZDeltaToCenterPosition() const
{
	return m_center.z;
}

//=============================================================================
// (retail 0x0087DC00)
void GeometryInfo::get(Coord3D *center)
{
	*center = m_center;
}

//=============================================================================
// (retail 0x0087DC20, 0x0087DC30)
Real GeometryInfo::boxMajorRadius() const
{
	return m_extent24;
}

Real GeometryInfo::boxMinorRadius() const
{
	return m_extent28;
}

//=============================================================================
// Saves or loads a shape's type under its own name (retail 0x0087DC40; DoXfer
// expands it in line).  Its EA spelling is not established.
Xfer &rva0087DC40(Xfer &xfer, GeometryType &type)
{
	return xfer.XferEnum("GeometryType", &type, sizeof(type));
}

//=============================================================================
// Retain the verified math helper that a removed Zero Hour body alone instantiated.
template double sqr<double>(double);

//=============================================================================
// (retail 0x0087DD60)
void GeometryShape::rva0087DD60(Bool enabled)
{
	m_enabled = enabled;
}

//=============================================================================
// (retail 0x0087DD70, 0x0087DD80, 0x0087DDA0)
Coord3D *GeometryInfo::fieldAt44()
{
	return &m_unknown44;
}

void GeometryInfo::setAt44(const Coord3D &point)
{
	(Coord3D &)m_unknown44 = point;
}

void GeometryInfo::setAt50(const Coord3D &point)
{
	(Coord3D &)m_innermostContactPoint = point;
}

//=============================================================================
// (retail 0x0087DDD0)
/*static*/ void GeometryInfo::parseGeometryName( INI* ini, void *instance, void *store, const void* /*userData*/ )
{
	GeometryInfo *geom = (GeometryInfo *)store;
	if (geom->m_shapes.size() != 0)
		INI::parseAsciiString(ini, instance, &geom->m_shapes.back().m_name, NULL);
}

//=============================================================================
// "GeometryActive" (retail 0x0087DE10)
/*static*/ void GeometryInfo::parseGeometryActive( INI* ini, void *instance, void *store, const void* /*userData*/ )
{
	GeometryInfo *geom = (GeometryInfo *)store;
	if (geom->m_shapes.size() != 0)
		INI::parseBool(ini, instance, &geom->m_shapes.back().m_enabled, NULL);
}

//=============================================================================
// "GeometryOffset" (retail 0x0087DE50)
/*static*/ void GeometryInfo::parseGeometryOffset( INI* ini, void *instance, void *store, const void* userData )
{
	GeometryInfo *geom = (GeometryInfo *)store;
	if (geom->m_shapes.size() != 0)
		INI::parseCoord3D(ini, instance, &geom->m_shapes.back().m_offset, userData);
}

//=============================================================================
static Real calcDistSquared(const Coord3D& a, const Coord3D& b)
{
	return sqr(a.x - b.x) + sqr(a.y - b.y) + sqr(a.z - b.z);
}

//=============================================================================
static Real calcPointToLineDistSquared(const Coord3D& pt, const Coord3D& lineStart, const Coord3D& lineEnd)
{
	Coord3D line, lineToPt, closest;

	line.x = lineEnd.x - lineStart.x;
	line.y = lineEnd.y - lineStart.y;
	line.z = lineEnd.z - lineStart.z;

	lineToPt.x = pt.x - lineStart.x;
	lineToPt.y = pt.y - lineStart.y;
	lineToPt.z = pt.z - lineStart.z;

	Real dot = calcDotProduct(lineToPt, line);
	if (dot <= 0.0f)
	{
		// angle is obtuse
		return calcDistSquared(pt, lineStart);
	}

	Real lineLenSqr = calcDistSquared(lineStart, lineEnd);
	DEBUG_ASSERTCRASH(lineLenSqr==calcDotProduct(line,line),("hmm"));
	if (lineLenSqr <= dot)
	{
		return calcDistSquared(pt, lineEnd);
	}

  Real tmp = dot / lineLenSqr;
	
	closest.x = lineStart.x + tmp * line.x;
	closest.y = lineStart.y + tmp * line.y;
	closest.z = lineStart.z + tmp * line.z;

  return calcDistSquared(pt, closest);
}

//=============================================================================
Bool GeometryInfo::isIntersectedByLineSegment(const Coord3D& loc, const Coord3D& from, const Coord3D& to) const
{
	DEBUG_CRASH(("this call does not work properly for nonspheres yet. use with caution."));

	/// @todo srj -- treats everything as a sphere for now. fix.
	Real distSquared = calcPointToLineDistSquared(loc, from, to);
	return distSquared <= sqr(m_boundingSphereRadius);
}

//=============================================================================
// given an object with this geom, how far above the object's canonical position does its max z extend?
// BFME answers with the tallest enabled shape, its offset included (retail 0x0087E000).
Real GeometryInfo::getMaxHeightAbovePosition() const
{
	Real best = 0.0f;

	for (std::vector<GeometryShape>::const_iterator shape = m_shapes.begin(); shape != m_shapes.end(); ++shape)
	{
		if (!shape->m_enabled)
			continue;

		Real height = shape->getMaxHeightAbovePosition();
		best = bfmeMax(height, best);
	}

	return best;
}

//=============================================================================
// given an object with this geom, how far below the object's canonical position does its max z extend?
// (retail 0x0087E070)
Real GeometryInfo::getMaxHeightBelowPosition() const
{
	Real best = 0.0f;

	for (std::vector<GeometryShape>::const_iterator shape = m_shapes.begin(); shape != m_shapes.end(); ++shape)
	{
		if (!shape->m_enabled)
			continue;

		Real below = shape->getMaxHeightBelowPosition();

		best = bfmeMax(below, best);
	}

	return best;
}

//=============================================================================
// (retail 0x0087E0D0)
Bool GeometryInfo::rva0087E0D0(const Coord3D *pos, Real angle, Coord3D *out)
{
	*out = *pos;
	if (m_rotationAnchorOffset.x == 0.0f && m_rotationAnchorOffset.y == 0.0f)
		return false;

	Real s = sinf(angle);
	Real c = cosf(angle);
	out->x += c * m_rotationAnchorOffset.x + s * m_rotationAnchorOffset.y;
	out->y += s * m_rotationAnchorOffset.x + c * m_rotationAnchorOffset.y;
	return true;
}

//=============================================================================
// The shape handed back for an index outside the list (retail 0x012D4CE8): a unit
// sphere, enabled.  Retail holds it as initialised data, with no start-up code;
// its data row still names the file and the placeholder type it was found under.
struct BfmeShapeE15;
extern BfmeShapeE15 g_bfmeBadE15;

// (retail 0x0087E150)
GeometryShape *GeometryInfo::rva0087E150(Int index)
{
	if (index >= 0 && index < m_shapes.size())
		return &m_shapes[index];

	return (GeometryShape *)&g_bfmeBadE15;
}

//=============================================================================
// One shape standing in for all of them (retail 0x0087E190).  A single shape is
// copied out whole.  The loop then gathers a 2D bounds of the enabled boxes and
// bails to the cylinder answer on any other type.  As retail compiled it, the max
// step writes lo instead of hi, so hi stays zero, and the box answer falls through
// into the cylinder answer, which overwrites it.
void GeometryInfo::rva0087E190(GeometryShape &out) const
{
	if (m_shapes.size() == 1)
		out = m_shapes[0];

	Region2D bounds;
	bounds.lo.x = bounds.lo.y = bounds.hi.x = bounds.hi.y = 0.0f;
	Real maxZ = 0.0f;

	for (std::vector<GeometryShape>::const_iterator it = m_shapes.begin(); it != m_shapes.end(); ++it)
	{
		if (!it->m_enabled)
			continue;
		if (it->m_type != GEOMETRY_BOX)
			goto cylinder;
		bounds.lo.x = bfmeMin(bounds.lo.x, it->m_offset.x - it->m_majorRadius);
		bounds.lo.y = bfmeMin(bounds.lo.y, it->m_offset.y - it->m_minorRadius);
		bounds.lo.x = bfmeMax(bounds.hi.x, it->m_offset.x - it->m_majorRadius);
		bounds.lo.y = bfmeMax(bounds.hi.y, it->m_offset.y - it->m_minorRadius);
		maxZ = bfmeMax(maxZ, it->m_height);
	}

	out.m_type = GEOMETRY_BOX;
	out.m_majorRadius = (bounds.hi.x - bounds.lo.x) * 0.5f;
	out.m_minorRadius = (bounds.hi.y - bounds.lo.y) * 0.5f;
	out.m_offset.x = bounds.lo.x + out.m_majorRadius;
	out.m_offset.y = bounds.lo.y + out.m_minorRadius;
	out.m_offset.z = 0.0f;

cylinder:
	out.m_type = GEOMETRY_CYLINDER;
	out.m_majorRadius = m_boundingCircleRadius;
	out.m_minorRadius = m_boundingCircleRadius;
	out.m_height = getMaxHeightAbovePosition();
	out.m_offset = GeometryOffset(0.0f, 0.0f, 0.0f);
}

//=============================================================================
// BFME grows Zero Hour's single-shape bounds over every enabled shape, each
// around its own offset centre (retail 0x0087E370).
void GeometryInfo::get2DBounds(const Coord3D &geomCenter, Real angle, Region2D &bounds) const
{
	Real *upperX = &bounds.hi.x;
	Real *lowerY = &bounds.lo.y;
	bounds.lo.x = geomCenter.x;
	*lowerY = geomCenter.y;
	*upperX = geomCenter.x;
	upperX[1] = geomCenter.y;

	for (std::vector<GeometryShape>::const_iterator it = m_shapes.begin(); it != m_shapes.end(); ++it)
	{
		if (!it->m_enabled)
			continue;

		Coord3D center;
		center.x = geomCenter.x;
		center.y = geomCenter.y;
		center.z = geomCenter.z;
		it->rva0087DB10(&center, angle);

		switch (it->m_type)
		{
		case GEOMETRY_SPHERE:
		case GEOMETRY_CYLINDER:
		{
			bounds.lo.x = bfmeMin(bounds.lo.x, center.x - it->m_majorRadius);
			*lowerY = bfmeMin(*lowerY, center.y - it->m_majorRadius);
			*upperX = bfmeMax(*upperX, center.x + it->m_majorRadius);
			bounds.hi.y = bfmeMax(bounds.hi.y, center.y + it->m_majorRadius);
			break;
		}

		case GEOMETRY_BOX:
		{
			Real c = (Real)cos(angle);
			Real s = (Real)sin(angle);
			Real exc = it->m_majorRadius * c;
			Real eyc = it->m_minorRadius * c;
			Real exs = it->m_majorRadius * s;
			Real eys = it->m_minorRadius * s;
			Real x, y;

			x = center.x - exc - eys;
			y = center.y + eyc - exs;
			if (bounds.lo.x > x) bounds.lo.x = x;
			if (*lowerY > y) *lowerY = y;
			if (*upperX < x) *upperX = x;
			if (bounds.hi.y < y) bounds.hi.y = y;

			x = center.x + exc - eys;
			y = center.y + eyc + exs;
			if (bounds.lo.x > x) bounds.lo.x = x;
			if (*lowerY > y) *lowerY = y;
			if (*upperX < x) *upperX = x;
			if (bounds.hi.y < y) bounds.hi.y = y;

			x = center.x + exc + eys;
			y = center.y - eyc + exs;
			if (bounds.lo.x > x) bounds.lo.x = x;
			if (*lowerY > y) *lowerY = y;
			if (*upperX < x) *upperX = x;
			if (bounds.hi.y < y) bounds.hi.y = y;

			x = center.x - exc + eys;
			y = center.y - eyc - exs;
			if (bounds.lo.x > x) bounds.lo.x = x;
			if (*lowerY > y) *lowerY = y;
			if (*upperX < x) *upperX = x;
			if (bounds.hi.y < y) bounds.hi.y = y;
			break;
		}
		}
	}
}

//=============================================================================
// Bounds of every enabled shape (retail 0x0087E650).  A sphere spans its major
// radius on all three axes; a cylinder and a box sit on their offset z and rise
// by their height, and a box uses its minor radius across y.
// The two Coord3D halves and their zero() calls are load-bearing: six scalar
// stores give a different register set.
void GeometryInfo::rva0087E650(Rva0087E650Bounds *bounds)
{
	bounds->lo.zero();
	bounds->hi.zero();

	for (std::vector<GeometryShape>::const_iterator it = m_shapes.begin(); it != m_shapes.end(); ++it)
	{
		if (!it->m_enabled)
			continue;

		switch (it->m_type)
		{
		case GEOMETRY_SPHERE:
			bounds->lo.x = bfmeMin(bounds->lo.x, it->m_offset.x - it->m_majorRadius);
			bounds->lo.y = bfmeMin(bounds->lo.y, it->m_offset.y - it->m_majorRadius);
			bounds->lo.z = bfmeMin(bounds->lo.z, it->m_offset.z - it->m_majorRadius);
			bounds->hi.x = bfmeMax(bounds->hi.x, it->m_offset.x + it->m_majorRadius);
			bounds->hi.y = bfmeMax(bounds->hi.y, it->m_offset.y + it->m_majorRadius);
			bounds->hi.z = bfmeMax(bounds->hi.z, it->m_offset.z + it->m_majorRadius);
			break;
		case GEOMETRY_CYLINDER:
			bounds->lo.x = bfmeMin(bounds->lo.x, it->m_offset.x - it->m_majorRadius);
			bounds->lo.y = bfmeMin(bounds->lo.y, it->m_offset.y - it->m_majorRadius);
			bounds->lo.z = bfmeMin(bounds->lo.z, it->m_offset.z);
			bounds->hi.x = bfmeMax(bounds->hi.x, it->m_offset.x + it->m_majorRadius);
			bounds->hi.y = bfmeMax(bounds->hi.y, it->m_offset.y + it->m_majorRadius);
			bounds->hi.z = bfmeMax(bounds->hi.z, it->m_offset.z + it->m_height);
			break;
		case GEOMETRY_BOX:
			bounds->lo.x = bfmeMin(bounds->lo.x, it->m_offset.x - it->m_majorRadius);
			bounds->lo.y = bfmeMin(bounds->lo.y, it->m_offset.y - it->m_minorRadius);
			bounds->lo.z = bfmeMin(bounds->lo.z, it->m_offset.z);
			bounds->hi.x = bfmeMax(bounds->hi.x, it->m_offset.x + it->m_majorRadius);
			bounds->hi.y = bfmeMax(bounds->hi.y, it->m_offset.y + it->m_minorRadius);
			bounds->hi.z = bfmeMax(bounds->hi.z, it->m_offset.z + it->m_height);
			break;
		}
	}
}

//=============================================================================
// (retail 0x0087E8D0)
Bool GeometryInfo::usePluralShadowName() const
{
	if (m_shapes.size() != 1)
		return false;

	return m_shapes[0].m_type == GEOMETRY_BOX;
}

//=============================================================================
// Where a shape sits for an object at pos turned by angle: the shape's offset
// turned about the object, added to pos (retail 0x0087E900; GeometryInfo's
// collision test calls it for each pair of shapes).  It returns BFME's Coord3D
// class, whose copy is member by member; GeometryOffset stands in for that class
// until this file moves from coord.h's struct to coord3d.h.
GeometryOffset rva0087E900(const Coord3D *pos, const GeometryShape *shape, Real angle)
{
	Real s = sinf(angle);
	Real c = cosf(angle);
	Coord3D offset;
	offset.set(shape->m_offset.x, shape->m_offset.y, shape->m_offset.z);
	Real x = offset.x;
	offset.x = x * c - offset.y * s;
	offset.y = offset.y * c + x * s;
	Coord3D result;
	result.set(pos);
	result.add(&offset);
	return result;
}

//=============================================================================
// (retail 0x0087EB30)
GeometryShape::GeometryShape(GeometryType type, Real height, Real majorRadius, Real minorRadius, const Coord3D& offset) :
	m_type(type),
	m_height(height),
	m_majorRadius(majorRadius),
	m_minorRadius(type == GEOMETRY_BOX ? minorRadius : majorRadius),
	m_offset(offset),
	m_enabled(true)
{
}

//=============================================================================
// (retail 0x0087EB80)
GeometryShape::GeometryShape() :
	m_type(GEOMETRY_SPHERE),
	m_height(1.0f),
	m_majorRadius(1.0f),
	m_minorRadius(1.0f),
	m_offset(0.0f, 0.0f, 0.0f),
	m_enabled(true)
{
}

//=============================================================================
// The innermost contact point sits above the position at two thirds of the
// geometry's height, and the point at +0x44 is raised to it when it lies lower
// (retail 0x0087EBB0; the height and contact-point parsers call it).
/*static*/ void GeometryInfo::rva0087EBB0(GeometryInfo *geom)
{
	Coord3D top;
	top.x = 0.0f;
	top.y = 0.0f;
	top.z = geom->getMaxHeightAbovePosition() * 0.67f;

	geom->setAt50(top);
	if (geom->fieldAt44()->z < top.z)
		geom->setAt44(top);
}

//=============================================================================
// given an object with this geom, located at 'pos', and another obj with the given
// pos & geom, calc the min and max pitches from this to that.  (retail 0x0087EC20)
void GeometryInfo::calcPitches(const Coord3D& thisPos, const GeometryInfo& that, const Coord3D& thatPos,
	Real& minPitch, Real& maxPitch) const
{
	Coord3D thisCenter;
	getCenterPosition(thisPos, thisCenter);

	Real dxy = sqrt(sqr(thatPos.x - thisCenter.x) + sqr(thatPos.y - thisCenter.y));

	Real dz;

	/** @todo srj -- this could be better, by calcing it for all the corners, not just top-center
		and bottom-center... oh well */
	dz = (thatPos.z + that.getMaxHeightAbovePosition()) - thisCenter.z;
	maxPitch = atan2(dz, dxy);

	Real below = that.getMaxHeightBelowPosition();
	dz = (thatPos.z - below) - thisCenter.z;
	minPitch = atan2(dz, dxy);
}

//=============================================================================
// A version constructed from its two numbers.  Retail's frame for DoXfer comes out
// only when the version is constructed, not assigned field by field, so BFME's
// Xfer::Version has such a constructor; xfer.h does not declare one yet because
// other units still aggregate-initialise it.
struct ConstructedXferVersion : public Xfer::Version
{
	ConstructedXferVersion(unsigned char major, unsigned char minor)
	{
		data[0] = major;
		data[1] = minor;
	}
};

void GeometryInfo::setFlag(Int shape, Bool active)
{
	if (shape >= 0 && shape < m_shapes.size())
		m_shapes[shape].rva0087DD60(active);
}

//=============================================================================
// A shape's reach from the object's position in 2D (retail 0x0087ED00).
Real GeometryShape::rva0087ED00() const
{
	Coord3D offset = {m_offset.x, m_offset.y, m_offset.z};
	Real result = 0.0f;
	switch (m_type)
	{
		case GEOMETRY_SPHERE:
			result = sqrt(sqr(offset.x) + sqr(offset.y)) + m_majorRadius;
			break;
		case GEOMETRY_CYLINDER:
			result = sqrt(sqr(offset.x) + sqr(offset.y)) + m_majorRadius;
			break;
		case GEOMETRY_BOX:
			result = sqrt(sqr(fabs(offset.x) + m_majorRadius) + sqr(fabs(offset.y) + m_minorRadius));
			break;
	}
	return result;
}

//=============================================================================
// A shape's reach from the object's position in 3D (retail 0x0087ED70).
Real GeometryShape::rva0087ED70() const
{
	Real result = 0.0f;
	switch (m_type)
	{
		case GEOMETRY_SPHERE:
			result = sqrt(sqr(m_offset.x) + sqr(m_offset.y) + sqr(m_offset.z)) + m_majorRadius;
			break;

		case GEOMETRY_CYLINDER:
		{
			Real planar = sqrt(sqr(m_offset.x) + sqr(m_offset.y)) + m_majorRadius;
			Real vertical = fabs(m_offset.z) + m_height * 0.5;
			Real offsetLength = sqrt(sqr(m_offset.x) + sqr(m_offset.y) + sqr(m_offset.z));
			planar = sqr(planar);
			planar += sqr(vertical);
			result = sqrt(planar) + offsetLength;
			break;
		}

		case GEOMETRY_BOX:
		{
			Real x = fabs(m_offset.x) + m_majorRadius;
			Real y = fabs(m_offset.y) + m_minorRadius;
			Real z = fabs(m_offset.z) + m_height * 0.5;
			result = sqrt((sqr(x) + sqr(y)) + sqr(z));
			break;
		}
	}
	return result;
}

//=============================================================================
// Rebuilds the bounding circle and sphere radii as the largest reach of any
// enabled shape, then the centre and the two extents from the shapes' bounds
// (retail 0x0087EE60).
void GeometryInfo::calcBoundingStuff()
{
	m_boundingCircleRadius = 0.0f;
	m_boundingSphereRadius = 0.0f;

	for (std::vector<GeometryShape>::const_iterator it = m_shapes.begin(); it != m_shapes.end(); ++it)
	{
		if (!it->m_enabled)
			continue;
		m_boundingCircleRadius = bfmeMax(m_boundingCircleRadius, it->rva0087ED00());
		m_boundingSphereRadius = bfmeMax(m_boundingSphereRadius, it->rva0087ED70());
	}

	Rva0087E650Bounds bounds;
	rva0087E650(&bounds);
	m_center.zero();
	m_center.x = (bounds.hi.x + bounds.lo.x) * 0.5f;
	m_center.y = (bounds.hi.y + bounds.lo.y) * 0.5f;
	m_center.z = (bounds.hi.z + bounds.lo.z) * 0.5f;
	m_extent24 = bfmeMax(bounds.hi.x, -bounds.lo.x);
	m_extent28 = bfmeMax(bounds.hi.y, -bounds.hi.y);
}

//=============================================================================
// (retail 0x0087F0F0)
Rva0087F0F0PlacedShape::Rva0087F0F0PlacedShape(const Coord3D &position, const GeometryShape &shape, Real angle) :
	m_shape(shape),
	m_position(position),
	m_angle(angle)
{
}

//=============================================================================
// (retail 0x0087F160)
/*static*/ void GeometryInfo::parseGeometryIsSmall( INI* ini, void * /*instance*/, void *store, const void* /*userData*/ )
{
	GeometryInfo *geom = (GeometryInfo *)store;
	geom->m_isSmall = INI::scanBool(ini->getNextToken());
	geom->calcBoundingStuff();
}

//=============================================================================
// The dimension fields apply to the shape declared last (retail 0x0087F180).
/*static*/ void GeometryInfo::parseGeometryHeight( INI* ini, void * /*instance*/, void *store, const void* /*userData*/ )
{
	GeometryInfo *geom = (GeometryInfo *)store;
	if (geom->m_shapes.size() != 0)
		geom->m_shapes.back().m_height = INI::scanReal(ini->getNextToken());
	geom->calcBoundingStuff();
	rva0087EBB0(geom);
}

//=============================================================================
// (retail 0x0087F1D0)
/*static*/ void GeometryInfo::parseGeometryMajorRadius( INI* ini, void * /*instance*/, void *store, const void* /*userData*/ )
{
	GeometryInfo *geom = (GeometryInfo *)store;
	if (geom->m_shapes.size() != 0)
		geom->m_shapes.back().m_majorRadius = INI::scanReal(ini->getNextToken());
	geom->calcBoundingStuff();
}

//=============================================================================
// (retail 0x0087F220)
/*static*/ void GeometryInfo::parseGeometryMinorRadius( INI* ini, void * /*instance*/, void *store, const void* /*userData*/ )
{
	GeometryInfo *geom = (GeometryInfo *)store;
	if (geom->m_shapes.size() != 0)
		geom->m_shapes.back().m_minorRadius = INI::scanReal(ini->getNextToken());
	geom->calcBoundingStuff();
}

//=============================================================================
// given an object with this geom, SET how far above the object's canonical position its max z should extend.
// BFME applies Zero Hour's switch to every enabled shape (retail 0x0087F270).
void GeometryInfo::setMaxHeightAbovePosition(Real z)
{
	for (std::vector<GeometryShape>::iterator it = m_shapes.begin(); it != m_shapes.end(); ++it)
	{
		if (!it->m_enabled)
			continue;

		switch(it->m_type)
		{
			case GEOMETRY_SPHERE:
				it->m_majorRadius = z;
				break;

			case GEOMETRY_BOX:
			case GEOMETRY_CYLINDER:
				it->m_height = z;
				break;
		};
	}

	calcBoundingStuff();
}

//=============================================================================
void GeometryInfo::expandFootprint(Real radius)
{
	for (std::vector<GeometryShape>::iterator it = m_shapes.begin(); it != m_shapes.end(); ++it)
	{
		if (it->m_enabled)
		{
			it->m_majorRadius += radius;
			it->m_minorRadius += radius;
		}
	}
	calcBoundingStuff();
}

//=============================================================================
// (retail 0x0087F2F0)
Bool GeometryInfo::CollidesWith(const Coord3D &thisPosition, Real thisAngle,
	const GeometryInfo &otherGeometry, const Coord3D &otherPosition, Real otherAngle) const
{
	Bool result = false;

	for (std::vector<GeometryShape>::const_iterator thisShape = m_shapes.begin(); thisShape != m_shapes.end(); ++thisShape)
	{
		if (!thisShape->m_enabled)
			continue;
		if (result)
			break;

		GeometryOffset thisCenter = rva0087E900(&thisPosition, thisShape, thisAngle);

		for (std::vector<GeometryShape>::const_iterator thatShape = otherGeometry.m_shapes.begin(); thatShape != otherGeometry.m_shapes.end(); ++thatShape)
		{
			if (!thatShape->m_enabled)
				continue;
			if (result)
				break;

			GeometryOffset thatCenter = rva0087E900(&otherPosition, thatShape, otherAngle);

			// the two must overlap in height before their footprints are compared
			if (otherPosition.z > thisShape->getMaxHeightAbovePosition() + thisCenter.z)
				continue;
			if (thisCenter.z > thatShape->getMaxHeightAbovePosition() + thatCenter.z)
				continue;

			Rva0087F0F0PlacedShape thisPlaced(thisCenter, *thisShape, thisAngle);
			Rva0087F0F0PlacedShape thatPlaced(thatCenter, *thatShape, otherAngle);

			switch (thisPlaced.m_shape.m_type)
			{
				case GEOMETRY_BOX:
					if (thatPlaced.m_shape.m_type == GEOMETRY_BOX)
						result = rva00880C30(&thisPlaced, &thatPlaced);
					else
						result = rva00880D10(&thatPlaced, &thisPlaced);
					break;

				case GEOMETRY_SPHERE:
				case GEOMETRY_CYLINDER:
					if (thatPlaced.m_shape.m_type == GEOMETRY_BOX)
						result = rva00880D10(&thisPlaced, &thatPlaced);
					else
						result = rva00880D90(&thisPlaced, &thatPlaced);
					break;
			}
		}
	}

	return result;
}

//=============================================================================
// (retail 0x0087F590)
Bool GeometryInfo::getBestContactPoint(Coord3D *out, const Coord3D *callerPos, const char *label,
	Int preference, Int seed, Bool skipCollideTest) const
{
	if (g_bfmeDockingTraceActive && callerPos && TheCRCParameterCheck)
		bfmeRetailCritterDesyncLog(TheCRCParameterCheck,
			"        GeometryInfo::getBestContactPoint, callerPos=%g,%g,%g, label=%s, pref=%d, seed=%d, skipCollideTest=%d, m_innermostContactPoint=%g,%g,%g",
			callerPos->x, callerPos->y, callerPos->z, label ? label : "NONE", preference, seed,
			skipCollideTest ? "TRUE" : "FALSE",
			m_innermostContactPoint.x, m_innermostContactPoint.y, m_innermostContactPoint.z);

	*out = m_innermostContactPoint;

	switch (preference)
	{
		case 3:
		{
			Int count = (Int)m_records.size();
			if (count >= 2)
			{
				// a point between two neighbouring contact points, chosen by the seed
				Int index = seed % (count - 1);
				GeometryOffset first = m_records[index].m_position;
				GeometryOffset second = m_records[index + 1].m_position;
				Real t = (Real)((seed >> 8) & 255);
				t *= (1.0f / 255.0f);
				first.x *= t;
				first.y *= t;
				first.z *= t;
				Real inverse = 1.0f - t;
				second.x *= inverse;
				second.y *= inverse;
				second.z *= inverse;
				first.x += second.x;
				first.y += second.y;
				first.z += second.z;
				*out = first;
			}

			if (out->z > getMaxHeightAbovePosition())
				out->z = getMaxHeightAbovePosition();

			if (!skipCollideTest &&
				!CollidesWith(g_Va0130E908, 0.0f, *(const GeometryInfo *)&g_bfmeStaticAAO, *out, 0.0f))
			{
				for (std::vector<GeometryShape>::const_iterator shape = m_shapes.begin(); shape != m_shapes.end(); ++shape)
				{
					if (!shape->m_enabled)
						continue;
					out->x = shape->m_offset.x;
					out->y = shape->m_offset.y;
					break;
				}
			}

			if (out->z > getMaxHeightAbovePosition())
				out->z = getMaxHeightAbovePosition();
			else if (out->z < getMaxHeightAbovePosition() * 0.1f)
				out->z = getMaxHeightAbovePosition() * 0.1f;
			return true;
		}

		case 1:
			*out = m_unknown44;
			if (out->z > getMaxHeightAbovePosition())
				out->z = getMaxHeightAbovePosition();
			return true;

		case 0:
		{
			if (callerPos)
			{
				// the nearest contact point carrying the label
				Int count = (Int)m_records.size();
				Int best = count;
				Real bestDistance = 3.402823466e+38f;
				for (Int i = 0; i < count; ++i)
				{
					const ContactPoint *record;
					if (label)
					{
						const AsciiString &name = m_records[i].m_name;
						record = &m_records[i];
						if (name.compare(label) != 0)
							continue;
					}
					else
					{
						const AsciiString &name = m_records[i].m_name;
						record = &m_records[i];
						if (name.compare("") != 0)
							continue;
					}

					Coord3D pos = record->m_position;
					if (pos.z > getMaxHeightAbovePosition())
						pos.z = getMaxHeightAbovePosition();

					if (!skipCollideTest &&
						!CollidesWith(g_Va0130E908, 0.0f, *(const GeometryInfo *)&g_bfmeStaticAAO, pos, 0.0f))
						continue;

					Real dx = pos.x - callerPos->x;
					Real dy = pos.y - callerPos->y;
					Real dz = pos.z - callerPos->z;
					Real d = dz * dz + (dx * dx + dy * dy);
					if (d < bestDistance)
					{
						bestDistance = d;
						best = i;
					}
				}

				if (best != count)
				{
					*out = m_records[best].m_position;
					if (out->z > getMaxHeightAbovePosition())
						out->z = getMaxHeightAbovePosition();
					else if (out->z < getMaxHeightAbovePosition() * 0.1f)
						out->z = getMaxHeightAbovePosition() * 0.1f;
					return true;
				}
			}
			break;
		}

		default:
			break;
	}

	return false;
}

//=============================================================================
// (retail 0x0087F9C0)
void GeometryInfo::setFlag(const AsciiString& name, Bool active)
{
	for (std::vector<GeometryShape>::iterator it = m_shapes.begin(); it != m_shapes.end(); ++it)
	{
		if (it->m_name.compare(name) == 0)
			it->rva0087DD60(active);
	}

	calcBoundingStuff();
}

//=============================================================================
// (retail 0x0087FA50)
void GeometryInfo::rva0087FA50(const AsciiString& name, Bool active)
{
	Bool found = active;
	std::vector<GeometryShape>::iterator it;
	for (it = m_shapes.begin(); it != m_shapes.end(); ++it)
	{
		found |= (it->m_name.compare(name) == 0 && it->m_enabled);
	}

	if (!found)
		return;

	for (it = m_shapes.begin(); it != m_shapes.end(); ++it)
	{
		if (it->m_name.compare(name) != 0)
			it->m_enabled = active;
	}
}

//=============================================================================
// "AdditionalGeometry" appends one default shape of the parsed type (retail
// 0x00880020).  Retail holds the INI in a local of its own: the argument's stack
// slot is free by the time the vector grows, and the compiler parks push_back's
// empty tag object there.  How EA spelled that local is not known.
/*static*/ void GeometryInfo::parseAdditionalGeometry( INI* ini, void * /*instance*/, void *store, const void* /*userData*/ )
{
	INI *parser = ini;
	GeometryInfo *geom = (GeometryInfo *)store;
	GeometryShape shape((GeometryType)INI::scanIndexList(parser->getNextToken(), GeometryNames), 1.0f, 1.0f, 1.0f);
	geom->m_shapes.push_back(shape);
	geom->calcBoundingStuff();
}

//=============================================================================
// (retail 0x008800D0)
void GeometryInfo::rva008800D0(const Coord3D *position, const AsciiString *label)
{
	ContactPoint record;
	(Coord3D &)record.m_position = *position;
	record.m_name = *label;
	m_records.push_back(record);
}

//=============================================================================
// (retail 0x00880180)
/*static*/ void GeometryInfo::rva00880180( INI* ini, void * /*instance*/, void *store, const void* /*userData*/ )
{
	AsciiString label("");
	Coord3D pos;
	pos.x = INI::scanReal(ini->getNextSubToken("X"));
	pos.y = INI::scanReal(ini->getNextSubToken("Y"));
	pos.z = INI::scanReal(ini->getNextSubToken("Z"));

	const char *token = ini->getNextTokenOrNull();
	if (token)
		label.StringBase<char>::set(token, (int)strlen(token));

	GeometryInfo *geom = (GeometryInfo *)store;
	geom->rva008800D0(&pos, &label);
	if (geom->fieldAt44()->z < pos.z)
		geom->setAt44(pos);

	rva0087EBB0(geom);
}

//=============================================================================
// "Geometry" starts over with one default shape of the parsed type (retail 0x00880480).
/*static*/ void GeometryInfo::parseGeometryType( INI* ini, void * /*instance*/, void *store, const void* /*userData*/ )
{
	GeometryInfo *geom = (GeometryInfo *)store;
	GeometryType type = (GeometryType)INI::scanIndexList(ini->getNextToken(), GeometryNames);
	geom->m_shapes.resize(1, GeometryShape());
	geom->m_shapes[0].m_type = type;
	geom->calcBoundingStuff();
}

//=============================================================================
// BFME keeps the dimensions in the first shape (retail 0x008804E0).
void GeometryInfo::set(GeometryType type, Bool isSmall, Real height, Real majorRadius, Real minorRadius)
{
	GeometryShape shape(type, height, majorRadius, minorRadius);
	m_isSmall = isSmall;

	if (m_shapes.size() != 1)
		m_shapes.resize(1);
	m_shapes[0] = shape;

	calcBoundingStuff();
}

//=============================================================================
// Version 2 adds each shape's enabled flag.  (retail 0x00880600)
void GeometryInfo::DoXfer( Xfer &xfer )
{
	if (xfer.IsLightCRC())
		return;

	ConstructedXferVersion version(1, 2);
	xfer == version;

	xfer == m_isSmall;

	Int shapeCount = m_shapes.size();
	xfer == shapeCount;
	m_shapes.resize(shapeCount);

	for (Int i = 0; i < shapeCount; ++i)
	{
		GeometryShape& shape = m_shapes[i];
		rva0087DC40(xfer, shape.m_type);
		xfer == shape.m_height;
		xfer == shape.m_majorRadius;
		xfer == shape.m_minorRadius;
		xfer == (Coord3DBase &)shape.m_offset;
		if (version.data[1] > 1)
			xfer == shape.m_enabled;
	}

	xfer == m_boundingCircleRadius;
	xfer == m_boundingSphereRadius;
	xfer == m_extent24;
	xfer == m_extent28;
	xfer == (Coord3DBase &)m_center;
	xfer == (Coord3DBase &)m_unknown44;
	xfer == (Coord3DBase &)m_innermostContactPoint;
}

//=============================================================================
// "GeometryOther" builds a geometry from Key:Value pairs and appends it to a list
// (retail 0x00880780).
/*static*/ void GeometryInfo::parseGeometryOther( INI* ini, void * /*instance*/, void *store, const void* /*userData*/ )
{
	GeometryInfo geom(GEOMETRY_SPHERE, false, 10.0f, 10.0f, 10.0f);

	const char *token = ini->getNextTokenOrNull(ini->getSepsColon());
	if (token)
	{
		GeometryShape& shape = geom.m_shapes[0];
		do
		{
			const char *value = ini->getNextTokenOrNull(ini->getSepsColon());
			if (!value)
				break;

			if (!strcmp(token, "GeomType"))
				shape.m_type = (GeometryType)INI::scanIndexList(value, GeometryNames);
			else if (!strcmp(token, "IsSmall"))
				geom.m_isSmall = INI::scanBool(value);
			else if (!strcmp(token, "Height"))
				shape.m_height = INI::scanReal(value);
			else if (!strcmp(token, "MajorRadius"))
				shape.m_majorRadius = INI::scanReal(value);
			else if (!strcmp(token, "MinorRadius"))
				shape.m_minorRadius = INI::scanReal(value);
			else if (!strcmp(token, "OffsetX"))
				shape.m_offset.x = INI::scanReal(value);
			else if (!strcmp(token, "OffsetY"))
				shape.m_offset.y = INI::scanReal(value);
			else if (!strcmp(token, "OffsetZ"))
				shape.m_offset.z = INI::scanReal(value);

			token = ini->getNextTokenOrNull(ini->getSepsColon());
		} while (token);
	}

	geom.calcBoundingStuff();
	((std::vector<GeometryInfo> *)store)->push_back(geom);
}

//=============================================================================
// (retail 0x008809E0).  Retail takes sine and cosine with one fsincos, which
// this compiler only emits from inline assembly.
Rva008809E0Box2D::Rva008809E0Box2D(const Coord2D *center, Real angle, Real extentX, Real extentY)
{
	m_center.x = center->x;
	m_center.y = center->y;

	Real c;
	Real s;
	__asm
	{
		fld angle
		fsincos
		fstp c
		fstp s
	}

	m_axisY.x = -s;
	m_extentX = extentX;
	m_extentY = extentY;
	m_axisX.x = c;
	m_axisX.y = s;
	m_axisY.y = c;
}

//=============================================================================
// Whether a circle of this radius about the point reaches into the box: the
// point may lie no further than the radius outside any of the four sides
// (retail 0x00880A30).
Bool Rva008809E0Box2D::contains(const Coord2D *point, Real radius) const
{
	Coord2D delta;
	delta.x = point->x - m_center.x;
	delta.y = point->y - m_center.y;

	for (UnsignedInt side = 0; side < 4; ++side)
	{
		Real distance;
		switch (side)
		{
			case 0:
				distance = delta.y * m_axisY.y + delta.x * m_axisY.x - m_extentY;
				break;
			case 1:
				distance = delta.y * m_axisX.y + delta.x * m_axisX.x - m_extentX;
				break;
			case 2:
				distance = -(delta.y * m_axisY.y);
				{
					Real term = delta.x * m_axisY.x;
					term = -term;
					distance += term;
				}
				distance -= m_extentY;
				break;
			case 3:
				distance = -(delta.y * m_axisX.y);
				{
					Real term = delta.x * m_axisX.x;
					term = -term;
					distance += term;
				}
				distance -= m_extentX;
				break;
			default:
				distance = 3.402823466e+38f;
				break;
		}

		if (distance > radius)
			return false;
	}

	return true;
}

//=============================================================================
// Whether two turned rectangles overlap: they do unless one of the four side
// directions separates them (retail 0x00880AF0).
Bool Rva008809E0Box2D::rva00880AF0(const Rva008809E0Box2D *other) const
{
	// Retail reads the other centre's y before its x and only then subtracts.  The
	// two conditional reads force that order and are not EA's code.  The plainer
	// form (a two-float constructor for delta, dot products over Coord2D) gets the
	// delta right but leaves two multiplies with their operands exchanged, 6 bytes.
	Real delta[2];
	Real y = (this ? other->m_center.y : other->m_center.y);
	Real x = (other ? other : other)->m_center.x;
	delta[0] = x - m_center.x;
	delta[1] = y - m_center.y;

	Real coefficients[4];
	coefficients[0] = abs2D(dot2D(other->m_axisX.x, other->m_axisX.y, m_axisX.x, m_axisX.y));
	coefficients[1] = abs2D(dot2D(other->m_axisY.x, other->m_axisY.y, m_axisX.x, m_axisX.y));
	if (abs2D(dot2D(delta[0], delta[1], m_axisX.x, m_axisX.y)) >
			coefficients[1] * other->m_extentY + coefficients[0] * other->m_extentX + m_extentX)
		return false;

	coefficients[2] = abs2D(dot2D(other->m_axisX.x, other->m_axisX.y, m_axisY.x, m_axisY.y));
	coefficients[3] = abs2D(dot2D(other->m_axisY.x, other->m_axisY.y, m_axisY.x, m_axisY.y));
	if (abs2D(dot2D(delta[0], delta[1], m_axisY.x, m_axisY.y)) >
			coefficients[3] * other->m_extentY + coefficients[2] * other->m_extentX + m_extentY)
		return false;

	if (abs2D(dot2D(delta[0], delta[1], other->m_axisX.x, other->m_axisX.y)) >
			coefficients[0] * m_extentX + coefficients[2] * m_extentY + other->m_extentX)
		return false;

	if (abs2D(dot2D(delta[0], delta[1], other->m_axisY.x, other->m_axisY.y)) >
			coefficients[1] * m_extentX + coefficients[3] * m_extentY + other->m_extentY)
		return false;

	return true;
}

//=============================================================================
// box against box (retail 0x00880C30)
Bool rva00880C30(const Rva0087F0F0PlacedShape *box, const Rva0087F0F0PlacedShape *otherBox)
{
	Rva008809E0Box2D footprint((const Coord2D *)&box->m_position, box->m_angle,
		box->m_shape.m_majorRadius, box->m_shape.m_minorRadius);
	Rva008809E0Box2D otherFootprint((const Coord2D *)&otherBox->m_position, otherBox->m_angle,
		otherBox->m_shape.m_majorRadius, otherBox->m_shape.m_minorRadius);

	return footprint.rva00880AF0(&otherFootprint);
}

//=============================================================================
// sphere or cylinder against box (retail 0x00880D10)
Bool rva00880D10(const Rva0087F0F0PlacedShape *round, const Rva0087F0F0PlacedShape *box)
{
	Rva008809E0Box2D footprint((const Coord2D *)&box->m_position, box->m_angle,
		box->m_shape.m_majorRadius, box->m_shape.m_minorRadius);

	return footprint.contains((const Coord2D *)&round->m_position, round->m_shape.m_majorRadius);
}

//=============================================================================
// sphere or cylinder against sphere or cylinder (retail 0x00880D90)
Bool rva00880D90(const Rva0087F0F0PlacedShape *round, const Rva0087F0F0PlacedShape *otherRound)
{
	Coord3D diff;
	vecDiff2D(&otherRound->m_position, &round->m_position, &diff);

	Real distSqr = calcSqrDist2D(&diff);
	Real touchingDistSqr = sqr(round->m_shape.m_majorRadius + otherRound->m_shape.m_majorRadius);
	if (touchingDistSqr < distSqr)
		return false;

	return true;
}

//=============================================================================
// Zero Hour's clipPointToFootprint instantiated clamp<Real>.  Its row at 0x0006C410
// lies outside this unit's range, so retail emitted it from another unit; the
// instantiation stays here only to keep that verified row backed by source.
template Real clamp<Real>(Real, Real, Real);

//=============================================================================
// Zero Hour functions removed from this file.  Each was written against Zero
// Hour's single-shape members, which BFME's GeometryInfo does not have, and
// none has a BFME body located in retail yet:
//
//   getCenterPosition, clipPointToFootprint, isPointInFootprint,
//   makeRandomOffsetWithinFootprint, makeRandomOffsetOnPerimeter,
//   getFootprintArea
//
// tweakExtents and getDescriptiveString were _DEBUG/_INTERNAL only.  BFME's
// Snapshot has no crc; LoadPostProcess and GetSnapshotName are inline (retail
// 0x000FFE10, 0x000FFE20).

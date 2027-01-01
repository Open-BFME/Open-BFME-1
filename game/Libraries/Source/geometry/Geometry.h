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

// FILE: Geometry.h ///////////////////////////////////////////////////////////////////////////////
// Author: Colin Day, November 2001
// Desc:	 Geometry descriptions
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef __GEOMETRY_H_
#define __GEOMETRY_H_

#include "../../../GameEngine/Source/Common/System/base_type.h"
#include "../WWVegas/WWLib/ascii_string.h"
#include "../../../GameEngine/Source/Common/System/snapshot.h"
#include <vector>

class INI;

//-------------------------------------------------------------------------------------------------
/** Geometry type descriptions, keep this in the same order as GeometryNames[] below
	*
	* NOTE: Do *NOT* change the order of these defines unless you update the
	* partition manager ... in particular theCollideTestProcs depend on the 
	* order of this geometry and the fact that the values start at 1
	*/
//-------------------------------------------------------------------------------------------------
enum GeometryType
{
	GEOMETRY_SPHERE = 0,	///< partition/collision testing as sphere. (majorRadius = radius)
	GEOMETRY_CYLINDER,		///< partition/collision testing as cylinder. (majorRadius = radius, height = height)
	GEOMETRY_BOX,					///< partition/collision testing as rectangular box (majorRadius = half len in forward dir; minorRadius = half len in side dir; height = height)

	GEOMETRY_NUM_TYPES,  // keep this last
	GEOMETRY_FIRST = GEOMETRY_SPHERE
};

#ifdef DEFINE_GEOMETRY_NAMES
static const char *GeometryNames[] = 
{
	"SPHERE",		
	"CYLINDER",	
	"BOX",			
	NULL
};
#endif  // end DEFINE_GEOMETRY_NAMES

//-------------------------------------------------------------------------------------------------
#if defined(_DEBUG) || defined(_INTERNAL)
enum ExtentModType
{
	EXTENTMOD_INVALID = 0,
	EXTENTMOD_TYPE = 1,
	EXTENTMOD_MAJOR = 2,
	EXTENTMOD_MINOR = 3,
	EXTENTMOD_HEIGHT = 4,
};
static const Real EXTENT_BIG_CHANGE = 10.0f;
#endif

//-------------------------------------------------------------------------------------------------
/** One shape of a GeometryInfo.  BFME keeps a vector of these where Zero Hour kept one
	* type/height/major/minor set directly in GeometryInfo.  0x24 bytes: the shape loops in
	* Geometry.cpp step by 0x24 and read the type at +0x00, the height at +0x04, the radii at
	* +0x08 and +0x0C, the offset at +0x10 and the enable byte at +0x20. */
//-------------------------------------------------------------------------------------------------
// The offset is zeroed before the name is constructed, so its type constructs itself.
struct GeometryOffset : public Coord3D
{
	GeometryOffset() {}
	GeometryOffset(Real ax, Real ay, Real az) { x = ax; y = ay; z = az; }
	GeometryOffset(const Coord3D& that) { x = that.x; y = that.y; z = that.z; }
	GeometryOffset(const GeometryOffset& that) { x = that.x; y = that.y; z = that.z; }
};

class GeometryShape
{
public:
	GeometryType m_type;				// +0x00
	Real m_height;							// +0x04
	Real m_majorRadius;					// +0x08
	Real m_minorRadius;					// +0x0C
	GeometryOffset m_offset;		// +0x10 from the object's position
	AsciiString m_name;					// +0x1C
	Bool m_enabled;							// +0x20 a disabled shape is skipped by every query

	// Both are defined in Geometry.cpp (retail 0x0087EB80 and 0x0087EB30).
	GeometryShape();
	GeometryShape(GeometryType type, Real height, Real majorRadius, Real minorRadius, const Coord3D& offset);

	GeometryShape(GeometryType type, Real height, Real majorRadius, Real minorRadius)
		: m_type(type), m_height(height), m_majorRadius(majorRadius),
			m_minorRadius(type == GEOMETRY_BOX ? minorRadius : majorRadius), m_offset(0.0f, 0.0f, 0.0f), m_enabled(true)
	{
	}

	// Sets the enabled byte (retail 0x0087DD60).  Its EA name is not established.
	void rva0087DD60(Bool enabled);

	// Adds this shape's offset, turned by angle, to pos (retail 0x0087DB10).  Its EA
	// name is not established.
	void rva0087DB10(Coord3D *pos, Real angle) const;

	// how far above the object's position this one shape reaches (retail 0x0087DBA0)
	Real getMaxHeightAbovePosition() const
	{
		Real height = 0.0f;
		switch (m_type)
		{
			case GEOMETRY_SPHERE:
				height = m_majorRadius;
				break;
			case GEOMETRY_CYLINDER:
			case GEOMETRY_BOX:
				height = m_height;
				break;
		}
		return height + m_offset.z;
	}

	// how far below the object's position this one shape reaches (retail 0x0087DBD0)
	Real getMaxHeightBelowPosition() const
	{
		switch (m_type)
		{
			case GEOMETRY_SPHERE:
				return m_majorRadius;
			case GEOMETRY_CYLINDER:
			case GEOMETRY_BOX:
				return 0.0f;
		}
		return 0.0f;
	}

	// The shape's reach from the object's position in 2D (retail 0x0087ED00) and in
	// 3D (0x0087ED70).  Their names are not established.
	Real rva0087ED00() const;
	Real rva0087ED70() const;
};

// Min corner then max corner of every enabled shape; filled by GeometryInfo::rva0087E650.
struct Rva0087E650Bounds
{
	Coord3D lo, hi;
};

//-------------------------------------------------------------------------------------------------
/** Element of the second vector of a GeometryInfo, 0x10 bytes.  Its role is not established. */
//-------------------------------------------------------------------------------------------------
struct ContactPoint
{
	GeometryOffset m_position;	// +0x00
	AsciiString m_name;					// +0x0C
};

//-------------------------------------------------------------------------------------------------
/** Geometry information */
//-------------------------------------------------------------------------------------------------
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Geometry.h
// BFME layout, 0x5C bytes (Object::lazySet allocates 0x5C for a copy).  Members whose role is
// not established keep their offset as their name.
class GeometryInfo : public Snapshot
{
private:
	Bool m_isSmall;									// +0x04 if true, geometry is assumed to fit in a single partition cell
	Coord2D m_rotationAnchorOffset;	// +0x08 ("GeometryRotationAnchorOffset")

	Real m_boundingCircleRadius;		// +0x10 not in INI file -- size of bounding circle (2d)
	Real m_boundingSphereRadius;		// +0x14 not in INI -- size of bounding sphere (3d)
	GeometryOffset m_center;								// +0x18 middle of the shapes' bounds, relative to the position
	Real m_extent24;								// +0x24
	Real m_extent28;								// +0x28
	std::vector<GeometryShape> m_shapes;		// +0x2C
	std::vector<ContactPoint> m_records;	// +0x38
	GeometryOffset m_unknown44;						// +0x44
	GeometryOffset m_innermostContactPoint;	// +0x50 (the name is in getBestContactPoint's trace text)

	void calcBoundingStuff();

	// Zero Hour computed the centre; BFME adds the stored one to the position.
	void getCenterPosition(const Coord3D& pos, Coord3D& center) const
	{
		center = m_center;
		center.x += pos.x;
		center.y += pos.y;
		center.z += pos.z;
	}

protected:

	// snapshot methods.  Retail defines the first two inline: their only copies are at
	// 0x000FFE10 and 0x000FFE20, outside Geometry.cpp's own range.
	virtual void LoadPostProcess();
	virtual const char *GetSnapshotName();

public:

	// Inline in retail: the selected copies sit at 0x00100580 and 0x001B3C60, in
	// another unit's range, and were built with exception handling.  Compiled that
	// way these two bodies, the compiler's own copy constructor (0x000FFD10) and
	// destructor (0x000FFCA0) reproduce retail byte for byte.  Their ledger rows
	// still name the older per-function files (GeometryInfoConstructor.cpp,
	// GeometryInfoDefaultConstructor.cpp, GeometryInfoCopyConstructor.cpp,
	// R4VptrTailDestructors.cpp); the unit retail emitted them from is not known.
	GeometryInfo(GeometryType type, Bool isSmall, Real height, Real majorRadius, Real minorRadius)
	{
		m_rotationAnchorOffset.x = 0.0f;
		m_rotationAnchorOffset.y = 0.0f;
		set(type, isSmall, height, majorRadius, minorRadius);
		m_unknown44.set(0.0f, 0.0f, height * 0.5f);
		m_innermostContactPoint.zero();
		m_records.clear();
	}

	GeometryInfo()
	{
		m_rotationAnchorOffset.x = 0.0f;
		m_rotationAnchorOffset.y = 0.0f;
		set(GEOMETRY_SPHERE, true, 0.1f, 0.1f, 0.1f);
	}

	virtual void DoXfer( Xfer &xfer );		// public in retail: ?DoXfer@GeometryInfo@@UAEXAAVXfer@@@Z

	static void parseGeometryType( INI* ini, void * /*instance*/, void *store, const void* /*userData*/ );
	static void parseGeometryIsSmall( INI* ini, void * /*instance*/, void *store, const void* /*userData*/ );
	static void parseGeometryHeight( INI* ini, void * /*instance*/, void *store, const void* /*userData*/ );
	static void parseGeometryMajorRadius( INI* ini, void * /*instance*/, void *store, const void* /*userData*/ );
	static void parseGeometryMinorRadius( INI* ini, void * /*instance*/, void *store, const void* /*userData*/ );
	static void parseGeometryActive( INI* ini, void *instance, void *store, const void* /*userData*/ );
	static void parseGeometryOffset( INI* ini, void *instance, void *store, const void* userData );
	static void parseAdditionalGeometry( INI* ini, void * /*instance*/, void *store, const void* /*userData*/ );
	static void parseGeometryOther( INI* ini, void * /*instance*/, void *store, const void* /*userData*/ );

	// "GeometryName" names the shape declared last (retail 0x0087DDD0)
	static void parseGeometryName( INI* ini, void *instance, void *store, const void* userData );

	// The point at +0x44 and the innermost contact point (retail 0x0087DD70,
	// 0x0087DD80, 0x0087DDA0).  Nothing in retail calls them out of line; their EA
	// names are not established.
	Coord3D *fieldAt44();
	void setAt44(const Coord3D &point);
	void setAt50(const Coord3D &point);

	// "GeometryRotationAnchorOffset" (retail 0x0087DAE0)
	static void parseGeometryRotationAnchorOffset( INI* ini, void *instance, void *store, const void* userData );

	// pos moved by the rotation anchor offset turned by angle; false, with out a
	// plain copy of pos, when there is no offset (retail 0x0087E0D0).  Its EA name
	// is not established.
	Bool rva0087E0D0(const Coord3D *pos, Real angle, Coord3D *out);

	// "GeometryContactPoint", "AttackContactPoint" and "SwoopContactPoint": X: Y: Z:
	// and an optional label (retail 0x00880180).  Its EA name is not established.
	static void rva00880180( INI* ini, void * /*instance*/, void *store, const void* /*userData*/ );

	// Refreshes the innermost contact point from the height (retail 0x0087EBB0).  It
	// takes the geometry as an argument, so it is a static member.
	static void rva0087EBB0(GeometryInfo *geom);

	// The shape at an index, or a default shape when the index is out of range
	// (retail 0x0087E150).  WorldBuilder's build names this body
	// GeometryInfo::getGeometryShape; the rename is the EA-name lane's.
	GeometryShape *rva0087E150(Int index);

	// Gives every shape with this name the flag as its enabled state, then
	// refreshes the bounds (retail 0x0087F9C0).  Its EA name is not established.
	void setFlag(const AsciiString& name, Bool active);

	// Whether the geometry is exactly one shape and that shape is a box (retail
	// 0x0087E8D0).  Its EA name is not established.
	Bool usePluralShadowName() const;

	// The two extents calcBoundingStuff keeps at +0x24 and +0x28 (retail 0x0087DC20
	// and 0x0087DC30); callers use them as a single box's half sizes.
	Real boxMajorRadius() const;
	Real boxMinorRadius() const;

	// Copies the centre of the shapes' bounds, relative to the position (retail
	// 0x0087DC00).  Its EA name is not established.
	void get(Coord3D *center);

	// Adds one labelled contact point (retail 0x008800D0).
	void rva008800D0(const Coord3D *position, const AsciiString *label);

	// Whether any enabled shape of this geometry, for an object at thisPosition turned
	// by thisAngle, overlaps any enabled shape of the other (retail 0x0087F2F0).  The
	// name is EA's: WorldBuilder's copy of this body reports "Invalid geometry type in
	// GeometryInfo::CollidesWith."
	Bool CollidesWith(const Coord3D &thisPosition, Real thisAngle,
		const GeometryInfo &otherGeometry, const Coord3D &otherPosition, Real otherAngle) const;

	// Where something approaching from callerPos should touch this geometry
	// (retail 0x0087F590; the name is in its trace text).
	Bool getBestContactPoint(Coord3D *out, const Coord3D *callerPos, const char *label,
		Int preference, Int seed, Bool skipCollideTest) const;

	// Stores a shape's enabled byte by index; nothing in retail calls it (0x0087ECC0).
	void setFlag(Int shape, Bool active);
	// When a shape with this name is enabled, or active is set, gives every shape
	// with a different name that state (retail 0x0087FA50).  WorldBuilder's build
	// names this body GeometryInfo::setActiveAllShapesNotMatchingLabel; the rename
	// is the EA-name lane's.
	void rva0087FA50(const AsciiString& name, Bool active);

	// One shape standing in for all of them (retail 0x0087E190); the partition code
	// asks for it.  Its name is not established.
	void rva0087E190(GeometryShape &out) const;

	// bounds of every enabled shape, relative to the position (retail 0x0087E650)
	void rva0087E650(Rva0087E650Bounds *bounds);

	void set(GeometryType type, Bool isSmall, Real height, Real majorRadius, Real minorRadius);

	inline Bool getIsSmall() const { return m_isSmall; }

	inline Real getBoundingCircleRadius() const { return m_boundingCircleRadius; }
	inline Real getBoundingSphereRadius() const { return m_boundingSphereRadius; }

	Bool isIntersectedByLineSegment(const Coord3D& loc, const Coord3D& from, const Coord3D& to) const;

	// given an object with this geom, how far above the object's canonical position does its max z extend?
	Real getMaxHeightAbovePosition() const;

	// given an object with this geom, how far below the object's canonical position does its max z extend?
	Real getMaxHeightBelowPosition() const;

	// given an object with this geom, how far above/below the object's canonical position is its center?
	Real getZDeltaToCenterPosition() const;

	// given an object with this geom, located at 'pos', and another obj with the given
	// pos & geom, calc the min and max pitches from this to that.
	void calcPitches(const Coord3D& thisPos, const GeometryInfo& that, const Coord3D& thatPos,
		Real& minPitch, Real& maxPitch) const;

	/// expand the 2d footprint
	void expandFootprint(Real radius);

	/// get the 2d bounding box
	void get2DBounds(const Coord3D& geomCenter, Real angle, Region2D& bounds	) const;

	// given an object with this geom, SET how far above the object's canonical position its max z should extend.
	void setMaxHeightAbovePosition(Real z);

};

#endif 


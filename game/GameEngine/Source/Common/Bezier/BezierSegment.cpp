// cl: /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /DBFME_STLP_NODE_ALLOC /Iinputs/reference/shims/stlp_nodealloc /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main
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


#include "PreRTS.h"
#include "Common/BezierSegment.h"
#include "Common/BezFwdIterator.h"

#include <D3DX8Math.h>

// Retail's one-argument resize is owned by Coord3DVectorDefaultResizeThunk.cpp.
// Preserve its 22-byte default-value forwarding body instead of emitting the
// 32-byte Zero Hour variant while instantiating the remaining vector members.
namespace _STL {
// Coord3DVectorFillInsert.cpp supplies the 310-byte retail specialization at 0x000B7AF0.
template <> void vector<Coord3D, allocator<Coord3D> >::_M_fill_insert(Coord3D *, unsigned int, const Coord3D &);
template <> void vector<Coord3D, allocator<Coord3D> >::resize(size_type);
}

template class _STL::vector<Coord3D, _STL::allocator<Coord3D> >;

// Retail BezierSegment::BezierSegment (0x000B6D00) is implemented in BezierSegmentConstructionAndLength.cpp.

//-------------------------------------------------------------------------------------------------
// Select-any COMDAT: a strong definition would collide in the link with the
// inline copy in bezier_segment.cpp.
inline __declspec(noinline) BezierSegment::BezierSegment(Real x0, Real y0, Real z0, 
														 Real x1, Real y1, Real z1, 
														 Real x2, Real y2, Real z2, 
														 Real x3, Real y3, Real z3)
{
	m_controlPoints[0].x = x0;
	m_controlPoints[0].y = y0;
	m_controlPoints[0].z = z0;

	m_controlPoints[1].x = x1;
	m_controlPoints[1].y = y1;
	m_controlPoints[1].z = z1;

	m_controlPoints[2].x = x2;
	m_controlPoints[2].y = y2;
	m_controlPoints[2].z = z2;

	m_controlPoints[3].x = x3;
	m_controlPoints[3].y = y3;
	m_controlPoints[3].z = z3;
}

// Select-any COMDAT: a strong definition would collide in the link with the
// inline copy in bezier_segment.cpp.
inline __declspec(noinline) BezierSegment::BezierSegment(Real cp[12])
{
	m_controlPoints[0].x = cp[0];
	m_controlPoints[0].y = cp[1];
	m_controlPoints[0].z = cp[2];

	m_controlPoints[1].x = cp[3];
	m_controlPoints[1].y = cp[4];
	m_controlPoints[1].z = cp[5];

	m_controlPoints[2].x = cp[6];
	m_controlPoints[2].y = cp[7];
	m_controlPoints[2].z = cp[8];

	m_controlPoints[3].x = cp[9];
	m_controlPoints[3].y = cp[10];
	m_controlPoints[3].z = cp[11];
}

// Select-any COMDAT: a strong definition would collide in the link with the
// inline copy in bezier_segment.cpp.
inline __declspec(noinline) BezierSegment::BezierSegment(const Coord3D& cp0, const Coord3D& cp1, const Coord3D& cp2, const Coord3D& cp3)
{
	m_controlPoints[0] = cp0;
	m_controlPoints[1] = cp1;
	m_controlPoints[2] = cp2;
	m_controlPoints[3] = cp3;
}

// Retail BezierSegment::BezierSegment (0x000B6F00) is implemented in BezierSegmentConstructionAndLength.cpp.


//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
// ?splitSegmentAtT@BezierSegment@@QBEXMAAV1@0@Z
void BezierSegment::splitSegmentAtT(Real tValue, BezierSegment &outSeg1, BezierSegment &outSeg2) const
{
	// I think there are faster ways to do this. Could someone clue me in?

	Coord3D p0p1 = { m_controlPoints[1].x - m_controlPoints[0].x,
									 m_controlPoints[1].y - m_controlPoints[0].y,
									 m_controlPoints[1].z - m_controlPoints[0].z, };

	Coord3D p1p2 = { m_controlPoints[2].x - m_controlPoints[1].x,
									 m_controlPoints[2].y - m_controlPoints[1].y,
									 m_controlPoints[2].z - m_controlPoints[1].z, };

	Coord3D p2p3 = { m_controlPoints[3].x - m_controlPoints[2].x,
									 m_controlPoints[3].y - m_controlPoints[2].y,
									 m_controlPoints[3].z - m_controlPoints[2].z, };

	p0p1.scale(tValue);
	p1p2.scale(tValue);
	p2p3.scale(tValue);

	p0p1.add(&m_controlPoints[0]);
	p1p2.add(&m_controlPoints[1]);
	p2p3.add(&m_controlPoints[2]);

	Coord3D triLeft = { p1p2.x - p0p1.x, 
											p1p2.y - p0p1.y, 
											p1p2.z - p0p1.z, };

	Coord3D triRight = { p2p3.x - p1p2.x, 
											 p2p3.y - p1p2.y, 
											 p2p3.z - p1p2.z, };

	triLeft.scale(tValue);
	triRight.scale(tValue);

	triLeft.add(&p0p1);
	triRight.add(&p1p2);

	outSeg1.m_controlPoints[0] = m_controlPoints[0];
	outSeg1.m_controlPoints[1] = p0p1;
	outSeg1.m_controlPoints[2] = triLeft;
	evaluateBezSegmentAtT(tValue, &outSeg1.m_controlPoints[3]);

	outSeg2.m_controlPoints[0] = outSeg1.m_controlPoints[3];
	outSeg2.m_controlPoints[1] = triRight;
	outSeg2.m_controlPoints[2] = p2p3;
	outSeg2.m_controlPoints[3] = m_controlPoints[3];	
}

//-------------------------------------------------------------------------------------------------
// The Basis Matrix for a bezier segment
// Retail VA 0x012A8380 holds this sixteen-float basis matrix.
const D3DXMATRIX BezierSegment::s_bezBasisMatrix = D3DXMATRIX(
	-1.0f,  3.0f, -3.0f,  1.0f,
	 3.0f, -6.0f,  3.0f,  0.0f,
	-3.0f,  3.0f,  0.0f,  0.0f,
	 1.0f,  0.0f,  0.0f,  0.0f
);

struct ForceBezierSegmentBezierSegmentTag {};
inline void *operator new(unsigned int, void *memory, ForceBezierSegmentBezierSegmentTag *)
{
	return memory;
}

// ?forceBezierSegmentBezierSegment@@YAXPAXMMMMMMMMMMMM@Z absent-from-retail
void forceBezierSegmentBezierSegment(void *memory, Real x0, Real y0, Real z0, 
														 Real x1, Real y1, Real z1, 
														 Real x2, Real y2, Real z2, 
														 Real x3, Real y3, Real z3)
{
	new (memory, (ForceBezierSegmentBezierSegmentTag *)0) BezierSegment(x0, y0, z0, x1, y1, z1, x2, y2, z2, x3, y3, z3);
}

struct ForceBezierSegmentBezierSegment2Tag {};
inline void *operator new(unsigned int, void *memory, ForceBezierSegmentBezierSegment2Tag *)
{
	return memory;
}

// ?forceBezierSegmentBezierSegment2@@YAXPAXQAM@Z absent-from-retail
void forceBezierSegmentBezierSegment2(void *memory, Real cp[12])
{
	new (memory, (ForceBezierSegmentBezierSegment2Tag *)0) BezierSegment(cp);
}

struct ForceBezierSegmentBezierSegment3Tag {};
inline void *operator new(unsigned int, void *memory, ForceBezierSegmentBezierSegment3Tag *)
{
	return memory;
}

// ?forceBezierSegmentBezierSegment3@@YAXPAXABUCoord3D@@111@Z absent-from-retail
void forceBezierSegmentBezierSegment3(void *memory, const Coord3D& cp0, const Coord3D& cp1, const Coord3D& cp2, const Coord3D& cp3)
{
	new (memory, (ForceBezierSegmentBezierSegment3Tag *)0) BezierSegment(cp0, cp1, cp2, cp3);
}

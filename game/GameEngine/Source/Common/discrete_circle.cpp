// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Igame/GameEngine/Include/Precompiled /Igame/Libraries/Source/WWVegas/WWMath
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

// FILE: DiscreteCircle.cpp ////////////////////////////////////////////////////
//-----------------------------------------------------------------------------
//                                                                          
//                       EA Pacific.                          
//                                                                          
//                       Confidential Information                           
//                Copyright (C) 2002 - All Rights Reserved                  
//                                                                          
//-----------------------------------------------------------------------------
//
// Project:   RTS3
//
// File name: DiscreteCircle.cpp
//
// Created:   John McDonald, September 2002
//
// Desc:      ???
//
//-----------------------------------------------------------------------------

#include "prerts.h"
#include "coord.h"
#include "discrete_circle.h"

namespace _STL
{
// Same body as in HorzLineVectorInsertOverflowBody.cpp: STLport's own code, but
// retail calls the twelve-byte copy and fill that carry the Coord3D names.
template <> inline void vector<HorzLine>::_M_insert_overflow(HorzLine *position,
	const HorzLine &value, const __false_type &, size_t fillLength, bool atEnd)
{
	const __false_type &tag = reinterpret_cast<const __false_type &>(atEnd);
	const size_t oldSize = size();
	const size_t length = oldSize + (max)(oldSize, fillLength);

	HorzLine *newStart = this->_M_end_of_storage.allocate(length);
	HorzLine *newFinish = (HorzLine *)__uninitialized_copy(
		(Coord3D *)this->_M_start, (Coord3D *)position, (Coord3D *)newStart, tag);
	if (fillLength == 1)
	{
		_Construct(newFinish, value);
		++newFinish;
	}
	else
		newFinish = (HorzLine *)__uninitialized_fill_n(
			(Coord3D *)newFinish, fillLength, (const Coord3D &)value, tag);
	if (!atEnd)
		newFinish = (HorzLine *)__uninitialized_copy(
			(Coord3D *)position, (Coord3D *)this->_M_finish, (Coord3D *)newFinish, tag);
	_M_clear();
	_M_set(newStart, newFinish, newStart + length);
}
template HorzLine *__uninitialized_copy(HorzLine *, HorzLine *, HorzLine *, const __false_type &);
template HorzLine *__uninitialized_fill_n(HorzLine *, unsigned int, const HorzLine &, const __false_type &);
}

//-------------------------------------------------------------------------------------------------
DiscreteCircle::DiscreteCircle(Int xCenter, Int yCenter, Int radius)
{
	m_yPos = yCenter;
	m_yPosDoubled = (yCenter << 1);
	m_edges.reserve(radius << 1);	// largest that it should ever be.

	generateEdgePairs(xCenter, yCenter, radius);
	removeDuplicates();
}

//-------------------------------------------------------------------------------------------------
void DiscreteCircle::drawCircle(ScanlineDrawFunc functionToDrawWith, void *parmToPass)
{
	for (VecHorzLine::const_iterator it = m_edges.begin(); it != m_edges.end(); ++it) {
		(functionToDrawWith)(it->xStart, it->xEnd, it->yPos, parmToPass);
		if (it->yPos != m_yPos) {
			(functionToDrawWith)(it->xStart, it->xEnd, m_yPosDoubled - it->yPos, parmToPass);
		}
	}
}

//-------------------------------------------------------------------------------------------------
void DiscreteCircle::generateEdgePairs(Int xCenter, Int yCenter, Int radius)
{
	// Uses Bresenham to generate points.
	Int x = 0;
	Int y = radius;
	Int d = (1 - radius) << 1;

	while (y >= 0) {
		HorzLine hl;
		hl.xStart = xCenter - x;
		hl.xEnd		= xCenter + x;
		hl.yPos		= yCenter + y;
		m_edges.push_back(hl);
		
		if (d + y > 0) {
			--y;
			d -= ((y << 1) - 1);
		} 

		if (x > d) {
			++x;
			d += ((x << 1) + 1);
		}
	}
}

//-------------------------------------------------------------------------------------------------
void DiscreteCircle::removeDuplicates()
{
	VecHorzLineIt it, nextIt;
	for ( it = m_edges.begin(); it != m_edges.end(); /* empty */) {
		nextIt = it;
		++nextIt;
		if (nextIt == m_edges.end()) {
			break;
		}

		if (it->yPos == nextIt->yPos) {
			it = m_edges.erase(it);
		} else { 
			++it;
		}
	}
}
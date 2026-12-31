// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main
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

//----------------------------------------------------------------------------
//                                                                          
//                       Westwood Studios Pacific.                          
//                                                                          
//                       Confidential Information                           
//                Copyright (C) 2001 - All Rights Reserved                  
//                                                                          
//----------------------------------------------------------------------------
//
// Project:   Generals
//
// Module:    Debug
//
// File name: DebugDisplay.cpp
//
// Created:   11/13/01 TR
//
//----------------------------------------------------------------------------

//----------------------------------------------------------------------------
//         Includes                                                      
//----------------------------------------------------------------------------

#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?bfmeReportEQH@@YAXPAUBfmeSinkEQH@@PAX1@Z")() throw(...);
extern "C" void __identifier("?bfmeWriteFP@BfmeThingFP@@QAEXPBD@Z")() throw(...);
extern "C" void __identifier("?m@Gen_005bd0d0@@QAEHXZ")() throw(...);
extern "C" void __identifier("?get@Rva005BD0E0Field@@QBEIXZ")() throw(...);
extern "C" void __identifier("?m@Gen_005bd0f0@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?m@Gen_005bd100@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?m@Gen_005bd110@@QAEXH@Z")() throw(...);

// Local BFME vtable layout matching retail 0x0110F898 (12 slots) and 0x0110F8D4 (13 slots)
// without modifying the shared GameClient/DebugDisplay.h header.
class DebugDisplayInterface
{
public:
	enum Color
	{
		WHITE,
		BLACK,
		YELLOW,
		RED,
		GREEN,
		BLUE,
		NUM_COLORS
	};

	BFME_TABLE_BASE
	virtual ~DebugDisplayInterface() {}
	virtual void ddSlot01() = 0;
	virtual void ddSlot02() = 0;
	virtual void setCursorPos( Int x, Int y ) = 0;
	virtual Int  getCursorXPos( void ) = 0;
	virtual Int  getCursorYPos( void ) = 0;
	virtual void ddSlot06() = 0;
	virtual void ddSlot07() = 0;
	virtual void ddSlot08() = 0;
	virtual void ddSlot09() = 0;
	virtual void ddSlot10() = 0;
	virtual void reset( void ) = 0;
};

class DebugDisplay : public DebugDisplayInterface
{
public:
	DebugDisplay();
	virtual ~DebugDisplay() {}

	BFME_TABLE_SLOT(ddSlot01, DebugDisplayInterface, "?bfmeReportEQH@@YAXPAUBfmeSinkEQH@@PAX1@Z")
	BFME_TABLE_SLOT(ddSlot02, DebugDisplayInterface, "?bfmeWriteFP@BfmeThingFP@@QAEXPBD@Z")
	virtual void setCursorPos( Int x, Int y );
	virtual Int  getCursorXPos( void );
	virtual Int  getCursorYPos( void );
	BFME_TABLE_SLOT(ddSlot06, DebugDisplayInterface, "?m@Gen_005bd0d0@@QAEHXZ")
	BFME_TABLE_SLOT(ddSlot07, DebugDisplayInterface, "?get@Rva005BD0E0Field@@QBEIXZ")
	BFME_TABLE_SLOT(ddSlot08, DebugDisplayInterface, "?m@Gen_005bd0f0@@QAEXH@Z")
	BFME_TABLE_SLOT(ddSlot09, DebugDisplayInterface, "?m@Gen_005bd100@@QAEXH@Z")
	BFME_TABLE_SLOT(ddSlot10, DebugDisplayInterface, "?m@Gen_005bd110@@QAEXH@Z")
	virtual void reset( void );

protected:
	virtual void drawText( Int x, Int y, Char *text ) = 0;

public:

	// Kept non-virtual locally so they do not alter the retail 13-slot vtable.
	void printf( Char *format, ... );
	Int  getWidth( void );
	Int  getHeight( void );
	void setTextColor( Color color );
	void setRightMargin( Int rightPos );
	void setLeftMargin( Int leftPos );

protected:
	Color m_textColor;
	Int   m_xPos;
	Int   m_yPos;
	Int   m_width;
	Int   m_height;
	Int   m_rightMargin;
	Int   m_leftMargin;
};

//----------------------------------------------------------------------------
//         Externals                                                     
//----------------------------------------------------------------------------



//----------------------------------------------------------------------------
//         Defines                                                         
//----------------------------------------------------------------------------



//----------------------------------------------------------------------------
//         Private Types                                                     
//----------------------------------------------------------------------------



//----------------------------------------------------------------------------
//         Private Data                                                     
//----------------------------------------------------------------------------



//----------------------------------------------------------------------------
//         Public Data                                                      
//----------------------------------------------------------------------------



//----------------------------------------------------------------------------
//         Private Prototypes                                               
//----------------------------------------------------------------------------



//----------------------------------------------------------------------------
//         Private Functions                                               
//----------------------------------------------------------------------------



//----------------------------------------------------------------------------
//         Public Functions                                                
//----------------------------------------------------------------------------


//============================================================================
// DebugDisplay::DebugDisplay
//============================================================================

// (folded home; DebugDisplayCtorThunk.cpp is deleted)
// (claimed from this file now; the marker here was stale)
DebugDisplay::DebugDisplay()
: m_width(0),
	m_height(0)
{
	reset();
}

//============================================================================
// DebugDisplay::reset
//============================================================================

// (folded home; DebugDisplayCtorThunk.cpp is deleted)
// (claimed from this file now; the marker here was stale)
// BFME's DebugDisplayInterface carries ONE more virtual ahead of the list this
// header declares, so every slot below sits four bytes further along than the
// shared header computes -- retail calls setTextColor at +0x20 where we emit
// +0x1C, and so on for setRightMargin, getWidth and setLeftMargin. Reached with
// a TU-local view rather than by renumbering a header the whole tree includes.
// The constructor inlines reset(), so fixing the slots here fixes both bodies.
class BfmeDebugDisplayVTable
{
public:
	virtual void bfme_extra_slot_00( void ) = 0;		///< vtable +0x00, absent from ZH
	virtual void bfme_destructor( void ) = 0;		///< +0x04
	virtual void bfme_printf( void ) = 0;			///< +0x08
	virtual void setCursorPos( Int x, Int y ) = 0;	///< +0x0C
	virtual Int  getCursorXPos( void ) = 0;			///< +0x10
	virtual Int  getCursorYPos( void ) = 0;			///< +0x14
	virtual Int  getWidth( void ) = 0;				///< +0x18
	virtual Int  getHeight( void ) = 0;				///< +0x1C
	virtual void setTextColor( Color color ) = 0;	///< +0x20
	virtual void setRightMargin( Int rightPos ) = 0;	///< +0x24
	virtual void setLeftMargin( Int leftPos ) = 0;	///< +0x28
};

void DebugDisplay::reset( void )
{
	BfmeDebugDisplayVTable *v = (BfmeDebugDisplayVTable *)this;
	v->setCursorPos( 0, 0 );
	v->setTextColor( WHITE );
	v->setRightMargin( 0 );
	v->setLeftMargin( v->getWidth() );
}
//============================================================================
// DebugDisplay::setCursorPos
//============================================================================

void	DebugDisplay::setCursorPos( Int x, Int y )
{
	m_xPos = x;
	m_yPos = y;
}

//============================================================================
// DebugDisplay::getCursorXPos
//============================================================================

Int		DebugDisplay::getCursorXPos( void )
{
	return m_xPos;
}

//============================================================================
// DebugDisplay::getCursorYPos
//============================================================================

Int		DebugDisplay::getCursorYPos( void )
{
	return m_yPos;
}

//============================================================================
// DebugDisplay::getWidth
//============================================================================

// ?getWidth@DebugDisplay@@ present-unmatched
Int		DebugDisplay::getWidth( void )
{
	return m_width;
}

//============================================================================
// DebugDisplay::getHeight
//============================================================================

// ?getHeight@DebugDisplay@@ present-unmatched
Int		DebugDisplay::getHeight( void )
{
	return m_height;
}

//============================================================================
// DebugDisplay::setTextColor
//============================================================================

// ?setTextColor@DebugDisplay@@ present-unmatched
void	DebugDisplay::setTextColor( Color color )
{
	m_textColor = color;
}	

//============================================================================
// DebugDisplay::setRightMargin
//============================================================================

// ?setRightMargin@DebugDisplay@@ present-unmatched
void	DebugDisplay::setRightMargin( Int rightPos )
{
	m_rightMargin = rightPos;
}

//============================================================================
// DebugDisplay::setLeftMargin
//============================================================================

// ?setLeftMargin@DebugDisplay@@UAEXH@Z present-unmatched
void	DebugDisplay::setLeftMargin( Int leftPos )
{
	m_leftMargin = leftPos;
}

//============================================================================
// DebugDisplay::printf
//============================================================================

// ?printf@DebugDisplay@@ present-unmatched
void	DebugDisplay::printf( Char *format, ...)
{
	va_list args;
	int result;
	static char text[5*1024];

  va_start( args, format );
	result = vsprintf( text, format, args );
  va_end( args );

	if ( result < 0 )
	{
		// error while printing string
		return;
	}

	DEBUG_ASSERTCRASH( result < sizeof(text), ("text overflow in DebugDisplay::printf() - string too long"));

	// find every line and print it
	Char *ptr = text;;
	Char *lineStart = ptr;
	Int lineLen = 0;
	Char ch;

	while ( (ch = *ptr++) != 0 )
	{
		switch ( ch )
		{
			case '\n':
			{
				if ( lineLen > 0 )
				{
					*(ptr -1) = 0; // replace '/n' with null
					drawText( m_rightMargin + m_xPos, m_yPos, lineStart );
					lineLen = 0;
				}
				lineStart = ptr;
				m_yPos++;
				m_xPos = 0;
				break;
			}

			default:
			{
				lineLen++;
				break;
			}
		}
	}

	if ( lineLen > 0 )
	{
		drawText( m_rightMargin + m_xPos, m_yPos, lineStart );
		m_xPos += lineLen;
	}
}

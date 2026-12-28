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

// FILE: W3DDisplayString.h ///////////////////////////////////////////////////
//-----------------------------------------------------------------------------
//                                                                          
//                       Westwood Studios Pacific.                          
//                                                                          
//                       Confidential Information					         
//                Copyright (C) 2001 - All Rights Reserved                  
//                                                                          
//-----------------------------------------------------------------------------
//
// Project:    RTS3
//
// File name:  W3DDisplayString.h
//
// Created:    Colin Day, July 2001
//
// Desc:       Display string W3D implementation, display strings hold
//						 double byte characters and all the data we need to render
//						 those strings to the screen.
//
//-----------------------------------------------------------------------------
///////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef __W3DDISPLAYSTRING_H_
#define __W3DDISPLAYSTRING_H_

// SYSTEM INCLUDES ////////////////////////////////////////////////////////////

// USER INCLUDES //////////////////////////////////////////////////////////////
#include "Common/GameMemory.h"
#include "GameClient/DisplayString.h"
#include "WW3D2/Render2DSentence.h"

#include "../../../../../../game/GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?setColors006F4690@W3DDisplayString@@QAEXHH@Z")() throw(...);
extern "C" void __identifier("?setTextColor@W3DDisplayString@@QAEXPAH@Z")() throw(...);
extern "C" void __identifier("?setDropColor@W3DDisplayString@@QAEXPAH@Z")() throw(...);
extern "C" void __identifier("?drawText006F5170@W3DDisplayString@@IAEXHHHH@Z")() throw(...);
extern "C" void __identifier("?bfmeSetPoint@Bfme5TrackA@@QAEXMM@Z")() throw(...);
extern "C" void __identifier("?bfmeSetPoint@Bfme5TrackB@@QAEXMM@Z")() throw(...);
extern "C" void __identifier("?bfmeAppend@Bfme5TextWidget@@QAEXABUBfme5WideString@@@Z")() throw(...);

// FORWARD REFERENCES /////////////////////////////////////////////////////////
class W3DDisplayStringManager;

// TYPE DEFINES ///////////////////////////////////////////////////////////////

// W3DDisplayString -----------------------------------------------------------
/** */
//-----------------------------------------------------------------------------
class W3DDisplayString : public DisplayString
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( W3DDisplayString, "W3DDisplayString" )

public:

	friend W3DDisplayStringManager;

	W3DDisplayString( void );
	// ~W3DDisplayString( void );  // destructor defined by memory pool

	void reset( void );
	void notifyTextChanged( void );							///< called when text contents change
	void draw( Int x, Int y, Color color, Color dropColor );  ///< render text
	void draw( Int x, Int y, Color color, Color dropColor, Int xDrop, Int yDrop );  ///< render text with the drop shadow being at the offsets passed in
	void getSize( Int *width, Int *height );		///< get render size
	Int	getWidth( Int charPos = -1);
	virtual void draw( Int x, Int y );
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( setColors, W3DDisplayString, "?setColors006F4690@W3DDisplayString@@QAEXHH@Z" )
	BFME_TABLE_SLOT( setTextColor, W3DDisplayString, "?setTextColor@W3DDisplayString@@QAEXPAH@Z" )
	BFME_TABLE_SLOT( setDropColor, W3DDisplayString, "?setDropColor@W3DDisplayString@@QAEXPAH@Z" )
	BFME_TABLE_SLOT( drawText, W3DDisplayString, "?drawText006F5170@W3DDisplayString@@IAEXHHHH@Z" )
	BFME_TABLE_SLOT( bfmeDisplayStringSlot17, W3DDisplayString, "?bfmeSetPoint@Bfme5TrackA@@QAEXMM@Z" )
	BFME_TABLE_SLOT( bfmeDisplayStringSlot18, W3DDisplayString, "?bfmeSetPoint@Bfme5TrackB@@QAEXMM@Z" )
	BFME_TABLE_SLOT( bfmeDisplayStringSlot23, W3DDisplayString, "?bfmeAppend@Bfme5TextWidget@@QAEXABUBfme5WideString@@@Z" )
	void setWordWrap( Int wordWrap );						///< set the word wrap width
	void setWordWrapCentered( Bool isCentered ); ///< If this is set to true, the text on a new line is centered
	void setFont( GameFont *font );							///< set a font for display
	void setUseHotkey( Bool useHotkey, Color hotKeyColor = 0xffffffff );
	void setClipRegion( IRegion2D *region );		///< clip text in this region

protected:

	// BFME retail 0x006F4F50 returns Bool and consumes one out-flag pointer.
	Bool checkForChangedTextData(Bool *needNewPolys);
	// BFME private draw helper at 0x006F5170; four integer stack arguments.
	void drawText006F5170(Int x, Int y, Int xDrop, Int yDrop);

	void checkForChangedTextData( void );  /**< called when we need to update our
																				 render sentence and update extents */
	void usingResources( UnsignedInt frame );  /**< call this whenever display
																						 resources are in use */
	void computeExtents( void );  ///< compupte text width and height

	Render2DSentenceClass m_textRenderer;  ///< for drawing text
	// BFME's Render2DSentenceClass is 0xC bytes bigger than ZH's, so each of
	// the two embedded renderers pushes everything after it: the destructor
	// @0x6F4C50 takes m_textRendererHotKey's address at [esi+0xE0] (ours 0xD4)
	// and m_hotkey's at [esi+0x1B0] (ours 0x198) - +0xC then +0x18 cumulative.
	// Padding the holder rather than the renderer keeps this TU-scoped.
	char _bfme_pad_renderer0[0xC];
	Render2DSentenceClass m_textRendererHotKey;  ///< for drawing text
	char _bfme_pad_renderer1[0xC];
	Bool m_textChanged;  ///< when contents of string change this is TRUE
	Bool m_fontChanged;  ///< when font has chagned this is TRUE
	UnicodeString m_hotkey;		///< holds the current hotkey marker.
	Bool m_useHotKey;
	ICoord2D m_hotKeyPos;
	Color m_hotKeyColor;
	ICoord2D m_textPos;  ///< current text pos set in text renderer
	Color m_currTextColor,  ///< current color used in text renderer
				m_currDropColor;  ///< current color used for shadow in text
	// A further +0x1C lands between m_hotkey and m_size: computeExtents
	// @0x6F5420 writes m_size at [esi+0x1F0]/[esi+0x1F4] where ours gives
	// 0x1BC/0x1C0. What occupies it is unknown; only the offset is proven.
	Int m_bfmeResetFields[6];
	Bool m_bfmeFlag1EC;
	char _bfme_pad_pre_size_tail[3];
	ICoord2D m_size;				///< (width,height) size of rendered text
	IRegion2D m_clipRegion; ///< the clipping region for text
	UnsignedInt m_lastResourceFrame;  ///< last frame resources were used on
	Bool m_bfmeFlag20C;

};

///////////////////////////////////////////////////////////////////////////////
// INLINING ///////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
inline void W3DDisplayString::usingResources( UnsignedInt frame ) { m_lastResourceFrame = frame; }

// EXTERNALS //////////////////////////////////////////////////////////////////

#endif // __W3DDISPLAYSTRING_H_


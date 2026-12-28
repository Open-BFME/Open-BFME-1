// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/display /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad
// stlport
#define Matrix4x4 Matrix4  // BFME renamed it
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

// FILE: Display.cpp //////////////////////////////////////////////////////////
// The implementation of the Display class
// Author: Michael S. Booth, March 2001

#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine

#include "GameClient/Display.h"
#include "GameClient/Mouse.h"
#include "GameClient/VideoPlayer.h"
#include "GameClient/DisplayStringManager.h"
#include "GameClient/GameText.h"
#include "GameClient/GlobalLanguage.h"
//#include "GameLogic/ScriptEngine.h"
//#include "GameLogic/GameLogic.h"

extern void _bfme_debugRecordCallsite(int);

class BFMEIndexBufferDebugStream
{
public:
	virtual BFMEIndexBufferDebugStream *Put_Unsigned(unsigned);
	virtual void Slot04(); virtual void Slot08(); virtual void Slot0C();
	virtual void Slot10(); virtual void Slot14(); virtual void Slot18();
	virtual void Slot1C(); virtual void Slot20(); virtual void Slot24();
	virtual void Slot28(); virtual void Slot2C(); virtual void Slot30();
	virtual void Slot34();
	virtual BFMEIndexBufferDebugStream *Put_String(const char *);
	virtual void Slot3C(); virtual void Slot40(); virtual void Slot44();
	virtual void Slot48();
	virtual BFMEIndexBufferDebugStream *Finish(int);
};

class BFMEIndexBufferDebugClass
{
public:
	virtual void Slot00(); virtual void Slot04(); virtual void Slot08();
	virtual void Slot0C(); virtual void Slot10(); virtual void Slot14();
	virtual void Slot18(); virtual void Slot1C(); virtual void Slot20();
	virtual void Slot24(); virtual void Slot28(); virtual void Slot2C();
	virtual void Slot30(); virtual void Slot34(); virtual void Slot38();
	virtual void Slot3C(); virtual void Slot40(); virtual void Slot44();
	virtual void Slot48(); virtual void Slot4C(); virtual void Slot50();
	virtual void Slot54(); virtual void Slot58(); virtual void Slot5C();
	virtual void Begin_Report();
	virtual void Slot64(); virtual void Slot68();
	virtual BFMEIndexBufferDebugStream *Get_Stream(void *, void *);
};

extern void *g_Rva00F36E5C;

class BfmeSubVM0
{
public:
	virtual int Slot00(); virtual int Slot04(); virtual int Slot08();
	virtual int Slot0C(); virtual int Slot10(); virtual int Slot14();
	virtual int Slot18(); virtual int Slot1C(); virtual int Slot20();
	virtual int Slot24(); virtual int Slot28(); virtual int Slot2C();
	virtual int Slot30(); virtual int Slot34(); virtual int Slot38();
	virtual int Slot3C(); virtual int Slot40();
};

class BfmeStrVM0
{
public:
	virtual int Slot00(); virtual int Slot01(); virtual int Slot02(); virtual int Slot03();
	virtual int Slot04(); virtual int Slot05(); virtual int Slot06(); virtual int Slot07();
	virtual int Slot08(); virtual int Slot09(); virtual int Slot10(); virtual int Slot11();
	virtual int Slot12(); virtual int Slot13(); virtual int Slot14(); virtual int Slot15();
	virtual int Slot16(); virtual int Slot17(); virtual int Slot18(); virtual int Slot19();
	virtual int Slot20(); virtual int Slot21(); virtual int Slot22(); virtual int Slot23();
	virtual int Slot24(); virtual int Slot25(); virtual int Slot26(); virtual int Slot27();
	virtual int Slot28(); virtual int Slot29(); virtual int Slot30(); virtual int Slot31();
	virtual int Slot32(); virtual int Slot33(); virtual int Slot34(); virtual int Slot35();
	virtual int Slot36(); virtual int Slot37(); virtual int Slot38(); virtual int Slot39();
	virtual int Slot40(); virtual int Slot41(); virtual int Slot42(); virtual int Slot43();
	virtual int Slot44(); virtual int Slot45(); virtual int Slot46(); virtual int Slot47();
	virtual int Slot48(); virtual int Slot49(); virtual int Slot50(); virtual int Slot51();
	virtual int Slot52(); virtual int Slot53(); virtual int Slot54(); virtual int Slot55();
	virtual int Slot56(); virtual int Slot57(); virtual int Slot58(); virtual int Slot59();
	virtual bool Slot60();

	void bfmeGoVM0(int);

	char m_pad30[0x30];
	BfmeSubVM0 *m_34;
	void *m_38;
	void *volatile m_3C;
	void *volatile m_40;
	char m_pad44[0x18];
	int volatile m_5C;
	char m_pad60[0xD8];
	int volatile m_138;
};

extern __int64 Counter0040F780;
volatile __int64 g_Va012F1290 = 0;
extern double Interval0040F780;
extern "C" void __identifier("?bfmeMovieThreadWait@@YAHPAVBfmeMovieLockObj@@@Z")() throw(...);

#define g_bfmeClock Counter0040F780
#define g_bfmeClockResult g_Va012F1290
#define g_bfmeClockSeconds Interval0040F780

void BfmeStrVM0::bfmeGoVM0(int state)
{
	if (m_3C || m_40)
		return;

	if (state != 5)
	{
		int divisor = m_34->Slot40() - 2;
		g_bfmeClockResult = g_bfmeClock / divisor;
		g_bfmeClockSeconds = (1.0 / 30.0) / (double)g_bfmeClock * 1000.0;
	}

	m_3C = CreateMutexA(0, 0, 0);
	m_40 = CreateMutexA(0, 1, 0);
	m_138 = 0;

	if (m_40 == 0)
		return;
	if (m_3C == 0)
		return;

	m_5C = state;
	void *thread = CreateThread(0, 0, (unsigned long (__stdcall *)(void *))__identifier("?bfmeMovieThreadWait@@YAHPAVBfmeMovieLockObj@@@Z"), this, 0, 0);
	if (!SetThreadPriority(thread, 2))
	{
		_bfme_debugRecordCallsite(1);
		reinterpret_cast<BFMEIndexBufferDebugClass *>(g_Rva00F36E5C)->Begin_Report();
		BFMEIndexBufferDebugStream *stream = reinterpret_cast<BFMEIndexBufferDebugClass *>(g_Rva00F36E5C)->Get_Stream(0, 0);
		stream->Put_String("Could not set Movie Thread Priority")->Finish(1);
	}

	unsigned long result;
	do
	{
		result = WaitForSingleObject(m_3C, 1);
		if (result == 0)
			ReleaseMutex(m_3C);
	} while (result != 0x102);
}

// BFME's Mouse vtable is four slots wider ahead of setMouseLimits than ZH's
// Mouse.h: setWidth and setHeight both call [vtable+0x44], where the ZH header
// puts it at [vtable+0x34]. Only the one slot is pinned; the rest stay
// anonymous because nothing here needs them.
class BFMERetailMouseVTable
{
public:
	virtual void slot0() = 0;
	virtual void slot1() = 0;
	virtual void slot2() = 0;
	virtual void slot3() = 0;
	virtual void slot4() = 0;
	virtual void slot5() = 0;
	virtual void slot6() = 0;
	virtual void slot7() = 0;
	virtual void slot8() = 0;
	virtual void slot9() = 0;
	virtual void slot10() = 0;
	virtual void slot11() = 0;
	virtual void slot12() = 0;
	virtual void slot13() = 0;
	virtual void slot14() = 0;
	virtual void slot15() = 0;
	virtual void slot16() = 0;
	virtual void setMouseLimits() = 0;
};

// BFME inserts the width/height accessors around the view mutators.  Keep the
// calls in setDisplayMode on the retail slots instead of the shorter ZH View
// declaration, whose vtable layout puts these methods at different offsets.
class BFMERetailTacticalViewVTable
{
public:
	virtual void slot00() = 0;
	virtual void slot01() = 0;
	virtual void slot02() = 0;
	virtual void slot03() = 0;
	virtual void slot04() = 0;
	virtual void slot05() = 0;
	virtual void slot06() = 0;
	virtual void slot07() = 0;
	virtual void slot08() = 0;
	virtual void slot09() = 0;
	virtual void slot0A() = 0;
	virtual void slot0B() = 0;
	virtual void slot0C() = 0;
	virtual void slot0D() = 0;
	virtual void setWidth( Int width ) = 0;            // +0x38
	virtual Int getWidth() = 0;                         // +0x3c
	virtual void setHeight( Int height ) = 0;           // +0x40
	virtual Int getHeight() = 0;                        // +0x44
	virtual void setOrigin( Int x, Int y ) = 0;         // +0x48
	virtual void getOrigin( Int *x, Int *y ) = 0;       // +0x4c
};

// The focused build uses the upstream ZH Display declaration.  BFME adds
// three subsystem slots before the display attributes, so spell these calls
// through the retail vtable shape as well.
class BFMERetailDisplayVTable
{
public:
	virtual void slot00() = 0;
	virtual void slot04() = 0;
	virtual void slot08() = 0;
	virtual void slot0C() = 0;
	virtual void slot10() = 0;
	virtual void slot14() = 0;
	virtual void slot18() = 0;
	virtual void slot1C() = 0;
	virtual void slot20() = 0;
	virtual void setWidth( UnsignedInt width ) = 0;      // +0x24
	virtual void setHeight( UnsignedInt height ) = 0;    // +0x28
};

/// The Display singleton instance.
Display *TheDisplay = NULL;


// ??0Display@@QAE@XZ present-unmatched
Display::Display()
{
	m_viewList = NULL;
	m_width = 0;
	m_height = 0;
	m_bitDepth = 0;
	m_windowed = FALSE;
	m_videoBuffer = NULL;
	m_videoStream = NULL;
	m_debugDisplayCallback = NULL;
	m_debugDisplayUserData = NULL;
	m_debugDisplay = NULL;
	m_letterBoxFadeLevel = 0;
	m_letterBoxEnabled = FALSE;
	m_cinematicText = AsciiString::TheEmptyString;
	m_cinematicFont = NULL;
	m_cinematicTextFrames = 0;  
	m_movieHoldTime	= -1;
	m_copyrightHoldTime = -1;
	m_elapsedMovieTime = 0;
	m_elapsedCopywriteTime = 0;
	m_copyrightDisplayString = NULL;

	// Added by Sadullah Nader
	// Initializations missing and needed
	m_currentlyPlayingMovie.clear();
	m_letterBoxFadeStartTime = 0;
	// End Add
}

/**
 * Destructor for the Display.  Destroy all views attached to it.
 */
// byte-exact reconstruction: ParticleSystemManagerDestructor.cpp owns the retail container destructor.
// ??1Display@@UAE@XZ present-unmatched
Display::~Display()
{

	stopMovie();
	// delete all our views if present
	deleteViews();

}

/**
	* Delete all views in the Display
	*/
void Display::deleteViews( void )
{
	View *v, *next;

	for( v = m_viewList; v; v = next )
	{
		next = v->getNextView();
		delete v;
	}
	m_viewList = NULL;
}

/**
 * Attach the given view to the world
 * @todo Rethink the "attachView" notion...
 */
// ?attachView@Display@@UAEXPAVView@@@Z present-unmatched
void Display::attachView( View *view )
{
	// prepend to head of list
	m_viewList = view->prependViewToList( m_viewList );
}

/**
 * Render all views of the world
 */
void Display::drawViews( void )
{

	for( View *v = m_viewList; v; v = v->getNextView() )
		v->drawView();

}

/**
 * Updates all views of the world.  This forces state variables
   to refresh without actually drawing anything.
 */
// ?updateViews@Display@@UAEXXZ present-unmatched
void Display::updateViews( void )
{

	for( View *v = m_viewList; v; v = v->getNextView() )
		v->updateView();

}

/// Redraw the entire display
// ?draw@Display@@UAEXXZ present-unmatched
void Display::draw( void )
{
	// redraw all views
	drawViews();
	
	// redraw the in-game user interface
	/// @todo Switch between in-game and shell interfaces

}

/** Sets screen resolution/mode*/
Bool Display::setDisplayMode( UnsignedInt xres, UnsignedInt yres, UnsignedInt bitdepth, Bool windowed )
{
	//Get old values
	UnsignedInt oldDisplayHeight=getHeight();
	UnsignedInt oldDisplayWidth=getWidth();
	Int oldViewWidth=
		reinterpret_cast<BFMERetailTacticalViewVTable *>( TheTacticalView )->getWidth();
	Int oldViewHeight=
		reinterpret_cast<BFMERetailTacticalViewVTable *>( TheTacticalView )->getHeight();
	Int oldViewOriginX,oldViewOriginY;
	reinterpret_cast<BFMERetailTacticalViewVTable *>( TheTacticalView )
		->getOrigin(&oldViewOriginX,&oldViewOriginY);

	reinterpret_cast<BFMERetailDisplayVTable *>( this )->setWidth(xres);
	reinterpret_cast<BFMERetailDisplayVTable *>( this )->setHeight(yres);

	//Adjust view to match previous proportions
	reinterpret_cast<BFMERetailTacticalViewVTable *>( TheTacticalView )
		->setWidth((Real)oldViewWidth/(Real)oldDisplayWidth*(Real)xres);
	reinterpret_cast<BFMERetailTacticalViewVTable *>( TheTacticalView )
		->setHeight((Real)oldViewHeight/(Real)oldDisplayHeight*(Real)yres);
	reinterpret_cast<BFMERetailTacticalViewVTable *>( TheTacticalView )
		->setOrigin((Real)oldViewOriginX/(Real)oldDisplayWidth*(Real)xres,
	(Real)oldViewOriginY/(Real)oldDisplayHeight*(Real)yres);
	return TRUE;
}

// Display::setWidth ==========================================================
/** Set the width of the display */
//=============================================================================
void Display::setWidth( UnsignedInt width )
{

	// set the new width
	m_width = width;

	// set the new mouse limits
	if( TheMouse )
		reinterpret_cast<BFMERetailMouseVTable *>(TheMouse)->setMouseLimits();

}  // end setWidth

// Display::setHeight =========================================================
/** Set the height of the display */
//=============================================================================
void Display::setHeight( UnsignedInt height )
{

	// se the new height
	m_height = height;

	// set the new mouse limits
	if( TheMouse )
		reinterpret_cast<BFMERetailMouseVTable *>(TheMouse)->setMouseLimits();

}  // end setHeight

//============================================================================
// Display::playLogoMovie
// minMovieLength is in milliseconds
// minCopyrightLength
//============================================================================

// ?playLogoMovie@Display@@UAEXVAsciiString@@HH@Z present-unmatched
void Display::playLogoMovie( AsciiString movieName, Int minMovieLength, Int minCopyrightLength )
{
	
	stopMovie();

	m_videoStream = TheVideoPlayer->open( movieName );

	if ( m_videoStream == NULL )
	{
		return;
	}
	
	m_currentlyPlayingMovie = movieName;
	m_movieHoldTime = minMovieLength;
	m_copyrightHoldTime = minCopyrightLength;
	m_elapsedMovieTime = timeGetTime();  // we're using time get time becuase legal want's actual "Seconds"
	
	m_videoBuffer = createVideoBuffer();
	if (	m_videoBuffer == NULL || 
				!m_videoBuffer->allocate(	m_videoStream->width(), 
													m_videoStream->height())
		)
	{
		stopMovie();
		return;
	}
	
}

//============================================================================
// Display::playMovie
//============================================================================

// ?playMovie@Display@@UAEXVAsciiString@@@Z present-unmatched
void Display::playMovie( AsciiString movieName)
{
	
	stopMovie();



	m_videoStream = TheVideoPlayer->open( movieName );

	if ( m_videoStream == NULL )
	{
		return;
	}
	
	m_currentlyPlayingMovie = movieName;

	m_videoBuffer = createVideoBuffer();
	if (	m_videoBuffer == NULL || 
				!m_videoBuffer->allocate(	m_videoStream->width(), 
													m_videoStream->height())
		)
	{
		stopMovie();
		return;
	}
	
}

//============================================================================
// Display::stopMovie
//============================================================================

// ?stopMovie@Display@@UAEXXZ present-unmatched
void Display::stopMovie( void )
{
	delete m_videoBuffer;
	m_videoBuffer = NULL;

	if ( m_videoStream )
	{
		m_videoStream->close();
		m_videoStream = NULL;
	}

	if (!m_currentlyPlayingMovie.StringBase<char>::isEmpty()) {
		//TheScriptEngine->notifyOfCompletedVideo(m_currentlyPlayingMovie); // Removing this sync-error cause MDC
		m_currentlyPlayingMovie = AsciiString::TheEmptyString;
	}
	if(m_copyrightDisplayString)
	{
		TheDisplayStringManager->freeDisplayString(m_copyrightDisplayString);
		m_copyrightDisplayString = NULL;
	}
	m_copyrightHoldTime = -1;
	m_movieHoldTime = -1;
}

//============================================================================
// Display::update
//============================================================================

// Retail 0x0040DE00 (502 bytes; Display vtable 0x010F0DC0 slot 5, see
// targets/game/reverse/identity_evidence/0040de00-display-update.md). BFME
// replaced Zero Hour's frame pump with the stream's advance call (slot +0x18)
// and the movie-frame trace shared with MovieFrame0040E9E0.cpp; the hold-time
// logic is Zero Hour's without the copyright display string. On the last frame
// a movie without flag 0x80 stops; with 0x200000 it ramps the playback rate
// down by 0.05 per update after a +0x10C frame delay. The ZH Display.h layout
// differs from BFME's, so the body reads the object through a retail-offset
// view. BFME 2's DisplayMovieUpdateRva0025CC7A.cpp (Display::update) is the
// same body four bytes higher. The 0x80 test is a byte read of the flags.
class Rva0040DE00MovieStream
{
public:
	virtual void slot00(); virtual void slot04(); virtual void slot08();
	virtual void slot0C(); virtual void slot10(); virtual void slot14();
	virtual unsigned advance( int flags );
	virtual void slot1C(); virtual void slot20(); virtual void slot24();
	virtual void slot28(); virtual void slot2C(); virtual void slot30();
	virtual void slot34(); virtual void slot38(); virtual void slot3C();
	virtual void slot40();
	virtual void setRate( float rate );
	virtual float getRate();
};

class Rva0040DE00DisplayView
{
public:
	virtual void slot00(); virtual void slot01(); virtual void slot02(); virtual void slot03();
	virtual void slot04(); virtual void slot05(); virtual void slot06(); virtual void slot07();
	virtual void slot08(); virtual void slot09(); virtual void slot10(); virtual void slot11();
	virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
	virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19();
	virtual void slot20(); virtual void slot21(); virtual void slot22(); virtual void slot23();
	virtual void slot24(); virtual void slot25(); virtual void slot26(); virtual void slot27();
	virtual void slot28(); virtual void slot29(); virtual void slot30(); virtual void slot31();
	virtual void slot32(); virtual void slot33(); virtual void slot34(); virtual void slot35();
	virtual void slot36(); virtual void slot37(); virtual void slot38(); virtual void slot39();
	virtual void slot40(); virtual void slot41(); virtual void slot42(); virtual void slot43();
	virtual void slot44(); virtual void slot45(); virtual void slot46(); virtual void slot47();
	virtual void slot48(); virtual void slot49(); virtual void slot50(); virtual void slot51();
	virtual void slot52(); virtual void slot53(); virtual void slot54(); virtual void slot55();
	virtual void slot56(); virtual void slot57(); virtual void slot58();
	virtual void stopMovie();                           // +0xEC

	char m_pad04[ 0x30 ];
	Rva0040DE00MovieStream *m_videoStream;              // +0x34
	int m_movieFlags;                                   // +0x38
	int m_3C;
	int m_40;
	char m_pad44[ 0x14 ];
	bool m_movieEnded;                                  // +0x58
	char m_pad59[ 0x83 ];
	Int m_movieHoldTime;                                // +0xDC
	Int m_copyrightHoldTime;                            // +0xE0
	UnsignedInt m_elapsedMovieTime;                     // +0xE4
	UnsignedInt m_elapsedCopywriteTime;                 // +0xE8
	char m_padEC[ 0x20 ];
	Int m_fadeOutDelay;                                 // +0x10C
};

class BfmeObjDC { public: void bfmeGoDC(); };
extern "C" UnsignedInt __stdcall bfme_timeGetTime( void );
extern Rva0040DE00MovieStream *g_Va012F1268;
extern Int g_Va012F12B8;
extern __int64 Previous0040E9E0, Current0040E9E0, Elapsed0040E9E0;
extern bool Trace0040E9E0;
extern double Sum0040E9E0;
extern Int Count0040E9E0;

// A per-use cast, not a view pointer local: the local swaps the operands of
// the first hold-time sum.
#define MOVIE_VIEW ( (Rva0040DE00DisplayView *)this )

void Display::update( void )
{
	char text[ 40 ];
	if ( MOVIE_VIEW->m_videoStream && !MOVIE_VIEW->m_40 )
	{
		g_Va012F1268 = MOVIE_VIEW->m_videoStream;
		Elapsed0040E9E0 = Current0040E9E0 - Previous0040E9E0;
		unsigned result = MOVIE_VIEW->m_videoStream->advance( MOVIE_VIEW->m_movieFlags );
		if ( result & 4 )
			++g_Va012F12B8;
		( (BfmeObjDC *)this )->bfmeGoDC();
		if ( Trace0040E9E0 )
		{
			Previous0040E9E0 = Current0040E9E0;
			Sum0040E9E0 += (double)( Current0040E9E0 - Previous0040E9E0 );
			if ( Count0040E9E0++ > 30 )
			{
				Interval0040F780 = ( 1.0 / 30.0 ) / (double)Counter0040F780 * 1000.0;
				sprintf( text, "Avg frame time %4.4f\n", Interval0040F780 * Sum0040E9E0 );
				OutputDebugStringA( text );
				Sum0040E9E0 = 0.0;
				Count0040E9E0 = 0;
			}
		}
		if ( result & 2 )
		{
			if ( MOVIE_VIEW->m_copyrightHoldTime < 0 && MOVIE_VIEW->m_movieHoldTime < 0 )
			{
				MOVIE_VIEW->m_movieEnded = true;
				if ( !( (char)MOVIE_VIEW->m_movieFlags & 0x80 ) )
					MOVIE_VIEW->stopMovie();
				else if ( MOVIE_VIEW->m_movieFlags & 0x200000 )
				{
					if ( MOVIE_VIEW->m_fadeOutDelay <= 0 )
					{
						Real rate = MOVIE_VIEW->m_videoStream->getRate() - 0.05f;
						if ( rate <= 0.0f )
							MOVIE_VIEW->stopMovie();
						else
							MOVIE_VIEW->m_videoStream->setRate( rate );
					}
					else
						--MOVIE_VIEW->m_fadeOutDelay;
				}
			}
			else
			{
				if ( MOVIE_VIEW->m_elapsedCopywriteTime == 0 )
					MOVIE_VIEW->m_elapsedCopywriteTime = bfme_timeGetTime();
				if ( MOVIE_VIEW->m_movieHoldTime + MOVIE_VIEW->m_elapsedMovieTime < bfme_timeGetTime() &&
						MOVIE_VIEW->m_copyrightHoldTime + MOVIE_VIEW->m_elapsedCopywriteTime < bfme_timeGetTime() )
				{
					MOVIE_VIEW->m_movieHoldTime = -1;
					MOVIE_VIEW->m_elapsedMovieTime = 0;
					MOVIE_VIEW->m_elapsedCopywriteTime = 0;
					MOVIE_VIEW->m_copyrightHoldTime = -1;
				}
			}
		}
	}
}

#undef MOVIE_VIEW

//============================================================================
// Display::reset
//============================================================================

// ?reset@Display@@UAEXXZ: retail body 0x40fd90 lives in game/GameEngine/Source/Common/Rva0040FD90Clear.cpp;
// the Zero Hour body here was a second strong definition.
#pragma comment(linker, "/alternatename:?reset@Display@@UAEXXZ=?bfmeClearFD@BfmeObjFD@@QAEXXZ")

//============================================================================
// Display::isMoviePlaying
//============================================================================

// ?isMoviePlaying@Display@@UAE_NXZ present-unmatched
Bool Display::isMoviePlaying(void)
{
	return m_videoStream != NULL && m_videoBuffer != NULL;
}

//============================================================================
// Display::setDebugDisplayCallback
//============================================================================

// ?setDebugDisplayCallback@Display@@UAEXP6AXPAVDebugDisplayInterface@@PAXPAU_iobuf@@@Z1@Z present-unmatched
void Display::setDebugDisplayCallback( DebugDisplayCallback *callback, void *userData )
{
	m_debugDisplayCallback = callback;
	m_debugDisplayUserData = userData;
}

//============================================================================
// Display::getDebugDisplayCallback
//============================================================================

// ?getDebugDisplayCallback@Display@@UAEP6AXPAVDebugDisplayInterface@@PAXPAU_iobuf@@@ZXZ present-unmatched
Display::DebugDisplayCallback *Display::getDebugDisplayCallback()
{
	return m_debugDisplayCallback;
}

// Globals this unit owns, read from the retail image.
// retail 0x012F12B8: int in zero-initialised data
extern "C" unsigned int __identifier("?g_Va012F12B8@@3HA") = 0;

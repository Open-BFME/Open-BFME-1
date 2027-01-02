// cl: /DNDEBUG /MD /EHsc
// readable body of ?initReverseAnimateWindow@ProcessAnimateWindowSlideFromBottomTimed@@UAEXPAVAnimateWindow@@I@Z: game/GameEngine/Source/GameClient/GUI/ProcessAnimateWindow.cpp
// Open-BFME5: convert the retail animation initializer to clean C++.

#include "../../../Include/Common/ScalarTypes.h"



// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include/Lib/BaseType.h
#include "../../../../Libraries/Include/Lib/ICoord2D.h"

struct BFMECoord2D
{
	Real x;
	Real y;

	BFMECoord2D( void ) {}
	BFMECoord2D( Real x_, Real y_ ) : x(x_), y(y_) {}
	BFMECoord2D( const BFMECoord2D &that ) : x(that.x), y(that.y) {}
	~BFMECoord2D( void ) {}
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/GameWindow.h
class GameWindow
{
public:
	Int winSetPosition( Int x, Int y );
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/AnimateWindowManager.h
class AnimateWindow
{
public:
	virtual void unused( void ) = 0;

	GameWindow *getGameWindow( void ) { return m_gameWindow; }
	ICoord2D getRestPos( void ) { return m_restPos; }

private:
	char m_padding[0x1c];
	ICoord2D m_restPos;
	GameWindow *m_gameWindow;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/Display.h
class Display
{
public:
	virtual void slot00( void ) = 0;
	virtual void slot01( void ) = 0;
	virtual void slot02( void ) = 0;
	virtual void slot03( void ) = 0;
	virtual void slot04( void ) = 0;
	virtual void slot05( void ) = 0;
	virtual void slot06( void ) = 0;
	virtual void slot07( void ) = 0;
	virtual void slot08( void ) = 0;
	virtual void slot09( void ) = 0;
	virtual void slot10( void ) = 0;
	virtual UnsignedInt getWidth( void ) = 0;
};

class BFMEAnimateWindowLayout
{
public:
	void setAnimData( ICoord2D startPos, ICoord2D endPos, ICoord2D curPos,
		ICoord2D restPos, BFMECoord2D vel, UnsignedInt startTime,
		UnsignedInt endTime );
};

extern Display *TheDisplay;
extern char g_bfmeInitDYB;
extern unsigned __int64 g_bfmeElapsedDYB;
unsigned __int64 g_Va012ED898 = 0;
extern "C" __declspec(dllimport) UnsignedInt __stdcall timeGetTime( void );

extern "C" __declspec(noinline) UnsignedInt __stdcall bfme_timeGetTime( void )
{
	// BFME's pause-clock state predates the shared Zero Hour declarations.
	if (!g_bfmeInitDYB) {
		const unsigned __int64 elapsed =
			static_cast<unsigned __int64>(timeGetTime()) -
			g_bfmeElapsedDYB;
		g_Va012ED898 = elapsed;
		return static_cast<UnsignedInt>(elapsed);
	}
	return static_cast<UnsignedInt>(g_Va012ED898);
}

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/ProcessAnimateWindow.h
class ProcessAnimateWindowSlideFromBottomTimed
{
public:
	virtual ~ProcessAnimateWindowSlideFromBottomTimed();
	virtual void initAnimateWindow( AnimateWindow * );
	virtual void initReverseAnimateWindow( AnimateWindow *, UnsignedInt );
	virtual Bool updateAnimateWindow( AnimateWindow * );
	virtual Bool reverseAnimateWindow( AnimateWindow * );
	virtual void setMaxDuration( UnsignedInt );

	UnsignedInt m_maxDuration;

private:
	friend void forceProcessAnimateWindowSlideFromBottomTimedDeletingDestructor(const ProcessAnimateWindowSlideFromBottomTimed &);
};

// Instantiation makes MSVC emit the scalar-deleting destructor at 0x00496830. Retail is the PUBLIC
// spelling: ILT 0x00034798 CONFIRMS ??_GProcessAnimateWindowSlideFromBottomTimed@@UAEPAXI@Z and
// CONTRADICTS @@MAE (p=2.74e-03), so the local view declares the dtor public.
// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceProcessAnimateWindowSlideFromBottomTimedDeletingDestructor(const ProcessAnimateWindowSlideFromBottomTimed &that)
{
	ProcessAnimateWindowSlideFromBottomTimed value(that);
}

// ?initReverseAnimateWindow@ProcessAnimateWindowSlideFromBottomTimed@@UAEXPAVAnimateWindow@@I@Z
void ProcessAnimateWindowSlideFromBottomTimed::initReverseAnimateWindow( AnimateWindow *animWin,
	UnsignedInt maxDelay )
{
	ICoord2D restPos = {0,0};
	ICoord2D startPos = {0,0};
	ICoord2D curPos = {0,0};
	ICoord2D endPos = {0,0};
	BFMECoord2D vel(0.0f,0.0f);

	if(!animWin)
		return;

	GameWindow *win = animWin->getGameWindow();
	if(!win)
		return;

	restPos = animWin->getRestPos();
	startPos.x = restPos.x;
	curPos.y = startPos.y = restPos.y;

	Int travelDistance = TheDisplay->getWidth();
	endPos.x = curPos.x = restPos.x;
	endPos.y = restPos.y + travelDistance;

	win->winSetPosition(startPos.x, startPos.y);

	UnsignedInt now = bfme_timeGetTime();
	((BFMEAnimateWindowLayout *)animWin)->setAnimData(startPos, endPos, curPos,
		restPos, vel, now, now + m_maxDuration);
}

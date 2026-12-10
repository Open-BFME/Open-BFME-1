// cl: /DNDEBUG /MD /EHsc
// Clean C++ reconstruction of the retail SlideFromBottom update body.
//
// Identity: AnimateWindowManager::getProcessAnimate selects this processor
// for WIN_ANIMATION_SLIDE_BOTTOM.  The matched constructor at 0x004963B0
// installs ProcessAnimateWindowSlideFromBottom's vtable, and the matched
// reverseAnimateWindow body at 0x004966E0 is the adjacent slot of the same
// class.  The algorithm and virtual ordering are also present in the
// GeneralsMD ProcessAnimateWindow.cpp reference source.

#include "../../../Include/Common/ScalarTypes.h"

// ??1ProcessAnimateWindowSlideFromBottom@@MAE@XZ is pinned at ILT 0x0003EF7C,
// the 5-byte row ?j_0003ef7c@@YAXXZ (game/gen_small/thunks_030.cpp) whose target
// is the matched 7-byte empty destructor at 0x004963F0; nothing defines the
// name here, so bind it to the stub row the census routes it through.
#pragma comment(linker, "/alternatename:??1ProcessAnimateWindowSlideFromBottom@@MAE@XZ=?j_0003ef7c@@YAXXZ")




// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include/Lib/BaseType.h
#include "../../../../Libraries/Include/Lib/ICoord2D.h"

// Coord2D is a two-float value in the upstream BaseType.h.  The explicit
// special members preserve the BFME caller's return-value lifetime shape.
struct Coord2D
{
	Real x;
	Real y;

	Coord2D(void) {}
	Coord2D(const Coord2D &that) : x(that.x), y(that.y) {}
	~Coord2D(void) {}
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/GameWindow.h
class GameWindow
{
public:
	Int winSetPosition(Int x, Int y);
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/AnimateWindowManager.h
class AnimateWindow
{
public:
	virtual void unused(void) = 0;

	UnsignedInt getStartTime(void) { return m_startTime; }
	GameWindow *getGameWindow(void) { return m_gameWindow; }
	ICoord2D getCurPos(void) { return m_curPos; }
	ICoord2D getEndPos(void) { return m_endPos; }
	// The matched 0x00495610 body is out of line.  Keeping its real body
	// visible here lets MSVC reuse the hidden-result temporary without making
	// a second non-inline definition of the already matched member.
	__declspec(noinline) Coord2D getVel(void) { return m_vel; }
	Bool isFinished(void) { return m_isFinished; }
	void setFinished(Bool finished) { m_isFinished = finished; }
	void setCurPos(ICoord2D pos) { m_curPos = pos; }
	void setVel(Coord2D vel) { m_vel = vel; }

private:
	UnsignedInt m_delay;
	ICoord2D m_startPos;
	ICoord2D m_endPos;
	ICoord2D m_curPos;
	ICoord2D m_restPos;
	GameWindow *m_gameWindow;
	Coord2D m_vel;
	UnsignedInt m_startTime;
	UnsignedInt m_endTime;
	unsigned char m_padding[5];
	Bool m_isFinished;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/ProcessAnimateWindow.h
// The Zero Hour base as ProcessAnimateWindow.cpp sees it: its inline
// setMaxDuration is the sixth slot of every processor's vftable.
class ProcessAnimateWindow
{
public:
	ProcessAnimateWindow( void ){};
	virtual ~ProcessAnimateWindow( void ){};

	virtual void initAnimateWindow( AnimateWindow *animWin ) = 0;
	virtual void initReverseAnimateWindow( AnimateWindow *animWin, UnsignedInt maxDelay = 0 ) = 0;
	virtual Bool updateAnimateWindow( AnimateWindow *animWin ) = 0;
	virtual Bool reverseAnimateWindow( AnimateWindow *animWin ) = 0;
	virtual void setMaxDuration(UnsignedInt maxDuration) { }
};

class ProcessAnimateWindowSlideFromBottom : public ProcessAnimateWindow
{
public:
	virtual ~ProcessAnimateWindowSlideFromBottom();
	friend void forceProcessAnimateWindowSlideFromBottomDeletingDestructor(const ProcessAnimateWindowSlideFromBottom &);

public:
	virtual void initAnimateWindow(AnimateWindow *);
	virtual void initReverseAnimateWindow(AnimateWindow *, UnsignedInt);
	virtual Bool updateAnimateWindow(AnimateWindow *);
	virtual Bool reverseAnimateWindow(AnimateWindow *);

private:
	Coord2D m_maxVel;
	Int m_slowDownThreshold;
	Real m_slowDownRatio;
	Real m_speedUpRatio;
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceProcessAnimateWindowSlideFromBottomDeletingDestructor(const ProcessAnimateWindowSlideFromBottom &that)
{
	ProcessAnimateWindowSlideFromBottom value(that);
}

extern "C" UnsignedInt __stdcall bfme_timeGetTime(void);


// ?updateAnimateWindow@ProcessAnimateWindowSlideFromBottom@@UAE_NPAVAnimateWindow@@@Z
Bool ProcessAnimateWindowSlideFromBottom::updateAnimateWindow(AnimateWindow *animWin)
{
	if (!animWin)
		return true;

	if (animWin->isFinished())
		return true;

	if (bfme_timeGetTime() < animWin->getStartTime())
		return false;

	GameWindow *win = animWin->getGameWindow();
	if (!win)
		return true;

	ICoord2D curPos = animWin->getCurPos();
	ICoord2D endPos = animWin->getEndPos();
	Coord2D velocity = animWin->getVel();
	Real &velocityY = velocity.y;
	curPos.y += (Int)velocityY;

	if (curPos.y < endPos.y)
	{
		curPos.y = endPos.y;
		animWin->setFinished(true);
		win->winSetPosition(curPos.x, curPos.y);
		return true;
	}

	win->winSetPosition(curPos.x, curPos.y);
	animWin->setCurPos(curPos);

	if (curPos.y - endPos.y <= m_slowDownThreshold)
		velocityY *= m_slowDownRatio;
	if (velocityY >= -1.0f)
		velocityY = -1.0f;
	animWin->setVel(velocity);
	return false;
}

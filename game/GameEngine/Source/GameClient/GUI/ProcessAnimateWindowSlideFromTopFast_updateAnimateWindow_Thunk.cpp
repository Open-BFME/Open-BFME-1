// ?updateAnimateWindow@ProcessAnimateWindowSlideFromTopFast@@UAE_NPAVAnimateWindow@@@Z
// cl: /DNDEBUG /MD /EHsc
// Retail 0x00497140, 237 bytes. This is a relocation-masked byte twin of
// ProcessAnimateWindowSlideFromTop::updateAnimateWindow at 0x00496130.

#include "../../../Include/Common/ScalarTypes.h"




#include "../../../../Libraries/Include/Lib/ICoord2D.h"

struct Coord2D
{
	Real x;
	Real y;
	Coord2D(void) {}
	Coord2D(const Coord2D &that) : x(that.x), y(that.y) {}
	~Coord2D(void) {}
};

class GameWindow
{
public:
	Int winSetPosition(Int x, Int y);
};

class AnimateWindow
{
public:
	virtual ~AnimateWindow(void);

	UnsignedInt getStartTime(void) { return m_startTime; }
	GameWindow *getGameWindow(void) { return m_gameWindow; }
	const ICoord2D &getCurPos(void) { return m_curPos; }
	const ICoord2D &getEndPos(void) { return m_endPos; }
	Coord2D getVel(void) { return m_vel; }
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
// The Zero Hour base as ProcessAnimateWindow.cpp sees it: it fixes the slot
// order (initAnimateWindow before initReverseAnimateWindow, as retail's
// table holds them) and its inline setMaxDuration is the sixth slot.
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

class ProcessAnimateWindowSlideFromTopFast : public ProcessAnimateWindow
{
public:
	virtual ~ProcessAnimateWindowSlideFromTopFast();

private:
	friend void forceProcessAnimateWindowSlideFromTopFastDeletingDestructor(const ProcessAnimateWindowSlideFromTopFast &);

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

// Instantiation makes MSVC emit the scalar-deleting destructor at 0x00497970. Retail is the PUBLIC
// spelling: ILT 0x0002A6C6 CONFIRMS ??_GProcessAnimateWindowSlideFromTopFast@@UAEPAXI@Z and
// CONTRADICTS @@MAE (p=2.61e-03), so the local view declares the dtor public.
// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceProcessAnimateWindowSlideFromTopFastDeletingDestructor(const ProcessAnimateWindowSlideFromTopFast &that)
{
	ProcessAnimateWindowSlideFromTopFast value(that);
}

extern "C" UnsignedInt __stdcall bfme_timeGetTime(void);

Bool ProcessAnimateWindowSlideFromTopFast::updateAnimateWindow(AnimateWindow *animWin)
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
	Coord2D vel = animWin->getVel();
	curPos.y += (Int)vel.y;

	if (curPos.y > endPos.y)
	{
		curPos.y = endPos.y;
		win->winSetPosition(curPos.x, curPos.y);
		animWin->setFinished(true);
		return true;
	}

	win->winSetPosition(curPos.x, curPos.y);
	animWin->setCurPos(curPos);

	if (endPos.y - curPos.y <= m_slowDownThreshold)
		vel.y *= m_slowDownRatio;

	if (vel.y < 1.0f)
		vel.y = 1.0f;

	animWin->setVel(vel);
	return false;
}

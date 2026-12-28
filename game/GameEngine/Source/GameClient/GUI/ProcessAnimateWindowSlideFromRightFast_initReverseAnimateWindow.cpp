// cl: /DNDEBUG /MD /EHsc
// Clean C++ reconstruction of the manager-selected SlideFromRightFast
// initReverseAnimateWindow virtual (slot 2), retail RVA 0x00497410, 178 bytes.
// The proven identity is the original class and its manager registration;
// fields and helper calls below use the observed AnimateWindow layout.

#include "../../../Include/Common/ScalarTypes/UnsignedInt.h"
#include "../../../Include/Common/ScalarTypes/Int.h"
#include "../../../Include/Common/ScalarTypes/Real.h"
#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?b_004952b0@@YGXPAX@Z")() throw(...);

// Retail mangles this class's Bool virtuals and its Bool setter as `_N`, not `E`: the
// AnimateWindow view here has to spell Bool the way the class really does or every
// reference it makes lands on a name no definition carries (`?setFinished@AnimateWindow@@
// QAEXE@Z`, `?updateAnimateWindow@ProcessAnimateWindowSlideFromRightFast@@UAEEPAVAnimateWindow@@@Z`).
typedef bool Bool;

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
	Int winGetPosition(Int *x, Int *y);
};

class AnimateWindow
{
public:
	virtual void unused(void) = 0;

	UnsignedInt getDelay(void) const { return m_delay; }
	GameWindow *getGameWindow(void) { return m_gameWindow; }
	Coord2D getVel(void);
	ICoord2D getCurPos(void) { return m_curPos; }
	ICoord2D getEndPos(void) { return m_endPos; }
	ICoord2D getStartPos(void) { return m_startPos; }
	void setStartTime(UnsignedInt value) { m_startTime = value; }
	void setFinished(Bool value) { m_isFinished = value; }
	void setVel(Coord2D value) { m_vel = value; }
	void setCurPos(ICoord2D value) { m_curPos = value; }

private:
	UnsignedInt m_delay;

public:
	ICoord2D m_startPos;
	ICoord2D m_endPos;

private:
	ICoord2D m_curPos;
	ICoord2D m_restPos;
	GameWindow *m_gameWindow;
	Coord2D m_vel;
	UnsignedInt m_startTime;
	UnsignedInt m_endTime;
	unsigned char m_padding[5];
	Bool m_isFinished;
};

class ProcessAnimateWindowSlideFromRightFast
{
public:
	virtual ~ProcessAnimateWindowSlideFromRightFast();
	friend void forceProcessAnimateWindowSlideFromRightFastDeletingDestructor(const ProcessAnimateWindowSlideFromRightFast &);

public:
	virtual void initAnimateWindow(AnimateWindow *);
	virtual void initReverseAnimateWindow(AnimateWindow *, UnsignedInt);
	virtual Bool updateAnimateWindow(AnimateWindow *);
	virtual Bool reverseAnimateWindow(AnimateWindow *);
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot05, ProcessAnimateWindowSlideFromRightFast, "?b_004952b0@@YGXPAX@Z" )
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceProcessAnimateWindowSlideFromRightFastDeletingDestructor(const ProcessAnimateWindowSlideFromRightFast &that)
{
	ProcessAnimateWindowSlideFromRightFast value(that);
}

extern "C" UnsignedInt __stdcall bfme_timeGetTime(void);

// ?initReverseAnimateWindow@ProcessAnimateWindowSlideFromRightFast@@UAEXPAVAnimateWindow@@I@Z
void ProcessAnimateWindowSlideFromRightFast::initReverseAnimateWindow(
	AnimateWindow *window, UnsignedInt maxDelay)
{
	if (!window)
		return;
	UnsignedInt delay = window->getDelay();
	if (delay > 0)
		window->setStartTime(bfme_timeGetTime() + (maxDelay - delay));
	{
		Coord2D vel = window->getVel();
		vel.x *= -1.0f;
		vel.y *= -1.0f;
		window->setFinished(0);
		window->setVel(vel);
	}
	GameWindow *win = window->getGameWindow();
	ICoord2D pos, tempPos;
	win->winGetPosition(&pos.x, &pos.y);
	tempPos = window->getCurPos();
	tempPos.y = pos.y;
	window->setCurPos(tempPos);
	tempPos = window->getEndPos();
	tempPos.y = pos.y;
	window->m_endPos = tempPos;
	tempPos = window->getStartPos();
	tempPos.y = pos.y;
	window->m_startPos = tempPos;
}

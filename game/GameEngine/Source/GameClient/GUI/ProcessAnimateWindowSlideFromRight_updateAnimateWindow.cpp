// ?updateAnimateWindow@ProcessAnimateWindowSlideFromRight@@UAE_NPAVAnimateWindow@@@Z
// cl: /DNDEBUG /MD /EHsc
// Retail 0x00495850, 230 bytes.  BFME's SlideFromRight and
// SlideFromRightFast implementations are byte twins apart from relocations.

#include "../../../Include/Common/ScalarTypes.h"

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?b_004952b0@@YGXPAX@Z")() throw(...);
extern "C" void __identifier("?initAnimateWindow@ProcessAnimateWindowSlideFromRight@@UAEXPAVAnimateWindow@@@Z")() throw(...);
extern "C" void __identifier("?initReverseAnimateWindow@ProcessAnimateWindowSlideFromRight@@UAEXPAVAnimateWindow@@I@Z")() throw(...);
extern "C" void __identifier("?reverseAnimateWindow@ProcessAnimateWindowSlideFromRight@@UAE_NPAVAnimateWindow@@@Z")() throw(...);
extern "C" void __identifier("?updateAnimateWindow@ProcessAnimateWindowSlideFromRight@@UAE_NPAVAnimateWindow@@@Z")() throw(...);

// ??1ProcessAnimateWindowSlideFromRight@@MAE@XZ is pinned at ILT 0x00043FB8,
// the 5-byte row ?j_00043fb8@@YAXXZ (game/gen_small/thunks_032.cpp) whose target
// is the matched 7-byte empty destructor at 0x00495690; nothing defines the
// name here, so bind it to the stub row the census routes it through.
#pragma comment(linker, "/alternatename:??1ProcessAnimateWindowSlideFromRight@@MAE@XZ=?j_00043fb8@@YAXXZ")






#include "../../../../Libraries/Include/Lib/ICoord2D.h"

struct Coord2D
{
	Real x;
	Real y;
	Coord2D(const Coord2D &that) throw() : x(that.x), y(that.y) {}
	~Coord2D(void) throw() {}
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
	ICoord2D getCurPos(void) { return m_curPos; }
	ICoord2D getEndPos(void) { return m_endPos; }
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
	int m_animType;
	Bool m_needsToFinish;
	Bool m_isFinished;
};

class ProcessAnimateWindow
{
public:
	virtual ~ProcessAnimateWindow(void) {}
	virtual void initAnimateWindow(AnimateWindow *) = 0;
	virtual void initReverseAnimateWindow(AnimateWindow *, UnsignedInt) = 0;
	virtual Bool updateAnimateWindow(AnimateWindow *) = 0;
	virtual Bool reverseAnimateWindow(AnimateWindow *) = 0;
};

class Rva00495850ProcessAnimateWindowSlideFromRight : public ProcessAnimateWindow
{
public:
	virtual ~Rva00495850ProcessAnimateWindowSlideFromRight();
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

extern "C" UnsignedInt __stdcall bfme_timeGetTime(void);

Bool Rva00495850ProcessAnimateWindowSlideFromRight::updateAnimateWindow(
	AnimateWindow *animWin)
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
	curPos.x += (Int)vel.x;

	if (curPos.x < endPos.x)
	{
		curPos.x = endPos.x;
		animWin->setFinished(true);
		return true;
	}

	win->winSetPosition(curPos.x, curPos.y);
	animWin->setCurPos(curPos);

	if (curPos.x - endPos.x <= m_slowDownThreshold)
		vel.x *= m_slowDownRatio;
	if (vel.x >= -1.0f)
		vel.x = -1.0f;
	animWin->setVel(vel);
	return false;
}

// Open-BFME: protected scalar-deleting destructor for ProcessAnimateWindowSlideFromRight.
// Constructor 0x00495650 installs dedicated vtable 0x00CFA254; its slot
// zero routes through ILT 0x00015203 to this 30-byte wrapper, whose complete
// destructor route ILT 0x00043FB8 reaches cleanup body 0x00495690.

class ProcessAnimateWindowSlideFromRight
{
protected:
	virtual ~ProcessAnimateWindowSlideFromRight();
private:
	friend void forceProcessAnimateWindowSlideFromRightDeletingDestructor(const ProcessAnimateWindowSlideFromRight &);
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, ProcessAnimateWindowSlideFromRight, "?initAnimateWindow@ProcessAnimateWindowSlideFromRight@@UAEXPAVAnimateWindow@@@Z" )
	BFME_TABLE_SLOT( tableSlot02, ProcessAnimateWindowSlideFromRight, "?initReverseAnimateWindow@ProcessAnimateWindowSlideFromRight@@UAEXPAVAnimateWindow@@I@Z" )
	BFME_TABLE_SLOT( tableSlot03, ProcessAnimateWindowSlideFromRight, "?updateAnimateWindow@ProcessAnimateWindowSlideFromRight@@UAE_NPAVAnimateWindow@@@Z" )
	BFME_TABLE_SLOT( tableSlot04, ProcessAnimateWindowSlideFromRight, "?reverseAnimateWindow@ProcessAnimateWindowSlideFromRight@@UAE_NPAVAnimateWindow@@@Z" )
	BFME_TABLE_SLOT( tableSlot05, ProcessAnimateWindowSlideFromRight, "?b_004952b0@@YGXPAX@Z" )
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceProcessAnimateWindowSlideFromRightDeletingDestructor(const ProcessAnimateWindowSlideFromRight &that)
{
	ProcessAnimateWindowSlideFromRight value(that);
}

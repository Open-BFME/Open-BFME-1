// cl: /DNDEBUG /MD /EHsc
// Readable body of ?initAnimateWindow@ProcessAnimateWindowSlideFromLeft@@UAEXPAVAnimateWindow@@@Z.
// Retail 0x00495B90, 235 bytes.  The manager selects this implementation for
// WIN_ANIMATION_SLIDE_LEFT; the class layout and method contract come from the
// original ProcessAnimateWindow header.

#include "../../../Include/Common/ScalarTypes.h"



#include "../../../../Libraries/Include/Lib/ICoord2D.h"

struct BFMECoord2D
{
	Real x;
	Real y;

	BFMECoord2D(void) {}
	BFMECoord2D(const BFMECoord2D &that) : x(that.x), y(that.y) {}
	~BFMECoord2D(void) {}
};

class GameWindow
{
public:
	Int winGetPosition(Int *x, Int *y);
	Int winSetPosition(Int x, Int y);
};

class AnimateWindow
{
public:
	virtual void unused(void) = 0;

	UnsignedInt getDelay(void) const { return m_delay; }
	GameWindow *getGameWindow(void) { return m_gameWindow; }

private:
	UnsignedInt m_delay;
	unsigned char m_padding[0x20];
	GameWindow *m_gameWindow;
};

class Display
{
public:
	virtual void slot00(void) = 0;
	virtual void slot01(void) = 0;
	virtual void slot02(void) = 0;
	virtual void slot03(void) = 0;
	virtual void slot04(void) = 0;
	virtual void slot05(void) = 0;
	virtual void slot06(void) = 0;
	virtual void slot07(void) = 0;
	virtual void slot08(void) = 0;
	virtual void slot09(void) = 0;
	virtual void slot10(void) = 0;
	virtual UnsignedInt getWidth(void) = 0;
};

class BFMEAnimateWindowLayout
{
public:
	void setAnimData(ICoord2D startPos, ICoord2D endPos, ICoord2D curPos,
		ICoord2D restPos, BFMECoord2D vel, UnsignedInt startTime,
		UnsignedInt endTime);
};

// Retail 0x0003D5B9 is the ILT thunk to AnimateWindow::setAnimData (0x0045CF50).
extern "C" void __identifier("?setAnimData@AnimateWindow@@QAEXUICoord2D@@000UCoord2D@@II@Z")();

typedef void (BFMEAnimateWindowLayout::*BFMESetAnimDataThunk)(
	ICoord2D startPos, ICoord2D endPos, ICoord2D curPos,
	ICoord2D restPos, BFMECoord2D vel, UnsignedInt startTime,
	UnsignedInt endTime);
union BFMESetAnimDataThunkPun
{
	void (*address)(void);
	BFMESetAnimDataThunk method;
};

extern Display *TheDisplay;
extern "C" UnsignedInt __stdcall bfme_timeGetTime(void);

class ProcessAnimateWindowSlideFromLeft
{
public:
	virtual ~ProcessAnimateWindowSlideFromLeft();
	virtual void initAnimateWindow(AnimateWindow *animWin);

	BFMECoord2D m_maxVel;
};

// ?initAnimateWindow@ProcessAnimateWindowSlideFromLeft@@UAEXPAVAnimateWindow@@@Z
void ProcessAnimateWindowSlideFromLeft::initAnimateWindow(AnimateWindow *animWin)
{
	ICoord2D restPos = {0, 0};
	ICoord2D startPos = {0, 0};
	ICoord2D curPos = {0, 0};
	ICoord2D endPos = {0, 0};
	BFMECoord2D vel;

	if (!animWin)
		return;

	GameWindow *win = animWin->getGameWindow();
	if (!win)
		return;

	win->winGetPosition(&restPos.x, &restPos.y);
	endPos.x = restPos.x;
	endPos.y = restPos.y;

	Int travelDistance = TheDisplay->getWidth();
	startPos.x = curPos.x = restPos.x - travelDistance;
	startPos.y = curPos.y = restPos.y;

	win->winSetPosition(startPos.x, startPos.y);

	vel.x = m_maxVel.x;
	vel.y = m_maxVel.y;

	BFMESetAnimDataThunkPun thunk; thunk.address = __identifier("?setAnimData@AnimateWindow@@QAEXUICoord2D@@000UCoord2D@@II@Z"); (((BFMEAnimateWindowLayout *)animWin)->*thunk.method)(startPos, endPos, curPos,
		restPos, vel, bfme_timeGetTime() + animWin->getDelay(), 0);
}

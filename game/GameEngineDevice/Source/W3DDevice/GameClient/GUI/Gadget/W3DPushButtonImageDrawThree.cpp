// ?W3DGadgetPushButtonImageDrawThree@@YAXPAVGameWindow@@PAVWinInstanceData@@@Z
// Retail 0x00794120 (1317 bytes): sub esp,0x58 prologue through the ret at
// +0x524 (0x00794644).  The earlier 1314-byte ledger claim stopped inside the
// final "add esp,0x58" (83 | c4 58 c3 at 0x00794642); the full extent is 1317.
//
// Identity: the matched W3DGadgetPushButtonImageDraw dispatcher (0x00795EE0)
// calls this symbol for the horizontal three-piece image button.  The body is
// the Zero Hour W3DPushButton.cpp DrawThree with BFME's expanded GameWindow
// draw-data arrays and float-coordinate Display helpers.  drawButtonText is
// the matched file-local helper at 0x00793EE0; defining it static here gives
// the retail ECX/EAX private call convention at +0x317.
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHs-c-

#include "../../../../../../GameEngine/Include/Common/ScalarTypes/Int.h"
#include "../../../../../../GameEngine/Include/Common/ScalarTypes/UnsignedInt.h"
#include "../../../../../../GameEngine/Include/Common/ScalarTypes/UnsignedByte.h"
typedef unsigned char Bool;
#include "../../../../../../GameEngine/Include/Common/ScalarTypes/Real.h"
typedef int Color;

class GameFont;
class VideoBuffer;
class Image;

// BFME ICoord2D has a user-declared empty constructor (retail ??0ICoord2D@@QAE@XZ).
struct ICoord2D
{
	Int x;
	Int y;
	ICoord2D() {}
};

struct IRegion2D
{
	ICoord2D lo;
	ICoord2D hi;
};

// Image width at +0x24; the rest of Image stays opaque.
inline Int imageWidth(const Image *image)
{
	return *(const Int *)((const unsigned char *)image + 0x24);
}

// BFME DisplayString slots used by drawButtonText; getTextLength is +0x0C.
class DisplayString
{
public:
	virtual void unused00();
	virtual void unused01();
	virtual void unused02();
	virtual Int getTextLength(void);
	virtual void unused04();
	virtual void unused05();
	virtual void setFont(GameFont *font);
	virtual GameFont *getFont(void);
	virtual void setWordWrap(Int width);
	virtual void setWordWrapCentered(Bool centered);
	virtual void setTextColor(Color color, Color dropColor);
	virtual void unused11();
	virtual void unused12();
	virtual void unused13();
	virtual void draw(Int x, Int y, Color color, Color dropColor);
	virtual void getSize(Int *width, Int *height);
};

struct WinDrawData
{
	const Image *image;
	Color color;
	Color borderColor;
};

class WinInstanceData
{
public:
	UnsignedInt getState(void) const { return m_state; }
	UnsignedInt getStatus(void) const { return m_status; }

private:
	unsigned char m_unreconstructed_00[0x08];
	UnsignedInt m_state;								// +0x08
	UnsignedInt m_style;								// +0x0C
	UnsignedInt m_status;								// +0x10
	unsigned char m_unreconstructed_14[0x168];

public:
	ICoord2D m_imageOffset;								// +0x17C
	unsigned char m_unreconstructed_184[0x18];
	DisplayString *m_text;								// +0x19C
	DisplayString *m_tooltip;							// +0x1A0
	VideoBuffer *m_videoBuffer;							// +0x1A4
};

class GameWindow
{
public:
	Int winGetScreenPosition(Int *x, Int *y);
	Int winGetSize(Int *width, Int *height);
	UnsignedInt winGetStatus(void);
	void *winGetUserData(void);
	void winSetUserData(void *data);
	GameFont *winGetFont(void);

	const Image *winGetEnabledImage(Int index) const { return m_enabledDrawData[index].image; }
	const Image *winGetDisabledImage(Int index) const { return m_disabledDrawData[index].image; }
	const Image *winGetHiliteImage(Int index) const { return m_hiliteDrawData[index].image; }

private:
	unsigned char m_unreconstructed_00[0x48];
	WinDrawData m_enabledDrawData[9];					// +0x48
	WinDrawData m_disabledDrawData[9];					// +0xB4
	WinDrawData m_hiliteDrawData[9];					// +0x120
};

class GameWindowManager
{
public:
	virtual void unused00(); virtual void unused01();
	virtual void unused02(); virtual void unused03();
	virtual void unused04(); virtual void unused05();
	virtual void unused06(); virtual void unused07();
	virtual void unused08(); virtual void unused09();
	virtual void unused10(); virtual void unused11();
	virtual void unused12(); virtual void unused13();
	virtual void unused14(); virtual void unused15();
	virtual void unused16(); virtual void unused17();
	virtual void unused18(); virtual void unused19();
	virtual void unused20(); virtual void unused21();
	virtual void unused22(); virtual void unused23();
	virtual void unused24(); virtual void unused25();
	virtual void unused26(); virtual void unused27();
	virtual void unused28(); virtual void unused29();
	virtual void unused30(); virtual void unused31();
	virtual void unused32(); virtual void unused33();
	virtual void unused34(); virtual void unused35();
	virtual void unused36(); virtual void unused37();
	virtual void unused38(); virtual void unused39();
	virtual void unused40(); virtual void unused41();
	virtual void unused42(); virtual void unused43();
	virtual void unused44(); virtual void unused45();
	virtual void unused46(); virtual void unused47();
	virtual void unused48(); virtual void unused49();
	virtual void unused50(); virtual void unused51();
	virtual void unused52(); virtual void unused53();
	virtual void unused54(); virtual void unused55();
	virtual void unused56(); virtual void unused57();
	virtual void unused58(); virtual void unused59();
	virtual void unused60();

	virtual void winDrawImage(const Image *image,
		Int startX, Int startY, Int endX, Int endY,
		Color color = 0xffffffff);						// +0xF4
};

// Display's remaining-clock helper at 0x00793CD0, under its ledger name.
class Gen_00793CD0
{
public:
	void bfmeRun(void *, void *, void *, void *, void *, void *);
	void drawRemainingRectClock(Real startX, Real startY, Real width,
		Real height, Real percent, Color color)
	{
		typedef void (Gen_00793CD0::*Call)(Real, Real, Real, Real, Real, Color);
		(this->*(Call)&Gen_00793CD0::bfmeRun)(startX, startY, width, height, percent, color);
	}
};

class Display
{
public:
	virtual void unused00(); virtual void unused01();
	virtual void unused02(); virtual void unused03();
	virtual void unused04(); virtual void unused05();
	virtual void unused06(); virtual void unused07();
	virtual void unused08(); virtual void unused09();
	virtual void unused10(); virtual void unused11();
	virtual void unused12(); virtual void unused13();
	virtual void unused14(); virtual void unused15();
	virtual void unused16(); virtual void unused17();
	virtual void unused18(); virtual void unused19();
	virtual void unused20(); virtual void unused21();
	virtual void unused22(); virtual void unused23();
	virtual void unused24(); virtual void unused25();
	virtual void unused26(); virtual void unused27();
	virtual void unused28(); virtual void unused29();
	virtual void unused30(); virtual void unused31();
	virtual void unused32(); virtual void unused33();
	virtual void setClipRegion(IRegion2D *region);		// +0x88
	virtual void unused35();
	virtual void enableClipping(Bool onoff);			// +0x90
	virtual void unused37(); virtual void unused38();
	virtual void unused39(); virtual void unused40();
	virtual void unused41(); virtual void unused42();
	virtual void unused43(); virtual void unused44();
	virtual void unused45(); virtual void unused46();
	virtual void unused47(); virtual void unused48();
	virtual void unused49(); virtual void unused50();
	virtual void unused51(); virtual void unused52();
	virtual void unused53(); virtual void unused54();
	virtual void unused55();
	virtual void drawVideoBuffer(VideoBuffer *buffer, Real startX,
		Real startY, Real endX, Real endY, Color color = -1);	// +0xE0

	// Direct helper bodies at the retail call sites, not vtable slots.
	void drawImage(const Image *image, Real startX, Real startY,
		Real endX, Real endY, Color color, Int mode);
	void drawRectClock(Real startX, Real startY, Real width, Real height,
		Real percent, Color color);
	void drawOpenRect(Real startX, Real startY, Real width, Real height,
		Real lineWidth, Color color);
};

extern GameWindowManager *TheWindowManager;
extern Display *TheDisplay;

struct PushButtonData
{
	UnsignedByte drawClock;								// +0x00
	Int percentClock;									// +0x04
	Color colorClock;									// +0x08
	UnsignedByte drawBorder;							// +0x0C
	Color colorBorder;									// +0x10
	void *userData;										// +0x14
	const Image *overlayImage;							// +0x18
};

enum
{
	WIN_STATUS_ENABLED = 0x00000008,
	WIN_STATE_SELECTED = 0x00000004,
	WIN_STATE_HILITED = 0x00000002,
	WIN_STATUS_WRAP_CENTERED = 0x00040000,
	GAME_COLOR_UNDEFINED = 0x00FFFFFF,
	NORMAL_CLOCK = 1,
	INVERSE_CLOCK = 2
};

inline Int BitTest(UnsignedInt bits, UnsignedInt mask)
{
	return (bits & mask) != 0;
}

inline const Image *buttonEnabled(GameWindow *window, Int index)
{
	return window->winGetEnabledImage(index);
}

inline const Image *buttonDisabled(GameWindow *window, Int index)
{
	return window->winGetDisabledImage(index);
}

inline const Image *buttonHilite(GameWindow *window, Int index)
{
	return window->winGetHiliteImage(index);
}

void getButtonTextColors(GameWindow *window, WinInstanceData *instData,
	Color *textColor, Color *dropColor);

// File-local text helper (retail 0x00793EE0); the caller passes window in
// ECX and instData in EAX, the private register convention of a static.
static void drawButtonText(GameWindow *window, WinInstanceData *instData)
{
	ICoord2D origin, size, textPos;
	Int width, height;
	Color textColor, dropColor;
	DisplayString *text = instData->m_text;

	if (text == 0 || text->getTextLength() == 0)
		return;

	window->winGetScreenPosition(&origin.x, &origin.y);
	window->winGetSize(&size.x, &size.y);
	text->setWordWrapCentered(BitTest(instData->getStatus(),
		WIN_STATUS_WRAP_CENTERED));
	text->setWordWrap(size.x);

	getButtonTextColors(window, instData, &textColor, &dropColor);

	if (text->getFont() != window->winGetFont())
		text->setFont(window->winGetFont());
	text->getSize(&width, &height);

	textPos.x = origin.x + (size.x / 2) - (width / 2);
	textPos.y = origin.y + (size.y / 2) - (height / 2);
	text->setTextColor(textColor, dropColor);
	text->draw(textPos.x, textPos.y, 1, 1);
}

// ?W3DGadgetPushButtonImageDrawThree@@YAXPAVGameWindow@@PAVWinInstanceData@@@Z
void W3DGadgetPushButtonImageDrawThree(GameWindow *window, WinInstanceData *instData)
{
	const Image *leftImage, *rightImage, *centerImage;
	ICoord2D origin, size, start, end;
	Int xOffset, yOffset;
	Int i;

	window->winGetScreenPosition(&origin.x, &origin.y);
	window->winGetSize(&size.x, &size.y);

	xOffset = instData->m_imageOffset.x;
	yOffset = instData->m_imageOffset.y;

	if (BitTest(window->winGetStatus(), WIN_STATUS_ENABLED) == 0)
	{
		if (BitTest(instData->getState(), WIN_STATE_SELECTED))
		{
			leftImage = buttonDisabled(window, 1);
			rightImage = buttonDisabled(window, 4);
			centerImage = buttonDisabled(window, 3);
		}
		else
		{
			leftImage = buttonDisabled(window, 0);
			rightImage = buttonDisabled(window, 6);
			centerImage = buttonDisabled(window, 5);
		}
	}
	else if (BitTest(instData->getState(), WIN_STATE_HILITED))
	{
		if (BitTest(instData->getState(), WIN_STATE_SELECTED))
		{
			leftImage = buttonHilite(window, 1);
			rightImage = buttonHilite(window, 4);
			centerImage = buttonHilite(window, 3);
		}
		else
		{
			leftImage = buttonHilite(window, 0);
			rightImage = buttonHilite(window, 6);
			centerImage = buttonHilite(window, 5);
		}
	}
	else
	{
		if (BitTest(instData->getState(), WIN_STATE_SELECTED))
		{
			leftImage = buttonEnabled(window, 1);
			rightImage = buttonEnabled(window, 4);
			centerImage = buttonEnabled(window, 3);
		}
		else
		{
			leftImage = buttonEnabled(window, 0);
			rightImage = buttonEnabled(window, 6);
			centerImage = buttonEnabled(window, 5);
		}
	}

	if (leftImage == 0 || rightImage == 0 || centerImage == 0)
		return;

	ICoord2D leftSize, rightSize;
	leftSize.x = imageWidth(leftImage);
	rightSize.x = imageWidth(rightImage);

	ICoord2D leftEnd, rightStart;
	leftEnd.x = origin.x + leftSize.x + xOffset;
	leftEnd.y = origin.y + size.y + yOffset;
	rightStart.x = origin.x + size.x - rightSize.x + xOffset;
	rightStart.y = origin.y + yOffset;

	Int centerWidth, pieces;
	centerWidth = rightStart.x - leftEnd.x;

	if (centerWidth <= 0)
	{
		start.x = origin.x + xOffset;
		start.y = origin.y + yOffset;
		end.y = leftEnd.y;
		end.x = origin.x + xOffset + size.x / 2;
		TheWindowManager->winDrawImage(leftImage, start.x, start.y, end.x, end.y);

		start.y = rightStart.y;
		start.x = end.x;
		end.x = origin.x + size.x;
		end.y = start.y + size.y;
		TheWindowManager->winDrawImage(rightImage, start.x, start.y, end.x, end.y);
	}
	else
	{
		pieces = centerWidth / imageWidth(centerImage);
		start.x = leftEnd.x;
		start.y = origin.y + yOffset;
		end.y = start.y + size.y + yOffset;
		for (i = 0; i < pieces; i++)
		{
			end.x = start.x + imageWidth(centerImage);
			TheWindowManager->winDrawImage(centerImage, start.x, start.y, end.x, end.y);
			start.x += imageWidth(centerImage);
		}

		IRegion2D reg;
		reg.lo.x = start.x;
		reg.lo.y = start.y;
		reg.hi.x = rightStart.x;
		reg.hi.y = end.y;
		centerWidth = rightStart.x - start.x;
		if (centerWidth > 0)
		{
			TheDisplay->setClipRegion(&reg);
			end.x = start.x + imageWidth(centerImage);
			TheWindowManager->winDrawImage(centerImage, start.x, start.y, end.x, end.y);
			TheDisplay->enableClipping(0);
		}

		start.x = origin.x + xOffset;
		start.y = origin.y + yOffset;
		end = leftEnd;
		TheWindowManager->winDrawImage(leftImage, start.x, start.y, end.x, end.y);

		start = rightStart;
		end.x = start.x + rightSize.x;
		end.y = start.y + size.y;
		TheWindowManager->winDrawImage(rightImage, start.x, start.y, end.x, end.y);
	}

	if (instData->m_text && instData->m_text->getTextLength())
		drawButtonText(window, instData);

	window->winGetScreenPosition(&start.x, &start.y);
	window->winGetSize(&size.x, &size.y);

	if (instData->m_videoBuffer)
	{
		TheDisplay->drawVideoBuffer(instData->m_videoBuffer,
			(Real)start.x, (Real)start.y,
			(Real)(start.x + size.x), (Real)(start.y + size.y));
	}

	PushButtonData *pData = (PushButtonData *)window->winGetUserData();
	if (pData)
	{
		if (pData->overlayImage)
		{
			TheDisplay->drawImage(pData->overlayImage,
				(Real)origin.x, (Real)origin.y,
				(Real)(origin.x + size.x), (Real)(origin.y + size.y),
				-1, 2);
		}

		if (pData->drawClock)
		{
			if (pData->drawClock == NORMAL_CLOCK)
				TheDisplay->drawRectClock((Real)start.x, (Real)start.y,
					(Real)size.x, (Real)size.y, (Real)pData->percentClock,
					pData->colorClock);
			else if (pData->drawClock == INVERSE_CLOCK)
				((Gen_00793CD0 *)TheDisplay)->drawRemainingRectClock((Real)start.x, (Real)start.y,
					(Real)size.x, (Real)size.y, (Real)pData->percentClock,
					pData->colorClock);
			pData->drawClock = 0;
			window->winSetUserData(pData);
		}

		if (pData->drawBorder && pData->colorBorder != GAME_COLOR_UNDEFINED)
			TheDisplay->drawOpenRect((Real)(start.x - 1), (Real)(start.y - 1),
				(Real)(size.x + 2), (Real)(size.y + 2), 1.0f, pData->colorBorder);
	}
}

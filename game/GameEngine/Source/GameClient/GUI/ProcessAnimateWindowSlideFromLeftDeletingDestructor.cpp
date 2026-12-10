// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: public scalar-deleting destructor for ProcessAnimateWindowSlideFromLeft.
// ILT 0x0000FE07 CONFIRMS ??_GProcessAnimateWindowSlideFromLeft@@UAEPAXI@Z and CONTRADICTS the
// @@MAE spelling (p=1.17e-03), so the local view declares the dtor public like the retail class.
// Constructor 0x00495AC0 installs dedicated vtable 0x00CFA270; its slot
// zero routes through ILT 0x0000FE07 to this 30-byte wrapper, whose complete
// destructor route ILT 0x00015FAA reaches cleanup body 0x00495B00.

#include "../../../Include/Common/ScalarTypes.h"

class AnimateWindow;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/ProcessAnimateWindow.h
// The Zero Hour base as ProcessAnimateWindow.cpp sees it, and the four
// overrides it lists, so this unit emits the same six-slot
// ??_7ProcessAnimateWindowSlideFromLeft@@6B@ as that object.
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

class ProcessAnimateWindowSlideFromLeft : public ProcessAnimateWindow
{
public:
	virtual ~ProcessAnimateWindowSlideFromLeft();
	virtual void initAnimateWindow( AnimateWindow *animWin );
	virtual void initReverseAnimateWindow( AnimateWindow *animWin, UnsignedInt maxDelay = 0 );
	virtual Bool updateAnimateWindow( AnimateWindow *animWin );
	virtual Bool reverseAnimateWindow( AnimateWindow *animWin );
private:
	friend void forceProcessAnimateWindowSlideFromLeftDeletingDestructor(const ProcessAnimateWindowSlideFromLeft &);
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceProcessAnimateWindowSlideFromLeftDeletingDestructor(const ProcessAnimateWindowSlideFromLeft &that)
{
	ProcessAnimateWindowSlideFromLeft value(that);
}

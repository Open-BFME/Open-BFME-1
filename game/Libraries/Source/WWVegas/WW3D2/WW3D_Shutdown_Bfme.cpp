// cl: /DNDEBUG /MD /EHsc
// Retail 0x008FD6E0: BFME WW3D teardown.  The retail object lifetime around
// the reset lock is kept explicit so MSVC emits the same EH state transitions.

class DX8Wrapper
{
public:
	static void Shutdown();
};

class DefaultStaticSortListClass
{
public:
	virtual void slot00(int);
};

extern void W3DRadarResetLock(void);
extern char bfmeUnlock1179(void);

struct BfmeRadarResetGuard
{
	BfmeRadarResetGuard(void) { W3DRadarResetLock(); }
	~BfmeRadarResetGuard(void) { bfmeUnlock1179(); }
};

class FrameGrabClass
{
public:
	virtual ~FrameGrabClass();
};
// VA 0x01359540 is the winmm IAT slot __imp__timeEndPeriod@4: the call is
// timeEndPeriod(1), declared dllimport by the WWLib mmsystem stand-in.
#include "../WWLib/mmsys.h"
class StaticSortListClass;

class WW3D
{
public:
	static bool Shutdown(void);
	// First block is inlined Stop_Movie_Capture: 0x133f42a is IsCapturing, not IsInitted.
private:
	static FrameGrabClass *Movie;
	static bool IsInitted;
	static bool Lite;
	static bool IsCapturing;
	// VA 0x0133F444, defined in ww3d.cpp.
	static StaticSortListClass *DefaultStaticSortLists;
};
#define g_WW3D_SecondaryResource ((DefaultStaticSortListClass *)WW3D::DefaultStaticSortLists)

bool WW3D::Shutdown(void)
{
	if (IsCapturing)
	{
		FrameGrabClass *movie = Movie;
		IsCapturing = 0;
		if (movie)
			delete movie;
		Movie = 0;
	}
	timeEndPeriod(1);
	if (!Lite)
	{
		BfmeRadarResetGuard guard;
		DX8Wrapper::Shutdown();
	}
	if (g_WW3D_SecondaryResource)
	{
		g_WW3D_SecondaryResource->slot00(1);
	}
	IsInitted = 0;
	return true;
}

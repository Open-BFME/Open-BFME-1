// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: BfmeAptScreenOnlineShell scalar-deleting destructor at retail RVA
// 0x0055D000 (30 bytes). The exact OnlineShell.apt constructor at 0x0055D150
// installs primary vtable 0x01108F48 and secondary vtable 0x01108F44; the
// matched complete destructor at 0x0055CB50 resets both views and tears down
// the screen-reference vector and singleton state.

#include "../../../Include/GameClient/BfmeAptScreenBaseLayout.h"

// The window base fills 0x218 bytes, so the functor base after it needs its own
// entry: 0x0055CCD0 steps this back by 0x218 and jumps to the destructor above.
class _bfme_AptGameWindow
{
public:
	virtual ~_bfme_AptGameWindow();

private:
	BfmeAptScreenBaseLayout<> m_primaryStorage;
};

class BfmeAptFunctorMarker
{
public:
	virtual ~BfmeAptFunctorMarker();
};

class BfmeAptScreenOnlineShell : public _bfme_AptGameWindow, public BfmeAptFunctorMarker
{
public:
	virtual ~BfmeAptScreenOnlineShell();
};

void forceBfmeAptScreenOnlineShellDeletingDestructor()
{
	BfmeAptScreenOnlineShell value;
}

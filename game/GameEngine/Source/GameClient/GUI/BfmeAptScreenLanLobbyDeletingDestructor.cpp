// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: BfmeAptScreenLanLobby scalar-deleting destructor at retail RVA
// 0x0051A570 (30 bytes). The exact LanLobby.apt constructor at 0x00519F90
// installs primary vtable 0x01105A78, while the matched complete destructor
// at 0x005199A0 resets all three screen vtables and tears down lobby state.

#include "../../../Include/GameClient/BfmeAptScreenBaseLayout.h"

// The window base fills 0x218 bytes, so the functor base after it needs its own
// entry: 0x00519B90 steps this back by 0x218 and jumps to the destructor above.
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

class BfmeAptScreenLanLobby : public _bfme_AptGameWindow, public BfmeAptFunctorMarker
{
public:
	virtual ~BfmeAptScreenLanLobby();
};

void forceBfmeAptScreenLanLobbyDeletingDestructor()
{
	BfmeAptScreenLanLobby value;
}

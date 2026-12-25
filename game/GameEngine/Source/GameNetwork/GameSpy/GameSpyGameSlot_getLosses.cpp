// cl: /DNDEBUG /DWIN32 /MD

// The reference StagingRoomGameInfo.h declares getLosses inline on
// GameSpyGameSlot.  The retail constructor stores m_losses at +0x5c, and the
// adjacent setFavoriteSide body stores m_favoriteSide at +0x60.

#include "../../../Include/Common/ScalarTypes.h"

class GameSpyGameSlot
{
public:
	Int getLosses(void) const;

private:
	unsigned char m_body[0x5c];
	Int m_losses;
};

// Retail RVA 0x006370B0.
// Select-any COMDAT: a strong definition would collide in the link with the
// inline copy in LobbyUtilsGameTooltip.cpp.
inline __declspec(noinline) Int GameSpyGameSlot::getLosses(void) const
{
	return m_losses;
}

// ?forceGameSpyGameSlotGetLosses@@YAPAXXZ absent-from-retail
void *forceGameSpyGameSlotGetLosses()
{
	Int (GameSpyGameSlot::*function)(void) const = &GameSpyGameSlot::getLosses;
	return *(void **)&function;
}

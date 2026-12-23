// cl: /DNDEBUG /MD
//
// Tooltip callback of the player slot combo boxes at 0x00524B40
// (AptMpGameSetup.cpp).  It looks up which of the eight combo boxes owns the
// hovered list box and asks the screen's owner to refresh that player's slot.
// getGame() is the getter the sibling bodies 0x00525080 and 0x00523460 inline:
// it drops a game the owner no longer contains.

class GameWindow
{
public:
	void *winGetUserData();
};

class WinInstanceData;
class GameSlot;

class GameInfo
{
public:
	GameSlot *getSlot(int index);
};

class MpGameSetupOwner
{
public:
	virtual void slot0(void) = 0;
	virtual void slot1(void) = 0;
	virtual void slot2(void) = 0;
	virtual void slot3(void) = 0;
	virtual void slot4(void) = 0;
	virtual void slot5(void) = 0;
	virtual void slot6(void) = 0;
	virtual void slot7(void) = 0;
	virtual void slot8(void) = 0;
	virtual bool contains(GameInfo *game) = 0;
	virtual void slot10(void) = 0;
	virtual void updateSlot(GameSlot *slot) = 0;
};

struct Rva00524B40ComboBoxData
{
	unsigned char m_unmodelled00[0x28];
	GameWindow *m_listBox;
};

static __forceinline GameWindow *getComboListBox(GameWindow *comboBox)
{
	Rva00524B40ComboBoxData *data = (Rva00524B40ComboBoxData *)comboBox->winGetUserData();
	if (data && data->m_listBox)
		return data->m_listBox;
	return 0;
}

class SkirmishScreenState
{
public:
	__forceinline GameInfo *getGame()
	{
		if (m_first && !m_owner->contains(m_first))
			m_first = 0;
		if (m_second && !m_owner->contains(m_second))
			m_second = 0;
		return m_first;
	}

	unsigned char m_unmodelled000[4];
	MpGameSetupOwner *m_owner;
	GameInfo *m_first;
	GameInfo *m_second;
	unsigned char m_unmodelled010[0x58];
	GameWindow *m_player[8];
};

extern SkirmishScreenState *TheSkirmishScreenState;

void Rva00524B40Tooltip(GameWindow *window, WinInstanceData *, unsigned int)
{
	if (TheSkirmishScreenState == 0)
		return;

	int playerIndex = -1;
	for (int i = 0; i < 8; ++i)
	{
		if (window && window == getComboListBox(TheSkirmishScreenState->m_player[i]))
		{
			playerIndex = i;
			break;
		}
	}
	if (playerIndex == -1)
		return;

	TheSkirmishScreenState->getGame();
	if (TheSkirmishScreenState->m_first)
	{
		GameSlot *slot = TheSkirmishScreenState->m_first->getSlot(playerIndex);
		if (slot)
			TheSkirmishScreenState->m_owner->updateSlot(slot);
	}
}

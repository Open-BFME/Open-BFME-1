// cl: /DNDEBUG /MD /EHsc
//
// Drawable::updateHiddenStatus, retail 0x00411CD0 (201 bytes). Zero Hour's
// function of the same name: work out whether the drawable is hidden, take a
// hidden drawable out of the selection, then tell every draw module. The thunk
// table confirms the protected spelling exactly.
//
// BFME differences visible in the bytes: only a selected drawable whose object
// belongs to the local player is deselected, and message 0x3EC with the object's
// ID goes to the message stream first. The hidden state is given to the module
// itself (slot +0x38). An invisible drawable with the flag at +0x31B set asks the
// module for the state (slot +0xE4). The repeated test of the module pointer
// leaves no code behind; it only gives this and the module pointer retail's
// registers.

#include "../../Include/Common/ScalarTypes.h"
#include "../../Include/Common/Enums/StealthLookType.h"

class Drawable;
class Player;

class PlayerList
{
public:
	Player *getLocalPlayer() { return m_local; }

private:
	unsigned char pad00[0x0C];
	Player *m_local;						// +0x0C
};
extern PlayerList *ThePlayerList;

class Object
{
public:
	Player *getControllingPlayer() const;
	UnsignedInt getID() const { return m_id; }

private:
	unsigned char pad[0x74];
	UnsignedInt m_id;						// +0x74
};

class GameMessage
{
public:
	void appendObjectIDArgument(UnsignedInt id);
};

class MessageStream
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0C();
	virtual void slot10();
	virtual void slot14();
	virtual void slot18();
	virtual void slot1C();
	virtual void slot20();
	virtual void slot24();
	virtual void slot28();
	virtual void slot2C();
	virtual void slot30();
	virtual GameMessage *appendMessage(Int type);	// +0x34
};
extern MessageStream *TheMessageStream;

class InGameUI
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0C();
	virtual void slot10();
	virtual void slot14();
	virtual void slot18();
	virtual void slot1C();
	virtual void slot20();
	virtual void slot24();
	virtual void slot28();
	virtual void slot2C();
	virtual void slot30();
	virtual void slot34();
	virtual void slot38();
	virtual void slot3C();
	virtual void slot40();
	virtual void slot44();
	virtual void slot48();
	virtual void slot4C();
	virtual void slot50();
	virtual void slot54();
	virtual void slot58();
	virtual void slot5C();
	virtual void slot60();
	virtual void slot64();
	virtual void slot68();
	virtual void slot6C();
	virtual void slot70();
	virtual void slot74();
	virtual void slot78();
	virtual void slot7C();
	virtual void slot80();
	virtual void slot84();
	virtual void slot88();
	virtual void slot8C();
	virtual void slot90();
	virtual void slot94();
	virtual void slot98();
	virtual void slot9C();
	virtual void slotA0();
	virtual void slotA4();
	virtual void slotA8();
	virtual void slotAC();
	virtual void slotB0();
	virtual void slotB4();
	virtual void slotB8();
	virtual void slotBC();
	virtual void slotC0();
	virtual void slotC4();
	virtual void slotC8();
	virtual void slotCC();
	virtual void slotD0();
	virtual void slotD4();
	virtual void slotD8();
	virtual void slotDC();
	virtual void slotE0();
	virtual void deselectDrawable(Drawable *draw);	// +0xE4
};
extern InGameUI *TheInGameUI;

class DrawModule
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0C();
	virtual void slot10();
	virtual void slot14();
	virtual void slot18();
	virtual void slot1C();
	virtual void slot20();
	virtual void slot24();
	virtual void slot28();
	virtual void slot2C();
	virtual void slot30();
	virtual void slot34();
	virtual void setHidden(Bool hidden);			// +0x38
	virtual void slot3C();
	virtual void slot40();
	virtual void slot44();
	virtual void slot48();
	virtual void slot4C();
	virtual void slot50();
	virtual void slot54();
	virtual void slot58();
	virtual void slot5C();
	virtual void slot60();
	virtual void slot64();
	virtual void slot68();
	virtual void slot6C();
	virtual void slot70();
	virtual void slot74();
	virtual void slot78();
	virtual void slot7C();
	virtual void slot80();
	virtual void slot84();
	virtual void slot88();
	virtual void slot8C();
	virtual void slot90();
	virtual void slot94();
	virtual void slot98();
	virtual void slot9C();
	virtual void slotA0();
	virtual void slotA4();
	virtual void slotA8();
	virtual void slotAC();
	virtual void slotB0();
	virtual void slotB4();
	virtual void slotB8();
	virtual void slotBC();
	virtual void slotC0();
	virtual void slotC4();
	virtual void slotC8();
	virtual void slotCC();
	virtual void slotD0();
	virtual void slotD4();
	virtual void slotD8();
	virtual void slotDC();
	virtual void slotE0();
	virtual Bool isHiddenWhenInvisible();			// +0xE4
};

class Drawable
{
public:
	DrawModule **getDrawModules() { return m_modules; }
	Object *getObject() { return m_object; }

protected:
	void updateHiddenStatus();

private:
	unsigned char pad000[0x0FC];
	Object *m_object;						// +0x0FC
	unsigned char pad100[0x150 - 0x100];
	DrawModule **m_modules;					// +0x150
	unsigned char pad154[0x15C - 0x154];
	StealthLookType m_stealthLook;			// +0x15C
	unsigned char pad160[0x31B - 0x160];
	Bool m_flag31B;
	unsigned char pad31C[0x3AC - 0x31C];
	Bool m_selected;						// +0x3AC
	Bool m_hidden;							// +0x3AD
	Bool m_hiddenByStealth;					// +0x3AE
};

// ?updateHiddenStatus@Drawable@@IAEXXZ
void Drawable::updateHiddenStatus()
{
	Bool hidden = m_hidden || m_hiddenByStealth;
	if (hidden)
	{
		if (m_selected && getObject())
		{
			Player *localPlayer = ThePlayerList->getLocalPlayer();
			if (getObject()->getControllingPlayer() == localPlayer)
			{
				GameMessage *msg = TheMessageStream->appendMessage(0x3EC);
				msg->appendObjectIDArgument(getObject()->getID());
				TheInGameUI->deselectDrawable(this);
			}
		}
	}

	for (DrawModule **dm = getDrawModules(); *dm; ++dm)
	{
		if (!*dm)
			continue;
		if (m_flag31B && m_stealthLook == STEALTHLOOK_INVISIBLE && !m_hiddenByStealth)
			hidden = (*dm)->isHiddenWhenInvisible();
		(*dm)->setHidden(hidden);
	}
}

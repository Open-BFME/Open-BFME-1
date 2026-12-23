// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include
//
// GameWindowManager::gogoGadgetComboBox, retail 0x0047F6E0 (1240 bytes), slot 24
// of the base window manager vtable at VA 0x00CF8B60.
//
// BFME replaced Zero Hour's position, size and instance arguments with one
// creation record; the matched text entry (0x0047FCF0) and slider (0x0047D2B0)
// factories read the same record. The record type's real name is unknown, so the
// owner keeps an address-derived name like those siblings. The body follows the matched BFME 2 factory
// (Open-BFME-2 e2e99959950e,
// Code/GameEngine/Source/GameClient/GUI/GameWindowManager_gogoGadgetComboBox.cpp)
// on BFME 1 offsets and vtable slots. Its three child windows each take their
// own creation record and share one WinInstanceData.
//
// Evidence: targets/game/reverse/identity_evidence/0047f6e0-gogo-gadget-combo-box.md

#include "../../../Include/Common/ScalarTypes.h"

extern "C" void *memcpy(void *, const void *, unsigned int);

class GameWindow;
class GameFont;

#include "ascii_string.h"
#include "unicode_string.h"

typedef Int Color;

class DisplayString
{
public:
	virtual void v00();
	virtual void setText(UnicodeString);
	virtual UnicodeString getText();
	virtual Int getTextLength();
};

class WinInstanceData
{
public:
	Int m_id;						// +0x04
	UnsignedInt m_state;			// +0x08
	UnsignedInt m_style;			// +0x0C
	UnsignedInt m_status;			// +0x10
	GameWindow *m_owner;			// +0x14
	unsigned char m_pad18[0x184 - 0x18];
	GameFont *m_font;				// +0x184
	AsciiString m_textLabelString;	// +0x188
	unsigned char m_pad18C[0x19C - 0x18C];
	DisplayString *m_text;			// +0x19C
	unsigned char m_pad1A0[0x1A8 - 0x1A0];

	WinInstanceData();
	void init();
	UnicodeString getTooltipText();
	Int getTextLength() { return m_text ? m_text->getTextLength() : 0; }
	virtual ~WinInstanceData();
};

typedef char Rva0047F6E0WinInstanceDataSizeCheck[
	(sizeof(WinInstanceData) == 0x1A8) ? 1 : -1];

struct Rva0047F6E0FactoryInput
{
	Rva0047F6E0FactoryInput() :
		parent(0), status(0), x(0), y(0), width(0), height(0),
		m_18(0), m_1C(0), m_20(0), m_24(0), m_28(0), m_2C(0), instance(0) {}

	GameWindow *parent;
	UnsignedInt status;
	Int x;
	Int y;
	Int width;
	Int height;
	UnsignedInt m_18;
	UnsignedInt m_1C;
	UnsignedInt m_20;
	UnsignedInt m_24;
	UnsignedInt m_28;
	UnsignedInt m_2C;
	WinInstanceData *instance;		// +0x30
};

class GameWindow
{
public:
	void winSetUserData(void *data);
	void *winGetUserData();
	Int winSetOwner(GameWindow *owner);
	GameFont *winGetFont();
	UnsignedInt winGetStyle();
	Int winHide(Bool hide);
	void winSetTooltip(UnicodeString tip);
	Int getTooltipDelay() { return m_tooltipDelay; }
	void setTooltipDelay(Int delay) { m_tooltipDelay = delay; }
	Color winGetEnabledTextColor();
	Color winGetEnabledTextBorderColor();
	Color winGetDisabledTextColor();
	Color winGetDisabledTextBorderColor();
	Color winGetHiliteTextColor();
	Color winGetHiliteTextBorderColor();
	void winSetEnabledTextColors(Color color, Color borderColor);
	void winSetDisabledTextColors(Color color, Color borderColor);
	void winSetHiliteTextColors(Color color, Color borderColor);

private:
	unsigned char m_pad00[0x1C8];
	Int m_tooltipDelay;				// +0x1C8
};

// GameWindow::winGetTextLength under its ledger name.
class Rva00478520
{
public:
	Int call();
};

enum
{
	GWS_PUSH_BUTTON = 0x1,
	GWS_SCROLL_LISTBOX = 0x20,
	GWS_ENTRY_FIELD = 0x40,
	GWS_MOUSE_TRACK = 0x400,
	GWS_COMBO_BOX = 0x8000
};

enum
{
	WIN_STATUS_ACTIVE = 0x1,
	WIN_STATUS_ENABLED = 0x8,
	WIN_STATUS_HIDDEN = 0x10,
	WIN_STATUS_ABOVE = 0x20,
	WIN_STATUS_IMAGE = 0x80,
	WIN_STATUS_NO_INPUT = 0x200,
	WIN_STATUS_BORDER = 0x1000,
	WIN_STATUS_ONE_LINE = 0x4000
};

struct EntryData
{
	unsigned char m_pad00[0x16];
	Bool drawTextFromStart;
	unsigned char m_pad17[0x28 - 0x17];
};

struct ListboxData;

struct _ComboBoxData
{
	Bool isEditable;
	Int maxDisplay;
	Int maxChars;
	Bool asciiOnly;
	Bool lettersAndNumbersOnly;
	ListboxData *listboxData;		// +0x10
	EntryData *entryData;			// +0x14
	Int entryCount;
	Bool dontHide;					// +0x1C
	unsigned char m_pad1D[0x24 - 0x1D];
	GameWindow *dropDownButton;		// +0x24
	GameWindow *editBox;			// +0x28
	GameWindow *listBox;			// +0x2C
	unsigned char m_pad30[0x34 - 0x30];
};
typedef _ComboBoxData ComboBoxData;

extern void GadgetListBoxSetAudioFeedback(GameWindow *listbox, Bool enable);
extern void GadgetComboBoxSetIsEditable(GameWindow *comboBox, Bool isEditable);
extern void GadgetComboBoxSetMaxChars(GameWindow *comboBox, Int maxChars);
extern void GadgetComboBoxSetMaxDisplay(GameWindow *comboBox, Int maxDisplay);

class Rva0047F6E0GameWindowManager
{
public:
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual void v03();
	virtual void v04();
	virtual void v05();
	virtual void v06();
	virtual void v07();
	virtual void v08();
	virtual void v09();
	virtual void v10();
	virtual void v11();
	virtual void v12();
	virtual void v13();
	virtual GameWindow *gogoGadgetPushButton(Rva0047F6E0FactoryInput *, GameFont *, Bool);
	virtual void v15();
	virtual void v16();
	virtual void v17();
	virtual void v18();
	virtual GameWindow *gogoGadgetListBox(Rva0047F6E0FactoryInput *, ListboxData *, GameFont *, Bool);
	virtual void v20();
	virtual void v21();
	virtual void v22();
	virtual GameWindow *gogoGadgetTextEntry(Rva0047F6E0FactoryInput *, EntryData *, GameFont *, Bool);
	virtual GameWindow *gogoGadgetComboBox(Rva0047F6E0FactoryInput *, ComboBoxData *, GameFont *, Bool);
	virtual void assignDefaultGadgetLook(GameWindow *, GameFont *, Bool);
	virtual void v26();
	virtual void v27();
	virtual void v28();
	virtual GameWindow *create(Rva0047F6E0FactoryInput *);
	virtual void v30();
	virtual void v31();
	virtual void v32();
	virtual void v33();
	virtual void v34();
	virtual void v35();
	virtual void v36();
	virtual void v37();
	virtual void v38();
	virtual void v39();
	virtual void v40();
	virtual void v41();
	virtual void v42();
	virtual void v43();
	virtual void v44();
	virtual void v45();
	virtual void v46();
	virtual void v47();
	virtual void v48();
	virtual void v49();
	virtual void v50();
	virtual void v51();
	virtual void v52();
	virtual void v53();
	virtual void v54();
	virtual void v55();
	virtual void v56();
	virtual void v57();
	virtual void v58();
	virtual void v59();
	virtual void v60();
	virtual void v61();
	virtual void v62();
	virtual void v63();
	virtual void v64();
	virtual void v65();
	virtual void v66();
	virtual Int winFontHeight(GameFont *);
};

class GameWindowManager;
extern GameWindowManager *TheWindowManager;

#define THE_WINDOW_MANAGER ((Rva0047F6E0GameWindowManager *)TheWindowManager)

GameWindow *Rva0047F6E0GameWindowManager::gogoGadgetComboBox(Rva0047F6E0FactoryInput *view,
	ComboBoxData *comboBoxDataTemplate, GameFont *defaultFont, Bool defaultVisual)
{
	GameWindow *comboBox;
	ComboBoxData *comboBoxData;
	Bool title = false;

	// we MUST have a combo box style window to do this
	if (!(view->instance->m_style & GWS_COMBO_BOX))
		return NULL;

	// create the combo box
	comboBox = create(view);
	if (comboBox == NULL)
		return NULL;

	// allocate the combo box data, copy template data over and set it into box
	comboBoxData = new ComboBoxData;
	memcpy(comboBoxData, comboBoxDataTemplate, sizeof(ComboBoxData));
	comboBox->winSetUserData(comboBoxData);

	// set the owner to the parent, or if no parent it will be itself
	comboBox->winSetOwner(view->parent);

	// adjust for list title if present
	if (view->instance->getTextLength())
		title = true;

	// create the windows that make up the combo box
	WinInstanceData winInstData;
	Int buttonWidth, buttonHeight;
	Int fontHeight;
	Int top;
	Int bottom;

	// do we have a title
	if (((Rva00478520 *)comboBox)->call())
		title = true;

	// remove unwanted status bits
	view->status &= ~(WIN_STATUS_BORDER | WIN_STATUS_HIDDEN);

	fontHeight = THE_WINDOW_MANAGER->winFontHeight(comboBox->winGetFont());
	top = title ? (fontHeight + 1) : 0;
	bottom = title ? (view->height - (fontHeight + 1)) : view->height;

	// initialize instData
	winInstData.init();

	// size of button
	buttonWidth = 21;
	buttonHeight = 22;

	// create drop down button
	winInstData.m_owner = comboBox;
	winInstData.m_style = GWS_PUSH_BUTTON;

	// if the combo box tracks, so will this sub control
	if (comboBox->winGetStyle() & GWS_MOUSE_TRACK)
		winInstData.m_style |= GWS_MOUSE_TRACK;

	Rva0047F6E0FactoryInput buttonView;
	buttonView.parent = comboBox;
	buttonView.status = view->status | WIN_STATUS_ACTIVE | WIN_STATUS_ENABLED;
	buttonView.x = view->width - buttonWidth;
	buttonView.width = buttonWidth;
	buttonView.height = view->height;
	buttonView.instance = &winInstData;
	comboBoxData->dropDownButton = THE_WINDOW_MANAGER->gogoGadgetPushButton(&buttonView, 0, true);
	comboBoxData->dropDownButton->winSetTooltip(view->instance->getTooltipText());
	comboBoxData->dropDownButton->setTooltipDelay(comboBox->getTooltipDelay());

	// create text entry
	UnsignedInt statusTextEntry;
	winInstData.init();
	winInstData.m_owner = comboBox;
	winInstData.m_style |= GWS_ENTRY_FIELD;
	winInstData.m_textLabelString.StringBase<char>::set(" ", 1);
	if (comboBox->winGetStyle() & GWS_MOUSE_TRACK)
		winInstData.m_style |= GWS_MOUSE_TRACK;

	if (comboBoxData->isEditable)
	{
		statusTextEntry = view->status;
	}
	else
	{
		statusTextEntry = view->status | WIN_STATUS_NO_INPUT;
		comboBoxData->entryData->drawTextFromStart = true;
	}

	Rva0047F6E0FactoryInput entryView;
	entryView.parent = comboBox;
	entryView.status = statusTextEntry;
	entryView.width = view->width - buttonWidth;
	entryView.height = view->height;
	entryView.instance = &winInstData;
	comboBoxData->editBox = THE_WINDOW_MANAGER->gogoGadgetTextEntry(&entryView,
		comboBoxData->entryData, winInstData.m_font, false);
	comboBoxData->editBox->winSetTooltip(view->instance->getTooltipText());
	comboBoxData->editBox->setTooltipDelay(comboBox->getTooltipDelay());

	delete comboBoxData->entryData;
	comboBoxData->entryData = (EntryData *)comboBoxData->editBox->winGetUserData();

	// create list box
	winInstData.init();
	winInstData.m_owner = comboBox;
	if (comboBox->winGetStyle() & GWS_MOUSE_TRACK)
		winInstData.m_style |= GWS_MOUSE_TRACK;
	winInstData.m_style |= WIN_STATUS_HIDDEN;
	winInstData.m_style |= GWS_SCROLL_LISTBOX;
	view->status &= ~WIN_STATUS_IMAGE;
	UnsignedInt statusListBox = view->status;

	Rva0047F6E0FactoryInput listView;
	listView.parent = comboBox;
	listView.status = statusListBox | WIN_STATUS_ABOVE | WIN_STATUS_ONE_LINE;
	listView.y = view->height;
	listView.width = view->width;
	listView.height = view->height;
	listView.instance = &winInstData;
	comboBoxData->listBox = THE_WINDOW_MANAGER->gogoGadgetListBox(&listView,
		comboBoxData->listboxData, winInstData.m_font, false);
	comboBoxData->listBox->winHide(true);

	delete comboBoxData->listboxData;
	comboBoxData->listboxData = (ListboxData *)comboBoxData->listBox->winGetUserData();
	comboBoxData->listBox->winSetTooltip(view->instance->getTooltipText());
	comboBoxData->listBox->setTooltipDelay(comboBox->getTooltipDelay());

	GadgetListBoxSetAudioFeedback(comboBoxData->listBox, true);

	// initialize the combo box's variables and the controls with them
	GadgetComboBoxSetIsEditable(comboBox, comboBoxData->isEditable);
	GadgetComboBoxSetMaxChars(comboBox, comboBoxData->maxChars);
	GadgetComboBoxSetMaxDisplay(comboBox, comboBoxData->maxDisplay);

	// initialize the control's text colors
	Color color, border;
	color = comboBox->winGetEnabledTextColor();
	border = comboBox->winGetEnabledTextBorderColor();
	if (comboBoxData->listBox)
		comboBoxData->listBox->winSetEnabledTextColors(color, border);
	if (comboBoxData->editBox)
		comboBoxData->editBox->winSetEnabledTextColors(color, border);

	color = comboBox->winGetDisabledTextColor();
	border = comboBox->winGetDisabledTextBorderColor();
	if (comboBoxData->listBox)
		comboBoxData->listBox->winSetDisabledTextColors(color, border);
	if (comboBoxData->editBox)
		comboBoxData->editBox->winSetDisabledTextColors(color, border);

	color = comboBox->winGetHiliteTextColor();
	border = comboBox->winGetHiliteTextBorderColor();
	if (comboBoxData->listBox)
		comboBoxData->listBox->winSetHiliteTextColors(color, border);
	if (comboBoxData->editBox)
		comboBoxData->editBox->winSetHiliteTextColors(color, border);

	comboBoxData->dontHide = false;

	// assign the default images/colors
	assignDefaultGadgetLook(comboBox, defaultFont, defaultVisual);

	return comboBox;
}

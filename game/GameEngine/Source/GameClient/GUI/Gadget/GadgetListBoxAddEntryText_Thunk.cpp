// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib

#include "../../../../Include/Common/ScalarTypes.h"


typedef unsigned int WindowMsgData;

struct UnicodeStringData
{
	unsigned int m_refCount;
	unsigned short m_length;
};

#include "../../../../../Libraries/Source/string/StringBase.h"

class UnicodeString : public StringBase<unsigned short>
{
public:
	UnicodeString(const unsigned short *text)
		: StringBase<unsigned short>(text)
	{
	}

	UnicodeString(const UnicodeString &source)
		: StringBase<unsigned short>(source)
	{
	}

	~UnicodeString()
	{
	}

	bool isEmpty() const
	{
		return m_data == 0 || ((UnicodeStringData *)m_data)->m_length == 0;
	}

	UnicodeString &operator=(const UnicodeString &source)
	{
		set(*(const StringBase<unsigned short> *)&source);
		return *this;
	}
};

class GameWindow
{
public:
	void *winGetUserData();
};

struct _ListboxData
{
	short listLength;
	short columns;
	unsigned char m_unmodelled_04[9];
	Bool scrollIfAtEnd;
	unsigned char m_unmodelled_0e[0x1e];
	short endPos;
};

typedef struct _ListboxData ListboxData;

typedef struct _AddMessageStruct
{
	Int row;
	Int column;
	const void *data;
	Int type;
	Bool overwrite;
	Int width;
	Int height;
} AddMessageStruct;

class GameWindowManager
{
public:
	virtual void _bfme_pad_00() = 0;
	virtual void _bfme_pad_04() = 0;
	virtual void _bfme_pad_08() = 0;
	virtual void _bfme_pad_0C() = 0;
	virtual void _bfme_pad_10() = 0;
	virtual void _bfme_pad_14() = 0;
	virtual void _bfme_pad_18() = 0;
	virtual void _bfme_pad_1C() = 0;
	virtual void _bfme_pad_20() = 0;
	virtual void _bfme_pad_24() = 0;
	virtual void _bfme_pad_28() = 0;
	virtual void _bfme_pad_2C() = 0;
	virtual void _bfme_pad_30() = 0;
	virtual void _bfme_pad_34() = 0;
	virtual void _bfme_pad_38() = 0;
	virtual void _bfme_pad_3C() = 0;
	virtual void _bfme_pad_40() = 0;
	virtual void _bfme_pad_44() = 0;
	virtual void _bfme_pad_48() = 0;
	virtual void _bfme_pad_4C() = 0;
	virtual void _bfme_pad_50() = 0;
	virtual void _bfme_pad_54() = 0;
	virtual void _bfme_pad_58() = 0;
	virtual void _bfme_pad_5C() = 0;
	virtual void _bfme_pad_60() = 0;
	virtual void _bfme_pad_64() = 0;
	virtual void _bfme_pad_68() = 0;
	virtual void _bfme_pad_6C() = 0;
	virtual void _bfme_pad_70() = 0;
	virtual void _bfme_pad_74() = 0;
	virtual void _bfme_pad_78() = 0;
	virtual void _bfme_pad_7C() = 0;
	virtual void _bfme_pad_80() = 0;
	virtual void _bfme_pad_84() = 0;
	virtual void _bfme_pad_88() = 0;
	virtual void _bfme_pad_8C() = 0;
	virtual void _bfme_pad_90() = 0;
	virtual void _bfme_pad_94() = 0;
	virtual void _bfme_pad_98() = 0;
	virtual void _bfme_pad_9C() = 0;
	virtual void _bfme_pad_A0() = 0;
	virtual void _bfme_pad_A4() = 0;
	virtual void _bfme_pad_A8() = 0;
	virtual void _bfme_pad_AC() = 0;
	virtual void _bfme_pad_B0() = 0;
	virtual void _bfme_pad_B4() = 0;
	virtual void _bfme_pad_B8() = 0;
	virtual void _bfme_pad_BC() = 0;
	virtual void _bfme_pad_C0() = 0;
	virtual void _bfme_pad_C4() = 0;
	virtual void _bfme_pad_C8() = 0;
	virtual void _bfme_pad_CC() = 0;
	virtual void _bfme_pad_D0() = 0;
	virtual Int winSendSystemMsg(GameWindow *window, UnsignedInt message,
		WindowMsgData data1, WindowMsgData data2) = 0;
};

extern GameWindowManager *TheWindowManager;

struct AddEntryTextListRow
{
	int listHeight;
	short rowTop;
	short unused6;
	void *cell;
};

struct AddEntryTextListView
{
	char unused00[0x18];
	AddEntryTextListRow *listData;		// +0x18
	char unused1c[0x10];
	short endPos;				// +0x2c
	char unused2e[0x0e];
	short displayHeight;			// +0x3c
	char unused3e[6];
	short displayPos;			// +0x44
};

// Retail's 0x004B6BA0 is a register-convention static of GadgetListBox.cpp;
// like GadgetListBox.cpp and GadgetListBoxInput.cpp, this split TU keeps its
// own static copy so the compiler picks that convention and the call binds by
// the pinned ?getListboxBottomEntry@@YAHPAU_ListboxData@@@Z.
static int getListboxBottomEntry(ListboxData *raw)
{
	AddEntryTextListView *list = (AddEntryTextListView *)raw;
	for (int entry = list->endPos - 1;; --entry)
	{
		if (entry < 0)
			return 0;
		if (list->listData[entry].listHeight == list->displayPos + list->displayHeight)
			return entry;
		if (list->listData[entry].listHeight < list->displayPos + list->displayHeight)
		{
			if (entry != list->endPos - 1)
				return entry + 1;
			return entry;
		}
	}
}
bool GadgetListBoxIsFull(GameWindow *window);
void GadgetListBoxSetBottomVisibleEntry(GameWindow *window, Int newPos);

// The vtable slot, caller data layout, and retail address identify this as
// the BFME listbox text insertion body.
Int GadgetListBoxAddEntryText(GameWindow *listbox, UnicodeString text,
	Int color, Int row, Int column, Bool overwrite)
{
	if (!listbox)
		return -1;

	if (text.isEmpty())
		text = UnicodeString(L" ");

	Int index;
	AddMessageStruct addInfo;
	addInfo.row = row;
	addInfo.column = column;
	addInfo.type = 1;
	addInfo.data = &text;
	addInfo.overwrite = overwrite;
	addInfo.height = -1;
	addInfo.width = -1;

	ListboxData *listData = (ListboxData *)listbox->winGetUserData();
	Bool wasFull = listData->listLength <= listData->endPos;
	Int newEntryOffset = wasFull ? 0 : 1;

	ListboxData *bottomData = (ListboxData *)listbox->winGetUserData();
	Int oldBottomIndex;
	if (bottomData == 0)
		oldBottomIndex = 0;
	else
		oldBottomIndex = getListboxBottomEntry(bottomData);

	index = TheWindowManager->winSendSystemMsg(listbox, 0x4011,
		(WindowMsgData)&addInfo, (WindowMsgData)color);

	if (listData->scrollIfAtEnd && index - oldBottomIndex == newEntryOffset &&
		GadgetListBoxIsFull(listbox))
		GadgetListBoxSetBottomVisibleEntry(listbox, index);

	return index;
}

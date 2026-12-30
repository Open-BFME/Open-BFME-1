// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/gameinfo /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/shims/stringinline /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@AAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@QAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
// stlport

#define ASCIISTRING_H
#define UNICODESTRING_H

template <typename T> struct StringInlineData
{
	int m_refCount;
	int m_length;
	T m_text[1];
};

template <typename T> class StringBase
{
	friend class AsciiString;
	friend class UnicodeString;

private:
	StringBase() : m_data(0) {}
	StringBase(const T *text);
	StringBase(const StringBase<T> &other);
public:
	void set(const StringBase<T> &other);
private:
	~StringBase() { releaseBuffer(); }
private:
	void releaseBuffer();

	StringInlineData<T> *m_data;
};

class AsciiString : private StringBase<char>
{
public:
	AsciiString() : StringBase<char>() {}
	AsciiString(const char *text) : StringBase<char>(text) {}
	AsciiString(const AsciiString &other) : StringBase<char>(other) {}

	static AsciiString TheEmptyString;
	const char *str(void) const
	{
		return m_data ? m_data->m_text : "";
	}
	int getLength(void) const;
	int compareNoCase(const AsciiString &other) const;
};

class UnicodeString : private StringBase<unsigned short>
{
public:
	UnicodeString() : StringBase<unsigned short>() {}
	UnicodeString(const unsigned short *text)
		: StringBase<unsigned short>(text) {}
	UnicodeString(const UnicodeString &other)
		: StringBase<unsigned short>(other) {}
	~UnicodeString() {}

	UnicodeString &operator=(const UnicodeString &other)
	{
		((StringBase<unsigned short> *)this)->set(
			*(const StringBase<unsigned short> *)&other);
		return *this;
	}

	static UnicodeString TheEmptyString;
	int getLength(void) const;
	bool isEmpty(void) const;
	const unsigned short *str(void) const;
	int compareNoCase(const UnicodeString &other) const;
};

static bool operator==(const AsciiString &left, const AsciiString &right)
{
	return left.compareNoCase(right) == 0;
}

inline bool operator<(const AsciiString &left, const AsciiString &right)
{
	return left.compareNoCase(right) < 0;
}

inline bool operator==(const UnicodeString &left, const UnicodeString &right)
{
	return left.compareNoCase(right) == 0;
}

inline bool operator<(const UnicodeString &left, const UnicodeString &right)
{
	return left.compareNoCase(right) < 0;
}

class BFMERetailAsciiString
{
public:
	BFMERetailAsciiString() : m_data(0) {}
	~BFMERetailAsciiString() { releaseBuffer(); }
	void clear() { releaseBuffer(); }

private:
	void releaseBuffer();
	void *m_data;
};

#include "PreRTS.h"

#include "../../Include/Common/ScalarTypes.h"




#include "../../Include/Common/Enums/SlotState.h"









enum
{
	MAX_SLOTS = 8
};

struct GameSlotConnectInfo
{
	int m_unused;
	unsigned short m_port;
	char m_padding[2];
};

struct Rva0061F6C0ResetConnectInfo
{
	int m_unused;
	unsigned short m_port;
	char m_padding[2];
};

struct GameSlotConnectStorage
{
	GameSlotConnectStorage &operator=(const GameSlotConnectInfo &that)
	{
		*(unsigned int *)this = *(const unsigned int *)&that.m_port;
		return *this;
	}

	unsigned short m_port;
	char m_padding[2];
};

struct Rva0061F6C0LocalPad
{
	Rva0061F6C0LocalPad() {}
	~Rva0061F6C0LocalPad() {}
	char m_data[8];
};

class GameTextInterface
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0c();
	virtual void slot10();
	virtual void slot14();
	virtual void slot18();
	virtual void slot1c();
	virtual void slot20();
	virtual void slot24();
	virtual UnicodeString fetch(const char *label, bool *exists = 0);
};

extern GameTextInterface *TheGameText;
// Retail's GameSlot vftable lives at 0x01075D50 (dir32_addresses.csv records
// both ??_7BfmeOwnVSW@@6B@ and ??_7GameSlot@@6B@ at that VA); this TU models
// GameSlot with an explicit m_vtable slot, so bind the retail name directly.
extern "C" const char __identifier("??_7GameSlot@@6B@")[];

class GameSlot
{
public:
	// Retail inlines the constructor here. The int keeps this copy off the name of
	// the shared out-of-line body, retail 0x0061F0C0.
	explicit GameSlot(int);
	GameSlot(const GameSlot &other);
	void reset();

	void setStateLocal(SlotState state,
		UnicodeString name = UnicodeString::TheEmptyString,
		const GameSlotConnectInfo *connectInfo = 0)
	{
		if (!(isAILocal() && (state == SLOT_EASY_AI || state == SLOT_MED_AI ||
			state == SLOT_BRUTAL_AI)))
		{
			m_color = -1;
			m_startPos = -1;
			m_playerTemplate = -1;
			m_teamNumber = -1;
		}

		if (state == SLOT_PLAYER)
		{
			m_state = state;
			m_name = name;
		}
		else
		{
			m_state = state;
			m_isAccepted = true;
			m_hasMap = true;
			switch (state)
			{
			case SLOT_OPEN:
				m_name = TheGameText->fetch("GUI:Open");
				break;
			case SLOT_EASY_AI:
				m_name = TheGameText->fetch("GUI:EasyAI");
				break;
			case SLOT_MED_AI:
				m_name = TheGameText->fetch("GUI:MediumAI");
				break;
			case SLOT_BRUTAL_AI:
				m_name = TheGameText->fetch("GUI:HardAI");
				break;
			case SLOT_CLOSED:
			default:
				m_name = TheGameText->fetch("GUI:Closed");
				break;
			}
		}

	m_connectInfo = *connectInfo;
	m_ip = 0;
	}

	Bool isOccupiedLocal() const
	{
		return m_state == SLOT_PLAYER || m_state == SLOT_EASY_AI ||
			m_state == SLOT_MED_AI || m_state == SLOT_BRUTAL_AI;
	}

	Bool isAILocal() const
	{
		return m_state == SLOT_EASY_AI || m_state == SLOT_MED_AI ||
			m_state == SLOT_BRUTAL_AI;
	}

private:
	void *m_vtable;
	SlotState m_state;
	Bool m_isAccepted;
	Bool m_hasMap;
	Bool m_isMuted;
	Int m_color;
	Int m_startPos;
	Int m_playerTemplate;
	Int m_teamNumber;
	Int m_origColor;
	Int m_origStartPos;
	Int m_origPlayerTemplate;
	UnicodeString m_name;
	BFMERetailAsciiString m_slotNameKeyText;
	UnsignedInt m_ip;
	GameSlotConnectStorage m_connectInfo;
	Int m_nat;
	UnsignedInt m_lastFrameInGame;
	Bool m_disconnected;
};

inline GameSlot::GameSlot(int)
	: m_vtable((void *)__identifier("??_7GameSlot@@6B@")),
	  m_name(),
	  m_slotNameKeyText()
{
	reset();
}

void GameSlot::reset()
{
	int emptyValue = -1;
	m_color = (m_state = SLOT_CLOSED, m_isAccepted = false,
		m_hasMap = true, emptyValue);
	Rva0061F6C0ResetConnectInfo emptyConnectInfo;
	emptyConnectInfo.m_port = 0;
	*(volatile unsigned int *)&m_connectInfo =
		*(const unsigned int *)&emptyConnectInfo.m_port;
	m_startPos = emptyValue;
	m_playerTemplate = emptyValue;
	m_teamNumber = emptyValue;
	m_nat = 1;
	m_lastFrameInGame = 0;
	m_disconnected = false;
	m_ip = 0;
	m_isMuted = false;
	m_origPlayerTemplate = emptyValue;
	m_origStartPos = emptyValue;
	m_origColor = emptyValue;
	m_slotNameKeyText.clear();
}

// The retail caller reaches this body through the ILT entry. The reference is
// emitted by the compiler when it copies `newSlot` into the by-value parameter
// of the call below; no declaration can respell it to ?j_00034c34@@YAXXZ.
#pragma comment(linker, "/alternatename:??0GameSlot@@QAE@ABV0@@Z=?j_00034c34@@YAXXZ")

// setSlot(Int, GameSlot) is called through its ILT thunk, so the body is
// reached as a member call whose parameter stays by value (retail copies the
// slot into the outgoing argument area itself).
extern "C" void __identifier("?setSlot@GameInfo@@QAEXHVGameSlot@@@Z")();

class GameInfo
{
public:
	virtual void closeOpenSlots();

private:
	char m_pad04[0x10];
	GameSlot *m_slot[MAX_SLOTS];

	GameSlot *getSlot(Int slotNum)
	{
		if (m_slot == 0)
			return 0;
		if (slotNum < 0 && slotNum >= MAX_SLOTS)
			return 0;
		return m_slot[slotNum];
	}
};

// ?closeOpenSlots@GameInfo@@UAEXXZ
void GameInfo::closeOpenSlots()
{
	for (Int i = 0; i < MAX_SLOTS; ++i)
	{
		if (!(getSlot(i)->isOccupiedLocal()))
		{
			GameSlot newSlot(0);
			GameSlotConnectInfo connectInfo;
			connectInfo.m_port = 0;
			newSlot.setStateLocal(SLOT_CLOSED, UnicodeString::TheEmptyString,
				(const GameSlotConnectInfo *)&connectInfo);
			typedef void (GameInfo::*SetSlotFn)(Int, GameSlot);
			// setSlot is reached through its ILT thunk at 0x0001da39. The
			// parameter stays by value so the compiler still copies the slot
			// into the outgoing argument area, as retail does.
			union
			{
				void (*fn)();
				SetSlotFn call;
			} setSlot = { __identifier("?setSlot@GameInfo@@QAEXHVGameSlot@@@Z") };
			(this->*setSlot.call)(i, newSlot);
		}
	}
}

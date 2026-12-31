// cl: /DNDEBUG /MD /EHsc /Iinputs/reference/shims/languagefilter /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWLib
// readable body of ?getUser@LANGameSlot@@QAEPAULANPlayer@@XZ: game/GameEngine/Source/GameNetwork/LANGameInfo.cpp

#include "Lib/BaseType.h"
#include "../../../Libraries/Source/string/StringBase.h"

#define LANUnicodeString UnicodeString
class LANUnicodeString
{
public:
	~UnicodeString()
	{
		reinterpret_cast<StringBase<WideChar> &>( *this ).releaseBuffer();
	}

	UnicodeString &operator=( const UnicodeString &source )
	{
		reinterpret_cast<StringBase<WideChar> &>( *this ).set(
			reinterpret_cast<const StringBase<WideChar> &>( source ) );
		return *this;
	}

private:
	void *m_data;
};

#include "../../Include/Common/Enums/SlotState.h"









struct LANPlayerAddress
{
	UnsignedInt m_IP;
	UnsignedInt m_bfmeLayoutPad;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameNetwork/GameInfo.h
class GameSlot
{
public:
	virtual void reset(void) = 0;
	Bool isHuman(void) const;
	UnicodeString getName(void) const;

protected:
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
	UnsignedInt m_bfmeNamePad;
	LANPlayerAddress m_address;
	UnsignedInt m_lastFrameInGame;
	Bool m_disconnected;
	UnsignedInt m_bfmeLayoutPad;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameNetwork/LANPlayer.h
struct LANPlayer
{
public:
	void setLastHeard(UnsignedInt lastHeard) { m_lastHeard = lastHeard; }
	void setNext(LANPlayer *next) { m_next = next; }

	UnicodeString m_name;
	UnicodeString m_login;
	UnicodeString m_host;
	UnsignedInt m_lastHeard;
	LANPlayer *m_next;
	LANPlayerAddress m_address;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameNetwork/LANGameInfo.h
class LANGameSlot : public GameSlot
{
public:
	LANPlayer *getUser(void);
	UnsignedInt getLastHeard(void) const { return m_lastHeard; }

private:
	LANPlayer m_user;
	UnsignedInt m_serial;
	UnsignedInt m_lastHeard;
};

LANPlayer *LANGameSlot::getUser(void)
{
	if (isHuman())
	{
		m_user.m_address = m_address;
		m_user.setLastHeard(getLastHeard());
		m_user.m_name = getName();
		m_user.setNext(NULL);
		return &m_user;
	}
	return NULL;
}

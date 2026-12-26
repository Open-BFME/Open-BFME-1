// cl: /DNDEBUG /MD /EHsc /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/shims/campaignmanagerascii /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Igame/Libraries/Source/WWVegas/WWLib

#include "Common/AsciiString.h"

#include "../../Include/Common/Enums/SlotState.h"









class GameSlot;

// Retail 0x008881D0 is StringBase<unsigned short>::releaseBuffer (called by public clear()).
class UnicodeString
{
public:
	// Kept empty so only StringBase<unsigned short>::clear/releaseBuffer is called.
};

static __forceinline int compareNoCaseUni_LocalView(const UnicodeString &a, const UnicodeString &b)
{
	return reinterpret_cast<const StringBase<unsigned short> *>(&a)->compareNoCase(
		*reinterpret_cast<const StringBase<unsigned short> *>(&b));
}

static __forceinline void releaseUni_LocalView(UnicodeString &s)
{
	reinterpret_cast<StringBase<unsigned short> *>(&s)->clear();
}

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameNetwork/GameInfo.h
class GameSlot
{
public:
	virtual void reset(void) = 0;
	bool isPlayer(UnicodeString userName) const;
protected:
	SlotState m_state;
	unsigned char m_gap08[0x28 - 0x08];
	UnicodeString m_name;
};

bool GameSlot::isPlayer(UnicodeString userName) const
{
	bool result;
	if (m_state == SLOT_PLAYER && compareNoCaseUni_LocalView(m_name, userName) == 0) {
		result = true;
	} else {
		result = false;
	}

done:
	releaseUni_LocalView(userName);
	return result;
}

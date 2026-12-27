// cl: /DNDEBUG /MD /EHsc
// readable body of ?getSlotNum@GameInfo@@QBEHVAsciiString@@@Z: game/GameEngine/Source/GameNetwork/GameInfo.cpp
// The local string declarations preserve BFME's by-value ABI and call names.

#include "../../Include/Common/ScalarTypes.h"


template <typename T> struct StringInlineData
{
	int m_refCount;
	int m_length;
	T m_text[1];
};

#include "../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

extern "C" void __identifier("?compareNoCase@?$StringBase@G@@QBEHABV1@@Z")();


class UnicodeString : private StringBase<unsigned short>
{
public:
	UnicodeString() : StringBase<unsigned short>() {}
	UnicodeString( const unsigned short *text ) : StringBase<unsigned short>( text ) {}
	UnicodeString( const UnicodeString &other ) : StringBase<unsigned short>( other ) {}
	~UnicodeString() {}
	void translate( const AsciiString &source );
	int compareNoCaseLocal( const UnicodeString &other ) const throw()
	{
		typedef int (StringBase<unsigned short>::*Fn)( const StringBase<unsigned short> & ) const throw();
		union { void (*fn)(); Fn call; } u = { __identifier("?compareNoCase@?$StringBase@G@@QBEHABV1@@Z") };
		return (this->*u.call)( other );
	}
};

// GameSlot::isPlayer (0x006202C0, GameSlotIsPlayerUnicodeThunk.cpp) and
// GameInfo::getConstSlot (0x0061E900, GameInfo.cpp) are rowed bodies elsewhere;
// these TU-local views only
// need them inlined into getSlotNum below, so they keep a TU-unique spelling.
// Same instructions, no second COMDAT under retail's mangled names.
class GameSlot
{
public:
	virtual void reset(void) = 0;
	Bool isPlayerLocal(UnicodeString userName) const throw();

protected:
	int m_state;
	unsigned char m_gap08[0x28 - 0x08];
	UnicodeString m_name;
};

// ?isPlayerLocal@GameSlot@@QBE_NVUnicodeString@@@Z present-unmatched
__forceinline Bool GameSlot::isPlayerLocal(UnicodeString userName) const throw()
{
	Bool result;
	if (m_state == 5 && m_name.compareNoCaseLocal(userName) == 0)
		result = true;
	else
		result = false;

	return result;
}

class GameInfo
{
private:
	unsigned char m_pad0[0x0c];
	Bool m_inGame;
	unsigned char m_pad0d[3];
	void *m_pad10;
	GameSlot *m_slots[8];

public:
	const GameSlot *getConstSlotLocal(Int slotNum) const
	{
		if (slotNum < 0 || slotNum >= 8)
			return 0;
		return m_slots[slotNum];
	}
	Int getSlotNum(AsciiString userName) const;
};

// ?getSlotNum@GameInfo@@QBEHVAsciiString@@@Z
Int GameInfo::getSlotNum(AsciiString userName) const
{
	if (!m_inGame)
		return -1;

	UnicodeString uName;
	uName.translate(userName);
	for (Int i = 0; i < 8; ++i)
	{
		const GameSlot *slot = getConstSlotLocal(i);
		if (slot->isPlayerLocal(uName))
			return i;
	}
	return -1;
}

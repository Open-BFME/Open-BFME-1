// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// Open-BFME5: GameSpyStagingRoom::getGameName, retail 0x00385F20.
//
// The one-line accessor. It returns UnicodeString by value, so the body is
// mostly the return-slot protocol: reserve four bytes, take &m_gameName as
// this+0x418, clear the unwind state slot, and copy-construct into the hidden
// return pointer.
//
// The offset is what tells this body from its 0x004CE820 twin (identical shape,
// this+0x3a0, now address-derived): retail's incremental-link table puts the
// const getGameName mangling on slot 35619, whose thunk jumps here, and
// contradicts that mangling at 0x004CE820 (tools/ilt_oracle.py check; evidence
// targets/game/reverse/identity_evidence/00385f20-getGameName.md). Eight lobby
// TUs call the slot, and their GameSpyStagingRoom view puts m_id at +0x41C
// right after this four-byte string.

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/UnicodeString.h
// Retail's UnicodeString derives from StringBase<unsigned short> and holds
// nothing of its own, so its copy ctor is a forwarder retail inlines: the call
// site encodes the base body at 0x00888400
// (??0?$StringBase@G@@AAE@ABV0@@Z). The delegation has to be visible here
// for this TU to encode the same call.
#include "../../../../Libraries/Source/string/StringBase.h"

#include "../../../../Libraries/Source/WWVegas/WWLib/unicode_string.h"
inline UnicodeString::UnicodeString(const UnicodeString &that) { ((StringBase<unsigned short> *)this)->StringBase<unsigned short>::StringBase(*(const StringBase<unsigned short> *)&that); }


// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameNetwork/GameSpy/StagingRoomGameInfo.h
class GameSpyStagingRoom
{
public:
	UnicodeString getGameName(void) const;

private:
	char m_unreconstructed_00[0x418];
	UnicodeString m_gameName;						///< retail this+0x418
};

// ?getGameName@GameSpyStagingRoom@@QBE?AVUnicodeString@@XZ
UnicodeString GameSpyStagingRoom::getGameName(void) const
{
	return m_gameName;
}

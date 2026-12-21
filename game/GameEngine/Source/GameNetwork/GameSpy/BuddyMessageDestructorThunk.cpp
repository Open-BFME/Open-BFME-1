// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Ob2 /Gy /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main /Igame/Libraries/Source/WWVegas/WWLib
// stlport
//
// Retail ~BuddyMessage (0x004EA4B0, 90 B) releases the +0x14 wide string and
// the +0x10 and +0x08 narrow strings in reverse member order, each by a direct
// call to StringBase<T>::releaseBuffer (0x008881D0 / 0x00887940). The members
// use the real string types so those calls carry their real callee names; the
// former private stand-in classes needed /alternatename aliases that cannot
// prove this body as retail's copy.

#include "ascii_string.h"

#include "unicode_string.h"

// Retail inlines ~UnicodeString: temporaries are released by a direct call to
// StringBase<unsigned short>::releaseBuffer (0x008881D0), not the ??1UnicodeString stub.
inline UnicodeString::~UnicodeString() { ((StringBase<unsigned short> *)this)->releaseBuffer(); }

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameNetwork/GameSpy/BuddyDefs.h
class BuddyMessage
{
public:
	BuddyMessage(const BuddyMessage &);
	~BuddyMessage();

	unsigned int m_timestamp;
	unsigned int m_senderID;
	AsciiString m_senderNick;
	unsigned int m_recipientID;
	AsciiString m_recipientNick;
	UnicodeString m_message;
};

// ??1BuddyMessage@@QAE@XZ
// inline __declspec(noinline): the four GUI TUs that destroy a BuddyMessage
// emit the same body as a "pick any" COMDAT; a strong definition here would
// collide with them. forceBuddyMessageDestructor below emits this copy.
inline __declspec(noinline) BuddyMessage::~BuddyMessage()
{
}

// ?forceBuddyMessageDestructor@@YAXPAVBuddyMessage@@@Z absent-from-retail
void forceBuddyMessageDestructor(BuddyMessage *message){ message->~BuddyMessage(); }

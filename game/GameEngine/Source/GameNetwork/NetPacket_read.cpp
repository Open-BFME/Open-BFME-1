// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// readable body of ?readAckBothMessage@NetPacket@@KAPAVNetCommandMsg@@PAEAAH@Z: game/GameEngine/Source/GameNetwork/NetPacket.cpp
// readable body of ?readAckStage1Message@NetPacket@@KAPAVNetCommandMsg@@PAEAAH@Z: game/GameEngine/Source/GameNetwork/NetPacket.cpp
// readable body of ?readAckStage2Message@NetPacket@@KAPAVNetCommandMsg@@PAEAAH@Z: game/GameEngine/Source/GameNetwork/NetPacket.cpp
// readable body of ?readFileAnnounceMessage@NetPacket@@KAPAVNetCommandMsg@@PAEAAH@Z: game/GameEngine/Source/GameNetwork/NetPacket.cpp
// readable body of ?readFileMessage@NetPacket@@KAPAVNetCommandMsg@@PAEAAH@Z: game/GameEngine/Source/GameNetwork/NetPacket.cpp
// readable body of ?readFrameMessage@NetPacket@@KAPAVNetCommandMsg@@PAEAAH@Z: game/GameEngine/Source/GameNetwork/NetPacket.cpp

// NetPacket's per-type message readers.
//
// Each one allocates the command class for its type and pulls that class's own
// fields out of the packet buffer, advancing the caller's cursor. They are the
// mirror of the FillBufferWith* serialisers.
//
// Every allocation here is a plain ??2@YAPAXI@Z, not a memory pool: BFME
// de-pooled the whole netcode object graph, so the sizes retail pushes are the
// de-pooled ones -- 0x1C for a bare NetCommandMsg where the reference's pooled
// layout would be four bytes larger.
//
// These live outside NetPacket.cpp because that file models the command classes
// through the reference's pooled headers, which put every field four bytes too
// high and route allocation through newInstance().
//
// Naming note: this family is where several ledger rows were misattributed.
// readKeepAliveMessage, readDisconnectKeepAliveMessage, readLoadCompleteMessage,
// readTimeOutGameStartMessage, readPacketRouterQueryMessage and
// readPacketRouterAckMessage were all claimed on one 86-byte body at 0x0006C090,
// which is GameEngine::createMessageStream and constructs nothing of the sort;
// readProgressMessage was claimed on readPlayerLeaveMessage's body; and
// readDisconnectFrameMessage, readDisconnectScreenOffMessage and
// readFrameResendRequestMessage on readDestroyPlayerMessage's. The bodies below
// are the real ones, identified by the constructor each one calls.

#include <string.h>
#include <wchar.h>

// Declared here so the array allocation binds to the game's own operator new[]
// at 0x00881F70 rather than the CRT import the /MD default would pull in.
void *__cdecl operator new[](unsigned int size);

#include "../../Include/Common/ScalarTypes.h"




#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?bfmeDescribeZH@BfmeOrderZH@@QAE?AVAsciiString@@XZ")() throw(...);
extern "C" void __identifier("?bfmeDescribeZI@BfmeOrderZI@@QAE?AVAsciiString@@XZ")() throw(...);
extern "C" void __identifier("?bfmeDescribeZO@BfmeOrderZO@@QAE?AVAsciiStringZO@@XZ")() throw(...);
extern "C" void __identifier("?bfmeDescribeZQ@BfmeOrderZQ@@QAE?AVAsciiString@@XZ")() throw(...);
extern "C" void __identifier("?bfmeDescribeZS@BfmeOrderZS@@QAE?AVAsciiString@@XZ")() throw(...);
extern "C" void __identifier("?get@Rva00662790Holder@@QAEIXZ")() throw(...);
extern "C" void __identifier("?get@Rva00673830Holder@@QAEIXZ")() throw(...);
extern "C" void __identifier("?get@Rva00673A40WordGetter@@QBEIXZ")() throw(...);
extern "C" void __identifier("?getContentsAsAsciiString@NetCommandMsg@@UAE?AVAsciiString@@XZ")() throw(...);
extern "C" void __identifier("?getContentsAsAsciiString@NetFrameCommandMsg@@UAE?AVAsciiString@@XZ")() throw(...);
extern "C" void __identifier("?getSortNumber@NetAckStage1CommandMsg@@UAEHXZ")() throw(...);
extern "C" void __identifier("?method@Rva00675A80@@QAE?AVAsciiString@@XZ")() throw(...);
extern "C" void __identifier("?rva00674E10@NetAckStage2CommandMsg@@QAE?AVAsciiString@@XZ")() throw(...);
extern "C" void __identifier("?unknownSlot08@NetCommandMsg@@UAE_NXZ")() throw(...);

enum { NETCOMMANDTYPE_FRAMEINFO = 3, NETCOMMANDTYPE_ROUTERFALLBACK = 22 };

enum { MAX_SLOTS = 8 };

// See NetCommandMsg_text.cpp for why the string classes are the StringBase
// instantiations themselves rather than wrappers, and why every holder has to
// be a friend to reach the private constructors.
static int stringLength(const char *s)
{
	return (int)strlen(s);
}

static int stringLength(const unsigned short *s)
{
	return (int)wcslen((const wchar_t *)s);
}

template <typename T>
class StringBase
{
	friend class BFMENetRequestGameSpyStatsAuthKeyCommandMsg;
	friend class BFMENetGameSpyStatsAuthKeyCommandMsg;
	friend class NetFileCommandMsg;
	friend class NetFileAnnounceCommandMsg;
	friend class NetDisconnectChatCommandMsg;
	friend class NetChatCommandMsg;
	friend class NetPacket;

public:
	// Inline in retail: the chat readers expand this into a length call followed
	// by the counted overload rather than calling it.
	void set(const T *str) { set(str, stringLength(str)); }
	void set(const T *str, int len);

	// Inline in retail: assignment lands straight on set().
	StringBase<T> &operator=(const StringBase<T> &src) { set(src); return *this; }
	void set(const StringBase<T> &src);

private:
	// Inline: retail expands the default construction into the single zero
	// store rather than calling ??0?$StringBase@G@@AAE@XZ.
	StringBase() { m_data = 0; }
	StringBase(const T *str);
	StringBase(const StringBase<T> &src);
	~StringBase();
	void releaseBuffer();

	struct Header
	{
		int ref_count;
		unsigned short length;
		unsigned short capacity;
		T data[1];
	};

	Header *m_data;
};

// Retail calls releaseBuffer (0x00887940) directly, not the 0x0005EE90 stub.
template <> inline StringBase<char>::~StringBase() { releaseBuffer(); }
typedef StringBase<char> AsciiString;
typedef StringBase<unsigned short> UnicodeString;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameNetwork/NetCommandMsg.h
class NetCommandMsg
{
public:
	NetCommandMsg();
	virtual ~NetCommandMsg();

protected:
	UnsignedInt m_timestamp;						// this+0x04
	UnsignedInt m_executionFrame;					// this+0x08
	UnsignedInt m_playerID;							// this+0x0C
	UnsignedShort m_id;								// this+0x10
	Int m_commandType;								// this+0x14
	Int m_referenceCount;							// this+0x18
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, NetCommandMsg, "?get@Rva00662790Holder@@QAEIXZ" )
	BFME_TABLE_SLOT( tableSlot02, NetCommandMsg, "?unknownSlot08@NetCommandMsg@@UAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot03, NetCommandMsg, "?getContentsAsAsciiString@NetCommandMsg@@UAE?AVAsciiString@@XZ" )
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameNetwork/NetCommandMsg.h
class NetKeepAliveCommandMsg : public NetCommandMsg
{
public:
	NetKeepAliveCommandMsg();
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameNetwork/NetCommandMsg.h
class NetDisconnectKeepAliveCommandMsg : public NetCommandMsg
{
public:
	NetDisconnectKeepAliveCommandMsg();
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameNetwork/NetCommandMsg.h
class NetAckBothCommandMsg : public NetCommandMsg
{
public:
	NetAckBothCommandMsg();
	void setCommandID(UnsignedShort commandID);
	void setOriginalPlayerID(UnsignedByte originalPlayerID);

	UnsignedShort m_commandID;						// this+0x1C
	UnsignedByte m_originalPlayerID;				// this+0x1E
	UnsignedInt m_originalExecutionFrame;			// this+0x20
	BFME_TABLE_SLOT( tableSlot01, NetCommandMsg, "?get@Rva00673830Holder@@QAEIXZ" )
	BFME_TABLE_SLOT( tableSlot03, NetCommandMsg, "?bfmeDescribeZH@BfmeOrderZH@@QAE?AVAsciiString@@XZ" )
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameNetwork/NetCommandMsg.h
class NetAckStage1CommandMsg : public NetCommandMsg
{
public:
	NetAckStage1CommandMsg();
	void setCommandID(UnsignedShort commandID);
	void setOriginalPlayerID(UnsignedByte originalPlayerID);

	UnsignedShort m_commandID;						// this+0x1C
	UnsignedByte m_originalPlayerID;				// this+0x1E
	UnsignedInt m_originalExecutionFrame;			// this+0x20
	BFME_TABLE_SLOT( tableSlot01, NetCommandMsg, "?getSortNumber@NetAckStage1CommandMsg@@UAEHXZ" )
	BFME_TABLE_SLOT( tableSlot03, NetCommandMsg, "?bfmeDescribeZI@BfmeOrderZI@@QAE?AVAsciiString@@XZ" )
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameNetwork/NetCommandMsg.h
class NetAckStage2CommandMsg : public NetCommandMsg
{
public:
	NetAckStage2CommandMsg();
	void setCommandID(UnsignedShort commandID);
	void setOriginalPlayerID(UnsignedByte originalPlayerID);

	UnsignedShort m_commandID;						// this+0x1C
	UnsignedByte m_originalPlayerID;				// this+0x1E
	UnsignedInt m_originalExecutionFrame;			// this+0x20
	BFME_TABLE_SLOT( tableSlot01, NetCommandMsg, "?get@Rva00673A40WordGetter@@QBEIXZ" )
	BFME_TABLE_SLOT( tableSlot03, NetCommandMsg, "?rva00674E10@NetAckStage2CommandMsg@@QAE?AVAsciiString@@XZ" )
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameNetwork/NetCommandMsg.h
class NetProgressCommandMsg : public NetCommandMsg
{
public:
	NetProgressCommandMsg();
	void setPercentage(UnsignedByte percent);

	UnsignedByte m_percent;							// this+0x1C
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameNetwork/NetCommandMsg.h
class NetDisconnectFrameCommandMsg : public NetCommandMsg
{
public:
	NetDisconnectFrameCommandMsg();
	void setDisconnectFrame(UnsignedInt frame);

	UnsignedInt m_disconnectFrame;					// this+0x1C
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameNetwork/NetCommandMsg.h
class NetDisconnectScreenOffCommandMsg : public NetCommandMsg
{
public:
	NetDisconnectScreenOffCommandMsg();
	void setNewFrame(UnsignedInt frame);

	UnsignedInt m_newFrame;							// this+0x1C
};

class BFMENetInformPlayerLeaveFrameCommandMsg : public NetCommandMsg
{
public:
	BFMENetInformPlayerLeaveFrameCommandMsg();
	void setLeavingPlayerID(Int playerID);
	void setLeaveFrame(UnsignedInt frame);
	UnsignedInt m_leaveFrame;
	Int m_leavingPlayerID;
	BFME_TABLE_SLOT( tableSlot03, NetCommandMsg, "?bfmeDescribeZO@BfmeOrderZO@@QAE?AVAsciiStringZO@@XZ" )
};

class BFMENetRequestFrameDataCommandMsg : public NetCommandMsg
{
public:
	BFMENetRequestFrameDataCommandMsg();
	void setFirstFrame(UnsignedInt frame);
	void setLastFrame(UnsignedInt frame);
	UnsignedInt m_firstFrame;
	UnsignedInt m_lastFrame;
	BFME_TABLE_SLOT( tableSlot03, NetCommandMsg, "?bfmeDescribeZQ@BfmeOrderZQ@@QAE?AVAsciiString@@XZ" )
};

// Type 3, the frame-info command, and the only one whose constructor retail
// inlines into its reader -- so the constructor is written inline here too.
// FINDINGS pins what the three fields carry: sendFrameInfo stamps the sender's
// TheGameLogic->getFrame() at +0x1C and the frame's total command count at
// +0x24, and the receiving half copies +0x20 into the per-player dword array at
// ConnectionManager+0x120A0. Nothing names that third value, so it keeps its
// offset. The count starting at -1 is the same "not yet known" sentinel the base
// uses for m_executionFrame.
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameNetwork/NetCommandMsg.h
class NetFrameCommandMsg : public NetCommandMsg
{
public:
	virtual ~NetFrameCommandMsg();
	NetFrameCommandMsg()
	{
		m_frame = 0;
		m_field20 = 0;
		m_commandCount = -1;
		m_commandType = NETCOMMANDTYPE_FRAMEINFO;
	}

	UnsignedInt m_frame;							// this+0x1C
	UnsignedInt m_field20;							// this+0x20
	UnsignedInt m_commandCount;						// this+0x24
	BFME_TABLE_SLOT( tableSlot03, NetCommandMsg, "?getContentsAsAsciiString@NetFrameCommandMsg@@UAE?AVAsciiString@@XZ" )
};

// BFME-only type 22: the router fallback list published by 0x00666000.
// Entries are ordered player IDs; the reader widens wire bytes, including
// the unused-entry marker 255. Retail inlines this constructor into the reader.
class BFMENetRouterFallbackCommandMsg : public NetCommandMsg
{
public:
	BFMENetRouterFallbackCommandMsg()
	{
		m_commandType = NETCOMMANDTYPE_ROUTERFALLBACK;
	}

	void setPlayerOrder(const Int *players);

	Int m_playerOrder[MAX_SLOTS];						// this+0x1C .. +0x38
};

class BFMENetRequestPlayerLeaveCommandMsg : public NetCommandMsg
{
public:
	BFMENetRequestPlayerLeaveCommandMsg();
	void setRequestedPlayerID(Int playerID);

	Int m_requestedPlayerID;						// this+0x1C
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameNetwork/NetCommandMsg.h
class NetDisconnectChatCommandMsg : public NetCommandMsg
{
public:
	NetDisconnectChatCommandMsg();
	void setText(UnicodeString text);

	UnicodeString m_text;							// this+0x1C
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameNetwork/NetCommandMsg.h
class NetChatCommandMsg : public NetCommandMsg
{
public:
	NetChatCommandMsg();
	void setText(UnicodeString text);
	void setPlayerMask(Int playerMask);

	UnicodeString m_text;							// this+0x1C
	Int m_playerMask;								// this+0x20
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameNetwork/NetCommandMsg.h
class NetFileCommandMsg : public NetCommandMsg
{
public:
	NetFileCommandMsg();
	void setFileData(UnsignedByte *data, UnsignedInt dataLength);

	// Inline: retail expands it to the member assignment rather than calling out.
	void setPortableFilename(AsciiString filename) { m_portableFilename = filename; }

	AsciiString m_portableFilename;					// this+0x1C
	UnsignedByte *m_data;							// this+0x20
	UnsignedInt m_dataLength;						// this+0x24
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameNetwork/NetCommandMsg.h
class NetFileAnnounceCommandMsg : public NetCommandMsg
{
public:
	NetFileAnnounceCommandMsg();
	void setFileID(UnsignedShort fileID);
	void setPlayerMask(UnsignedByte playerMask);

	void setPortableFilename(AsciiString filename) { m_portableFilename = filename; }

	AsciiString m_portableFilename;					// this+0x1C
	UnsignedShort m_fileID;							// this+0x20
	UnsignedByte m_playerMask;						// this+0x22
};

class BFMENetRequestGameSpyStatsAuthKeyCommandMsg : public NetCommandMsg
{
public:
	BFMENetRequestGameSpyStatsAuthKeyCommandMsg();
	void setText1C(AsciiString text);

	AsciiString m_text1C;							// this+0x1C
	BFME_TABLE_SLOT( tableSlot03, NetCommandMsg, "?method@Rva00675A80@@QAE?AVAsciiString@@XZ" )
};

class BFMENetGameSpyStatsAuthKeyCommandMsg : public NetCommandMsg
{
public:
	BFMENetGameSpyStatsAuthKeyCommandMsg();
	void setText1C(AsciiString text);
	void setText20(AsciiString text);

	AsciiString m_text1C;							// this+0x1C
	AsciiString m_text20;							// this+0x20
	BFME_TABLE_SLOT( tableSlot03, NetCommandMsg, "?bfmeDescribeZS@BfmeOrderZS@@QAE?AVAsciiString@@XZ" )
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameNetwork/NetPacket.h
class NetPacket
{
protected:
	static NetCommandMsg *readFrameMessage(UnsignedByte *packetData, Int &readOffset);
	static NetCommandMsg *readRouterFallbackMessage(UnsignedByte *packetData, Int &readOffset);
	static NetCommandMsg *readFileMessage(UnsignedByte *packetData, Int &readOffset);
	static NetCommandMsg *readFileAnnounceMessage(UnsignedByte *packetData, Int &readOffset);
	static NetCommandMsg *readRequestPlayerLeaveMessage(UnsignedByte *packetData, Int &readOffset);
	static NetCommandMsg *readAckBothMessage(UnsignedByte *packetData, Int &readOffset);
	static NetCommandMsg *readAckStage1Message(UnsignedByte *packetData, Int &readOffset);
	static NetCommandMsg *readAckStage2Message(UnsignedByte *packetData, Int &readOffset);
	static NetCommandMsg *readKeepAliveMessage(UnsignedByte *data, Int &i);
	static NetCommandMsg *readDisconnectKeepAliveMessage(UnsignedByte *data, Int &i);
	static NetCommandMsg *readProgressMessage(UnsignedByte *packetData, Int &readOffset);
	static NetCommandMsg *readLoadCompleteMessage(UnsignedByte *data, Int &i);
	static NetCommandMsg *readTimeOutGameStartMessage(UnsignedByte *data, Int &i);
	static NetCommandMsg *readDisconnectFrameMessage(UnsignedByte *packetData, Int &readOffset);
	static NetCommandMsg *readDisconnectScreenOffMessage(UnsignedByte *packetData, Int &readOffset);
	static NetCommandMsg *readInformPlayerLeaveFrameMessage(UnsignedByte *packetData, Int &readOffset);
	static NetCommandMsg *readRequestFrameDataMessage(UnsignedByte *packetData, Int &readOffset);
};

NetCommandMsg *NetPacket::readFrameMessage(UnsignedByte *packetData, Int &readOffset)
{
	NetFrameCommandMsg *msg = new NetFrameCommandMsg;

	UnsignedInt frame = 0;
	memcpy(&frame, packetData + readOffset, sizeof(frame));
	readOffset += sizeof(frame);
	msg->m_frame = frame;

	UnsignedInt field20 = 0;
	memcpy(&field20, packetData + readOffset, sizeof(field20));
	readOffset += sizeof(field20);
	msg->m_field20 = field20;

	UnsignedInt commandCount = 0;
	memcpy(&commandCount, packetData + readOffset, sizeof(commandCount));
	readOffset += sizeof(commandCount);
	msg->m_commandCount = commandCount;

	return msg;
}

NetCommandMsg *NetPacket::readRouterFallbackMessage(UnsignedByte *packetData, Int &readOffset)
{
	BFMENetRouterFallbackCommandMsg *msg = new BFMENetRouterFallbackCommandMsg;
	Int playerOrder[MAX_SLOTS];

	for (Int slot = 0; slot < MAX_SLOTS; ++slot) {
		playerOrder[slot] = packetData[readOffset];
		++readOffset;
	}
	msg->setPlayerOrder(playerOrder);

	return msg;
}

NetCommandMsg *NetPacket::readRequestPlayerLeaveMessage(UnsignedByte *packetData, Int &readOffset)
{
	BFMENetRequestPlayerLeaveCommandMsg *msg = new BFMENetRequestPlayerLeaveCommandMsg;

	Int playerID = 0;
	memcpy(&playerID, packetData + readOffset, sizeof(playerID));
	readOffset += sizeof(playerID);
	msg->setRequestedPlayerID(playerID);

	return msg;
}

NetCommandMsg *NetPacket::readAckBothMessage(UnsignedByte *packetData, Int &readOffset)
{
	NetAckBothCommandMsg *msg = new NetAckBothCommandMsg;

	UnsignedShort commandID = 0;
	memcpy(&commandID, packetData + readOffset, sizeof(UnsignedShort));
	readOffset += sizeof(UnsignedShort);
	msg->setCommandID(commandID);

	UnsignedByte originalPlayerID = 0;
	memcpy(&originalPlayerID, packetData + readOffset, sizeof(UnsignedByte));
	readOffset += sizeof(UnsignedByte);
	msg->setOriginalPlayerID(originalPlayerID);

	// BFME-only, and written through the field rather than a setter -- there is
	// no setOriginalExecutionFrame anywhere in the image.
	UnsignedInt originalExecutionFrame = 0;
	memcpy(&originalExecutionFrame, packetData + readOffset, sizeof(originalExecutionFrame));
	readOffset += sizeof(originalExecutionFrame);
	msg->m_originalExecutionFrame = originalExecutionFrame;

	return msg;
}

NetCommandMsg *NetPacket::readAckStage1Message(UnsignedByte *packetData, Int &readOffset)
{
	NetAckStage1CommandMsg *msg = new NetAckStage1CommandMsg;

	UnsignedShort commandID = 0;
	memcpy(&commandID, packetData + readOffset, sizeof(UnsignedShort));
	readOffset += sizeof(UnsignedShort);
	msg->setCommandID(commandID);

	UnsignedByte originalPlayerID = 0;
	memcpy(&originalPlayerID, packetData + readOffset, sizeof(UnsignedByte));
	readOffset += sizeof(UnsignedByte);
	msg->setOriginalPlayerID(originalPlayerID);

	// BFME-only, and written through the field rather than a setter -- there is
	// no setOriginalExecutionFrame anywhere in the image.
	UnsignedInt originalExecutionFrame = 0;
	memcpy(&originalExecutionFrame, packetData + readOffset, sizeof(originalExecutionFrame));
	readOffset += sizeof(originalExecutionFrame);
	msg->m_originalExecutionFrame = originalExecutionFrame;

	return msg;
}

NetCommandMsg *NetPacket::readAckStage2Message(UnsignedByte *packetData, Int &readOffset)
{
	NetAckStage2CommandMsg *msg = new NetAckStage2CommandMsg;

	UnsignedShort commandID = 0;
	memcpy(&commandID, packetData + readOffset, sizeof(UnsignedShort));
	readOffset += sizeof(UnsignedShort);
	msg->setCommandID(commandID);

	UnsignedByte originalPlayerID = 0;
	memcpy(&originalPlayerID, packetData + readOffset, sizeof(UnsignedByte));
	readOffset += sizeof(UnsignedByte);
	msg->setOriginalPlayerID(originalPlayerID);

	// BFME-only, and written through the field rather than a setter -- there is
	// no setOriginalExecutionFrame anywhere in the image.
	UnsignedInt originalExecutionFrame = 0;
	memcpy(&originalExecutionFrame, packetData + readOffset, sizeof(originalExecutionFrame));
	readOffset += sizeof(originalExecutionFrame);
	msg->m_originalExecutionFrame = originalExecutionFrame;

	return msg;
}

NetCommandMsg *NetPacket::readKeepAliveMessage(UnsignedByte *data, Int &i)
{
	NetKeepAliveCommandMsg *msg = new NetKeepAliveCommandMsg;

	return msg;
}

NetCommandMsg *NetPacket::readDisconnectKeepAliveMessage(UnsignedByte *data, Int &i)
{
	NetDisconnectKeepAliveCommandMsg *msg = new NetDisconnectKeepAliveCommandMsg;

	return msg;
}

NetCommandMsg *NetPacket::readProgressMessage(UnsignedByte *packetData, Int &readOffset)
{
	NetProgressCommandMsg *msg = new NetProgressCommandMsg;

	UnsignedByte percentage = 0;
	memcpy(&percentage, packetData + readOffset, sizeof(UnsignedByte));
	readOffset += sizeof(UnsignedByte);
	msg->setPercentage(percentage);

	return msg;
}

// Both carry no payload at all, so both are a bare NetCommandMsg whose type the
// caller stamps. They are two separate 86-byte bodies rather than one folded
// copy only because each encodes its own SEH scope-table pointer.
NetCommandMsg *NetPacket::readLoadCompleteMessage(UnsignedByte *data, Int &i)
{
	NetCommandMsg *msg = new NetCommandMsg;

	return msg;
}

NetCommandMsg *NetPacket::readTimeOutGameStartMessage(UnsignedByte *data, Int &i)
{
	NetCommandMsg *msg = new NetCommandMsg;

	return msg;
}

NetCommandMsg *NetPacket::readDisconnectFrameMessage(UnsignedByte *packetData, Int &readOffset)
{
	NetDisconnectFrameCommandMsg *msg = new NetDisconnectFrameCommandMsg;

	UnsignedInt disconnectFrame = 0;
	memcpy(&disconnectFrame, packetData + readOffset, sizeof(disconnectFrame));
	readOffset += sizeof(disconnectFrame);
	msg->setDisconnectFrame(disconnectFrame);

	return msg;
}

NetCommandMsg *NetPacket::readDisconnectScreenOffMessage(UnsignedByte *packetData, Int &readOffset)
{
	NetDisconnectScreenOffCommandMsg *msg = new NetDisconnectScreenOffCommandMsg;

	UnsignedInt newFrame = 0;
	memcpy(&newFrame, packetData + readOffset, sizeof(newFrame));
	readOffset += sizeof(newFrame);
	msg->setNewFrame(newFrame);

	return msg;
}

NetCommandMsg *NetPacket::readInformPlayerLeaveFrameMessage(UnsignedByte *packetData, Int &readOffset)
{
	BFMENetInformPlayerLeaveFrameCommandMsg *msg = new BFMENetInformPlayerLeaveFrameCommandMsg;
	Int playerID = 0;
	memcpy(&playerID, packetData + readOffset, sizeof(playerID));
	readOffset += sizeof(playerID);
	msg->setLeavingPlayerID(playerID);
	UnsignedInt leaveFrame = 0;
	memcpy(&leaveFrame, packetData + readOffset, sizeof(leaveFrame));
	readOffset += sizeof(leaveFrame);
	msg->setLeaveFrame(leaveFrame);
	return msg;
}

NetCommandMsg *NetPacket::readRequestFrameDataMessage(UnsignedByte *packetData, Int &readOffset)
{
	BFMENetRequestFrameDataCommandMsg *msg = new BFMENetRequestFrameDataCommandMsg;
	UnsignedInt firstFrame = 0;
	memcpy(&firstFrame, packetData + readOffset, sizeof(firstFrame));
	readOffset += sizeof(firstFrame);
	msg->setFirstFrame(firstFrame);
	UnsignedInt lastFrame = 0;
	memcpy(&lastFrame, packetData + readOffset, sizeof(lastFrame));
	readOffset += sizeof(lastFrame);
	msg->setLastFrame(lastFrame);
	return msg;
}

// The filename arrives in its portable form and NUL-terminated, so both file
// readers copy it out byte by byte before anything else.
NetCommandMsg *NetPacket::readFileMessage(UnsignedByte *packetData, Int &readOffset)
{
	NetFileCommandMsg *msg = new NetFileCommandMsg;
	char filename[260];
	char *filenameCursor = filename;

	while (packetData[readOffset] != 0) {
		*filenameCursor = packetData[readOffset];
		++filenameCursor;
		++readOffset;
	}
	*filenameCursor = 0;
	++readOffset;
	msg->setPortableFilename(AsciiString(filename));

	UnsignedInt dataLength = 0;
	memcpy(&dataLength, packetData + readOffset, sizeof(dataLength));
	readOffset += sizeof(dataLength);

	UnsignedByte *fileData = new UnsignedByte[dataLength];
	memcpy(fileData, packetData + readOffset, dataLength);
	readOffset += dataLength;

	msg->setFileData(fileData, dataLength);

	return msg;
}

NetCommandMsg *NetPacket::readFileAnnounceMessage(UnsignedByte *packetData, Int &readOffset)
{
	NetFileAnnounceCommandMsg *msg = new NetFileAnnounceCommandMsg;
	char filename[260];
	char *filenameCursor = filename;

	while (packetData[readOffset] != 0) {
		*filenameCursor = packetData[readOffset];
		++filenameCursor;
		++readOffset;
	}
	*filenameCursor = 0;
	++readOffset;
	msg->setPortableFilename(AsciiString(filename));

	UnsignedShort fileID = 0;
	memcpy(&fileID, packetData + readOffset, sizeof(fileID));
	readOffset += sizeof(fileID);
	msg->setFileID(fileID);

	UnsignedByte playerMask = 0;
	memcpy(&playerMask, packetData + readOffset, sizeof(playerMask));
	readOffset += sizeof(playerMask);
	msg->setPlayerMask(playerMask);

	return msg;
}


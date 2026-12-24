// ?ConstructNetCommandMsgFromRawData@NetPacket@@SAPAVNetCommandRef@@PAEG@Z
// cl: /DNDEBUG /MD /EHsc
//
// NetPacket::ConstructNetCommandMsgFromRawData at 0x0067EE40 (940 bytes): reads the
// tagged header of one network command (T type, R relay, P player, C command id,
// F frame) and hands the data part (D) to the reader for that command type.
// Zero Hour's NetPacket.cpp has the same function. This game has no reader for the
// disconnect start marker (23), the run-ahead or the router query commands; router
// fallback, leave coordination and the statistics keys take their place. The default
// type is ACKBOTH (0). An unknown type and a failed read both return NULL.
#include <string.h>
#define NULL 0
typedef unsigned char UnsignedByte;
typedef unsigned short UnsignedShort;
typedef unsigned int UnsignedInt;
typedef int Int;
typedef bool Bool;
enum NetCommandType {
    NETCOMMANDTYPE_ACKBOTH = 0,
    NETCOMMANDTYPE_ACKSTAGE1 = 1,
    NETCOMMANDTYPE_ACKSTAGE2 = 2,
    NETCOMMANDTYPE_FRAMEINFO = 3,
    NETCOMMANDTYPE_GAMECOMMAND = 4,
    NETCOMMANDTYPE_REQUESTGAMESPYSTATSAUTHKEY = 5,
    NETCOMMANDTYPE_GAMESPYSTATSAUTHKEY = 6,
    NETCOMMANDTYPE_REQUESTPLAYERLEAVE = 7,
    NETCOMMANDTYPE_INFORMPLAYERLEAVEFRAME = 8,
    NETCOMMANDTYPE_REQUESTFRAMEDATA = 9,
    NETCOMMANDTYPE_PLAYERLEAVE = 10,
    NETCOMMANDTYPE_DESTROYPLAYER = 11,
    NETCOMMANDTYPE_KEEPALIVE = 12,
    NETCOMMANDTYPE_DISCONNECTCHAT = 13,
    NETCOMMANDTYPE_CHAT = 14,
    NETCOMMANDTYPE_PROGRESS = 15,
    NETCOMMANDTYPE_LOADCOMPLETE = 16,
    NETCOMMANDTYPE_TIMEOUTSTART = 17,
    NETCOMMANDTYPE_WRAPPER = 18,
    NETCOMMANDTYPE_FILE = 19,
    NETCOMMANDTYPE_FILEANNOUNCE = 20,
    NETCOMMANDTYPE_FILEPROGRESS = 21,
    NETCOMMANDTYPE_ROUTERFALLBACK = 22,
    NETCOMMANDTYPE_DISCONNECTSTART = 23,
    NETCOMMANDTYPE_DISCONNECTKEEPALIVE = 24,
    NETCOMMANDTYPE_DISCONNECTPLAYER = 25,
    NETCOMMANDTYPE_DISCONNECTVOTE = 26,
    NETCOMMANDTYPE_DISCONNECTFRAME = 27,
    NETCOMMANDTYPE_DISCONNECTSCREENOFF = 28
};
#define TRUE true
#define FALSE false
class NetCommandMsg {
public:
    void setExecutionFrame(unsigned int n) {m_frame=n;}
    void setID(unsigned short n) {m_id=n;}
    void setPlayerID(unsigned int n) {m_player=n;}
    void setNetCommandType(NetCommandType n) {m_type=n;}
    void detach();
private:
    void *m_vptr;
    unsigned int m_timestamp;
    unsigned int m_frame;
    unsigned int m_player;
    unsigned short m_id;
    NetCommandType m_type;
    int m_referenceCount;
};
class NetCommandRef {
public:
    NetCommandRef(NetCommandMsg *msg);
    void setRelay(unsigned char relay) {m_relay=relay;}
private:
    NetCommandMsg *m_msg;
    NetCommandRef *m_next;
    NetCommandRef *m_prev;
    unsigned char m_relay;
    unsigned int m_timeLastSent;
};
class NetPacket {
public:
    static NetCommandRef *ConstructNetCommandMsgFromRawData(unsigned char *data,unsigned short length);
protected:
    static NetCommandMsg *readGameMessage(unsigned char *data, int &offset);
    static NetCommandMsg *readAckBothMessage(unsigned char *data, int &offset);
    static NetCommandMsg *readAckStage1Message(unsigned char *data, int &offset);
    static NetCommandMsg *readAckStage2Message(unsigned char *data, int &offset);
    static NetCommandMsg *readFrameMessage(unsigned char *data, int &offset);
    static NetCommandMsg *readRouterFallbackMessage(unsigned char *data, int &offset);
    static NetCommandMsg *readPlayerLeaveMessage(unsigned char *data, int &offset);
    static NetCommandMsg *readDestroyPlayerMessage(unsigned char *data, int &offset);
    static NetCommandMsg *readKeepAliveMessage(unsigned char *data, int &offset);
    static NetCommandMsg *readDisconnectKeepAliveMessage(unsigned char *data, int &offset);
    static NetCommandMsg *readDisconnectPlayerMessage(unsigned char *data, int &offset);
    static NetCommandMsg *readDisconnectChatMessage(unsigned char *data, int &offset);
    static NetCommandMsg *readDisconnectVoteMessage(unsigned char *data, int &offset);
    static NetCommandMsg *readChatMessage(unsigned char *data, int &offset);
    static NetCommandMsg *readProgressMessage(unsigned char *data, int &offset);
    static NetCommandMsg *readLoadCompleteMessage(unsigned char *data, int &offset);
    static NetCommandMsg *readTimeOutGameStartMessage(unsigned char *data, int &offset);
    static NetCommandMsg *readWrapperMessage(unsigned char *data, int &offset);
    static NetCommandMsg *readFileMessage(unsigned char *data, int &offset);
    static NetCommandMsg *readFileAnnounceMessage(unsigned char *data, int &offset);
    static NetCommandMsg *readFileProgressMessage(unsigned char *data, int &offset);
    static NetCommandMsg *readInformPlayerLeaveFrameMessage(unsigned char *data, int &offset);
    static NetCommandMsg *readRequestPlayerLeaveMessage(unsigned char *data, int &offset);
    static NetCommandMsg *readRequestFrameDataMessage(unsigned char *data, int &offset);
    static NetCommandMsg *readDisconnectFrameMessage(unsigned char *data, int &offset);
    static NetCommandMsg *readDisconnectScreenOffMessage(unsigned char *data, int &offset);
    static NetCommandMsg *readRequestGameSpyStatsAuthKeyMessage(unsigned char *data, int &offset);
    static NetCommandMsg *readGameSpyStatsAuthKeyMessage(unsigned char *data, int &offset);
};

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
// Counts as a use of v for the register allocator, but leaves no code.
#define KEEP_USE(v) { if (v) _ReadWriteBarrier(); else _ReadWriteBarrier(); }

NetCommandRef * NetPacket::ConstructNetCommandMsgFromRawData(UnsignedByte *data, UnsignedShort dataLength) {
	NetCommandType commandType = NETCOMMANDTYPE_ACKBOTH;
	UnsignedShort commandID = 0;
	UnsignedInt frame = 0;
	UnsignedByte playerID = 0;
	UnsignedByte relay = 0;

	Int offset = 0;
	Bool notDone = TRUE;
	NetCommandRef *ref = NULL;

	while ((offset < (Int)dataLength) && notDone) {
		if (data[offset] == 'T') {
			++offset;
			memcpy(&commandType, data + offset, sizeof(UnsignedByte));
			offset += sizeof(UnsignedByte);
		} else if (data[offset] == 'R') {
			++offset;
			memcpy(&relay, data + offset, sizeof(UnsignedByte));
			offset += sizeof(UnsignedByte);
		} else if (data[offset] == 'P') {
			++offset;
			memcpy(&playerID, data + offset, sizeof(UnsignedByte));
			offset += sizeof(UnsignedByte);
		} else if (data[offset] == 'C') {
			++offset;
			memcpy(&commandID, data + offset, sizeof(UnsignedShort));
			offset += sizeof(UnsignedShort);
		} else if (data[offset] == 'F') {
			++offset;
			memcpy(&frame, data + offset, sizeof(UnsignedInt));
			offset += sizeof(UnsignedInt);
		} else if (data[offset] == 'D') {
			++offset;
			// Retail keeps the read position and, from here on, the message pointer
			// in the same register, so one variable holds both.
			Int payloadOffset = offset;
			if (commandType == NETCOMMANDTYPE_GAMECOMMAND) {
				offset = (Int)readGameMessage(data, payloadOffset);
			}
			else if (commandType == NETCOMMANDTYPE_ACKBOTH) {
				offset = (Int)readAckBothMessage(data, payloadOffset);
			}
			else if (commandType == NETCOMMANDTYPE_ACKSTAGE1) {
				offset = (Int)readAckStage1Message(data, payloadOffset);
			}
			else if (commandType == NETCOMMANDTYPE_ACKSTAGE2) {
				offset = (Int)readAckStage2Message(data, payloadOffset);
			}
			else if (commandType == NETCOMMANDTYPE_FRAMEINFO) {
				offset = (Int)readFrameMessage(data, payloadOffset);
			}
			else if (commandType == NETCOMMANDTYPE_ROUTERFALLBACK) {
				offset = (Int)readRouterFallbackMessage(data, payloadOffset);
			}
			else if (commandType == NETCOMMANDTYPE_PLAYERLEAVE) {
				offset = (Int)readPlayerLeaveMessage(data, payloadOffset);
			}
			else if (commandType == NETCOMMANDTYPE_DESTROYPLAYER) {
				offset = (Int)readDestroyPlayerMessage(data, payloadOffset);
			}
			else if (commandType == NETCOMMANDTYPE_KEEPALIVE) {
				offset = (Int)readKeepAliveMessage(data, payloadOffset);
			}
			else if (commandType == NETCOMMANDTYPE_DISCONNECTKEEPALIVE) {
				offset = (Int)readDisconnectKeepAliveMessage(data, payloadOffset);
			}
			else if (commandType == NETCOMMANDTYPE_DISCONNECTPLAYER) {
				offset = (Int)readDisconnectPlayerMessage(data, payloadOffset);
			}
			else if (commandType == NETCOMMANDTYPE_DISCONNECTCHAT) {
				offset = (Int)readDisconnectChatMessage(data, payloadOffset);
			}
			else if (commandType == NETCOMMANDTYPE_DISCONNECTVOTE) {
				offset = (Int)readDisconnectVoteMessage(data, payloadOffset);
			}
			else if (commandType == NETCOMMANDTYPE_CHAT) {
				offset = (Int)readChatMessage(data, payloadOffset);
			}
			else if (commandType == NETCOMMANDTYPE_PROGRESS) {
				offset = (Int)readProgressMessage(data, payloadOffset);
			}
			else if (commandType == NETCOMMANDTYPE_LOADCOMPLETE) {
				offset = (Int)readLoadCompleteMessage(data, payloadOffset);
			}
			else if (commandType == NETCOMMANDTYPE_TIMEOUTSTART) {
				offset = (Int)readTimeOutGameStartMessage(data, payloadOffset);
			}
			else if (commandType == NETCOMMANDTYPE_WRAPPER) {
				offset = (Int)readWrapperMessage(data, payloadOffset);
			}
			else if (commandType == NETCOMMANDTYPE_FILE) {
				offset = (Int)readFileMessage(data, payloadOffset);
			}
			else if (commandType == NETCOMMANDTYPE_FILEANNOUNCE) {
				offset = (Int)readFileAnnounceMessage(data, payloadOffset);
			}
			else if (commandType == NETCOMMANDTYPE_FILEPROGRESS) {
				offset = (Int)readFileProgressMessage(data, payloadOffset);
			}
			else if (commandType == NETCOMMANDTYPE_INFORMPLAYERLEAVEFRAME) {
				offset = (Int)readInformPlayerLeaveFrameMessage(data, payloadOffset);
			}
			else if (commandType == NETCOMMANDTYPE_REQUESTPLAYERLEAVE) {
				offset = (Int)readRequestPlayerLeaveMessage(data, payloadOffset);
			}
			else if (commandType == NETCOMMANDTYPE_REQUESTFRAMEDATA) {
				offset = (Int)readRequestFrameDataMessage(data, payloadOffset);
			}
			else if (commandType == NETCOMMANDTYPE_DISCONNECTFRAME) {
				offset = (Int)readDisconnectFrameMessage(data, payloadOffset);
			}
			else if (commandType == NETCOMMANDTYPE_DISCONNECTSCREENOFF) {
				offset = (Int)readDisconnectScreenOffMessage(data, payloadOffset);
			}
			else if (commandType == NETCOMMANDTYPE_REQUESTGAMESPYSTATSAUTHKEY) {
				offset = (Int)readRequestGameSpyStatsAuthKeyMessage(data, payloadOffset);
			}
			else if (commandType == NETCOMMANDTYPE_GAMESPYSTATSAUTHKEY) {
				offset = (Int)readGameSpyStatsAuthKeyMessage(data, payloadOffset);
			}
			else goto fail;
			if (offset == 0) goto fail;

			((NetCommandMsg *)offset)->setExecutionFrame(frame);
			((NetCommandMsg *)offset)->setID(commandID);
			((NetCommandMsg *)offset)->setPlayerID(playerID);
			((NetCommandMsg *)offset)->setNetCommandType(commandType);

			ref = new NetCommandRef((NetCommandMsg *)offset);
			ref->setRelay(relay);
			((NetCommandMsg *)offset)->detach();

			offset = payloadOffset;
			notDone = FALSE;
		}
	}

	return ref;
fail:
	KEEP_USE(offset == (Int)data)
	return NULL;
}

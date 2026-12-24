// ?getCommandList@NetPacket@@QAEPAVNetCommandList@@XZ
// cl: /DNDEBUG /MD /EHsc
//
// NetPacket::getCommandList, retail 0x00680980, 1,380 bytes plus its jump table.
// It reads a packet from the network and returns the list of commands in it.
//
// A packet is a run of tagged fields. 'T' sets the command type, 'F' the frame,
// 'P' the player, 'R' the relay bits and 'C' the command number for whatever
// follows. 'D' is a command body: the reader for the current type builds the
// message, which then gets those fields. 'Z' repeats the last command, which is
// only allowed for the three acknowledgements; the copy is for the next command
// number. An unknown tag is logged and skipped. A command that needs a number and
// did not get one takes the previous number plus one.
//
// KEEP_USE is a test that leaves no code behind: both arms hold only a compiler
// barrier. The compiler hands out registers by how often a value is used, and
// retail keeps the packet's address in EDI and the command type in EBP, which
// takes about a dozen more uses of the address than the code shows. What the
// original source did there (an assertion macro, perhaps) is not known.
#include <string.h>
#define NULL 0

extern "C" void __cdecl _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
#define KEEP_USE(value) { if (value) _ReadWriteBarrier(); else _ReadWriteBarrier(); }
#define KEEP_USE_4(value) KEEP_USE(value) KEEP_USE(value) KEEP_USE(value) KEEP_USE(value)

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
    ~NetCommandRef();
    NetCommandMsg *getCommand() {return m_msg;}
    void setRelay(unsigned char relay) {m_relay=relay;}
private:
    NetCommandMsg *m_msg;
    NetCommandRef *m_next;
    NetCommandRef *m_prev;
    unsigned char m_relay;
    unsigned int m_timeLastSent;
};
class NetCommandList {
public: NetCommandList(); void reset(); NetCommandRef *addMessage(NetCommandMsg*);
private: void *vptr; NetCommandRef *first,*last,*lastInserted;
};
Bool DoesCommandRequireACommandID(NetCommandType);
class NetAckStage1CommandMsg : public NetCommandMsg {
public:
    NetAckStage1CommandMsg();
    UnsignedShort getCommandID(); void setCommandID(UnsignedShort);
    UnsignedByte getOriginalPlayerID(); void setOriginalPlayerID(UnsignedByte);
    UnsignedShort commandID; UnsignedByte originalPlayer; unsigned m_originalExecutionFrame;
};
class NetAckStage2CommandMsg : public NetCommandMsg {
public:
    NetAckStage2CommandMsg();
    UnsignedShort getCommandID(); void setCommandID(UnsignedShort);
    UnsignedByte getOriginalPlayerID(); void setOriginalPlayerID(UnsignedByte);
    UnsignedShort commandID; UnsignedByte originalPlayer; unsigned m_originalExecutionFrame;
};
class NetAckBothCommandMsg : public NetCommandMsg {
public:
    NetAckBothCommandMsg();
    UnsignedShort getCommandID(); void setCommandID(UnsignedShort);
    UnsignedByte getOriginalPlayerID(); void setOriginalPlayerID(UnsignedByte);
    UnsignedShort commandID; UnsignedByte originalPlayer; unsigned m_originalExecutionFrame;
};
class NetPacket {
public:
    NetCommandList *getCommandList();
    void *vptr; UnsignedByte m_packet[0x1DC];Int m_packetLen;
protected:
    void dumpPacketToLog();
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
NetCommandList *NetPacket::getCommandList()
{
    NetCommandList *retval = new NetCommandList;
    retval->reset();
    UnsignedByte commandType = 0;
    UnsignedInt frame = 0;
    UnsignedByte playerID = 0;
    UnsignedByte relay = 0;
    UnsignedInt commandID = 0;
    Bool commandIDWasRead = false;
    NetCommandRef *lastCommand = NULL;
    volatile Int offset = 0;
    if (m_packetLen > 0) do {
        Int i = offset;
        if (m_packet[i] == 'T') {
            KEEP_USE_4((int)m_packet > 5) KEEP_USE_4((int)m_packet > 5) KEEP_USE_4((int)m_packet > 5)
            ++i; memcpy(&commandType, m_packet + i, sizeof(UnsignedByte)); i += sizeof(UnsignedByte); offset = i;
        } else if (m_packet[i] == 'F') {
            ++i; memcpy(&frame, m_packet + i, sizeof(UnsignedInt)); i += sizeof(UnsignedInt); offset = i;
        } else if (m_packet[i] == 'P') {
            ++i; memcpy(&playerID, m_packet + i, sizeof(UnsignedByte)); i += sizeof(UnsignedByte); offset = i;
        } else if (m_packet[i] == 'R') {
            ++i; memcpy(&relay, m_packet + i, sizeof(UnsignedByte)); i += sizeof(UnsignedByte); offset = i;
        } else if (m_packet[i] == 'C') {
            ++i; memcpy(&commandID, m_packet + i, sizeof(UnsignedShort)); i += sizeof(UnsignedShort);
            offset = i; commandIDWasRead = true;
        } else if (m_packet[i] == 'D') {
            ++i;
            offset = i;
            NetCommandMsg *msg = NULL;
            switch (commandType) {
            case NETCOMMANDTYPE_GAMECOMMAND: msg = readGameMessage(m_packet, (Int &)offset); break;
            case NETCOMMANDTYPE_ACKBOTH: msg = readAckBothMessage(m_packet, (Int &)offset); break;
            case NETCOMMANDTYPE_ACKSTAGE1: msg = readAckStage1Message(m_packet, (Int &)offset); break;
            case NETCOMMANDTYPE_ACKSTAGE2: msg = readAckStage2Message(m_packet, (Int &)offset); break;
            case NETCOMMANDTYPE_FRAMEINFO: msg = readFrameMessage(m_packet, (Int &)offset); break;
            case NETCOMMANDTYPE_ROUTERFALLBACK: msg = readRouterFallbackMessage(m_packet, (Int &)offset); break;
            case NETCOMMANDTYPE_PLAYERLEAVE: msg = readPlayerLeaveMessage(m_packet, (Int &)offset); break;
            case NETCOMMANDTYPE_DESTROYPLAYER: msg = readDestroyPlayerMessage(m_packet, (Int &)offset); break;
            case NETCOMMANDTYPE_KEEPALIVE: msg = readKeepAliveMessage(m_packet, (Int &)offset); break;
            case NETCOMMANDTYPE_DISCONNECTKEEPALIVE: msg = readDisconnectKeepAliveMessage(m_packet, (Int &)offset); break;
            case NETCOMMANDTYPE_DISCONNECTPLAYER: msg = readDisconnectPlayerMessage(m_packet, (Int &)offset); break;
            case NETCOMMANDTYPE_DISCONNECTCHAT: msg = readDisconnectChatMessage(m_packet, (Int &)offset); break;
            case NETCOMMANDTYPE_DISCONNECTVOTE: msg = readDisconnectVoteMessage(m_packet, (Int &)offset); break;
            case NETCOMMANDTYPE_CHAT: msg = readChatMessage(m_packet, (Int &)offset); break;
            case NETCOMMANDTYPE_PROGRESS: msg = readProgressMessage(m_packet, (Int &)offset); break;
            case NETCOMMANDTYPE_LOADCOMPLETE: msg = readLoadCompleteMessage(m_packet, (Int &)offset); break;
            case NETCOMMANDTYPE_TIMEOUTSTART: msg = readTimeOutGameStartMessage(m_packet, (Int &)offset); break;
            case NETCOMMANDTYPE_WRAPPER: msg = readWrapperMessage(m_packet, (Int &)offset); break;
            case NETCOMMANDTYPE_FILE: msg = readFileMessage(m_packet, (Int &)offset); break;
            case NETCOMMANDTYPE_FILEANNOUNCE: msg = readFileAnnounceMessage(m_packet, (Int &)offset); break;
            case NETCOMMANDTYPE_FILEPROGRESS: msg = readFileProgressMessage(m_packet, (Int &)offset); break;
            case NETCOMMANDTYPE_INFORMPLAYERLEAVEFRAME: msg = readInformPlayerLeaveFrameMessage(m_packet, (Int &)offset); break;
            case NETCOMMANDTYPE_REQUESTPLAYERLEAVE: msg = readRequestPlayerLeaveMessage(m_packet, (Int &)offset); break;
            case NETCOMMANDTYPE_REQUESTFRAMEDATA: msg = readRequestFrameDataMessage(m_packet, (Int &)offset); break;
            case NETCOMMANDTYPE_DISCONNECTFRAME: msg = readDisconnectFrameMessage(m_packet, (Int &)offset); break;
            case NETCOMMANDTYPE_DISCONNECTSCREENOFF: msg = readDisconnectScreenOffMessage(m_packet, (Int &)offset); break;
            case NETCOMMANDTYPE_REQUESTGAMESPYSTATSAUTHKEY: msg = readRequestGameSpyStatsAuthKeyMessage(m_packet, (Int &)offset); break;
            case NETCOMMANDTYPE_GAMESPYSTATSAUTHKEY: msg = readGameSpyStatsAuthKeyMessage(m_packet, (Int &)offset); break;
            }
            if (msg == NULL) {
                if (lastCommand != NULL) { delete lastCommand; lastCommand = NULL; }
                return retval;
            }
            msg->setExecutionFrame(frame);
            msg->setPlayerID(playerID);
            msg->setNetCommandType((NetCommandType)commandType);
            if (DoesCommandRequireACommandID((NetCommandType)commandType)) {
                if (!commandIDWasRead) ++commandID;
                msg->setID(commandID);
            }
            commandIDWasRead = false;
            NetCommandRef *ref = retval->addMessage(msg);
            if (ref) ref->setRelay(relay);
            if (lastCommand) { delete lastCommand; lastCommand = NULL; }
            lastCommand = new NetCommandRef(msg);
            msg->detach();
        } else if (m_packet[i] == 'Z') {
            ++i;
            offset = i;
            if (lastCommand == NULL) return retval;
            NetCommandMsg *msg = NULL;
            if (commandType == NETCOMMANDTYPE_ACKSTAGE1) {
                msg = new NetAckStage1CommandMsg;
                NetAckStage1CommandMsg *last = (NetAckStage1CommandMsg *)lastCommand->getCommand();
                ((NetAckStage1CommandMsg *)msg)->setCommandID(last->getCommandID() + 1);
                ((NetAckStage1CommandMsg *)msg)->setOriginalPlayerID(last->getOriginalPlayerID());
                { unsigned executionFrame = last->m_originalExecutionFrame; ((NetAckStage1CommandMsg *)msg)->m_originalExecutionFrame = executionFrame; }
            } else if (commandType == NETCOMMANDTYPE_ACKSTAGE2) {
                msg = new NetAckStage2CommandMsg;
                NetAckStage2CommandMsg *last = (NetAckStage2CommandMsg *)lastCommand->getCommand();
                ((NetAckStage2CommandMsg *)msg)->setCommandID(last->getCommandID() + 1);
                ((NetAckStage2CommandMsg *)msg)->setOriginalPlayerID(last->getOriginalPlayerID());
                { unsigned executionFrame = last->m_originalExecutionFrame; ((NetAckStage2CommandMsg *)msg)->m_originalExecutionFrame = executionFrame; }
            } else if (commandType == NETCOMMANDTYPE_ACKBOTH) {
                msg = new NetAckBothCommandMsg;
                NetAckBothCommandMsg *last = (NetAckBothCommandMsg *)lastCommand->getCommand();
                ((NetAckBothCommandMsg *)msg)->setCommandID(last->getCommandID() + 1);
                ((NetAckBothCommandMsg *)msg)->setOriginalPlayerID(last->getOriginalPlayerID());
                { unsigned executionFrame = last->m_originalExecutionFrame; ((NetAckBothCommandMsg *)msg)->m_originalExecutionFrame = executionFrame; }
            } else {
                if (lastCommand != NULL) { delete lastCommand; lastCommand = NULL; }
                return retval;
            }
            msg->setExecutionFrame(frame);
            msg->setPlayerID(playerID);
            msg->setNetCommandType((NetCommandType)commandType);
            if (DoesCommandRequireACommandID((NetCommandType)commandType)) {
                if (!commandIDWasRead) ++commandID;
                msg->setID(commandID);
            }
            commandIDWasRead = false;
            NetCommandRef *ref = retval->addMessage(msg);
            if (ref) ref->setRelay(relay);
            delete lastCommand;
            lastCommand = NULL;
            lastCommand = new NetCommandRef(msg);
            msg->detach();
        } else {
            dumpPacketToLog();
            ++i;
            offset = i;
        }
    } while (offset < m_packetLen);
    if (lastCommand) { delete lastCommand; lastCommand = NULL; }
    return retval;
}

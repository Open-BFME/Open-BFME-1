// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc

#include "../../Include/Common/ScalarTypes.h"



#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?bfmeDescribeZK@BfmeMessageZK@@QAE?AVAsciiString@@XZ")() throw(...);
extern "C" void __identifier("?get@Rva00662790Holder@@QAEIXZ")() throw(...);
extern "C" void __identifier("?getContentsAsAsciiString@NetCommandMsg@@UAE?AVAsciiString@@XZ")() throw(...);
extern "C" void __identifier("?is@Rva00673690@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?unknownSlot08@NetCommandMsg@@UAE_NXZ")() throw(...);

class GameMessageArgument
{
public:
    virtual ~GameMessageArgument() {}

    GameMessageArgument *m_next;
};

class NetCommandMsg
{
public:
    virtual ~NetCommandMsg() {}

    UnsignedInt m_timestamp;
    UnsignedInt m_executionFrame;
    UnsignedInt m_playerID;
    UnsignedShort m_id;
    Int m_commandType;
    Int m_referenceCount;
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, NetCommandMsg, "?get@Rva00662790Holder@@QAEIXZ" )
	BFME_TABLE_SLOT( tableSlot02, NetCommandMsg, "?unknownSlot08@NetCommandMsg@@UAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot03, NetCommandMsg, "?getContentsAsAsciiString@NetCommandMsg@@UAE?AVAsciiString@@XZ" )
};

class NetGameCommandMsg : public NetCommandMsg
{
public:
    virtual ~NetGameCommandMsg();

    Int m_numArgs;
    Int m_argSize;
    Int m_type;
    GameMessageArgument *m_argList;
    GameMessageArgument *m_argTail;
	BFME_TABLE_SLOT( tableSlot02, NetCommandMsg, "?is@Rva00673690@@QBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot03, NetCommandMsg, "?bfmeDescribeZK@BfmeMessageZK@@QAE?AVAsciiString@@XZ" )
};

NetGameCommandMsg::~NetGameCommandMsg()
{
    GameMessageArgument *arg = m_argList;
    while (arg != 0)
    {
        m_argList = m_argList->m_next;
        delete arg;
        arg = m_argList;
    }
}

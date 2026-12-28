// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: scalar-deleting destructors for five concrete network command
// messages. Their exact constructors and dedicated vtable slot-zero routes
// independently establish every identity below.

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?get@Rva00662790Holder@@QAEIXZ")() throw(...);
extern "C" void __identifier("?getContentsAsAsciiString@NetCommandMsg@@UAE?AVAsciiString@@XZ")() throw(...);
extern "C" void __identifier("?unknownSlot08@NetCommandMsg@@UAE_NXZ")() throw(...);

class NetDisconnectKeepAliveCommandMsg { public: NetDisconnectKeepAliveCommandMsg(); virtual ~NetDisconnectKeepAliveCommandMsg();
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, NetDisconnectKeepAliveCommandMsg, "?get@Rva00662790Holder@@QAEIXZ" )
	BFME_TABLE_SLOT( tableSlot02, NetDisconnectKeepAliveCommandMsg, "?unknownSlot08@NetCommandMsg@@UAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot03, NetDisconnectKeepAliveCommandMsg, "?getContentsAsAsciiString@NetCommandMsg@@UAE?AVAsciiString@@XZ" )
};
class NetDisconnectPlayerCommandMsg { public: NetDisconnectPlayerCommandMsg(); virtual ~NetDisconnectPlayerCommandMsg();
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( table2Slot01, NetDisconnectPlayerCommandMsg, "?get@Rva00662790Holder@@QAEIXZ" )
	BFME_TABLE_SLOT( table2Slot02, NetDisconnectPlayerCommandMsg, "?unknownSlot08@NetCommandMsg@@UAE_NXZ" )
	BFME_TABLE_SLOT( table2Slot03, NetDisconnectPlayerCommandMsg, "?getContentsAsAsciiString@NetCommandMsg@@UAE?AVAsciiString@@XZ" )
};
class NetDisconnectVoteCommandMsg { public: NetDisconnectVoteCommandMsg(); virtual ~NetDisconnectVoteCommandMsg();
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( table3Slot01, NetDisconnectVoteCommandMsg, "?get@Rva00662790Holder@@QAEIXZ" )
	BFME_TABLE_SLOT( table3Slot02, NetDisconnectVoteCommandMsg, "?unknownSlot08@NetCommandMsg@@UAE_NXZ" )
	BFME_TABLE_SLOT( table3Slot03, NetDisconnectVoteCommandMsg, "?getContentsAsAsciiString@NetCommandMsg@@UAE?AVAsciiString@@XZ" )
};
class NetProgressCommandMsg { public: NetProgressCommandMsg(); virtual ~NetProgressCommandMsg();
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( table4Slot01, NetProgressCommandMsg, "?get@Rva00662790Holder@@QAEIXZ" )
	BFME_TABLE_SLOT( table4Slot02, NetProgressCommandMsg, "?unknownSlot08@NetCommandMsg@@UAE_NXZ" )
	BFME_TABLE_SLOT( table4Slot03, NetProgressCommandMsg, "?getContentsAsAsciiString@NetCommandMsg@@UAE?AVAsciiString@@XZ" )
};
class NetFileProgressCommandMsg { public: NetFileProgressCommandMsg(); virtual ~NetFileProgressCommandMsg();
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( table5Slot01, NetFileProgressCommandMsg, "?get@Rva00662790Holder@@QAEIXZ" )
	BFME_TABLE_SLOT( table5Slot02, NetFileProgressCommandMsg, "?unknownSlot08@NetCommandMsg@@UAE_NXZ" )
	BFME_TABLE_SLOT( table5Slot03, NetFileProgressCommandMsg, "?getContentsAsAsciiString@NetCommandMsg@@UAE?AVAsciiString@@XZ" )
};

// Copy construction emits each deleting destructor without synthesizing
// a second default constructor beside NetCommandMsg_ctors.cpp.

// ctor 0x00673BD0; vtable 0x0111A500; slot-zero ILT 0x000458FE
void forceNetDisconnectKeepAliveCommandMsgDelete(const NetDisconnectKeepAliveCommandMsg &that) { NetDisconnectKeepAliveCommandMsg value(that); }
// ctor 0x00673C20; vtable 0x0111A514; slot-zero ILT 0x0001413C
void forceNetDisconnectPlayerCommandMsgDelete(const NetDisconnectPlayerCommandMsg &that) { NetDisconnectPlayerCommandMsg value(that); }
// ctor 0x00673CD0; vtable 0x0111A528; slot-zero ILT 0x000297CB
void forceNetDisconnectVoteCommandMsgDelete(const NetDisconnectVoteCommandMsg &that) { NetDisconnectVoteCommandMsg value(that); }
// ctor 0x00673D60; vtable 0x0111A53C; slot-zero ILT 0x0004376B
void forceNetProgressCommandMsgDelete(const NetProgressCommandMsg &that) { NetProgressCommandMsg value(that); }
// ctor 0x00674030; vtable 0x0111A564; slot-zero ILT 0x00045011
void forceNetFileProgressCommandMsgDelete(const NetFileProgressCommandMsg &that) { NetFileProgressCommandMsg value(that); }

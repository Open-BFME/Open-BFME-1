// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: scalar-deleting destructors for five concrete network command
// messages. Each exact constructor installs the dedicated vtable documented
// beside its force function; slot zero routes to the corresponding wrapper.

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?bfmeDescribeZI@BfmeOrderZI@@QAE?AVAsciiString@@XZ")() throw(...);
extern "C" void __identifier("?bfmeDescribeZM@BfmeOrderZM@@QAE?AVAsciiString@@XZ")() throw(...);
extern "C" void __identifier("?bfmeDescribeZN@BfmeOrderZN@@QAE?AVAsciiString@@XZ")() throw(...);
extern "C" void __identifier("?get@Rva00662790Holder@@QAEIXZ")() throw(...);
extern "C" void __identifier("?get@Rva00673A40WordGetter@@QBEIXZ")() throw(...);
extern "C" void __identifier("?getContentsAsAsciiString@NetCommandMsg@@UAE?AVAsciiString@@XZ")() throw(...);
extern "C" void __identifier("?getSortNumber@NetAckStage1CommandMsg@@UAEHXZ")() throw(...);
extern "C" void __identifier("?rva00674E10@NetAckStage2CommandMsg@@QAE?AVAsciiString@@XZ")() throw(...);
extern "C" void __identifier("?unknownSlot08@NetCommandMsg@@UAE_NXZ")() throw(...);

class NetAckStage1CommandMsg { public: NetAckStage1CommandMsg(); virtual ~NetAckStage1CommandMsg();
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, NetAckStage1CommandMsg, "?getSortNumber@NetAckStage1CommandMsg@@UAEHXZ" )
	BFME_TABLE_SLOT( tableSlot02, NetAckStage1CommandMsg, "?unknownSlot08@NetCommandMsg@@UAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot03, NetAckStage1CommandMsg, "?bfmeDescribeZI@BfmeOrderZI@@QAE?AVAsciiString@@XZ" )
};
class NetAckStage2CommandMsg { public: NetAckStage2CommandMsg(); virtual ~NetAckStage2CommandMsg();
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( table2Slot01, NetAckStage2CommandMsg, "?get@Rva00673A40WordGetter@@QBEIXZ" )
	BFME_TABLE_SLOT( table2Slot02, NetAckStage2CommandMsg, "?unknownSlot08@NetCommandMsg@@UAE_NXZ" )
	BFME_TABLE_SLOT( table2Slot03, NetAckStage2CommandMsg, "?rva00674E10@NetAckStage2CommandMsg@@QAE?AVAsciiString@@XZ" )
};
class NetPlayerLeaveCommandMsg { public: NetPlayerLeaveCommandMsg(); virtual ~NetPlayerLeaveCommandMsg();
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( table3Slot01, NetPlayerLeaveCommandMsg, "?get@Rva00662790Holder@@QAEIXZ" )
	BFME_TABLE_SLOT( table3Slot02, NetPlayerLeaveCommandMsg, "?unknownSlot08@NetCommandMsg@@UAE_NXZ" )
	BFME_TABLE_SLOT( table3Slot03, NetPlayerLeaveCommandMsg, "?bfmeDescribeZM@BfmeOrderZM@@QAE?AVAsciiString@@XZ" )
};
class NetDestroyPlayerCommandMsg { public: NetDestroyPlayerCommandMsg(); virtual ~NetDestroyPlayerCommandMsg();
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( table4Slot01, NetDestroyPlayerCommandMsg, "?get@Rva00662790Holder@@QAEIXZ" )
	BFME_TABLE_SLOT( table4Slot02, NetDestroyPlayerCommandMsg, "?unknownSlot08@NetCommandMsg@@UAE_NXZ" )
	BFME_TABLE_SLOT( table4Slot03, NetDestroyPlayerCommandMsg, "?bfmeDescribeZN@BfmeOrderZN@@QAE?AVAsciiString@@XZ" )
};
class NetKeepAliveCommandMsg { public: NetKeepAliveCommandMsg(); virtual ~NetKeepAliveCommandMsg();
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( table5Slot01, NetKeepAliveCommandMsg, "?get@Rva00662790Holder@@QAEIXZ" )
	BFME_TABLE_SLOT( table5Slot02, NetKeepAliveCommandMsg, "?unknownSlot08@NetCommandMsg@@UAE_NXZ" )
	BFME_TABLE_SLOT( table5Slot03, NetKeepAliveCommandMsg, "?getContentsAsAsciiString@NetCommandMsg@@UAE?AVAsciiString@@XZ" )
};

// Copy construction emits each deleting destructor without synthesizing
// a second default constructor beside NetCommandMsg_ctors.cpp.

// ctor 0x006738A0; vtable 0x0111A49C; slot-zero ILT 0x0003BF9D
void forceNetAckStage1CommandMsgDelete(const NetAckStage1CommandMsg &that) { NetAckStage1CommandMsg value(that); }
// ctor 0x006739B0; vtable 0x0111A4B0; slot-zero ILT 0x00002E32
void forceNetAckStage2CommandMsgDelete(const NetAckStage2CommandMsg &that) { NetAckStage2CommandMsg value(that); }
// ctor 0x00673AA0; vtable 0x0111A4C4; slot-zero ILT 0x0001BC89
void forceNetPlayerLeaveCommandMsgDelete(const NetPlayerLeaveCommandMsg &that) { NetPlayerLeaveCommandMsg value(that); }
// ctor 0x00673B10; vtable 0x0111A4D8; slot-zero ILT 0x0003AD37
void forceNetDestroyPlayerCommandMsgDelete(const NetDestroyPlayerCommandMsg &that) { NetDestroyPlayerCommandMsg value(that); }
// ctor 0x00673B80; vtable 0x0111A4EC; slot-zero ILT 0x0000A790
void forceNetKeepAliveCommandMsgDelete(const NetKeepAliveCommandMsg &that) { NetKeepAliveCommandMsg value(that); }

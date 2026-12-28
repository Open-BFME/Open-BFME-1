// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: scalar-deleting destructors for four concrete network command
// messages. Exact constructors and dedicated vtable slot-zero routes establish
// each class identity independently of the shared wrapper shape.

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?bfmeDescribeZO@BfmeOrderZO@@QAE?AVAsciiStringZO@@XZ")() throw(...);
extern "C" void __identifier("?bfmeDescribeZQ@BfmeOrderZQ@@QAE?AVAsciiString@@XZ")() throw(...);
extern "C" void __identifier("?get@Rva00662790Holder@@QAEIXZ")() throw(...);
extern "C" void __identifier("?getContentsAsAsciiString@NetCommandMsg@@UAE?AVAsciiString@@XZ")() throw(...);
extern "C" void __identifier("?unknownSlot08@NetCommandMsg@@UAE_NXZ")() throw(...);

class NetDisconnectFrameCommandMsg { public: NetDisconnectFrameCommandMsg(); virtual ~NetDisconnectFrameCommandMsg();
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, NetDisconnectFrameCommandMsg, "?get@Rva00662790Holder@@QAEIXZ" )
	BFME_TABLE_SLOT( tableSlot02, NetDisconnectFrameCommandMsg, "?unknownSlot08@NetCommandMsg@@UAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot03, NetDisconnectFrameCommandMsg, "?getContentsAsAsciiString@NetCommandMsg@@UAE?AVAsciiString@@XZ" )
};
class BFMENetInformPlayerLeaveFrameCommandMsg { public: BFMENetInformPlayerLeaveFrameCommandMsg(); virtual ~BFMENetInformPlayerLeaveFrameCommandMsg();
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( table2Slot01, BFMENetInformPlayerLeaveFrameCommandMsg, "?get@Rva00662790Holder@@QAEIXZ" )
	BFME_TABLE_SLOT( table2Slot02, BFMENetInformPlayerLeaveFrameCommandMsg, "?unknownSlot08@NetCommandMsg@@UAE_NXZ" )
	BFME_TABLE_SLOT( table2Slot03, BFMENetInformPlayerLeaveFrameCommandMsg, "?bfmeDescribeZO@BfmeOrderZO@@QAE?AVAsciiStringZO@@XZ" )
};
class BFMENetRequestFrameDataCommandMsg { public: BFMENetRequestFrameDataCommandMsg(); virtual ~BFMENetRequestFrameDataCommandMsg();
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( table3Slot01, BFMENetRequestFrameDataCommandMsg, "?get@Rva00662790Holder@@QAEIXZ" )
	BFME_TABLE_SLOT( table3Slot02, BFMENetRequestFrameDataCommandMsg, "?unknownSlot08@NetCommandMsg@@UAE_NXZ" )
	BFME_TABLE_SLOT( table3Slot03, BFMENetRequestFrameDataCommandMsg, "?bfmeDescribeZQ@BfmeOrderZQ@@QAE?AVAsciiString@@XZ" )
};
class NetDisconnectScreenOffCommandMsg { public: NetDisconnectScreenOffCommandMsg(); virtual ~NetDisconnectScreenOffCommandMsg();
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( table4Slot01, NetDisconnectScreenOffCommandMsg, "?get@Rva00662790Holder@@QAEIXZ" )
	BFME_TABLE_SLOT( table4Slot02, NetDisconnectScreenOffCommandMsg, "?unknownSlot08@NetCommandMsg@@UAE_NXZ" )
	BFME_TABLE_SLOT( table4Slot03, NetDisconnectScreenOffCommandMsg, "?getContentsAsAsciiString@NetCommandMsg@@UAE?AVAsciiString@@XZ" )
};

// Copy construction emits each deleting destructor without synthesizing
// a second default constructor beside NetCommandMsg_ctors.cpp.

// ctor 0x006740C0; vtable 0x0111A578; slot-zero ILT 0x00033109
void forceNetDisconnectFrameCommandMsgDelete(const NetDisconnectFrameCommandMsg &that) { NetDisconnectFrameCommandMsg value(that); }
// ctor 0x00674130; vtable 0x0111A58C; slot-zero ILT 0x0002EBF9
void forceBFMENetInformPlayerLeaveFrameCommandMsgDelete(const BFMENetInformPlayerLeaveFrameCommandMsg &that) { BFMENetInformPlayerLeaveFrameCommandMsg value(that); }
// ctor 0x00674260; vtable 0x0111A5B4; slot-zero ILT 0x0003AA62
void forceBFMENetRequestFrameDataCommandMsgDelete(const BFMENetRequestFrameDataCommandMsg &that) { BFMENetRequestFrameDataCommandMsg value(that); }
// ctor 0x00674310; vtable 0x0111A5C8; slot-zero ILT 0x000256DF
void forceNetDisconnectScreenOffCommandMsgDelete(const NetDisconnectScreenOffCommandMsg &that) { NetDisconnectScreenOffCommandMsg value(that); }

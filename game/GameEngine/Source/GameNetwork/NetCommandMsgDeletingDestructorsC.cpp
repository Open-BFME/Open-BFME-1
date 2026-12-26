// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: scalar-deleting destructors for four concrete network command
// messages. Exact constructors and dedicated vtable slot-zero routes establish
// each class identity independently of the shared wrapper shape.

class NetDisconnectFrameCommandMsg { public: NetDisconnectFrameCommandMsg(); virtual ~NetDisconnectFrameCommandMsg(); };
class BFMENetInformPlayerLeaveFrameCommandMsg { public: BFMENetInformPlayerLeaveFrameCommandMsg(); virtual ~BFMENetInformPlayerLeaveFrameCommandMsg(); };
class BFMENetRequestFrameDataCommandMsg { public: BFMENetRequestFrameDataCommandMsg(); virtual ~BFMENetRequestFrameDataCommandMsg(); };
class NetDisconnectScreenOffCommandMsg { public: NetDisconnectScreenOffCommandMsg(); virtual ~NetDisconnectScreenOffCommandMsg(); };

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

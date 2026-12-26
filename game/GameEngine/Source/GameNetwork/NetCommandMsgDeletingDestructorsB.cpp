// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: scalar-deleting destructors for five concrete network command
// messages. Their exact constructors and dedicated vtable slot-zero routes
// independently establish every identity below.

class NetDisconnectKeepAliveCommandMsg { public: NetDisconnectKeepAliveCommandMsg(); virtual ~NetDisconnectKeepAliveCommandMsg(); };
class NetDisconnectPlayerCommandMsg { public: NetDisconnectPlayerCommandMsg(); virtual ~NetDisconnectPlayerCommandMsg(); };
class NetDisconnectVoteCommandMsg { public: NetDisconnectVoteCommandMsg(); virtual ~NetDisconnectVoteCommandMsg(); };
class NetProgressCommandMsg { public: NetProgressCommandMsg(); virtual ~NetProgressCommandMsg(); };
class NetFileProgressCommandMsg { public: NetFileProgressCommandMsg(); virtual ~NetFileProgressCommandMsg(); };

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

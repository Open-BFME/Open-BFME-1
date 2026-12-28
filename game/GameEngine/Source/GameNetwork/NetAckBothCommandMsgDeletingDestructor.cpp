// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME5: NetAckBothCommandMsg protected scalar-deleting destructor at
// retail RVA 0x00674490 (30 bytes).  The exact constructors at 0x00673740
// and 0x006737A0 install vtable 0x0111A488.  Its slot-0 thunk routes through
// ILT 0x0003570B to this body, which calls NetCommandMsg::~NetCommandMsg()
// through ILT 0x0002F702 before operator delete.  The upstream header keeps
// both destructors commented, so the protected declarations below preserve
// the retail access decoration without changing the reference header.

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?bfmeDescribeZH@BfmeOrderZH@@QAE?AVAsciiString@@XZ")() throw(...);
extern "C" void __identifier("?get@Rva00662790Holder@@QAEIXZ")() throw(...);
extern "C" void __identifier("?get@Rva00673830Holder@@QAEIXZ")() throw(...);
extern "C" void __identifier("?getContentsAsAsciiString@NetCommandMsg@@UAE?AVAsciiString@@XZ")() throw(...);
extern "C" void __identifier("?unknownSlot08@NetCommandMsg@@UAE_NXZ")() throw(...);

class NetCommandMsg
{
protected:
public:
	virtual ~NetCommandMsg();
protected:
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, NetCommandMsg, "?get@Rva00662790Holder@@QAEIXZ" )
	BFME_TABLE_SLOT( tableSlot02, NetCommandMsg, "?unknownSlot08@NetCommandMsg@@UAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot03, NetCommandMsg, "?getContentsAsAsciiString@NetCommandMsg@@UAE?AVAsciiString@@XZ" )
};

class NetAckBothCommandMsg : public NetCommandMsg
{
	friend void forceNetAckBothCommandMsgDeletingDestructor();

public:
	virtual ~NetAckBothCommandMsg() {}
	BFME_TABLE_SLOT( tableSlot01, NetCommandMsg, "?get@Rva00673830Holder@@QAEIXZ" )
	BFME_TABLE_SLOT( tableSlot03, NetCommandMsg, "?bfmeDescribeZH@BfmeOrderZH@@QAE?AVAsciiString@@XZ" )
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceNetAckBothCommandMsgDeletingDestructor(const NetAckBothCommandMsg &that)
{
	NetAckBothCommandMsg value(that);
}

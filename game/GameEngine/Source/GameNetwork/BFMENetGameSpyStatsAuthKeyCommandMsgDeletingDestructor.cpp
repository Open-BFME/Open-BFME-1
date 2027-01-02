// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME5: BFMENetGameSpyStatsAuthKeyCommandMsg scalar-deleting destructor
// at retail RVA 0x00676210 (30 bytes). Its exact constructor at 0x00675BE0,
// complete destructor at 0x00675E60, and recovered text accessors and packet
// handlers establish the class. The destructor ILT is 0x0002413B.

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?bfmeDescribeZS@BfmeOrderZS@@QAE?AVAsciiString@@XZ")() throw(...);
extern "C" void __identifier("?get@Rva00662790Holder@@QAEIXZ")() throw(...);
extern "C" void __identifier("?unknownSlot08@NetCommandMsg@@UAE_NXZ")() throw(...);

class __declspec(novtable) NetCommandMsg
{
public:
	virtual ~NetCommandMsg();
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, NetCommandMsg, "?get@Rva00662790Holder@@QAEIXZ" )
	BFME_TABLE_SLOT( tableSlot02, NetCommandMsg, "?unknownSlot08@NetCommandMsg@@UAE_NXZ" )
	virtual void tableSlot03() = 0;
};

class BFMENetGameSpyStatsAuthKeyCommandMsg : public NetCommandMsg
{
public:
	virtual ~BFMENetGameSpyStatsAuthKeyCommandMsg();
	BFME_TABLE_SLOT( tableSlot03, NetCommandMsg, "?bfmeDescribeZS@BfmeOrderZS@@QAE?AVAsciiString@@XZ" )
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceBFMENetGameSpyStatsAuthKeyCommandMsgDeletingDestructor(const BFMENetGameSpyStatsAuthKeyCommandMsg &that)
{
	BFMENetGameSpyStatsAuthKeyCommandMsg value(that);
}

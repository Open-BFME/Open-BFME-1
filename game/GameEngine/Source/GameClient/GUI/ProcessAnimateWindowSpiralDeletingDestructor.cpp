// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: public scalar-deleting destructor for ProcessAnimateWindowSpiral.
// ILT 0x0003A43B CONFIRMS ??_GProcessAnimateWindowSpiral@@UAEPAXI@Z and CONTRADICTS the @@MAE
// spelling (p=1.96e-03), so the local view declares the dtor public like the retail class.
// Vtable 0x00CFA238 slots name this class (?initAnimateWindow@ProcessAnimateWindowSpiral@@UAEXPAVAnimateWindow@@@Z); its slot zero routes
// through ILT 0x0003A43B to this 30-byte wrapper, whose complete destructor
// route ILT 0x00048BC6 reaches cleanup body 0x00495600.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?b_004952b0@@YGXPAX@Z")() throw(...);
extern "C" void __identifier("?initAnimateWindow@ProcessAnimateWindowSpiral@@UAEXPAVAnimateWindow@@@Z")() throw(...);
extern "C" void __identifier("?initReverseAnimateWindow@ProcessAnimateWindowSpiral@@UAEXPAVAnimateWindow@@I@Z")() throw(...);
extern "C" void __identifier("?reverseAnimateWindow@ProcessAnimateWindowSpiral@@UAE_NPAVAnimateWindow@@@Z")() throw(...);
extern "C" void __identifier("?updateAnimateWindow@ProcessAnimateWindowSpiral@@UAE_NPAVAnimateWindow@@@Z")() throw(...);

class ProcessAnimateWindowSpiral
{
public:
	virtual ~ProcessAnimateWindowSpiral();
private:
	friend void forceProcessAnimateWindowSpiralDeletingDestructor(const ProcessAnimateWindowSpiral &);
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, ProcessAnimateWindowSpiral, "?initAnimateWindow@ProcessAnimateWindowSpiral@@UAEXPAVAnimateWindow@@@Z" )
	BFME_TABLE_SLOT( tableSlot02, ProcessAnimateWindowSpiral, "?initReverseAnimateWindow@ProcessAnimateWindowSpiral@@UAEXPAVAnimateWindow@@I@Z" )
	BFME_TABLE_SLOT( tableSlot03, ProcessAnimateWindowSpiral, "?reverseAnimateWindow@ProcessAnimateWindowSpiral@@UAE_NPAVAnimateWindow@@@Z" )
	BFME_TABLE_SLOT( tableSlot04, ProcessAnimateWindowSpiral, "?updateAnimateWindow@ProcessAnimateWindowSpiral@@UAE_NPAVAnimateWindow@@@Z" )
	BFME_TABLE_SLOT( tableSlot05, ProcessAnimateWindowSpiral, "?b_004952b0@@YGXPAX@Z" )
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceProcessAnimateWindowSpiralDeletingDestructor(const ProcessAnimateWindowSpiral &that)
{
	ProcessAnimateWindowSpiral value(that);
}

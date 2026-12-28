// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: protected scalar-deleting destructor for DeflectSpecialPower.
// Vtable 0x00CB44EC slots name this class (?getModuleNameKey@DeflectSpecialPower@@UBE?AW4NameKeyType@@XZ); its slot zero routes
// through ILT 0x000358A0 to this 30-byte wrapper, whose complete destructor
// route ILT 0x00007180 reaches cleanup body 0x0025A390.

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?reject@Rva11A2A0FalseWithArgumentThunk@@QAE_NH@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0025a330@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva0025A340False@@SA_NXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0025a350@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva0025A360False@@SA_NXZ" )() throw( ... );

class DeflectSpecialPower
{
protected:
	virtual ~DeflectSpecialPower();
private:
	friend void forceDeflectSpecialPowerDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( deflectSpecialPowerSlot01, DeflectSpecialPower, "?reject@Rva11A2A0FalseWithArgumentThunk@@QAE_NH@Z" )
	BFME_TABLE_SLOT( deflectSpecialPowerSlot02, DeflectSpecialPower, "?m@Gen_0025a330@@QAE_NXZ" )
	BFME_TABLE_SLOT( deflectSpecialPowerSlot03, DeflectSpecialPower, "?get@Rva0025A340False@@SA_NXZ" )
	BFME_TABLE_SLOT( deflectSpecialPowerSlot04, DeflectSpecialPower, "?m@Gen_0025a350@@QAE_NXZ" )
	BFME_TABLE_SLOT( deflectSpecialPowerSlot05, DeflectSpecialPower, "?get@Rva0025A360False@@SA_NXZ" )
};

void forceDeflectSpecialPowerDeletingDestructor()
{
	DeflectSpecialPower value;
}

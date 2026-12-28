// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: protected scalar-deleting destructor for BoneFXDamage.
// Vtable 0x00CB1FB4 slots name this class (?getClassMemoryPool@BoneFXDamage@@CAPAVMemoryPool@@XZ); its slot zero routes
// through ILT 0x000473D4 to this 30-byte wrapper, whose complete destructor
// route ILT 0x00008607 reaches cleanup body 0x00250660.

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?onHealing@BoneFXDamage@@UAEXPAVDamageInfo@@@Z" )() throw( ... );
extern "C" void __identifier( "?onBodyDamageStateChange@BoneFXDamage@@UAEXPBVDamageInfo@@W4BodyDamageType@@1@Z" )() throw( ... );

class BoneFXDamage
{
protected:
	virtual ~BoneFXDamage();
private:
	friend void forceBoneFXDamageDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( boneFXDamageSlot01, BoneFXDamage, "?onHealing@BoneFXDamage@@UAEXPAVDamageInfo@@@Z" )
	BFME_TABLE_SLOT( boneFXDamageSlot02, BoneFXDamage, "?onBodyDamageStateChange@BoneFXDamage@@UAEXPBVDamageInfo@@W4BodyDamageType@@1@Z" )
};

void forceBoneFXDamageDeletingDestructor()
{
	BoneFXDamage value;
}

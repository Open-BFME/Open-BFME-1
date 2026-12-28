// cl: /DNDEBUG /MD /EHsc
// Scalar wrapper 0x00253600 calls TensileFormationUpdate::~TensileFormationUpdate through ILT 0x0001AB1D.

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?onHealing@TransitionDamageFX@@UAEXPAVDamageInfo@@@Z" )() throw( ... );
extern "C" void __identifier( "?onBodyDamageStateChange@TransitionDamageFX@@UAEXPBVDamageInfo@@W4BodyDamageType@@1@Z" )() throw( ... );

class TensileFormationUpdate
{
public:
	virtual ~TensileFormationUpdate();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tensileFormationUpdateSlot01, TensileFormationUpdate, "?onHealing@TransitionDamageFX@@UAEXPAVDamageInfo@@@Z" )
	BFME_TABLE_SLOT( tensileFormationUpdateSlot02, TensileFormationUpdate, "?onBodyDamageStateChange@TransitionDamageFX@@UAEXPBVDamageInfo@@W4BodyDamageType@@1@Z" )
};

void Force_TensileFormationUpdate_Deleting_Destructor(TensileFormationUpdate *update)
{
	// Emit the deleting wrapper here while leaving the complete destructor external.
	if (false)
	{
		TensileFormationUpdate value;
	}
	delete update;
}

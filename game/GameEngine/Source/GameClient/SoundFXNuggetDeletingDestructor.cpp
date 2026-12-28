// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: protected scalar-deleting destructor for SoundFXNugget.
// Vtable 0x00CF33D8 slots name this class (?doFXPos@SoundFXNugget@@UBEXPBUCoord3D@@PBVMatrix3D@@M0@Z and ?doFXObj@SoundFXNugget@@UBEXPBVObject@@0@Z); its slot zero routes
// through ILT 0x0000C5E5 to this 30-byte wrapper, whose complete destructor
// route ILT 0x000020F9 reaches cleanup body 0x00428B50.

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?doFXPos@SoundFXNugget@@UBEXPBUCoord3D@@PBVMatrix3D@@M0@Z" )() throw( ... );
extern "C" void __identifier( "?doFXObj@SoundFXNugget@@UBEXPBVObject@@0@Z" )() throw( ... );
extern "C" void __identifier( "?method@Rva00428A50Owner@@QAEXHH@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeCheckETF@BfmeHostETF@@QAEDPAVBfmeAETF@@0@Z" )() throw( ... );

class SoundFXNugget
{
public:
	virtual ~SoundFXNugget();
private:
	friend void forceSoundFXNuggetDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( soundFXNuggetSlot01, SoundFXNugget, "?doFXPos@SoundFXNugget@@UBEXPBUCoord3D@@PBVMatrix3D@@M0@Z" )
	BFME_TABLE_SLOT( soundFXNuggetSlot02, SoundFXNugget, "?doFXObj@SoundFXNugget@@UBEXPBVObject@@0@Z" )
	BFME_TABLE_SLOT( soundFXNuggetSlot03, SoundFXNugget, "?method@Rva00428A50Owner@@QAEXHH@Z" )
	BFME_TABLE_SLOT( soundFXNuggetSlot04, SoundFXNugget, "?bfmeCheckETF@BfmeHostETF@@QAEDPAVBfmeAETF@@0@Z" )
};

void forceSoundFXNuggetDeletingDestructor()
{
	SoundFXNugget value;
}

// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: protected scalar-deleting destructor for CameraShakerVolumeFXNugget.
// Vtable 0x00CF3450 slots name this class (?doFXPos@CameraShakerVolumeFXNugget@@UBEXPBUCoord3D@@PBVMatrix3D@@M0@Z); its slot zero routes
// through ILT 0x0003E0DB to this 30-byte wrapper, whose complete destructor
// route ILT 0x000422AD reaches cleanup body 0x00427390.

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?doFXPos@CameraShakerVolumeFXNugget@@UBEXPBUCoord3D@@PBVMatrix3D@@M0@Z" )() throw( ... );
extern "C" void __identifier( "?doFXObj@CameraShakerVolumeFXNugget@@UBEXPBVObject@@0@Z" )() throw( ... );
extern "C" void __identifier( "?noop@Rva004298E0Object@@QAEXHH@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeCheckETF@BfmeHostETF@@QAEDPAVBfmeAETF@@0@Z" )() throw( ... );

class CameraShakerVolumeFXNugget
{
public:
	virtual ~CameraShakerVolumeFXNugget();
private:
	friend void forceCameraShakerVolumeFXNuggetDeletingDestructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( cameraShakerVolumeFXNuggetSlot01, CameraShakerVolumeFXNugget, "?doFXPos@CameraShakerVolumeFXNugget@@UBEXPBUCoord3D@@PBVMatrix3D@@M0@Z" )
	BFME_TABLE_SLOT( cameraShakerVolumeFXNuggetSlot02, CameraShakerVolumeFXNugget, "?doFXObj@CameraShakerVolumeFXNugget@@UBEXPBVObject@@0@Z" )
	BFME_TABLE_SLOT( cameraShakerVolumeFXNuggetSlot03, CameraShakerVolumeFXNugget, "?noop@Rva004298E0Object@@QAEXHH@Z" )
	BFME_TABLE_SLOT( cameraShakerVolumeFXNuggetSlot04, CameraShakerVolumeFXNugget, "?bfmeCheckETF@BfmeHostETF@@QAEDPAVBfmeAETF@@0@Z" )
};

void forceCameraShakerVolumeFXNuggetDeletingDestructor()
{
	CameraShakerVolumeFXNugget value;
}

// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: ActiveBody scalar-deleting destructor at retail RVA 0x00210B70
// (30 bytes).  The primary ActiveBody vtable at 0x010A78B0 reaches this
// wrapper; its name getter, pool getter, and virtual body methods identify the
// class.  The wrapper's ILT 0x00017EEA routes to the matched complete body at
// 0x0020F8E0, while the factory-pinned ActiveBody constructor is at 0x00211A50.

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?attemptHealing@ActiveBody@@UAEXPAVDamageInfo@@@Z" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva0020DF90Part@@QAEMPAX@Z" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva0020DFC0Object@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?getMaximumValue@GameClientRandomVariable@@QBEMXZ" )() throw( ... );
extern "C" void __identifier( "?positiveRatio@Rva0020E150Value@@QBEMXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva0020E190Owner@@QBEMXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva0020E1A0Owner@@QBEMXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva0020E180Owner@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?rva0020dee0Apply@Rva0020DEE0Inner@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?updateBodyParticleSystems@Rva0020FE20ActiveBodyInterface@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?onVeterancyLevelChanged@ActiveBody@@UAEXW4VeterancyLevel@@0@Z" )() throw( ... );
extern "C" void __identifier( "?set@Rva0020FB70@@QAEXI@Z" )() throw( ... );
extern "C" void __identifier( "?clear@Rva0020FB90@@QAEXI@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0020fac0@@QAE?AUAccessWord@@XZ" )() throw( ... );
extern "C" void __identifier( "?base@Rva0020FA70AllocProxy@@QBEPAXXZ" )() throw( ... );
extern "C" void __identifier( "?get_value@RvaA2170Offset140Getter@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0020fa90@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?mark@Rva0020FAA0@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?getValue@Offset94ByteGetterThunk@@QBEEXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva0020FAF0ByteField@@QBEEXZ" )() throw( ... );
extern "C" void __identifier( "?operation@Rva00212610Owner@@QAEXM_N@Z" )() throw( ... );
extern "C" void __identifier( "?setMaxHealth@ActiveBody@@UAEXMW4MaxHealthChangeType@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeRunBO@BfmeHostBO@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?setSawCompleteGameList@PeerThreadClass@@QAEX_N@Z" )() throw( ... );
extern "C" void __identifier( "?set3DWireFrameMode@W3DView@@UAEX_N@Z" )() throw( ... );
extern "C" void __identifier( "?applyDamageScalar@BodyModule@@UAEXM@Z" )() throw( ... );
extern "C" void __identifier( "?get@Rva0020DC60Owner@@QBEMXZ" )() throw( ... );
extern "C" void __identifier( "?rva0020E820@Rva0020E820@@QAE?AVAsciiString@@XZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva0020E850ChainedDword@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0020e860@@QAEMXZ" )() throw( ... );
extern "C" void __identifier( "?getPair@Rva0020E870Subobject@@QBE?AVRva0020E870Pair@@XZ" )() throw( ... );
extern "C" void __identifier( "?internalChangeHealth@ActiveBody@@UAEXMPAVDamageInfo@@@Z" )() throw( ... );
extern "C" void __identifier( "?setIndestructible@ActiveBody@@UAEX_N@Z" )() throw( ... );
extern "C" void __identifier( "?get@Rva0020FB20@@QBEEXZ" )() throw( ... );
extern "C" void __identifier( "?getSubdualDamageHealAmount@ActiveBody@@UBEMXZ" )() throw( ... );
extern "C" void __identifier( "?forwardAndFinish@Rva0020E100Owner@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?ret4@Rva0020DC10Owner@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?isCurrentlyPlaying@AudioManager@@UAE_NI@Z" )() throw( ... );
extern "C" void __identifier( "?ret4@Rva0020DC90Owner@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?Rva0020DCA0Noop@@YGXPAX0@Z" )() throw( ... );
extern "C" void __identifier( "?base@Rva0020FA60AllocProxy@@QAEPAXXZ" )() throw( ... );
extern "C" void __identifier( "?setAudioEventInfo@AudioEventRTS@@QBEXPBUAudioEventInfo@@@Z" )() throw( ... );

// The scalar-deleting destructor (??_G, matched 30B row) must call the rowed
// complete destructor ??1Rva0020F8E0Owner (0x0020F8E0, defined in
// Rva0020F8E0Destructor.cpp) rather than an ActiveBody complete destructor
// nothing defines. An explicit empty derived destructor inlines into the
// generated ??_G wrapper, leaving the direct base call.
struct Rva0020F8E0Owner
{
	virtual ~Rva0020F8E0Owner();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( rva0020F8E0OwnerSlot01, Rva0020F8E0Owner, "?attemptHealing@ActiveBody@@UAEXPAVDamageInfo@@@Z" )
	BFME_TABLE_SLOT( rva0020F8E0OwnerSlot02, Rva0020F8E0Owner, "?invoke@Rva0020DF90Part@@QAEMPAX@Z" )
	BFME_TABLE_SLOT( rva0020F8E0OwnerSlot03, Rva0020F8E0Owner, "?invoke@Rva0020DFC0Object@@QAEXXZ" )
	BFME_TABLE_SLOT( rva0020F8E0OwnerSlot04, Rva0020F8E0Owner, "?getMaximumValue@GameClientRandomVariable@@QBEMXZ" )
	BFME_TABLE_SLOT( rva0020F8E0OwnerSlot05, Rva0020F8E0Owner, "?positiveRatio@Rva0020E150Value@@QBEMXZ" )
	BFME_TABLE_SLOT( rva0020F8E0OwnerSlot06, Rva0020F8E0Owner, "?get@Rva0020E190Owner@@QBEMXZ" )
	BFME_TABLE_SLOT( rva0020F8E0OwnerSlot07, Rva0020F8E0Owner, "?get@Rva0020E1A0Owner@@QBEMXZ" )
	BFME_TABLE_SLOT( rva0020F8E0OwnerSlot08, Rva0020F8E0Owner, "?get@Rva0020E180Owner@@QBEHXZ" )
	BFME_TABLE_SLOT( rva0020F8E0OwnerSlot09, Rva0020F8E0Owner, "?rva0020dee0Apply@Rva0020DEE0Inner@@QAEXH@Z" )
	BFME_TABLE_SLOT( rva0020F8E0OwnerSlot10, Rva0020F8E0Owner, "?updateBodyParticleSystems@Rva0020FE20ActiveBodyInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( rva0020F8E0OwnerSlot11, Rva0020F8E0Owner, "?onVeterancyLevelChanged@ActiveBody@@UAEXW4VeterancyLevel@@0@Z" )
	BFME_TABLE_SLOT( rva0020F8E0OwnerSlot12, Rva0020F8E0Owner, "?set@Rva0020FB70@@QAEXI@Z" )
	BFME_TABLE_SLOT( rva0020F8E0OwnerSlot13, Rva0020F8E0Owner, "?clear@Rva0020FB90@@QAEXI@Z" )
	BFME_TABLE_SLOT( rva0020F8E0OwnerSlot14, Rva0020F8E0Owner, "?m@Gen_0020fac0@@QAE?AUAccessWord@@XZ" )
	BFME_TABLE_SLOT( rva0020F8E0OwnerSlot15, Rva0020F8E0Owner, "?base@Rva0020FA70AllocProxy@@QBEPAXXZ" )
	BFME_TABLE_SLOT( rva0020F8E0OwnerSlot16, Rva0020F8E0Owner, "?get_value@RvaA2170Offset140Getter@@QAEIXZ" )
	BFME_TABLE_SLOT( rva0020F8E0OwnerSlot17, Rva0020F8E0Owner, "?m@Gen_0020fa90@@QAEHXZ" )
	BFME_TABLE_SLOT( rva0020F8E0OwnerSlot18, Rva0020F8E0Owner, "?mark@Rva0020FAA0@@QAEHXZ" )
	BFME_TABLE_SLOT( rva0020F8E0OwnerSlot19, Rva0020F8E0Owner, "?getValue@Offset94ByteGetterThunk@@QBEEXZ" )
	BFME_TABLE_SLOT( rva0020F8E0OwnerSlot20, Rva0020F8E0Owner, "?get@Rva0020FAF0ByteField@@QBEEXZ" )
	BFME_TABLE_SLOT( rva0020F8E0OwnerSlot21, Rva0020F8E0Owner, "?operation@Rva00212610Owner@@QAEXM_N@Z" )
	BFME_TABLE_SLOT( rva0020F8E0OwnerSlot22, Rva0020F8E0Owner, "?setMaxHealth@ActiveBody@@UAEXMW4MaxHealthChangeType@@@Z" )
	BFME_TABLE_SLOT( rva0020F8E0OwnerSlot23, Rva0020F8E0Owner, "?bfmeRunBO@BfmeHostBO@@QAEXXZ" )
	BFME_TABLE_SLOT( rva0020F8E0OwnerSlot24, Rva0020F8E0Owner, "?setSawCompleteGameList@PeerThreadClass@@QAEX_N@Z" )
	BFME_TABLE_SLOT( rva0020F8E0OwnerSlot25, Rva0020F8E0Owner, "?set3DWireFrameMode@W3DView@@UAEX_N@Z" )
	BFME_TABLE_SLOT( rva0020F8E0OwnerSlot26, Rva0020F8E0Owner, "?applyDamageScalar@BodyModule@@UAEXM@Z" )
	BFME_TABLE_SLOT( rva0020F8E0OwnerSlot27, Rva0020F8E0Owner, "?get@Rva0020DC60Owner@@QBEMXZ" )
	BFME_TABLE_SLOT( rva0020F8E0OwnerSlot28, Rva0020F8E0Owner, "?rva0020E820@Rva0020E820@@QAE?AVAsciiString@@XZ" )
	BFME_TABLE_SLOT( rva0020F8E0OwnerSlot29, Rva0020F8E0Owner, "?get@Rva0020E850ChainedDword@@QBEHXZ" )
	BFME_TABLE_SLOT( rva0020F8E0OwnerSlot30, Rva0020F8E0Owner, "?m@Gen_0020e860@@QAEMXZ" )
	BFME_TABLE_SLOT( rva0020F8E0OwnerSlot31, Rva0020F8E0Owner, "?getPair@Rva0020E870Subobject@@QBE?AVRva0020E870Pair@@XZ" )
	BFME_TABLE_SLOT( rva0020F8E0OwnerSlot32, Rva0020F8E0Owner, "?internalChangeHealth@ActiveBody@@UAEXMPAVDamageInfo@@@Z" )
	BFME_TABLE_SLOT( rva0020F8E0OwnerSlot33, Rva0020F8E0Owner, "?setIndestructible@ActiveBody@@UAEX_N@Z" )
	BFME_TABLE_SLOT( rva0020F8E0OwnerSlot34, Rva0020F8E0Owner, "?get@Rva0020FB20@@QBEEXZ" )
	BFME_TABLE_SLOT( rva0020F8E0OwnerSlot35, Rva0020F8E0Owner, "?getSubdualDamageHealAmount@ActiveBody@@UBEMXZ" )
	BFME_TABLE_SLOT( rva0020F8E0OwnerSlot36, Rva0020F8E0Owner, "?forwardAndFinish@Rva0020E100Owner@@QAEXXZ" )
	BFME_TABLE_SLOT( rva0020F8E0OwnerSlot37, Rva0020F8E0Owner, "?ret4@Rva0020DC10Owner@@QAEXH@Z" )
	BFME_TABLE_SLOT( rva0020F8E0OwnerSlot38, Rva0020F8E0Owner, "?isCurrentlyPlaying@AudioManager@@UAE_NI@Z" )
	BFME_TABLE_SLOT( rva0020F8E0OwnerSlot39, Rva0020F8E0Owner, "?ret4@Rva0020DC90Owner@@QAEXH@Z" )
	BFME_TABLE_SLOT( rva0020F8E0OwnerSlot40, Rva0020F8E0Owner, "?Rva0020DCA0Noop@@YGXPAX0@Z" )
	BFME_TABLE_SLOT( rva0020F8E0OwnerSlot41, Rva0020F8E0Owner, "?base@Rva0020FA60AllocProxy@@QAEPAXXZ" )
	BFME_TABLE_SLOT( rva0020F8E0OwnerSlot42, Rva0020F8E0Owner, "?setAudioEventInfo@AudioEventRTS@@QBEXPBUAudioEventInfo@@@Z" )
};

class ActiveBody : public Rva0020F8E0Owner
{
public:
	virtual ~ActiveBody();
};

// ??1ActiveBody@@UAE@XZ present-unmatched
ActiveBody::~ActiveBody()
{
}

void forceActiveBodyDeletingDestructor()
{
	ActiveBody value;
}

// 60 identical 25-byte __cdecl forwarders onto virtual slot 0x90:
//
//     mov edx,[esp+8] / mov ecx,[esp+4] / mov eax,[ecx]
//     push 4 / push edx / push <DIR32> / call [eax+0x90] / ret
//
// WHAT THE BYTES SHOW.  Two stack arguments, neither popped, so this side is
// __cdecl; the first is loaded into ecx and its vptr dereferenced, so the callee
// is a __thiscall virtual at vtable byte offset 0x90 (slot 36) that clears its
// own three arguments.  Pushes are right-to-left: the DIR32 is argument one, the
// forwarded second parameter is argument two, and the literal 4 is argument
// three -- the same 4 in all 60 members.
//
// ONE AXIS: the DIR32 operand, a distinct string constant for each member; the
// text is read from retail .rdata at the operand. The vtable offset is a fixed
// 0x90 everywhere, which is why the
// receiver below carries 36 placeholder virtuals ahead of the called one --
// their only job is to put `dispatch` at byte offset 0x90.
//
// IDENTITY IS NOT RECOVERED.  Every function name is derived from an address.

class Xfer;

class MidVirtualSlot90Receiver
{
public:
#define BFME_SLOT90_PAD( N ) virtual void pad##N();
	BFME_SLOT90_PAD( 00 ) BFME_SLOT90_PAD( 01 ) BFME_SLOT90_PAD( 02 )
	BFME_SLOT90_PAD( 03 ) BFME_SLOT90_PAD( 04 ) BFME_SLOT90_PAD( 05 )
	BFME_SLOT90_PAD( 06 ) BFME_SLOT90_PAD( 07 ) BFME_SLOT90_PAD( 08 )
	BFME_SLOT90_PAD( 09 ) BFME_SLOT90_PAD( 10 ) BFME_SLOT90_PAD( 11 )
	BFME_SLOT90_PAD( 12 ) BFME_SLOT90_PAD( 13 ) BFME_SLOT90_PAD( 14 )
	BFME_SLOT90_PAD( 15 ) BFME_SLOT90_PAD( 16 ) BFME_SLOT90_PAD( 17 )
	BFME_SLOT90_PAD( 18 ) BFME_SLOT90_PAD( 19 ) BFME_SLOT90_PAD( 20 )
	BFME_SLOT90_PAD( 21 ) BFME_SLOT90_PAD( 22 ) BFME_SLOT90_PAD( 23 )
	BFME_SLOT90_PAD( 24 ) BFME_SLOT90_PAD( 25 ) BFME_SLOT90_PAD( 26 )
	BFME_SLOT90_PAD( 27 ) BFME_SLOT90_PAD( 28 ) BFME_SLOT90_PAD( 29 )
	BFME_SLOT90_PAD( 30 ) BFME_SLOT90_PAD( 31 ) BFME_SLOT90_PAD( 32 )
	BFME_SLOT90_PAD( 33 ) BFME_SLOT90_PAD( 34 ) BFME_SLOT90_PAD( 35 )
#undef BFME_SLOT90_PAD
	virtual Xfer &dispatch( const void *table, void *context, int flags );
};

#define BFME_SLOT90_FORWARD( NAME, TABLE )                                \
	void NAME( MidVirtualSlot90Receiver *receiver, void *context )        \
	{                                                                     \
		Xfer &result = receiver->dispatch( TABLE, context, 4 );                         \
	}

BFME_SLOT90_FORWARD( Rva0010BDC0, "ModelConditionFlagType" )
BFME_SLOT90_FORWARD( Rva0010BDE0, "GameDifficulty" )
BFME_SLOT90_FORWARD( Rva0010BE00, "CommandSourceType" )
BFME_SLOT90_FORWARD( Rva0010BE20, "WhichTurretType" )
BFME_SLOT90_FORWARD( Rva0010BE40, "Relationship" )
BFME_SLOT90_FORWARD( Rva0010BE60, "FormationID" )
BFME_SLOT90_FORWARD( Rva0010BE80, "WaypointID" )
BFME_SLOT90_FORWARD( Rva0010BF40, "WeaponSlotType" )
BFME_SLOT90_FORWARD( Rva0010BF60, "PathfindLayerEnum" )
BFME_SLOT90_FORWARD( Rva0010BF80, "RadarEventType" )
BFME_SLOT90_FORWARD( Rva0010BFA0, "SaveFileType" )
BFME_SLOT90_FORWARD( Rva0010BFC0, "BuildableStatus" )
BFME_SLOT90_FORWARD( Rva0010BFE0, "WeaponStatus" )
BFME_SLOT90_FORWARD( Rva0010C000, "AttitudeType" )
BFME_SLOT90_FORWARD( Rva0010C020, "AICommandType" )
BFME_SLOT90_FORWARD( Rva0010C040, "TurretTargetType" )
BFME_SLOT90_FORWARD( Rva0010C080, "ScaffoldTargetMotion" )
BFME_SLOT90_FORWARD( Rva0010C0A0, "BodyDamageType" )
BFME_SLOT90_FORWARD( Rva0010C0C0, "BodySideDestroyedType" )
BFME_SLOT90_FORWARD( Rva0010C0E0, "LocomotorSetType" )
BFME_SLOT90_FORWARD( Rva0010C100, "GuardTargetType" )
BFME_SLOT90_FORWARD( Rva0010C120, "FlammabilityStatusType" )
BFME_SLOT90_FORWARD( Rva0010C140, "DeployStateTypes" )
BFME_SLOT90_FORWARD( Rva0010C160, "DamageFXType" )
BFME_SLOT90_FORWARD( Rva0010C180, "DamageType" )
BFME_SLOT90_FORWARD( Rva0010C1A0, "DeathType" )
BFME_SLOT90_FORWARD( Rva0010C1C0, "StealthLookType" )
BFME_SLOT90_FORWARD( Rva0010C200, "FXTrigger" )
BFME_SLOT90_FORWARD( Rva0010C280, "GlobalWeatherType" )
BFME_SLOT90_FORWARD( Rva0010C2A0, "GlobalWeatherAffectsType" )
BFME_SLOT90_FORWARD( Rva0010C2C0, "AttributeModifierCategoryType" )
BFME_SLOT90_FORWARD( Rva0010C2E0, "ParticleSystemID" )
BFME_SLOT90_FORWARD( Rva0010C340, "ParticleShaderType" )
BFME_SLOT90_FORWARD( Rva0010C360, "WindMotion" )
BFME_SLOT90_FORWARD( Rva0010C380, "RotationType" )
BFME_SLOT90_FORWARD( Rva0010C3A0, "BridgeTowerType" )
// ObjectID transfer preserves slot 0x90's Xfer receiver return in EAX.
// The native StateMachine serializer uses it to continue its transfer chain.
// Proof: targets/game/reverse/identity_evidence/0010c3c0-objectid-return.md.
extern int g_slot90_0010C3C0;
Xfer &Rva0010C3C0( MidVirtualSlot90Receiver *receiver, void *context )
{
	return receiver->dispatch( &g_slot90_0010C3C0, context, 4 );
}
BFME_SLOT90_FORWARD( Rva0010C3E0, "DrawableID" )
BFME_SLOT90_FORWARD( Rva0010C400, "LivingWorldUniqueID" )
BFME_SLOT90_FORWARD( Rva0010C420, "RespawnModeType" )
BFME_SLOT90_FORWARD( Rva0010C440, "SiegeTypeEnum" )
extern const char g_bfmeStr1277[];
void Rva0010A660(MidVirtualSlot90Receiver *receiver, void *context)
{
    Xfer &result = receiver->dispatch(g_bfmeStr1277, context, 4);
}
BFME_SLOT90_FORWARD( Rva0010BEA0, "TimeOfDay" )
BFME_SLOT90_FORWARD( Rva0010BEC0, "Weather" )
BFME_SLOT90_FORWARD( Rva0010BEE0, "FactionType" )
BFME_SLOT90_FORWARD( Rva0010BF00, "LivingWorldObjectType" )
BFME_SLOT90_FORWARD( Rva0010BF20, "Scorches" )
BFME_SLOT90_FORWARD( Rva0010C060, "AimWeaponBehavior::AimType" )
BFME_SLOT90_FORWARD( Rva0010C1E0, "FXAction" )
BFME_SLOT90_FORWARD( Rva0010C220, "FX_Types" )
BFME_SLOT90_FORWARD( Rva0010C240, "ShadowType" )
extern const char BfmeXferDistributionTypeNames[];
void Rva0010C260(MidVirtualSlot90Receiver *receiver, void *context)
{
    Xfer &result = receiver->dispatch(BfmeXferDistributionTypeNames, context, 4);
}
BFME_SLOT90_FORWARD( Rva00360860, "ReinforcementState" )
BFME_SLOT90_FORWARD( Rva003A3ED0, "ArmyIconSize" )
BFME_SLOT90_FORWARD( Rva003BC6E0, "DelayedEventType" )
BFME_SLOT90_FORWARD( Rva00694C50, "AudioAffect" )
BFME_SLOT90_FORWARD( Rva00695920, "AudioViewType" )
BFME_SLOT90_FORWARD( Rva00695940, "AudioViewTypeBits" )
BFME_SLOT90_FORWARD( Rva00695960, "MusicSystem" )
BFME_SLOT90_FORWARD( Rva007324E0, "W3DToppleState" )

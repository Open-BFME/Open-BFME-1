// cl: /DNDEBUG /MD /EHsc -D_OPERATOR_NEW_DEFINED_ -D_STLP_USE_STATIC_LIB -D_STLP_NO_EXCEPTIONS -Iinputs/reference/shims/ini_bfme -Iinputs/reference/shims/sweep -Iinputs/reference/CnC_Generals_Zero_Hour/Generals/Code/GameEngine/Include -Iinputs/reference/CnC_Generals_Zero_Hour/Generals/Code/Libraries/Include
// stlport
// LocomotorTemplate's INI field table, retail VA 0x0109D860 (82 entries and a
// terminator), and the four name lists it points to. Every key, callback, list and
// offset is read from retail; the offsets stay numeric because the Zero Hour
// layout does not match BFME's 0x140-byte template.
//
// Zero Hour keeps this table as a function-local static of
// LocomotorTemplate::getFieldParse (GameLogic/Object/Locomotor.cpp). It sits at
// file scope here so that the data ledger can own it.
// Evidence: targets/game/reverse/identity_evidence/0109d860-locomotortemplate-fieldparse.md

#include "Common/INI.h"

extern "C" void __identifier("?parseBitString32@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseVelocityReal@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parsePercentToReal@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseDurationUnsignedInt@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseAngleReal@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseIndexList@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseAngularVelocityReal@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseInt@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseCanMoveBackwards@@YAXPAVINI@@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseDurationReal@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);

extern const char *TheLocomotorAppearanceNames[] =
{
	"TWO_LEGS",
	"FOUR_WHEELS",
	"HOVER",
	"WINGS",
	"FOUR_LEGS_HUGE",
	"GIANT_BIRD",
	"HORDE",
	"HUGE_TWO_LEGS",
	"TREADS",
	"OTHER",
	0
};

extern const char *TheLocomotorBehaviorZNames[] =
{
	"NO_Z_MOTIVE_FORCE",
	"SEA_LEVEL",
	"SURFACE_RELATIVE_HEIGHT",
	"ABSOLUTE_HEIGHT",
	"FIXED_SURFACE_RELATIVE_HEIGHT",
	"FIXED_ABSOLUTE_HEIGHT",
	"FIXED_RELATIVE_TO_GROUND_AND_BUILDINGS",
	"RELATIVE_TO_HIGHEST_LAYER",
	"FLOATING_Z",
	0
};

extern const char *TheLocomotorPriorityNames[] =
{
	"NO_FORMATION",
	"CAVALRY1",
	"CAVALRY2",
	"CAVALRY3",
	"MELEE1",
	"MELEE2",
	"MELEE3",
	"RANGED1",
	"RANGED2",
	"RANGED3",
	"ARTILLERY1",
	"ARTILLERY2",
	"ARTILLERY3",
	"UNUSED",
	0
};

extern const char *TheLocomotorSurfaceTypeNames[] =
{
	"GROUND",
	"WATER",
	"CLIFF",
	"AIR",
	"RUBBLE",
	"OBSTACLE",
	"IMPASSABLE",
	0
};

// Retail gives AeleronCorrectionRate the offset of ElevatorCorrectionRate (0x10C).
extern const FieldParse LocomotorTemplateFieldParse[] =
{
	{ "Surfaces", __identifier("?parseBitString32@INI@@SAXPAV1@PAX1PBX@Z"), TheLocomotorSurfaceTypeNames, 0x10 },
	{ "Speed", __identifier("?parseVelocityReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x1C },
	{ "LookAheadMult", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x14 },
	{ "NonDirtyTransform", __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x18 },
	{ "SpeedDamaged", __identifier("?parsePercentToReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x20 },
	{ "TurnTime", __identifier("?parseDurationUnsignedInt@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x28 },
	{ "TurnTimeDamaged", __identifier("?parseDurationUnsignedInt@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x2C },
	{ "SlowTurnRadius", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x30 },
	{ "FastTurnRadius", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x34 },
	{ "TurnThreshold", __identifier("?parseAngleReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x38 },
	{ "TurnThresholdHS", __identifier("?parseAngleReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x3C },
	{ "Acceleration", __identifier("?parseDurationUnsignedInt@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x40 },
	{ "Lift", __identifier("?parsePercentToReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x44 },
	{ "LiftDamaged", __identifier("?parsePercentToReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x48 },
	{ "Braking", __identifier("?parseDurationUnsignedInt@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x4C },
	{ "MinSpeed", __identifier("?parsePercentToReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x24 },
	{ "MinTurnSpeed", __identifier("?parsePercentToReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x50 },
	{ "PreferredHeight", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x54 },
	{ "PreferredHeightDamping", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x5C },
	{ "PreferredAttackHeight", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x58 },
	{ "CirclingRadius", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x60 },
	{ "SpeedLimitZ", __identifier("?parseVelocityReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x64 },
	{ "MaxThrustAngle", __identifier("?parseAngleReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x68 },
	{ "ZAxisBehavior", __identifier("?parseIndexList@INI@@SAXPAV1@PAX1PBX@Z"), TheLocomotorBehaviorZNames, 0x6C },
	{ "Appearance", __identifier("?parseIndexList@INI@@SAXPAV1@PAX1PBX@Z"), TheLocomotorAppearanceNames, 0x70 },
	{ "FormationPriority", __identifier("?parseIndexList@INI@@SAXPAV1@PAX1PBX@Z"), TheLocomotorPriorityNames, 0x74 },
	{ "AccDecTrigger", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x78 },
	{ "WalkDistance", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x7C },
	{ "MaxOverlappedHeight", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0xA0 },
	{ "MaxTurnWithoutReform", __identifier("?parseAngleReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x80 },
	{ "AccelerationPitchLimit", __identifier("?parseAngleReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x84 },
	{ "BounceAmount", __identifier("?parseAngularVelocityReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x88 },
	{ "PitchStiffness", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x8C },
	{ "RollStiffness", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x90 },
	{ "PitchDamping", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x94 },
	{ "RollDamping", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x98 },
	{ "PitchInDirectionOfZVelFactor", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x9C },
	{ "ForwardVelocityPitchFactor", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0xA4 },
	{ "LateralVelocityRollFactor", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0xA8 },
	{ "ForwardAccelerationPitchFactor", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0xAC },
	{ "LateralAccelerationRollFactor", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0xB0 },
	{ "UniformAxialDamping", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0xB4 },
	{ "TurnPivotOffset", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0xB8 },
	{ "Apply2DFrictionWhenAirborne", __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0xCE },
	{ "DownhillOnly", __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0xCF },
	{ "AllowAirborneMotiveForce", __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0xCD },
	{ "LocomotorWorksWhenDead", __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0xCC },
	{ "AirborneTargetingHeight", __identifier("?parseInt@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0xBC },
	{ "StickToGround", __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0xD0 },
	{ "CanMoveBackwards", __identifier("?parseCanMoveBackwards@@YAXPAVINI@@PAX1PBX@Z"), 0, 0xD4 },
	{ "HasSuspension", __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0xD8 },
	{ "FrontWheelTurnAngle", __identifier("?parseAngleReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0xE4 },
	{ "MaximumWheelExtension", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0xDC },
	{ "MaximumWheelCompression", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0xE0 },
	{ "CloseEnoughDist", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0xC0 },
	{ "CloseEnoughDist3D", __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0xC4 },
	{ "SlideIntoPlaceTime", __identifier("?parseDurationReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0xC8 },
	{ "CrewPowered", __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0xE8 },
	{ "UseTerrainSmoothing", __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0xE9 },
	{ "WanderWidthFactor", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0xEC },
	{ "WanderLengthFactor", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0xF0 },
	{ "WanderAboutPointRadius", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0xF4 },
	{ "ChargeSpeed", __identifier("?parsePercentToReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0xF8 },
	{ "ChargeAvailable", __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0xFC },
	{ "EnableHighSpeedTurnModelconditions", __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0xFD },
	{ "WaitForFormation", __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0xFE },
	{ "RudderCorrectionDegree", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x100 },
	{ "RudderCorrectionRate", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x104 },
	{ "ElevatorCorrectionDegree", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x108 },
	{ "ElevatorCorrectionRate", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x10C },
	{ "AeleronCorrectionDegree", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x110 },
	{ "AeleronCorrectionRate", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x10C },
	{ "SwoopStandoffRadius", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x118 },
	{ "SwoopStandoffHeight", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x11C },
	{ "SwoopTerminalVelocity", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x120 },
	{ "SwoopAccelerationRate", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x124 },
	{ "SwoopSpeedTuningFactor", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x128 },
	{ "BackingUpSpeed", __identifier("?parsePercentToReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x12C },
	{ "BackingUpStopWhenTurning", __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x130 },
	{ "BackingUpDistanceMin", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x134 },
	{ "BackingUpDistanceMax", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x138 },
	{ "BackingUpAngle", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x13C },
	{ 0, 0, 0, 0 }
};

// Two hundred and ninety-three compiler-generated ADJUSTOR THUNKS.  Each is a
// virtual-call entry that steps `this` back from a secondary base sub-object to
// the most-derived object and jumps to the real override:
//
//     sub ecx,<OFFSET> / jmp <REL32>
//
// WHAT THE BYTES SHOW.  ecx is decreased by a constant and control leaves
// through a jmp, so the callee inherits this frame and its `ret` returns to the
// virtual call site.  A DECREASE is the tell.  Ordinary pointer arithmetic
// written in source compiles to `add ecx,-N` -- the compiler spells a constant
// subtraction as an addition of its negation -- so `sub ecx,N` is not something
// hand-written code produces here.  The one construct that emits it is the
// thunk MSVC synthesises when a single override has to serve the vtable slot of
// a base that does not sit at offset zero: the slot is entered with a pointer
// to that base, and the override expects the most-derived pointer.
//
// THESE ARE THEREFORE NOT HAND-WRITTEN FUNCTIONS AT ALL, and they are declared
// the only way that reproduces them -- by declaring the inheritance that makes
// the compiler emit them.  Each row below builds a most-derived class over two
// polymorphic bases, the first sized so that the second lands at the offset the
// thunk subtracts, with ONE virtual function overridden for both.  The override
// itself is only DECLARED: it lives at the address the REL32 names and is
// pinned there, so the thunk in this translation unit is the claimed body and
// the override is an external.
//
// TWO AXES, BOTH READ DIRECTLY: the subtracted offset and the REL32 target.
// Eighteen distinct offsets from 4 to 832 bytes; offsets of 128 and above use
// the 32-bit immediate form and make the thunk eleven bytes instead of eight.
//
// GROUPING BY BYTES SEES THIS AS EIGHTEEN SEPARATE FAMILIES, one per offset, and
// a six-member threshold drops TEN of them -- sixteen rows at the offsets 20,
// 36, 60, 88, 96, 112, 180, 252, 600 and 832 bytes.  Sweeping the shape as a
// pattern with the offset wildcarded is what collected all two hundred and
// ninety-three.
//
// IDENTITY IS NOT RECOVERED.  Every class name is derived from the thunk's own
// address; the override pins are address-derived and additive.

#define BFME_ADJUSTOR_THUNK( NAME, OFFSET )                               \
	class NAME##Lead                                                      \
	{                                                                     \
	public:                                                               \
		virtual void handle();                                            \
		char m_fill[ ( OFFSET ) - 4 ];                                    \
	};                                                                    \
	class NAME##Alternate                                                 \
	{                                                                     \
	public:                                                               \
		virtual void handle();                                            \
	};                                                                    \
	class NAME : public NAME##Lead, public NAME##Alternate                \
	{                                                                     \
	public:                                                               \
		NAME();                                                           \
		virtual void handle();                                            \
	};                                                                    \
	NAME::NAME()                                                          \
	{                                                                     \
	}

// The same thunk where the override is a body the ledger defines under another
// name. The override forwards to it with a plain jump, so whatever the caller
// pushed is still in place there. The member pointer belongs to a class of its
// own: one of NAME has two bases and would carry a this-delta the union leaves
// unset.
class BfmeAdjustorBody
{
};

extern "C" void __identifier("?bfmeSeed@Gen_005FA3C0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("??_GRva005E6AD0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GRva005E6610@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005F9E40@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?bfmeRefresh@Gen_00600710@@QAEXPAVBfmeFlagTarget@@@Z")() throw(...);
#include "../../Include/Common/bfme_deleting_body.h"
BFME_DELETING_BODY( Rva005EB670Deleting, "?bfmeGoDJF@@YIXPAUBfmeThingDJF@@@Z" )
extern "C" void __identifier("?destroy@?$Rva005EB670Deleting@$0A@@@QAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GRva005E69D0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005FA160@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("??_GRva005E68E0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005F8F70@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005FA8D0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("??_GRva005E6DD0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005FA6D0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("??_GRva005E67F0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GRva005E6700@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?invoke@Rva005F0CC0Caller@@QAEXPAVRva005F0CC0Target@@@Z")() throw(...);
extern "C" void __identifier("??_GButterflyDrawModule@FXParticleSystem@@UAEPAXI@Z")() throw(...);
BFME_DELETING_BODY( Rva005E7A00Deleting, "??1Rva005E7A30@@UAE@XZ" )
extern "C" void __identifier("?destroy@?$Rva005E7A00Deleting@$0A@@@QAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GStreakDrawModule@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?invoke@Rva005F7F50Caller@@QAEXPAVRva005F7F50Target@@@Z")() throw(...);
extern "C" void __identifier("?invoke@Rva005F54B0Caller@@QAEXPAVRva005F54B0Target@@@Z")() throw(...);
extern "C" void __identifier("??_GQuadDrawModule@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GPointEmissionVolumeModule@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GRva005E7C50@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GRva005E2370@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GRva005E22B0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GRva005E2310@@UAEPAXI@Z")() throw(...);

extern "C" void __identifier("??_E?$ConcreteModuleTemplate@V?$ModuleTag@$07$E?LIFE_EVENT_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIFE_EVENT_MODULE_NAME@2@3QBDBVLifeEventModule@2@VLifeEventModuleTemplate@2@VParticleLifeEventModule@2@VParticleLifeEventModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_E?$ConcreteModuleTemplate@V?$ModuleTag@$07$E?TERRAIN_COLLISION_MODULE_KEY@FXParticleSystem@@3QBDB$E?TERRAIN_COLLISION_MODULE_NAME@2@3QBDBVTerrainCollisionModule@2@VTerrainCollisionModuleTemplate@2@VParticleTerrainCollisionModule@2@VParticleTerrainCollisionModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GSphereEmissionVolumeModule@FXParticleSystem@@UAEPAXI@Z")() throw(...);
BFME_DELETING_BODY( Rva005E7A70Deleting, "??1Rva005E7AA0@@UAE@XZ" )
extern "C" void __identifier("?destroy@?$Rva005E7A70Deleting@$0A@@@QAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GSphericalEmissionVelocityModule@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GCylindricalEmissionVelocityModule@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GOutwardEmissionVelocityModule@FXParticleSystem@@UAEPAXI@Z")() throw(...);

extern "C" void __identifier("??_E?$ConcreteModuleTemplate@V?$DefaultModuleTag@$02@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_E?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?BOX_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?BOX_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVBoxEmissionVolumeModule@2@VBoxEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_E?$ConcreteModuleTemplate@V?$DefaultModuleTag@$06@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?bfmeGoDLH@BfmeThingDLH@@QAEPAXE@Z")() throw(...);
extern "C" void __identifier("??_E?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?CYLINDER_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?CYLINDER_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVCylinderEmissionVolumeModule@2@VCylinderEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_E?$ConcreteModuleTemplate@V?$DefaultModuleTag@$01@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_E?$ConcreteModuleTemplate@V?$DefaultModuleTag@$05@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_E?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?LINE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?LINE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVLineEmissionVolumeModule@2@VLineEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_E?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?RENDEROBJECT_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?RENDEROBJECT_DRAW_MODULE_NAME@2@3QBDBVRenderObjectDrawModule@2@VRenderObjectDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z")() throw(...);

extern "C" void __identifier("?invoke@Rva005F30F0Caller@@QAEXPAVRva005F30F0Target@@@Z")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005FDAC0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
BFME_DELETING_BODY( Rva005E4EA0Deleting, "?bfmeGoDJA@@YIXPAUBfmeThingDJA@@@Z" )
extern "C" void __identifier("?destroy@?$Rva005E4EA0Deleting@$0A@@@QAEPAXI@Z")() throw(...);
extern "C" void __identifier("?bfmeRefresh@Gen_005fe880@@QAEXPAVBfmeFlagTarget@@@Z")() throw(...);
extern "C" void __identifier("??_GLineEmissionVolumeModule@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005F9890@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("??_GBoxEmissionVolumeModule@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005F8670@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("??_GCylinderEmissionVolumeModule@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005F9380@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("??_G?$DefaultModule@$05@FXParticleSystem@@UAEPAXI@Z")() throw(...);
BFME_DELETING_BODY( Rva005E7E30Deleting, "??1Rva005E7E60@@UAE@XZ" )
extern "C" void __identifier("?destroy@?$Rva005E7E30Deleting@$0A@@@QAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_G?$DefaultModule@$02@FXParticleSystem@@UAEPAXI@Z")() throw(...);
BFME_DELETING_BODY( Rva005E7FD0Deleting, "??1Rva005E8000@@UAE@XZ" )
extern "C" void __identifier("?destroy@?$Rva005E7FD0Deleting@$0A@@@QAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_G?$DefaultModule@$06@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GRva005E6BD0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GRva005E6CD0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GRva005E6ED0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?bfmeRefresh@Gen_005ee5a0@@QAEXPAVBfmeFlagTarget@@@Z")() throw(...);
BFME_DELETING_BODY( Rva005E7C90Deleting, "??1Rva005E7CC0@@UAE@XZ" )
extern "C" void __identifier("?destroy@?$Rva005E7C90Deleting@$0A@@@QAEPAXI@Z")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005EE7B0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("??_GRva005E7540@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?bfmeRefresh@Gen_005ff8d0@@QAEXPAVBfmeFlagTarget@@@Z")() throw(...);
BFME_DELETING_BODY( Rva005E7F00Deleting, "??1Rva005E7F30@@UAE@XZ" )
extern "C" void __identifier("?destroy@?$Rva005E7F00Deleting@$0A@@@QAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GRva005E7860@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005FFA00@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
BFME_DELETING_BODY( Rva005E7F70Deleting, "??1Rva005E7FA0@@UAE@XZ" )
extern "C" void __identifier("?destroy@?$Rva005E7F70Deleting@$0A@@@QAEPAXI@Z")() throw(...);
BFME_DELETING_BODY( Rva005E8040Deleting, "??1Rva005E8070@@UAE@XZ" )
extern "C" void __identifier("?destroy@?$Rva005E8040Deleting@$0A@@@QAEPAXI@Z")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005FDBC0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("??_GRva005E8260@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005FE940@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("??_GRva005E83B0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_G?$DefaultModule@$00@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_G?$DefaultModule@$01@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GRva005E2250@@UAEPAXI@Z")() throw(...);

#define BFME_ADJUSTOR_THUNK_TO( NAME, OFFSET, BODY )                               \
	class NAME##Lead                                                      \
	{                                                                     \
	public:                                                               \
		virtual void handle();                                            \
		char m_fill[ ( OFFSET ) - 4 ];                                    \
	};                                                                    \
	class NAME##Alternate                                                 \
	{                                                                     \
	public:                                                               \
		virtual void handle();                                            \
	};                                                                    \
	class NAME : public NAME##Lead, public NAME##Alternate                \
	{                                                                     \
	public:                                                               \
		NAME();                                                           \
		virtual void handle()                                             \
		{                                                                 \
			union { void (*symbol)(); void ( BfmeAdjustorBody::*member )(); } call;   \
			call.symbol = &BODY;                                          \
			( reinterpret_cast<BfmeAdjustorBody *>( this )->*call.member )(); \
		}                                                                 \
	};                                                                    \
	NAME::NAME()                                                          \
	{                                                                     \
	}

#define BFME_ADJUSTOR_THUNK_HEAD( NAME )                                  \
	class NAME##Lead                                                      \
	{                                                                     \
	public:                                                               \
		virtual void handle();                                            \
	};                                                                    \
	class NAME##Alternate                                                 \
	{                                                                     \
	public:                                                               \
		virtual void handle();                                            \
	};                                                                    \
	class NAME : public NAME##Lead, public NAME##Alternate                \
	{                                                                     \
	public:                                                               \
		NAME();                                                           \
		virtual void handle();                                            \
	};                                                                    \
	NAME::NAME()                                                          \
	{                                                                     \
	}

#define BFME_ADJUSTOR_THUNK_HEAD_TO( NAME, BODY )                                  \
	class NAME##Lead                                                      \
	{                                                                     \
	public:                                                               \
		virtual void handle();                                            \
	};                                                                    \
	class NAME##Alternate                                                 \
	{                                                                     \
	public:                                                               \
		virtual void handle();                                            \
	};                                                                    \
	class NAME : public NAME##Lead, public NAME##Alternate                \
	{                                                                     \
	public:                                                               \
		NAME();                                                           \
		virtual void handle()                                                \
		{                                                                    \
			union { void (*symbol)(); void ( BfmeAdjustorBody::*member )(); } call;\
			call.symbol = &BODY;                                                \
			( reinterpret_cast<BfmeAdjustorBody *>( this )->*call.member )();   \
		}                                                                    \
	};                                                                    \
	NAME::NAME()                                                          \
	{                                                                     \
	}

// The override behind Rva005E7BF0 (0x00600890) ends with ret 4: it takes the
// target it passes on to its +0x0C base (Rva00600890AdjustedHandle.cpp), so
// that slot is spelled with the argument.
#define BFME_ADJUSTOR_THUNK_TAKING( NAME, OFFSET, ARG )                  \
	class ARG;                                                            \
	class NAME##Lead                                                      \
	{                                                                     \
	public:                                                               \
		virtual void handle( ARG *arg );                                  \
		char m_fill[ ( OFFSET ) - 4 ];                                    \
	};                                                                    \
	class NAME##Alternate                                                 \
	{                                                                     \
	public:                                                               \
		virtual void handle( ARG *arg );                                  \
	};                                                                    \
	class NAME : public NAME##Lead, public NAME##Alternate                \
	{                                                                     \
	public:                                                               \
		NAME();                                                           \
		virtual void handle( ARG *arg );                                  \
	};                                                                    \
	NAME::NAME()                                                          \
	{                                                                     \
	}

BFME_DELETING_BODY( Rva006BAF60Deleting, "??1ModuleFactory@@UAE@XZ" )
extern "C" void __identifier("?destroy@?$Rva006BAF60Deleting@$0A@@@QAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GW3DParticleSystemManager@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GW3DInGameUI@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GW3DTerrainVisual@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GW3DTerrainVisualBase@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_E?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?HEMISPHERICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?HEMISPHERICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVHemisphericalEmissionVelocityModule@2@VHemisphericalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_E?$ConcreteModuleTemplate@UOrthoEmissionVelocityModuleTag@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_E?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?OUTWARD_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?OUTWARD_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVOutwardEmissionVelocityModule@2@VOutwardEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_E?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?CYLINDRICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?CYLINDRICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVCylindricalEmissionVelocityModule@2@VCylindricalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_E?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?SPHERE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVSphereEmissionVolumeModule@2@VSphereEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_E?$ConcreteModuleTemplate@UPointEmissionVolumeModuleTag@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_E?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?SPHERICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVSphericalEmissionVelocityModule@2@VSphericalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?bfmeGoDLI@BfmeThingDLI@@QAEPAXE@Z")() throw(...);
extern "C" void __identifier("??_E?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?BUTTERFLY_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?BUTTERFLY_DRAW_MODULE_NAME@2@3QBDBVButterflyDrawModule@2@VButterflyDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_E?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?QUAD_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?QUAD_DRAW_MODULE_NAME@2@3QBDBVQuadDrawModule@2@VQuadDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_E?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?STREAK_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?STREAK_DRAW_MODULE_NAME@2@3QBDBVStreakDrawModule@2@VStreakDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z")() throw(...);

BFME_ADJUSTOR_THUNK( Rva00075D30, 88 )
BFME_ADJUSTOR_THUNK( Rva000DFA70, 8 )
BFME_ADJUSTOR_THUNK( Rva000F2310, 8 )
BFME_ADJUSTOR_THUNK_HEAD( Rva001076E0 )
BFME_ADJUSTOR_THUNK( Rva001110A0, 8 )
BFME_ADJUSTOR_THUNK( Rva00112A30, 8 )
BFME_ADJUSTOR_THUNK_HEAD( Rva00122CE0 )
BFME_ADJUSTOR_THUNK( Rva00128F90, 8 )
BFME_ADJUSTOR_THUNK( Rva0014C2B0, 8 )
BFME_ADJUSTOR_THUNK( Rva0019E7F0, 8 )
BFME_ADJUSTOR_THUNK_HEAD( Rva001ADD50 )
BFME_ADJUSTOR_THUNK_HEAD( Rva001B0DA0 )
BFME_ADJUSTOR_THUNK( Rva001D3F40, 96 )
BFME_ADJUSTOR_THUNK( Rva001DFFD0, 8 )
BFME_ADJUSTOR_THUNK_HEAD( Rva001F1360 )
BFME_ADJUSTOR_THUNK( Rva001F77D0, 20 )
BFME_ADJUSTOR_THUNK_HEAD( Rva001FC4A0 )
BFME_ADJUSTOR_THUNK( Rva001FE500, 20 )
BFME_ADJUSTOR_THUNK( Rva002063C0, 20 )
BFME_ADJUSTOR_THUNK( Rva00219AA0, 32 )
BFME_ADJUSTOR_THUNK( Rva0022A220, 32 )
BFME_ADJUSTOR_THUNK( Rva0022B980, 32 )
BFME_ADJUSTOR_THUNK( Rva002B8070, 832 )
BFME_ADJUSTOR_THUNK( Rva002B9F70, 20 )
BFME_ADJUSTOR_THUNK( Rva002D6C50, 8 )
BFME_ADJUSTOR_THUNK( Rva00348420, 8 )
BFME_ADJUSTOR_THUNK( Rva00378640, 8 )
BFME_ADJUSTOR_THUNK( Rva0038F4A0, 8 )
BFME_ADJUSTOR_THUNK( Rva0039B520, 8 )
BFME_ADJUSTOR_THUNK( Rva003B5160, 8 )
BFME_ADJUSTOR_THUNK( Rva003C31C0, 8 )
BFME_ADJUSTOR_THUNK( Rva003CF000, 8 )
BFME_ADJUSTOR_THUNK_HEAD( Rva003DC180 )
BFME_ADJUSTOR_THUNK( Rva00419A00, 96 )
BFME_ADJUSTOR_THUNK( Rva00426670, 8 )
BFME_ADJUSTOR_THUNK( Rva0042B9B0, 36 )
BFME_ADJUSTOR_THUNK( Rva0044B3E0, 8 )
extern "C" void __identifier("??_G_bfme_AptGameWindow@@UAEPAXI@Z")() throw(...);
BFME_ADJUSTOR_THUNK_TO( Rva00465420, 536, __identifier("??_G_bfme_AptGameWindow@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK( Rva0050EAF0, 536 )
BFME_ADJUSTOR_THUNK( Rva00512040, 536 )
BFME_ADJUSTOR_THUNK( Rva00519BA0, 600 )
BFME_ADJUSTOR_THUNK( Rva0051D560, 536 )
extern "C" void __identifier("??_GAptPlayerStatus@@UAEPAXI@Z")() throw(...);
BFME_ADJUSTOR_THUNK_TO( Rva0052C040, 536, __identifier("??_GAptPlayerStatus@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK( Rva00538E30, 60 )
BFME_ADJUSTOR_THUNK( Rva0055E460, 536 )
BFME_ADJUSTOR_THUNK( Rva005699A0, 536 )
BFME_ADJUSTOR_THUNK( Rva005751C0, 536 )
BFME_ADJUSTOR_THUNK( Rva00579670, 536 )
BFME_ADJUSTOR_THUNK( Rva00579680, 600 )
BFME_ADJUSTOR_THUNK( Rva00596960, 8 )
BFME_ADJUSTOR_THUNK( Rva00599480, 536 )
BFME_ADJUSTOR_THUNK( Rva005C2FF0, 8 )
BFME_ADJUSTOR_THUNK( Rva005CB580, 8 )
BFME_ADJUSTOR_THUNK_TO( Rva005DCFD0, 8, __identifier("??_E?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?HEMISPHERICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?HEMISPHERICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVHemisphericalEmissionVelocityModule@2@VHemisphericalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK( Rva005DCFE0, 8 )
BFME_ADJUSTOR_THUNK( Rva005DCFF0, 8 )
BFME_ADJUSTOR_THUNK( Rva005DD000, 8 )
BFME_ADJUSTOR_THUNK_TO( Rva005DD010, 8, __identifier("??_E?$ConcreteModuleTemplate@V?$DefaultModuleTag@$02@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK( Rva005DD020, 8 )
BFME_ADJUSTOR_THUNK( Rva005DD030, 8 )
BFME_ADJUSTOR_THUNK( Rva005DD040, 8 )
BFME_ADJUSTOR_THUNK_TO( Rva005DD050, 8, __identifier("??_E?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?CYLINDRICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?CYLINDRICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVCylindricalEmissionVelocityModule@2@VCylindricalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK( Rva005DD060, 8 )
BFME_ADJUSTOR_THUNK_TO( Rva005DD070, 8, __identifier("?bfmeGoDLI@BfmeThingDLI@@QAEPAXE@Z") )
BFME_ADJUSTOR_THUNK( Rva005DD080, 8 )
BFME_ADJUSTOR_THUNK_TO( Rva005DD090, 8, __identifier("??_E?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?BOX_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?BOX_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVBoxEmissionVolumeModule@2@VBoxEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK( Rva005DD0A0, 8 )
BFME_ADJUSTOR_THUNK( Rva005DD0B0, 8 )
BFME_ADJUSTOR_THUNK( Rva005DD0C0, 8 )
BFME_ADJUSTOR_THUNK_TO( Rva005DD0D0, 8, __identifier("??_E?$ConcreteModuleTemplate@V?$DefaultModuleTag@$06@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK( Rva005DD0E0, 8 )
BFME_ADJUSTOR_THUNK_TO( Rva005DD0F0, 8, __identifier("?bfmeGoDLH@BfmeThingDLH@@QAEPAXE@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005DD100, 8, __identifier("??_E?$ConcreteModuleTemplate@UPointEmissionVolumeModuleTag@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005DD110, 8, __identifier("??_E?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?QUAD_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?QUAD_DRAW_MODULE_NAME@2@3QBDBVQuadDrawModule@2@VQuadDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK( Rva005DD120, 8 )
BFME_ADJUSTOR_THUNK_TO( Rva005DD130, 8, __identifier("??_E?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?OUTWARD_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?OUTWARD_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVOutwardEmissionVelocityModule@2@VOutwardEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK( Rva005DD140, 8 )
BFME_ADJUSTOR_THUNK( Rva005DD150, 8 )
BFME_ADJUSTOR_THUNK_TO( Rva005DD160, 8, __identifier("??_E?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?SPHERICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVSphericalEmissionVelocityModule@2@VSphericalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005DD170, 8, __identifier("??_E?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?SPHERE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVSphereEmissionVolumeModule@2@VSphereEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK( Rva005DD180, 8 )
BFME_ADJUSTOR_THUNK_TO( Rva005DD190, 8, __identifier("??_E?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?STREAK_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?STREAK_DRAW_MODULE_NAME@2@3QBDBVStreakDrawModule@2@VStreakDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005DD1A0, 8, __identifier("??_E?$ConcreteModuleTemplate@UOrthoEmissionVelocityModuleTag@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK( Rva005DD1B0, 8 )
BFME_ADJUSTOR_THUNK( Rva005DD1C0, 8 )
BFME_ADJUSTOR_THUNK_TO( Rva005DD1D0, 8, __identifier("??_E?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?BUTTERFLY_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?BUTTERFLY_DRAW_MODULE_NAME@2@3QBDBVButterflyDrawModule@2@VButterflyDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005DD1E0, 8, __identifier("??_E?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?CYLINDER_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?CYLINDER_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVCylinderEmissionVolumeModule@2@VCylinderEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK( Rva005DD1F0, 8 )
BFME_ADJUSTOR_THUNK( Rva005DD200, 8 )
BFME_ADJUSTOR_THUNK( Rva005DD210, 8 )
BFME_ADJUSTOR_THUNK( Rva005DD220, 8 )
BFME_ADJUSTOR_THUNK_TO( Rva005DD230, 8, __identifier("??_E?$ConcreteModuleTemplate@V?$DefaultModuleTag@$01@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK( Rva005DD240, 8 )
BFME_ADJUSTOR_THUNK_TO( Rva005DD250, 8, __identifier("??_E?$ConcreteModuleTemplate@V?$DefaultModuleTag@$05@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005DD260, 8, __identifier("??_E?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?LINE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?LINE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVLineEmissionVolumeModule@2@VLineEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK( Rva005DD270, 8 )
BFME_ADJUSTOR_THUNK( Rva005DD280, 8 )
BFME_ADJUSTOR_THUNK_TO( Rva005E2510, 24, __identifier("?invoke@Rva005F30F0Caller@@QAEXPAVRva005F30F0Target@@@Z") )
BFME_ADJUSTOR_THUNK( Rva005E2520, 24 )
BFME_ADJUSTOR_THUNK_TO( Rva005E2590, 24, __identifier("?invoke@Rva005F7F50Caller@@QAEXPAVRva005F7F50Target@@@Z") )
BFME_ADJUSTOR_THUNK( Rva005E25A0, 24 )
BFME_ADJUSTOR_THUNK( Rva005E2610, 24 )
BFME_ADJUSTOR_THUNK_TO( Rva005E2620, 24, __identifier("?invoke@Rva005F54B0Caller@@QAEXPAVRva005F54B0Target@@@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005E2690, 24, __identifier("?invoke@Rva005F0CC0Caller@@QAEXPAVRva005F0CC0Target@@@Z") )
BFME_ADJUSTOR_THUNK( Rva005E26A0, 24 )
BFME_ADJUSTOR_THUNK( Rva005E2720, 24 )
BFME_ADJUSTOR_THUNK( Rva005E2730, 24 )
BFME_ADJUSTOR_THUNK( Rva005E27A0, 24 )
BFME_ADJUSTOR_THUNK( Rva005E27B0, 24 )
BFME_ADJUSTOR_THUNK( Rva005E2F80, 28 )
BFME_ADJUSTOR_THUNK( Rva005E2F90, 28 )
BFME_ADJUSTOR_THUNK_TO( Rva005E3040, 28, __identifier("?bfmeSeed@Gen_005FDAC0@@QAEXPAVBfmeSeedTarget@@@Z") )
BFME_ADJUSTOR_THUNK( Rva005E3050, 28 )
BFME_ADJUSTOR_THUNK_TO( Rva005E30D0, 28, __identifier("?destroy@?$Rva005E4EA0Deleting@$0A@@@QAEPAXI@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005E30E0, 28, __identifier("?bfmeRefresh@Gen_005fe880@@QAEXPAVBfmeFlagTarget@@@Z") )
BFME_ADJUSTOR_THUNK( Rva005E3160, 32 )
BFME_ADJUSTOR_THUNK( Rva005E3170, 32 )
BFME_ADJUSTOR_THUNK( Rva005E31F0, 32 )
BFME_ADJUSTOR_THUNK( Rva005E3200, 32 )
BFME_ADJUSTOR_THUNK( Rva005E3280, 28 )
BFME_ADJUSTOR_THUNK( Rva005E3290, 28 )
BFME_ADJUSTOR_THUNK( Rva005E32A0, 12 )
BFME_ADJUSTOR_THUNK_TO( Rva005E32B0, 12, __identifier("??_E?$ConcreteModuleTemplate@V?$ModuleTag@$07$E?TERRAIN_COLLISION_MODULE_KEY@FXParticleSystem@@3QBDB$E?TERRAIN_COLLISION_MODULE_NAME@2@3QBDBVTerrainCollisionModule@2@VTerrainCollisionModuleTemplate@2@VParticleTerrainCollisionModule@2@VParticleTerrainCollisionModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK( Rva005E32C0, 12 )
BFME_ADJUSTOR_THUNK_TO( Rva005E32D0, 12, __identifier("??_E?$ConcreteModuleTemplate@V?$ModuleTag@$07$E?LIFE_EVENT_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIFE_EVENT_MODULE_NAME@2@3QBDBVLifeEventModule@2@VLifeEventModuleTemplate@2@VParticleLifeEventModule@2@VParticleLifeEventModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005E32E0, 8, __identifier("??_E?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?RENDEROBJECT_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?RENDEROBJECT_DRAW_MODULE_NAME@2@3QBDBVRenderObjectDrawModule@2@VRenderObjectDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK( Rva005E32F0, 8 )
BFME_ADJUSTOR_THUNK_TO( Rva005E3430, 28, __identifier("??_GPointEmissionVolumeModule@FXParticleSystem@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005E3440, 28, __identifier("?bfmeSeed@Gen_005FA3C0@@QAEXPAVBfmeSeedTarget@@@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005E3560, 28, __identifier("??_GLineEmissionVolumeModule@FXParticleSystem@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005E3570, 28, __identifier("?bfmeSeed@Gen_005F9890@@QAEXPAVBfmeSeedTarget@@@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005E3670, 28, __identifier("??_GBoxEmissionVolumeModule@FXParticleSystem@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005E3680, 28, __identifier("?bfmeSeed@Gen_005F8670@@QAEXPAVBfmeSeedTarget@@@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005E3770, 28, __identifier("??_GSphereEmissionVolumeModule@FXParticleSystem@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005E3780, 28, __identifier("?bfmeSeed@Gen_005FA8D0@@QAEXPAVBfmeSeedTarget@@@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005E3890, 28, __identifier("??_GCylinderEmissionVolumeModule@FXParticleSystem@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005E38A0, 28, __identifier("?bfmeSeed@Gen_005F9380@@QAEXPAVBfmeSeedTarget@@@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005E39D0, 24, __identifier("?bfmeSeed@Gen_005F9E40@@QAEXPAVBfmeSeedTarget@@@Z") )
BFME_ADJUSTOR_THUNK( Rva005E39E0, 24 )
BFME_ADJUSTOR_THUNK_TO( Rva005E3AC0, 24, __identifier("?bfmeSeed@Gen_005FA6D0@@QAEXPAVBfmeSeedTarget@@@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005E3AD0, 24, __identifier("??_GSphericalEmissionVelocityModule@FXParticleSystem@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK( Rva005E3B50, 24 )
BFME_ADJUSTOR_THUNK_TO( Rva005E3C40, 24, __identifier("?bfmeSeed@Gen_005F8F70@@QAEXPAVBfmeSeedTarget@@@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005E3C50, 24, __identifier("??_GCylindricalEmissionVelocityModule@FXParticleSystem@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005E3D40, 24, __identifier("?bfmeSeed@Gen_005FA160@@QAEXPAVBfmeSeedTarget@@@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005E3D50, 24, __identifier("??_GOutwardEmissionVelocityModule@FXParticleSystem@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK( Rva005E4CB0, 12 )
BFME_ADJUSTOR_THUNK( Rva005E4FA0, 24 )
BFME_ADJUSTOR_THUNK( Rva005E5020, 24 )
BFME_ADJUSTOR_THUNK( Rva005E50A0, 24 )
BFME_ADJUSTOR_THUNK( Rva005E5120, 24 )
BFME_ADJUSTOR_THUNK( Rva005E51A0, 24 )
BFME_ADJUSTOR_THUNK( Rva005E5230, 28 )
BFME_ADJUSTOR_THUNK( Rva005E52C0, 28 )
BFME_ADJUSTOR_THUNK( Rva005E5350, 28 )
BFME_ADJUSTOR_THUNK( Rva005E53E0, 28 )
BFME_ADJUSTOR_THUNK( Rva005E5470, 28 )
BFME_ADJUSTOR_THUNK( Rva005E5550, 12 )
BFME_ADJUSTOR_THUNK( Rva005E5640, 16 )
BFME_ADJUSTOR_THUNK( Rva005E5650, 16 )
BFME_ADJUSTOR_THUNK_TO( Rva005E5880, 24, __identifier("??_G?$DefaultModule@$05@FXParticleSystem@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005E58E0, 24, __identifier("??_GStreakDrawModule@FXParticleSystem@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005E5940, 24, __identifier("??_GQuadDrawModule@FXParticleSystem@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005E59A0, 24, __identifier("??_GButterflyDrawModule@FXParticleSystem@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK( Rva005E5A00, 24 )
BFME_ADJUSTOR_THUNK( Rva005E5A60, 24 )
BFME_DELETING_BODY( Rva005E7D60Deleting, "??1Rva005E7D90@@UAE@XZ" )
extern "C" void __identifier("?destroy@?$Rva005E7D60Deleting@$0A@@@QAEPAXI@Z")() throw(...);
BFME_ADJUSTOR_THUNK_TO( Rva005E5E40, 8, __identifier("?destroy@?$Rva005E7D60Deleting@$0A@@@QAEPAXI@Z") )
BFME_ADJUSTOR_THUNK( Rva005E5F20, 12 )
BFME_ADJUSTOR_THUNK( Rva005E5F30, 12 )
extern "C" void __identifier("??_G?$DefaultModule@$0A@@FXParticleSystem@@UAEPAXI@Z")() throw(...);
BFME_ADJUSTOR_THUNK_TO( Rva005E6010, 28, __identifier("??_G?$DefaultModule@$0A@@FXParticleSystem@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005E60D0, 8, __identifier("?destroy@?$Rva005E7E30Deleting@$0A@@@QAEPAXI@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005E6140, 28, __identifier("??_G?$DefaultModule@$02@FXParticleSystem@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005E6200, 8, __identifier("?destroy@?$Rva005E7FD0Deleting@$0A@@@QAEPAXI@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005E6270, 28, __identifier("??_G?$DefaultModule@$06@FXParticleSystem@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK( Rva005E6330, 12 )
BFME_ADJUSTOR_THUNK( Rva005E6400, 16 )
BFME_ADJUSTOR_THUNK( Rva005E6410, 16 )
BFME_ADJUSTOR_THUNK( Rva005E64F0, 32 )
BFME_ADJUSTOR_THUNK( Rva005E6560, 32 )
BFME_ADJUSTOR_THUNK_TO( Rva005E65C0, 24, __identifier("??_GRva005E6610@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005E66B0, 24, __identifier("??_GRva005E6700@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005E67A0, 24, __identifier("??_GRva005E67F0@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005E6890, 24, __identifier("??_GRva005E68E0@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005E6980, 24, __identifier("??_GRva005E69D0@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005E6A80, 28, __identifier("??_GRva005E6AD0@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005E6B80, 28, __identifier("??_GRva005E6BD0@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005E6C80, 28, __identifier("??_GRva005E6CD0@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005E6D80, 28, __identifier("??_GRva005E6DD0@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005E6E80, 28, __identifier("??_GRva005E6ED0@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK( Rva005E6F80, 28 )
BFME_ADJUSTOR_THUNK_TO( Rva005E7340, 28, __identifier("?bfmeRefresh@Gen_005ee5a0@@QAEXPAVBfmeFlagTarget@@@Z") )
BFME_ADJUSTOR_THUNK( Rva005E7350, 28 )
BFME_ADJUSTOR_THUNK_TO( Rva005E7400, 8, __identifier("?destroy@?$Rva005E7C90Deleting@$0A@@@QAEPAXI@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005E74E0, 12, __identifier("?bfmeSeed@Gen_005EE7B0@@QAEXPAVBfmeSeedTarget@@@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005E74F0, 12, __identifier("??_GRva005E7540@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005E7600, 28, __identifier("?bfmeRefresh@Gen_005ff8d0@@QAEXPAVBfmeFlagTarget@@@Z") )
BFME_ADJUSTOR_THUNK( Rva005E7610, 28 )
BFME_ADJUSTOR_THUNK_TO( Rva005E76C0, 8, __identifier("?destroy@?$Rva005E7F00Deleting@$0A@@@QAEPAXI@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005E7800, 12, __identifier("??_GRva005E7860@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005E7810, 12, __identifier("?bfmeSeed@Gen_005FFA00@@QAEXPAVBfmeSeedTarget@@@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005E7920, 28, __identifier("?bfmeRefresh@Gen_00600710@@QAEXPAVBfmeFlagTarget@@@Z") )
BFME_ADJUSTOR_THUNK( Rva005E7930, 28 )
BFME_ADJUSTOR_THUNK_TO( Rva005E79E0, 8, __identifier("?destroy@?$Rva005E7A00Deleting@$0A@@@QAEPAXI@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005E7A60, 8, __identifier("?destroy@?$Rva005E7A70Deleting@$0A@@@QAEPAXI@Z") )
BFME_ADJUSTOR_THUNK_TAKING( Rva005E7BF0, 12, BfmeSeedTarget )
BFME_ADJUSTOR_THUNK_TO( Rva005E7C00, 12, __identifier("??_GRva005E7C50@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK( Rva005E7CF0, 8 )
BFME_ADJUSTOR_THUNK( Rva005E7DC0, 8 )
extern "C" void __identifier("??_GGen_dtor_005e7ea0@@UAEPAXI@Z")() throw(...);
BFME_ADJUSTOR_THUNK_TO( Rva005E7E90, 8, __identifier("??_GGen_dtor_005e7ea0@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005E7F60, 8, __identifier("?destroy@?$Rva005E7F70Deleting@$0A@@@QAEPAXI@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005E8030, 8, __identifier("?destroy@?$Rva005E8040Deleting@$0A@@@QAEPAXI@Z") )
BFME_ADJUSTOR_THUNK( Rva005E8110, 12 )
BFME_ADJUSTOR_THUNK_TO( Rva005E8200, 12, __identifier("?bfmeSeed@Gen_005FDBC0@@QAEXPAVBfmeSeedTarget@@@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005E8210, 12, __identifier("??_GRva005E8260@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005E8350, 12, __identifier("?bfmeSeed@Gen_005FE940@@QAEXPAVBfmeSeedTarget@@@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005E8360, 12, __identifier("??_GRva005E83B0@@UAEPAXI@Z") )
extern "C" void __identifier("??_GGen_dtor_005ea390@@UAEPAXI@Z")() throw(...);
BFME_ADJUSTOR_THUNK_TO( Rva005EA380, 12, __identifier("??_GGen_dtor_005ea390@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK( Rva005EA640, 12 )
BFME_ADJUSTOR_THUNK( Rva005EA8A0, 12 )
BFME_ADJUSTOR_THUNK( Rva005EAB00, 12 )
BFME_ADJUSTOR_THUNK( Rva005EAD60, 12 )
BFME_ADJUSTOR_THUNK( Rva005EAFD0, 16 )
BFME_ADJUSTOR_THUNK( Rva005EB240, 12 )
BFME_ADJUSTOR_THUNK( Rva005EB380, 16 )
BFME_ADJUSTOR_THUNK_TO( Rva005EB4F0, 28, __identifier("??_G?$DefaultModule@$00@FXParticleSystem@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005EB560, 28, __identifier("??_G?$DefaultModule@$01@FXParticleSystem@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005EB5D0, 28, __identifier("?destroy@?$Rva005EB670Deleting@$0A@@@QAEPAXI@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005EB770, 24, __identifier("??_GRva005E2250@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005EB8F0, 24, __identifier("??_GRva005E22B0@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005EB9F0, 24, __identifier("??_GRva005E2310@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK_TO( Rva005EBAF0, 24, __identifier("??_GRva005E2370@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK( Rva005EBC50, 24 )
BFME_ADJUSTOR_THUNK( Rva005EBED0, 24 )
BFME_ADJUSTOR_THUNK( Rva005EC220, 28 )
BFME_ADJUSTOR_THUNK( Rva005EC480, 28 )
BFME_ADJUSTOR_THUNK( Rva005EC6F0, 28 )
BFME_ADJUSTOR_THUNK( Rva005EC920, 28 )
extern "C" void __identifier("??_GGen_dtor_005ecc10@@UAEPAXI@Z")() throw(...);
BFME_ADJUSTOR_THUNK_TO( Rva005ECB60, 28, __identifier("??_GGen_dtor_005ecc10@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK( Rva005ECB70, 28 )
BFME_ADJUSTOR_THUNK( Rva005ECDE0, 32 )
BFME_ADJUSTOR_THUNK( Rva005ED010, 28 )
BFME_ADJUSTOR_THUNK( Rva005ED1F0, 32 )
BFME_ADJUSTOR_THUNK( Rva005EE030, 28 )
BFME_ADJUSTOR_THUNK( Rva005FEC30, 28 )
BFME_ADJUSTOR_THUNK_HEAD_TO( Rva00602D20, __identifier("??_GW3DTerrainVisualBase@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK( Rva006174C0, 8 )
BFME_ADJUSTOR_THUNK( Rva00619830, 88 )
BFME_ADJUSTOR_THUNK( Rva00699070, 112 )
BFME_ADJUSTOR_THUNK( Rva00699080, 8 )
BFME_ADJUSTOR_THUNK( Rva006BAE90, 8 )
BFME_ADJUSTOR_THUNK_TO( Rva006BAF50, 8, __identifier("?destroy@?$Rva006BAF60Deleting@$0A@@@QAEPAXI@Z") )
BFME_ADJUSTOR_THUNK_HEAD( Rva006BC5C0 )
BFME_ADJUSTOR_THUNK_HEAD( Rva006BE530 )
BFME_ADJUSTOR_THUNK_HEAD( Rva006C1C00 )
BFME_ADJUSTOR_THUNK( Rva006CFA50, 8 )
BFME_ADJUSTOR_THUNK( Rva006F5C40, 8 )
BFME_ADJUSTOR_THUNK_TO( Rva006FA6E0, 8, __identifier("??_GW3DParticleSystemManager@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK( Rva006FBD60, 8 )
BFME_ADJUSTOR_THUNK_TO( Rva006FC3B0, 8, __identifier("??_GW3DInGameUI@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK( Rva00725FC0, 8 )
BFME_ADJUSTOR_THUNK_HEAD_TO( Rva00731040, __identifier("??_GW3DTerrainVisual@@UAEPAXI@Z") )
BFME_ADJUSTOR_THUNK( Rva00746160, 180 )
extern "C" void __identifier("?init@W3DView@@UAEXXZ")() throw(...);
BFME_ADJUSTOR_THUNK_TO( Rva007461A0, 252, __identifier("?init@W3DView@@UAEXXZ") )
BFME_ADJUSTOR_THUNK( Rva0079D350, 8 )
BFME_ADJUSTOR_THUNK_HEAD( Rva007A4AD0 )
BFME_ADJUSTOR_THUNK( Rva007A4AE0, 12 )
BFME_ADJUSTOR_THUNK( Rva007AF560, 8 )
BFME_ADJUSTOR_THUNK( Rva007BBDA0, 8 )
BFME_ADJUSTOR_THUNK_HEAD( Rva007F4BA0 )
BFME_ADJUSTOR_THUNK( Rva0091A090, 8 )
BFME_ADJUSTOR_THUNK( Rva0091FD00, 8 )
BFME_ADJUSTOR_THUNK( Rva00924920, 8 )
BFME_ADJUSTOR_THUNK( Rva0092C6C0, 8 )
BFME_ADJUSTOR_THUNK( Rva009313F0, 8 )
BFME_ADJUSTOR_THUNK( Rva0093BE80, 8 )
BFME_ADJUSTOR_THUNK( Rva0094EC10, 8 )
BFME_ADJUSTOR_THUNK( Rva0094FA80, 8 )
BFME_ADJUSTOR_THUNK( Rva00951040, 8 )
BFME_ADJUSTOR_THUNK( Rva00956220, 8 )
BFME_ADJUSTOR_THUNK( Rva009598C0, 8 )
BFME_ADJUSTOR_THUNK( Rva00959A00, 8 )
BFME_ADJUSTOR_THUNK( Rva00972860, 8 )
BFME_ADJUSTOR_THUNK( Rva009747B0, 24 )
BFME_ADJUSTOR_THUNK( Rva0097BBE0, 8 )
BFME_ADJUSTOR_THUNK( Rva0097E980, 8 )
BFME_ADJUSTOR_THUNK( Rva00982080, 8 )
BFME_ADJUSTOR_THUNK( Rva00982EB0, 8 )
BFME_ADJUSTOR_THUNK( Rva00984B50, 8 )
BFME_ADJUSTOR_THUNK( Rva009A2650, 8 )
BFME_ADJUSTOR_THUNK( Rva009F27D0, 8 )
BFME_ADJUSTOR_THUNK( Rva00956CF0, 8 )
BFME_ADJUSTOR_THUNK( Rva00957810, 8 )
BFME_ADJUSTOR_THUNK( Rva00957B80, 8 )
BFME_ADJUSTOR_THUNK( Rva0050DCA0, 536 )

// The carved retail body at 0x005E2780 contains only ret.
void Rva005E2780Noop(void)
{
}

void Rva000DFA50Noop(void)
{
}

// Deleting destructors of the three-base classes in V3MiDtorsWithListNode*.cpp. Their
// base tables are written out by hand, so the compiler does not generate these.
BFME_DELETING_BODY( Rva005E6CA0Deleting, "??1Rva005E6CD0@@UAE@XZ" )
extern "C" void __cdecl __identifier( "?destroy@?$Rva005E6CA0Deleting@$0A@@@QAEPAXI@Z" )() throw(...);
// ??_GRva005E6CD0@@UAEPAXI@Z absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??_GRva005E6CD0@@UAEPAXI@Z" )() throw(...)
{
	__identifier( "?destroy@?$Rva005E6CA0Deleting@$0A@@@QAEPAXI@Z" )();
}
BFME_DELETING_BODY( Rva005E6EA0Deleting, "??1Rva005E6ED0@@UAE@XZ" )
extern "C" void __cdecl __identifier( "?destroy@?$Rva005E6EA0Deleting@$0A@@@QAEPAXI@Z" )() throw(...);
// ??_GRva005E6ED0@@UAEPAXI@Z absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??_GRva005E6ED0@@UAEPAXI@Z" )() throw(...)
{
	__identifier( "?destroy@?$Rva005E6EA0Deleting@$0A@@@QAEPAXI@Z" )();
}
BFME_DELETING_BODY( Rva005E67C0Deleting, "??1Rva005E67F0@@UAE@XZ" )
extern "C" void __cdecl __identifier( "?destroy@?$Rva005E67C0Deleting@$0A@@@QAEPAXI@Z" )() throw(...);
// ??_GRva005E67F0@@UAEPAXI@Z absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??_GRva005E67F0@@UAEPAXI@Z" )() throw(...)
{
	__identifier( "?destroy@?$Rva005E67C0Deleting@$0A@@@QAEPAXI@Z" )();
}
BFME_DELETING_BODY( Rva005E69A0Deleting, "??1Rva005E69D0@@UAE@XZ" )
extern "C" void __cdecl __identifier( "?destroy@?$Rva005E69A0Deleting@$0A@@@QAEPAXI@Z" )() throw(...);
// ??_GRva005E69D0@@UAEPAXI@Z absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??_GRva005E69D0@@UAEPAXI@Z" )() throw(...)
{
	__identifier( "?destroy@?$Rva005E69A0Deleting@$0A@@@QAEPAXI@Z" )();
}
BFME_DELETING_BODY( Rva005E6AA0Deleting, "??1Rva005E6AD0@@UAE@XZ" )
extern "C" void __cdecl __identifier( "?destroy@?$Rva005E6AA0Deleting@$0A@@@QAEPAXI@Z" )() throw(...);
// ??_GRva005E6AD0@@UAEPAXI@Z absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??_GRva005E6AD0@@UAEPAXI@Z" )() throw(...)
{
	__identifier( "?destroy@?$Rva005E6AA0Deleting@$0A@@@QAEPAXI@Z" )();
}
BFME_DELETING_BODY( Rva005E66D0Deleting, "??1Rva005E6700@@UAE@XZ" )
extern "C" void __cdecl __identifier( "?destroy@?$Rva005E66D0Deleting@$0A@@@QAEPAXI@Z" )() throw(...);
// ??_GRva005E6700@@UAEPAXI@Z absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??_GRva005E6700@@UAEPAXI@Z" )() throw(...)
{
	__identifier( "?destroy@?$Rva005E66D0Deleting@$0A@@@QAEPAXI@Z" )();
}
BFME_DELETING_BODY( Rva005E68B0Deleting, "??1Rva005E68E0@@UAE@XZ" )
extern "C" void __cdecl __identifier( "?destroy@?$Rva005E68B0Deleting@$0A@@@QAEPAXI@Z" )() throw(...);
// ??_GRva005E68E0@@UAEPAXI@Z absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??_GRva005E68E0@@UAEPAXI@Z" )() throw(...)
{
	__identifier( "?destroy@?$Rva005E68B0Deleting@$0A@@@QAEPAXI@Z" )();
}
BFME_DELETING_BODY( Rva005E65E0Deleting, "??1Rva005E6610@@UAE@XZ" )
extern "C" void __cdecl __identifier( "?destroy@?$Rva005E65E0Deleting@$0A@@@QAEPAXI@Z" )() throw(...);
// ??_GRva005E6610@@UAEPAXI@Z absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??_GRva005E6610@@UAEPAXI@Z" )() throw(...)
{
	__identifier( "?destroy@?$Rva005E65E0Deleting@$0A@@@QAEPAXI@Z" )();
}
BFME_DELETING_BODY( Rva005E6BA0Deleting, "??1Rva005E6BD0@@UAE@XZ" )
extern "C" void __cdecl __identifier( "?destroy@?$Rva005E6BA0Deleting@$0A@@@QAEPAXI@Z" )() throw(...);
// ??_GRva005E6BD0@@UAEPAXI@Z absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??_GRva005E6BD0@@UAEPAXI@Z" )() throw(...)
{
	__identifier( "?destroy@?$Rva005E6BA0Deleting@$0A@@@QAEPAXI@Z" )();
}
BFME_DELETING_BODY( Rva005E6DA0Deleting, "??1Rva005E6DD0@@UAE@XZ" )
extern "C" void __cdecl __identifier( "?destroy@?$Rva005E6DA0Deleting@$0A@@@QAEPAXI@Z" )() throw(...);
// ??_GRva005E6DD0@@UAEPAXI@Z absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??_GRva005E6DD0@@UAEPAXI@Z" )() throw(...)
{
	__identifier( "?destroy@?$Rva005E6DA0Deleting@$0A@@@QAEPAXI@Z" )();
}
BFME_DELETING_BODY( Rva005EC7C0Deleting, "??1Rva005DDB80@@UAE@XZ" )
extern "C" void __cdecl __identifier( "?destroy@?$Rva005EC7C0Deleting@$0A@@@QAEPAXI@Z" )() throw(...);
// ??_GRva005DDB80@@UAEPAXI@Z absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??_GRva005DDB80@@UAEPAXI@Z" )() throw(...)
{
	__identifier( "?destroy@?$Rva005EC7C0Deleting@$0A@@@QAEPAXI@Z" )();
}
BFME_DELETING_BODY( Rva005EC9C0Deleting, "??1Rva005E4E40@@UAE@XZ" )
extern "C" void __cdecl __identifier( "?destroy@?$Rva005EC9C0Deleting@$0A@@@QAEPAXI@Z" )() throw(...);
// ??_GRva005E4E40@@UAEPAXI@Z absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??_GRva005E4E40@@UAEPAXI@Z" )() throw(...)
{
	__identifier( "?destroy@?$Rva005EC9C0Deleting@$0A@@@QAEPAXI@Z" )();
}
BFME_DELETING_BODY( Rva005EBA00Deleting, "??1Rva005E2310@@UAE@XZ" )
extern "C" void __cdecl __identifier( "?destroy@?$Rva005EBA00Deleting@$0A@@@QAEPAXI@Z" )() throw(...);
// ??_GRva005E2310@@UAEPAXI@Z absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??_GRva005E2310@@UAEPAXI@Z" )() throw(...)
{
	__identifier( "?destroy@?$Rva005EBA00Deleting@$0A@@@QAEPAXI@Z" )();
}
BFME_DELETING_BODY( Rva005EB900Deleting, "??1Rva005E22B0@@UAE@XZ" )
extern "C" void __cdecl __identifier( "?destroy@?$Rva005EB900Deleting@$0A@@@QAEPAXI@Z" )() throw(...);
// ??_GRva005E22B0@@UAEPAXI@Z absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??_GRva005E22B0@@UAEPAXI@Z" )() throw(...)
{
	__identifier( "?destroy@?$Rva005EB900Deleting@$0A@@@QAEPAXI@Z" )();
}
BFME_DELETING_BODY( Rva005EBB00Deleting, "??1Rva005E2370@@UAE@XZ" )
extern "C" void __cdecl __identifier( "?destroy@?$Rva005EBB00Deleting@$0A@@@QAEPAXI@Z" )() throw(...);
// ??_GRva005E2370@@UAEPAXI@Z absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??_GRva005E2370@@UAEPAXI@Z" )() throw(...)
{
	__identifier( "?destroy@?$Rva005EBB00Deleting@$0A@@@QAEPAXI@Z" )();
}
BFME_DELETING_BODY( Rva005EB780Deleting, "??1Rva005E2250@@UAE@XZ" )
extern "C" void __cdecl __identifier( "?destroy@?$Rva005EB780Deleting@$0A@@@QAEPAXI@Z" )() throw(...);
// ??_GRva005E2250@@UAEPAXI@Z absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??_GRva005E2250@@UAEPAXI@Z" )() throw(...)
{
	__identifier( "?destroy@?$Rva005EB780Deleting@$0A@@@QAEPAXI@Z" )();
}
BFME_DELETING_BODY( Rva005EC290Deleting, "??1Rva005E2E30@@UAE@XZ" )
extern "C" void __cdecl __identifier( "?destroy@?$Rva005EC290Deleting@$0A@@@QAEPAXI@Z" )() throw(...);
// ??_GRva005E2E30@@UAEPAXI@Z absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??_GRva005E2E30@@UAEPAXI@Z" )() throw(...)
{
	__identifier( "?destroy@?$Rva005EC290Deleting@$0A@@@QAEPAXI@Z" )();
}
BFME_DELETING_BODY( Rva005ECBE0Deleting, "??1Rva005DEAE0@@UAE@XZ" )
extern "C" void __cdecl __identifier( "?destroy@?$Rva005ECBE0Deleting@$0A@@@QAEPAXI@Z" )() throw(...);
// ??_GRva005DEAE0@@UAEPAXI@Z absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??_GRva005DEAE0@@UAEPAXI@Z" )() throw(...)
{
	__identifier( "?destroy@?$Rva005ECBE0Deleting@$0A@@@QAEPAXI@Z" )();
}
BFME_DELETING_BODY( Rva005EC990Deleting, "??1Rva005E2E90@@UAE@XZ" )
extern "C" void __cdecl __identifier( "?destroy@?$Rva005EC990Deleting@$0A@@@QAEPAXI@Z" )() throw(...);
// ??_GRva005E2E90@@UAEPAXI@Z absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??_GRva005E2E90@@UAEPAXI@Z" )() throw(...)
{
	__identifier( "?destroy@?$Rva005EC990Deleting@$0A@@@QAEPAXI@Z" )();
}
BFME_DELETING_BODY( Rva005EC790Deleting, "??1Rva005DDB20@@UAE@XZ" )
extern "C" void __cdecl __identifier( "?destroy@?$Rva005EC790Deleting@$0A@@@QAEPAXI@Z" )() throw(...);
// ??_GRva005DDB20@@UAEPAXI@Z absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??_GRva005DDB20@@UAEPAXI@Z" )() throw(...)
{
	__identifier( "?destroy@?$Rva005EC790Deleting@$0A@@@QAEPAXI@Z" )();
}

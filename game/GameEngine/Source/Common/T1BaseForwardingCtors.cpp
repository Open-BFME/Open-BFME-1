// Thirty-nine two-argument constructors, 46 or 53 bytes each, that do nothing
// but hand both arguments to a base constructor and then re-stamp every vptr
// the object owns.  Retail, the 46-byte arity:
//
//     mov eax,[esp+8]            ; second argument
//     push esi / mov esi,ecx     ; this
//     mov ecx,[esp+8]            ; first argument (esp moved by the push)
//     push eax / push ecx        ; (first, second) in __thiscall order
//     mov ecx,esi / call <BASE CTOR>
//     mov [esi],   <V0>
//     mov [esi+14],<V1>
//     mov [esi+18],<V2>
//     mov eax,esi / pop esi / ret 8
//
// WHAT THE BYTES SHOW.  `this` in ecx and `ret 8` is __thiscall with two dword
// parameters; the trailing `mov eax,esi` returns `this`, which is what a
// constructor does and what a void member never does.  Neither argument is
// touched between entry and the two pushes -- they are re-pushed unchanged, in
// the order that makes the callee see (first, second) -- so the body is a
// member-initialiser forward and nothing else.  No parameter is stored into
// the object, so no member is initialised from either one here.
//
// THE CONSTANT STORES ARE VPTRS, and their count and offsets read out the
// hierarchy.  0, 0x14, 0x18 (and for the 53-byte arity a fourth at 0x1C or
// 0x20) are distinct slots, each written exactly once, in ascending order:
// that is a constructor stamping its own vftables after all base construction
// has finished.  What matters is what is NOT here -- not one base's OWN vptr
// store survives.  MSVC 7.1 kills only the PRIMARY base's store (the derived
// store to +0 kills it); a secondary base's store to +0x14 stays live even
// though the derived one overwrites the same slot.  That asymmetry is visible
// three rows below, where exactly one such store does survive.  Zero surviving
// stores therefore cannot mean "several secondary bases whose stores were
// elided"; it means there is exactly ONE base, the one the `call` constructs,
// and the several vftables are that base's own -- it is the multiply-
// inheriting class, not this one.  Its constructor is a `call` and not inlined
// code, so it is defined outside this translation unit, which is why it
// appears here as a declaration with no body.
//
// THE OFFSETS SIZE THE BASE'S SUBOBJECTS.  The first runs 0x14 wide (a vptr
// plus four dwords), the second is a bare vptr at 0x14, the third a bare vptr
// at 0x18.  The 53-byte arity adds a fourth: at 0x1C when the third subobject
// is a bare vptr, at 0x20 when it carries one extra dword.  Twelve bases take
// the 0x1C form and two the 0x20 form, and the displacement is the only thing
// that separates them.
//
// ONE BASE PER CALL TARGET, ONE DERIVED CLASS PER ROW.  Five rows call
// 0x005E3A20 and four other targets are called twice each; those rows share a
// base and are spelled against one shared declaration.  Every row's vftable
// dwords are distinct from every other row's, and a vftable address is a
// class, so no two rows can be the same derived class -- 39 addresses, 39
// classes.  The vftable dwords themselves are DIR32 operands copied from
// retail and are not evidence; what they force is only that the classes
// differ.
//
// THE THREE 46-BYTE ROWS AT THE BOTTOM ARE THE CONTRARY SHAPE, and they are
// what makes the reading above a reading rather than a guess:
//
//     call <BASE CTOR> / mov [esi+14],<VB> / mov [esi],<V0> / mov [esi+14],<V1>
//
// A slot written twice with two different addresses is a base writing its own
// vptr and the derived overwriting it.  So here there ARE two bases: a first
// at +0 whose constructor is the `call` and whose own store was eliminated,
// and a second at +0x14 whose constructor is INLINED -- it has no body to
// call, so it is implicit or trivial -- and whose store survives.  Same first
// base (all three call 0x005DD290), two distinct second bases across the three
// rows.
//
// IDENTITY IS NOT RECOVERED.  Nothing in these bodies names a class: no string
// reaches them, no RTTI is walked, and the base constructors they call are
// themselves unclaimed.  Every name below is derived from an address -- the
// row's own for a derived class, the call target's for a base, the stored
// vftable's for the two second bases -- so the rows claim their bytes without
// asserting an identity nobody has proved.  Promoting them is a mechanical
// repoint once the bases are named.

// --------------------------------------------------------------- three vptrs

extern "C" void __identifier("??_GGen_dtor_005e4af0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E24F0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva005F30F0Caller@@QAEXPAVRva005F30F0Target@@@Z")() throw(...);
extern "C" void __identifier("?method@Rva005F31A0@@QAEHAAVRenderInfoClass@@PBVAABoxClass@@PAH@Z")() throw(...);
extern "C" void __identifier("?bfmeGoEIBb@BfmeThingEIB@@QAEPAVBfmeOtherEIB@@PAV2@@Z")() throw(...);
extern "C" void __identifier("?get@Rva005F30D0@@QAEHXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E2520@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("?b_005f3050@@YAXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_005e2500@@QAEIXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E2510@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("??_GGen_dtor_005e4b20@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E2570Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva005F7F50Caller@@QAEXPAVRva005F7F50Target@@@Z")() throw(...);
extern "C" void __identifier("?render@Rva005F8010@@QAEHAAVRenderInfoClass@@PBUBounds005F8010@@PAH@Z")() throw(...);
extern "C" void __identifier("?bfmeGoEIBe@BfmeThingEIB@@QAEPAVBfmeOtherEIB@@PAV2@@Z")() throw(...);
extern "C" void __identifier("?get@Rva005F7F30@@QAEHXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E25A0@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("?Rva005F7ED0@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva005E2580Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E2590@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("??_GGen_dtor_005e4b50@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E25F0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva005F54B0Caller@@QAEXPAVRva005F54B0Target@@@Z")() throw(...);
extern "C" void __identifier("?Rva005F5570Draw@QuadDrawModule@FXParticleSystem@@UAEHAAVRenderInfoClass@@ABVAABoxClass@@PAH@Z")() throw(...);
extern "C" void __identifier("?bfmeGoEIBd@BfmeThingEIB@@QAEPAVBfmeOtherEIB@@PAV2@@Z")() throw(...);
extern "C" void __identifier("?get@Rva005F5490@@QAEHXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E2610@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("?Rva005F5430@@YAXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_005e2600@@QAEIXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E2620@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("??_GGen_dtor_005e4b80@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E2670Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva005F0CC0Caller@@QAEXPAVRva005F0CC0Target@@@Z")() throw(...);
extern "C" void __identifier("?render@Rva005F1370Owner@@UAEHIABVAABoxClass@@PAH@Z")() throw(...);
extern "C" void __identifier("?bfmeGoEIBa@BfmeThingEIB@@QAEPAVBfmeOtherEIB@@PAV2@@Z")() throw(...);
extern "C" void __identifier("?get@Rva005F0CA0@@QAEHXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E26A0@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("?b_005f0910@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva005E2680Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E2690@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("??_GGen_dtor_005e4bb0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E26F0Ret@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005F67A0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?slot4@Rva005F6ED0@@QAEHAAVRenderInfoClass@@ABVAABoxClass@@PAH@Z")() throw(...);
extern "C" void __identifier("?selectModelNameAt005F6B60@Rva005F6B60Owner@@QAE?AVAsciiString@@XZ")() throw(...);
extern "C" void __identifier("?get@Rva005E2700@@QBEHXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E2730@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("?d_005F67E0@@YAXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_005e2710@@QAEIXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E2720@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("??_GGen_dtor_005e4be0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E2780Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005F4300@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?draw@LightningDraw005F43B0@@QAEHPAX0PAH@Z")() throw(...);
extern "C" void __identifier("?bfmeGoEIBc@BfmeThingEIB@@QAEPAVBfmeOtherEIB@@PAV2@@Z")() throw(...);
extern "C" void __identifier("?get@Rva005F42E0@@QAEHXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E27B0@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("?Rva005F4160Empty@@YAXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_005e2790@@QAEIXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E27A0@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("??_GHemisphericalEmissionVelocityModule@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E3AB0@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005FA6D0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?Rva005F9810Velocity@HemisphericalEmissionVelocityModule@FXParticleSystem@@UAE?AUCoord3D@2@II@Z")() throw(...);
extern "C" void __identifier("?handle@Rva005E3B50@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("?LoadPostProcess@EmissionVelocityInfo@FXParticleSystem@@UAEXXZ")() throw(...);
extern "C" void __identifier("?GetSnapshotName@EmissionVelocityInfo@FXParticleSystem@@UAEPBDXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E3AC0@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("??_GGen_dtor_005e4fb0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E39C0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005F9E40@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?getVelocity@OrthoEmissionVelocityModule@FXParticleSystem@@QAE?AUCoord3D@2@HH@Z")() throw(...);
extern "C" void __identifier("?handle@Rva005E4FA0@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E39D0@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("??_GGen_dtor_005e5030@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005FA670Velocity@SphericalEmissionVelocityModule@FXParticleSystem@@UAE?AUCoord3D@2@II@Z")() throw(...);
extern "C" void __identifier("?handle@Rva005E5020@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("??_GGen_dtor_005e50b0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?handle@Rva005E50A0@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("??_GGen_dtor_005e5130@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E3C30Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005F8F70@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?getVelocity@CylindricalEmissionVelocityModule@FXParticleSystem@@QAE?AUCoord3D@2@HH@Z")() throw(...);
extern "C" void __identifier("?handle@Rva005E5120@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E3C40@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("??_GGen_dtor_005e51b0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E3D30Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005FA160@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?bfmeMake1285@BfmeA1285@@QAEPAXPAXHPAVBfmeSink1285@@@Z")() throw(...);
extern "C" void __identifier("?handle@Rva005E51A0@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E3D40@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("??_GRva005E6610@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?create@HostX005ED230@@QAEPAVGenX005ED230@@XZ")() throw(...);
extern "C" void __identifier("?getInstance@?$ConcreteModuleClass@UOrthoEmissionVelocityModuleTag@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E65C0@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("??_GRva005E6700@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?create@HostX005ED360@@QAEPAVGenX005ED360@@XZ")() throw(...);
extern "C" void __identifier("?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$03$E?SPHERICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVSphericalEmissionVelocityModule@2@VSphericalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E66B0@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("??_GRva005E67F0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?create@Host005ED460@@QAEPAVGen005ED4E0@@XZ")() throw(...);
extern "C" void __identifier("?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$03$E?HEMISPHERICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?HEMISPHERICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVHemisphericalEmissionVelocityModule@2@VHemisphericalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E67A0@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("??_GRva005E68E0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?create@HostX005ED510@@QAEPAVGenX005ED510@@XZ")() throw(...);
extern "C" void __identifier("?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$03$E?CYLINDRICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?CYLINDRICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVCylindricalEmissionVelocityModule@2@VCylindricalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E6890@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("??_GRva005E69D0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?create@HostX005ED630@@QAEPAVGenX005ED630@@XZ")() throw(...);
extern "C" void __identifier("?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$03$E?OUTWARD_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?OUTWARD_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVOutwardEmissionVelocityModule@2@VOutwardEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E6980@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("??_GGen_dtor_005e4de0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E2F50NoOp@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeRefresh@Gen_005ef8b0@@QAEXPAVBfmeFlagTarget@@@Z")() throw(...);
extern "C" void __identifier("?invoke@Rva005E2F40@@QAEXXZ")() throw(...);
extern "C" void __identifier("?create@HostY005E5D90@@QAEPAVGenY005E5D90@@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E2F90@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("?Rva005E2F60NoOp@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva005E2F70Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E2F80@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("??_GGen_dtor_005e4e10@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?d_005E2FF0@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005FDAC0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?get@Rva005E3000FloatField@@QBEMXZ")() throw(...);
extern "C" void __identifier("?get@Rva005E3010Offset20@@QBEPAXXZ")() throw(...);
extern "C" void __identifier("?create@HostY005E6030@@QAEPAVGenY005E6030@@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E3050@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("?Rva005E3020Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_005e3030@@QAEIXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E3040@@WBM@AEXXZ")() throw(...);
#include "../../Include/Common/bfme_deleting_body.h"
BFME_DELETING_BODY( Rva005E4EA0Deleting, "?bfmeGoDJA@@YIXPAUBfmeThingDJA@@@Z" )
extern "C" void __identifier("?destroy@?$Rva005E4EA0Deleting@$0A@@@QAEPAXI@Z")() throw(...);
extern "C" void __identifier("?update@Rva005FE480Owner@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeRefresh@Gen_005fe880@@QAEXPAVBfmeFlagTarget@@@Z")() throw(...);
extern "C" void __identifier("?create@HostY005E6160@@QAEPAVGenY005E6160@@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E30D0@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("?Rva005E30B0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva005E30C0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E30E0@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("??_GGen_dtor_005e4ed0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?slot01@Rva005FC450LifeEventFamily@@UAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005FC540@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?create@HostY005E6290@@QAEPAVGenY005E6290@@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E3170@@WCA@AEXXZ")() throw(...);
extern "C" void __identifier("?Rva005E3140Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva005E3150Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E3160@@WCA@AEXXZ")() throw(...);
extern "C" void __identifier("??_GGen_dtor_005e4f00@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?slot1@Rva005FCF70TerrainCollisionFamily@@UAEXXZ")() throw(...);
extern "C" void __identifier("?DoXfer@TerrainCollisionModule@FXParticleSystem@@UAEXAAVXfer@@@Z")() throw(...);
extern "C" void __identifier("?create@HostY005E4C10@@QAEPAVGenY005E4C10@@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E3200@@WCA@AEXXZ")() throw(...);
extern "C" void __identifier("?Rva005E31D0NoOp@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva005E31E0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E31F0@@WCA@AEXXZ")() throw(...);
extern "C" void __identifier("??_GGen_dtor_005e4f30@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E3260Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005FB150@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?bfmePlotBounds1283@BfmeA1283@@QAEXUBfmeVec1283@@@Z")() throw(...);
extern "C" void __identifier("?get@Rva005E3270Bool@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?rva005FB530@LightningEmissionModule@FXParticleSystem@@UAE?AVCoord3D@@MMHH@Z")() throw(...);
extern "C" void __identifier("?getVelocity@LightningEmissionModule@FXParticleSystem@@UAE?AVCoord3D@@PBV3@MM@Z")() throw(...);
extern "C" void __identifier("?handle@Rva005E3290@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("?LoadPostProcess@EmissionVolumeInfo@FXParticleSystem@@UAEXXZ")() throw(...);
extern "C" void __identifier("?GetSnapshotName@EmissionVolumeInfo@FXParticleSystem@@UAEPBDXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E3280@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("??_GGen_dtor_005e5240@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E3420Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005FA3C0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?Rva005FA450Draw@PointEmissionVolumeModule@FXParticleSystem@@UAEXMMM@Z")() throw(...);
extern "C" void __identifier("?get@Rva005E3350Bool@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?t4Zero005FA4C0@@YGXPAUT4Triple3@@HHHH@Z")() throw(...);
extern "C" void __identifier("?Rva005FA400Velocity@PointEmissionVolumeModule@FXParticleSystem@@QAE?AUCoord3D@2@IMI@Z")() throw(...);
extern "C" void __identifier("?handle@Rva005E5230@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E3440@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("??_GGen_dtor_005e52d0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E3540Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005F9890@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?get@Rva005E3550Bool@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?getPosition@LineEmissionVolumeModule@FXParticleSystem@@UAE?AVCoord3D@@MMMM@Z")() throw(...);
extern "C" void __identifier("?getVelocity@LineEmissionVolumeModule@FXParticleSystem@@UAE?AVCoord3D@@PBV3@MM@Z")() throw(...);
extern "C" void __identifier("?handle@Rva005E52C0@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E3570@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("??_GGen_dtor_005e5360@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E3660Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005F8670@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?Rva005F8770Draw@Rva005F8770BoxCallbackView@@UAEXMMM@Z")() throw(...);
extern "C" void __identifier("?Rva005F8890Sample@Rva005F8890BoxEmissionVolumeModule@FXParticleSystem@@UAE?AURva005F8890Coord3D@2@IIII@Z")() throw(...);
extern "C" void __identifier("?Rva005F86C0Velocity@Rva005F86C0BoxCallbackView@@UAE?AVRva005F86C0Coord3D@@PBV2@MI@Z")() throw(...);
extern "C" void __identifier("?handle@Rva005E5350@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E3680@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("??_GGen_dtor_005e53f0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E3760Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005FA8D0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?bfmeDraw1257@BfmeA1257@@QAEXUBfmeVec1257@@@Z")() throw(...);
extern "C" void __identifier("?getPosition@SphereEmissionVolumeModule@FXParticleSystem@@UAE?AVCoord3D@@MMMM@Z")() throw(...);
extern "C" void __identifier("?getVelocity@SphereEmissionVolumeModule@FXParticleSystem@@UAE?AVCoord3D@@PBV3@MM@Z")() throw(...);
extern "C" void __identifier("?handle@Rva005E53E0@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E3780@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("??_GGen_dtor_005e5480@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E3880Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005F9380@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?bfmeDraw1253@BfmeA1253@@QAEXUBfmeVec1253@@@Z")() throw(...);
extern "C" void __identifier("?getPosition@CylinderEmissionVolumeModule@FXParticleSystem@@QAE?AUCoord3D@2@MMMM@Z")() throw(...);
extern "C" void __identifier("?Rva005F93F0CylinderCallback@Rva005F93F0CylinderCallbackView@FXParticleSystem@@UAE?AURva005F93F0Coord3D@2@PBURva005F93F0Input@2@MI@Z")() throw(...);
extern "C" void __identifier("?handle@Rva005E5470@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E38A0@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("??_GRva005E6AD0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?create@Host005ED750@@QAEPAVGen005ED7D0@@XZ")() throw(...);
extern "C" void __identifier("?getInstance@?$ConcreteModuleClass@UPointEmissionVolumeModuleTag@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E6A80@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("??_GRva005E6BD0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?create@Host005ED900@@QAEPAVGen005ED980@@XZ")() throw(...);
extern "C" void __identifier("?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$04$E?LINE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?LINE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVLineEmissionVolumeModule@2@VLineEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E6B80@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("??_GRva005E6CD0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?create@Host005EDA90@@QAEPAVGen005EDB10@@XZ")() throw(...);
extern "C" void __identifier("?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$04$E?BOX_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?BOX_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVBoxEmissionVolumeModule@2@VBoxEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E6C80@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("??_GRva005E6DD0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?create@Host005EDC00@@QAEPAVGen005EDC80@@XZ")() throw(...);
extern "C" void __identifier("?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$04$E?SPHERE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVSphereEmissionVolumeModule@2@VSphereEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E6D80@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("??_GRva005E6ED0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?create@Host005EDD60@@QAEPAVGen005EDDE0@@XZ")() throw(...);
extern "C" void __identifier("?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$04$E?CYLINDER_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?CYLINDER_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVCylinderEmissionVolumeModule@2@VCylinderEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E6E80@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("??_GGen_dtor_005e9250@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?dup_005e7310@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeRefresh@Gen_005ee5a0@@QAEXPAVBfmeFlagTarget@@@Z")() throw(...);
extern "C" void __identifier("?create@HostY005E7360@@QAEPAVGenY005E7360@@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E7350@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("?Rva005E7320Empty@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva005E7330Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E7340@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("??_GGen_dtor_005e9280@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E75D0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeRefresh@Gen_005ff8d0@@QAEXPAVBfmeFlagTarget@@@Z")() throw(...);
extern "C" void __identifier("?create@HostY005E7620@@QAEPAVGenY005E7620@@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E7610@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("?Rva005E75E0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva005E75F0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E7600@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("??_GGen_dtor_005e92b0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E78F0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeRefresh@Gen_00600710@@QAEXPAVBfmeFlagTarget@@@Z")() throw(...);
extern "C" void __identifier("?create@HostY005E7940@@QAEPAVGenY005E7940@@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E7930@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("?Rva005E7900Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva005E7910Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E7920@@WBM@AEXXZ")() throw(...);
BFME_DELETING_BODY( Rva005DEC80Deleting, "?bfmeGoCUC@@YIXPAUBfmeThingCUC@@@Z" )
extern "C" void __identifier("?destroy@?$Rva005DEC80Deleting@$0A@@@QAEPAXI@Z")() throw(...);
BFME_DELETING_BODY( Rva005DECB0Deleting, "?bfmeGoCUE@@YIXPAUBfmeThingCUE@@@Z" )
extern "C" void __identifier("?destroy@?$Rva005DECB0Deleting@$0A@@@QAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_G?$DefaultParticleModule@$03@FXParticleSystem@@UAEPAXI@Z")() throw(...);

// A table slot is a plain jump to the body the retail table holds.  The body is
// reached through the base whose table the slot belongs to, so "this" keeps the
// offset the caller passed; tableSelf() does that without a cast's null check.
#define BFME_TABLE_SLOT( METHOD, BASE, SYMBOL )                               \
	virtual void METHOD()                                                     \
	{                                                                         \
		struct Body {};                                                       \
		union { void (*symbol)(); void (Body::*member)(); } call;             \
		call.symbol = (void (*)())&__identifier( SYMBOL );                    \
		(reinterpret_cast<Body *>(BASE::tableSelf())->*call.member)();         \
	}

#define T1Derived_005E24B0_SLOTS \
	BFME_TABLE_SLOT( a0, T1P0_005F3750, "??_GGen_dtor_005e4af0@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, T1P0_005F3750, "?Rva005E24F0Noop@@YAXXZ" ) \
	virtual void a2() = 0; \
	BFME_TABLE_SLOT( a3, T1P0_005F3750, "?invoke@Rva005F30F0Caller@@QAEXPAVRva005F30F0Target@@@Z" ) \
	BFME_TABLE_SLOT( a4, T1P0_005F3750, "?method@Rva005F31A0@@QAEHAAVRenderInfoClass@@PBVAABoxClass@@PAH@Z" ) \
	BFME_TABLE_SLOT( a5, T1P0_005F3750, "?bfmeGoEIBb@BfmeThingEIB@@QAEPAVBfmeOtherEIB@@PAV2@@Z" ) \
	BFME_TABLE_SLOT( a6, T1P0_005F3750, "?get@Rva005F30D0@@QAEHXZ" ) \
	BFME_TABLE_SLOT( c0, T1P2_005F3750, "?handle@Rva005E2520@@WBI@AEXXZ" ) \
	BFME_TABLE_SLOT( c1, T1P2_005F3750, "?b_005f3050@@YAXXZ" ) \
	BFME_TABLE_SLOT( c2, T1P2_005F3750, "?m@Gen_005e2500@@QAEIXZ" ) \
	BFME_TABLE_SLOT( c3, T1P2_005F3750, "?handle@Rva005E2510@@WBI@AEXXZ" )

#define T1Derived_005E2530_SLOTS \
	BFME_TABLE_SLOT( a0, T1P0_005F84E0, "??_GGen_dtor_005e4b20@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, T1P0_005F84E0, "?Rva005E2570Noop@@YAXXZ" ) \
	virtual void a2() = 0; \
	BFME_TABLE_SLOT( a3, T1P0_005F84E0, "?invoke@Rva005F7F50Caller@@QAEXPAVRva005F7F50Target@@@Z" ) \
	BFME_TABLE_SLOT( a4, T1P0_005F84E0, "?render@Rva005F8010@@QAEHAAVRenderInfoClass@@PBUBounds005F8010@@PAH@Z" ) \
	BFME_TABLE_SLOT( a5, T1P0_005F84E0, "?bfmeGoEIBe@BfmeThingEIB@@QAEPAVBfmeOtherEIB@@PAV2@@Z" ) \
	BFME_TABLE_SLOT( a6, T1P0_005F84E0, "?get@Rva005F7F30@@QAEHXZ" ) \
	BFME_TABLE_SLOT( c0, T1P2_005F84E0, "?handle@Rva005E25A0@@WBI@AEXXZ" ) \
	BFME_TABLE_SLOT( c1, T1P2_005F84E0, "?Rva005F7ED0@@YAXXZ" ) \
	BFME_TABLE_SLOT( c2, T1P2_005F84E0, "?name@Rva005E2580Named@@QBEPBDXZ" ) \
	BFME_TABLE_SLOT( c3, T1P2_005F84E0, "?handle@Rva005E2590@@WBI@AEXXZ" )

#define T1Derived_005E25B0_SLOTS \
	BFME_TABLE_SLOT( a0, T1P0_005F6530, "??_GGen_dtor_005e4b50@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, T1P0_005F6530, "?Rva005E25F0Noop@@YAXXZ" ) \
	virtual void a2() = 0; \
	BFME_TABLE_SLOT( a3, T1P0_005F6530, "?invoke@Rva005F54B0Caller@@QAEXPAVRva005F54B0Target@@@Z" ) \
	BFME_TABLE_SLOT( a4, T1P0_005F6530, "?Rva005F5570Draw@QuadDrawModule@FXParticleSystem@@UAEHAAVRenderInfoClass@@ABVAABoxClass@@PAH@Z" ) \
	BFME_TABLE_SLOT( a5, T1P0_005F6530, "?bfmeGoEIBd@BfmeThingEIB@@QAEPAVBfmeOtherEIB@@PAV2@@Z" ) \
	BFME_TABLE_SLOT( a6, T1P0_005F6530, "?get@Rva005F5490@@QAEHXZ" ) \
	BFME_TABLE_SLOT( c0, T1P2_005F6530, "?handle@Rva005E2610@@WBI@AEXXZ" ) \
	BFME_TABLE_SLOT( c1, T1P2_005F6530, "?Rva005F5430@@YAXXZ" ) \
	BFME_TABLE_SLOT( c2, T1P2_005F6530, "?m@Gen_005e2600@@QAEIXZ" ) \
	BFME_TABLE_SLOT( c3, T1P2_005F6530, "?handle@Rva005E2620@@WBI@AEXXZ" )

#define T1Derived_005E2630_SLOTS \
	BFME_TABLE_SLOT( a0, T1P0_005F2D20, "??_GGen_dtor_005e4b80@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, T1P0_005F2D20, "?Rva005E2670Noop@@YAXXZ" ) \
	virtual void a2() = 0; \
	BFME_TABLE_SLOT( a3, T1P0_005F2D20, "?invoke@Rva005F0CC0Caller@@QAEXPAVRva005F0CC0Target@@@Z" ) \
	BFME_TABLE_SLOT( a4, T1P0_005F2D20, "?render@Rva005F1370Owner@@UAEHIABVAABoxClass@@PAH@Z" ) \
	BFME_TABLE_SLOT( a5, T1P0_005F2D20, "?bfmeGoEIBa@BfmeThingEIB@@QAEPAVBfmeOtherEIB@@PAV2@@Z" ) \
	BFME_TABLE_SLOT( a6, T1P0_005F2D20, "?get@Rva005F0CA0@@QAEHXZ" ) \
	BFME_TABLE_SLOT( c0, T1P2_005F2D20, "?handle@Rva005E26A0@@WBI@AEXXZ" ) \
	BFME_TABLE_SLOT( c1, T1P2_005F2D20, "?b_005f0910@@YAXXZ" ) \
	BFME_TABLE_SLOT( c2, T1P2_005F2D20, "?name@Rva005E2680Named@@QBEPBDXZ" ) \
	BFME_TABLE_SLOT( c3, T1P2_005F2D20, "?handle@Rva005E2690@@WBI@AEXXZ" )

#define T1Derived_005E26B0_SLOTS \
	BFME_TABLE_SLOT( a0, T1P0_005F7820, "??_GGen_dtor_005e4bb0@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, T1P0_005F7820, "?Rva005E26F0Ret@@YAXXZ" ) \
	virtual void a2() = 0; \
	BFME_TABLE_SLOT( a3, T1P0_005F7820, "?bfmeSeed@Gen_005F67A0@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( a4, T1P0_005F7820, "?slot4@Rva005F6ED0@@QAEHAAVRenderInfoClass@@ABVAABoxClass@@PAH@Z" ) \
	BFME_TABLE_SLOT( a5, T1P0_005F7820, "?selectModelNameAt005F6B60@Rva005F6B60Owner@@QAE?AVAsciiString@@XZ" ) \
	BFME_TABLE_SLOT( a6, T1P0_005F7820, "?get@Rva005E2700@@QBEHXZ" ) \
	BFME_TABLE_SLOT( c0, T1P2_005F7820, "?handle@Rva005E2730@@WBI@AEXXZ" ) \
	BFME_TABLE_SLOT( c1, T1P2_005F7820, "?d_005F67E0@@YAXXZ" ) \
	BFME_TABLE_SLOT( c2, T1P2_005F7820, "?m@Gen_005e2710@@QAEIXZ" ) \
	BFME_TABLE_SLOT( c3, T1P2_005F7820, "?handle@Rva005E2720@@WBI@AEXXZ" )

#define T1Derived_005E2740_SLOTS \
	BFME_TABLE_SLOT( a0, T1P0_005F4E90, "??_GGen_dtor_005e4be0@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, T1P0_005F4E90, "?Rva005E2780Noop@@YAXXZ" ) \
	virtual void a2() = 0; \
	BFME_TABLE_SLOT( a3, T1P0_005F4E90, "?bfmeSeed@Gen_005F4300@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( a4, T1P0_005F4E90, "?draw@LightningDraw005F43B0@@QAEHPAX0PAH@Z" ) \
	BFME_TABLE_SLOT( a5, T1P0_005F4E90, "?bfmeGoEIBc@BfmeThingEIB@@QAEPAVBfmeOtherEIB@@PAV2@@Z" ) \
	BFME_TABLE_SLOT( a6, T1P0_005F4E90, "?get@Rva005F42E0@@QAEHXZ" ) \
	BFME_TABLE_SLOT( c0, T1P2_005F4E90, "?handle@Rva005E27B0@@WBI@AEXXZ" ) \
	BFME_TABLE_SLOT( c1, T1P2_005F4E90, "?Rva005F4160Empty@@YAXXZ" ) \
	BFME_TABLE_SLOT( c2, T1P2_005F4E90, "?m@Gen_005e2790@@QAEIXZ" ) \
	BFME_TABLE_SLOT( c3, T1P2_005F4E90, "?handle@Rva005E27A0@@WBI@AEXXZ" )

#define T1Derived_005E3B10_SLOTS \
	BFME_TABLE_SLOT( a0, T1P0_005E3A20, "??_GHemisphericalEmissionVelocityModule@FXParticleSystem@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, T1P0_005E3A20, "?Rva005E3AB0@@YAXXZ" ) \
	virtual void a2() = 0; \
	BFME_TABLE_SLOT( a3, T1P0_005E3A20, "?bfmeSeed@Gen_005FA6D0@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( a4, T1P0_005E3A20, "?Rva005F9810Velocity@HemisphericalEmissionVelocityModule@FXParticleSystem@@UAE?AUCoord3D@2@II@Z" ) \
	BFME_TABLE_SLOT( c0, T1P2_005E3A20, "?handle@Rva005E3B50@@WBI@AEXXZ" ) \
	BFME_TABLE_SLOT( c1, T1P2_005E3A20, "?LoadPostProcess@EmissionVelocityInfo@FXParticleSystem@@UAEXXZ" ) \
	BFME_TABLE_SLOT( c2, T1P2_005E3A20, "?GetSnapshotName@EmissionVelocityInfo@FXParticleSystem@@UAEPBDXZ" ) \
	BFME_TABLE_SLOT( c3, T1P2_005E3A20, "?handle@Rva005E3AC0@@WBI@AEXXZ" )

#define T1Derived_005E4F60_SLOTS \
	BFME_TABLE_SLOT( a0, T1P0_005E3950, "??_GGen_dtor_005e4fb0@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, T1P0_005E3950, "?Rva005E39C0Noop@@YAXXZ" ) \
	virtual void a2() = 0; \
	BFME_TABLE_SLOT( a3, T1P0_005E3950, "?bfmeSeed@Gen_005F9E40@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( a4, T1P0_005E3950, "?getVelocity@OrthoEmissionVelocityModule@FXParticleSystem@@QAE?AUCoord3D@2@HH@Z" ) \
	BFME_TABLE_SLOT( c0, T1P2_005E3950, "?handle@Rva005E4FA0@@WBI@AEXXZ" ) \
	BFME_TABLE_SLOT( c1, T1P2_005E3950, "?LoadPostProcess@EmissionVelocityInfo@FXParticleSystem@@UAEXXZ" ) \
	BFME_TABLE_SLOT( c2, T1P2_005E3950, "?GetSnapshotName@EmissionVelocityInfo@FXParticleSystem@@UAEPBDXZ" ) \
	BFME_TABLE_SLOT( c3, T1P2_005E3950, "?handle@Rva005E39D0@@WBI@AEXXZ" )

#define T1Derived_005E4FE0_SLOTS \
	BFME_TABLE_SLOT( a0, T1P0_005E3A20, "??_GGen_dtor_005e5030@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, T1P0_005E3A20, "?Rva005E3AB0@@YAXXZ" ) \
	virtual void a2() = 0; \
	BFME_TABLE_SLOT( a3, T1P0_005E3A20, "?bfmeSeed@Gen_005FA6D0@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( a4, T1P0_005E3A20, "?Rva005FA670Velocity@SphericalEmissionVelocityModule@FXParticleSystem@@UAE?AUCoord3D@2@II@Z" ) \
	BFME_TABLE_SLOT( c0, T1P2_005E3A20, "?handle@Rva005E5020@@WBI@AEXXZ" ) \
	BFME_TABLE_SLOT( c1, T1P2_005E3A20, "?LoadPostProcess@EmissionVelocityInfo@FXParticleSystem@@UAEXXZ" ) \
	BFME_TABLE_SLOT( c2, T1P2_005E3A20, "?GetSnapshotName@EmissionVelocityInfo@FXParticleSystem@@UAEPBDXZ" ) \
	BFME_TABLE_SLOT( c3, T1P2_005E3A20, "?handle@Rva005E3AC0@@WBI@AEXXZ" )

#define T1Derived_005E5060_SLOTS \
	BFME_TABLE_SLOT( a0, T1P0_005E3A20, "??_GGen_dtor_005e50b0@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, T1P0_005E3A20, "?Rva005E3AB0@@YAXXZ" ) \
	virtual void a2() = 0; \
	BFME_TABLE_SLOT( a3, T1P0_005E3A20, "?bfmeSeed@Gen_005FA6D0@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( a4, T1P0_005E3A20, "?Rva005F9810Velocity@HemisphericalEmissionVelocityModule@FXParticleSystem@@UAE?AUCoord3D@2@II@Z" ) \
	BFME_TABLE_SLOT( c0, T1P2_005E3A20, "?handle@Rva005E50A0@@WBI@AEXXZ" ) \
	BFME_TABLE_SLOT( c1, T1P2_005E3A20, "?LoadPostProcess@EmissionVelocityInfo@FXParticleSystem@@UAEXXZ" ) \
	BFME_TABLE_SLOT( c2, T1P2_005E3A20, "?GetSnapshotName@EmissionVelocityInfo@FXParticleSystem@@UAEPBDXZ" ) \
	BFME_TABLE_SLOT( c3, T1P2_005E3A20, "?handle@Rva005E3AC0@@WBI@AEXXZ" )

#define T1Derived_005E50E0_SLOTS \
	BFME_TABLE_SLOT( a0, T1P0_005E3B90, "??_GGen_dtor_005e5130@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, T1P0_005E3B90, "?Rva005E3C30Noop@@YAXXZ" ) \
	virtual void a2() = 0; \
	BFME_TABLE_SLOT( a3, T1P0_005E3B90, "?bfmeSeed@Gen_005F8F70@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( a4, T1P0_005E3B90, "?getVelocity@CylindricalEmissionVelocityModule@FXParticleSystem@@QAE?AUCoord3D@2@HH@Z" ) \
	BFME_TABLE_SLOT( c0, T1P2_005E3B90, "?handle@Rva005E5120@@WBI@AEXXZ" ) \
	BFME_TABLE_SLOT( c1, T1P2_005E3B90, "?LoadPostProcess@EmissionVelocityInfo@FXParticleSystem@@UAEXXZ" ) \
	BFME_TABLE_SLOT( c2, T1P2_005E3B90, "?GetSnapshotName@EmissionVelocityInfo@FXParticleSystem@@UAEPBDXZ" ) \
	BFME_TABLE_SLOT( c3, T1P2_005E3B90, "?handle@Rva005E3C40@@WBI@AEXXZ" )

#define T1Derived_005E5160_SLOTS \
	BFME_TABLE_SLOT( a0, T1P0_005E3C90, "??_GGen_dtor_005e51b0@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, T1P0_005E3C90, "?Rva005E3D30Noop@@YAXXZ" ) \
	virtual void a2() = 0; \
	BFME_TABLE_SLOT( a3, T1P0_005E3C90, "?bfmeSeed@Gen_005FA160@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( a4, T1P0_005E3C90, "?bfmeMake1285@BfmeA1285@@QAEPAXPAXHPAVBfmeSink1285@@@Z" ) \
	BFME_TABLE_SLOT( c0, T1P2_005E3C90, "?handle@Rva005E51A0@@WBI@AEXXZ" ) \
	BFME_TABLE_SLOT( c1, T1P2_005E3C90, "?LoadPostProcess@EmissionVelocityInfo@FXParticleSystem@@UAEXXZ" ) \
	BFME_TABLE_SLOT( c2, T1P2_005E3C90, "?GetSnapshotName@EmissionVelocityInfo@FXParticleSystem@@UAEPBDXZ" ) \
	BFME_TABLE_SLOT( c3, T1P2_005E3C90, "?handle@Rva005E3D40@@WBI@AEXXZ" )

#define T1Derived_005E6580_SLOTS \
	BFME_TABLE_SLOT( a0, T1P0_005E3950, "??_GRva005E6610@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, T1P0_005E3950, "?Rva005E39C0Noop@@YAXXZ" ) \
	BFME_TABLE_SLOT( a2, T1P0_005E3950, "?create@HostX005ED230@@QAEPAVGenX005ED230@@XZ" ) \
	BFME_TABLE_SLOT( a3, T1P0_005E3950, "?bfmeSeed@Gen_005F9E40@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( a4, T1P0_005E3950, "?getVelocity@OrthoEmissionVelocityModule@FXParticleSystem@@QAE?AUCoord3D@2@HH@Z" ) \
	BFME_TABLE_SLOT( b0, T1P1_005E3950, "?getInstance@?$ConcreteModuleClass@UOrthoEmissionVelocityModuleTag@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ" ) \
	BFME_TABLE_SLOT( c0, T1P2_005E3950, "?handle@Rva005E65C0@@WBI@AEXXZ" ) \
	BFME_TABLE_SLOT( c1, T1P2_005E3950, "?LoadPostProcess@EmissionVelocityInfo@FXParticleSystem@@UAEXXZ" ) \
	BFME_TABLE_SLOT( c2, T1P2_005E3950, "?GetSnapshotName@EmissionVelocityInfo@FXParticleSystem@@UAEPBDXZ" ) \
	BFME_TABLE_SLOT( c3, T1P2_005E3950, "?handle@Rva005E39D0@@WBI@AEXXZ" )

#define T1Derived_005E6670_SLOTS \
	BFME_TABLE_SLOT( a0, T1P0_005E3A20, "??_GRva005E6700@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, T1P0_005E3A20, "?Rva005E3AB0@@YAXXZ" ) \
	BFME_TABLE_SLOT( a2, T1P0_005E3A20, "?create@HostX005ED360@@QAEPAVGenX005ED360@@XZ" ) \
	BFME_TABLE_SLOT( a3, T1P0_005E3A20, "?bfmeSeed@Gen_005FA6D0@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( a4, T1P0_005E3A20, "?Rva005FA670Velocity@SphericalEmissionVelocityModule@FXParticleSystem@@UAE?AUCoord3D@2@II@Z" ) \
	BFME_TABLE_SLOT( b0, T1P1_005E3A20, "?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$03$E?SPHERICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVSphericalEmissionVelocityModule@2@VSphericalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ" ) \
	BFME_TABLE_SLOT( c0, T1P2_005E3A20, "?handle@Rva005E66B0@@WBI@AEXXZ" ) \
	BFME_TABLE_SLOT( c1, T1P2_005E3A20, "?LoadPostProcess@EmissionVelocityInfo@FXParticleSystem@@UAEXXZ" ) \
	BFME_TABLE_SLOT( c2, T1P2_005E3A20, "?GetSnapshotName@EmissionVelocityInfo@FXParticleSystem@@UAEPBDXZ" ) \
	BFME_TABLE_SLOT( c3, T1P2_005E3A20, "?handle@Rva005E3AC0@@WBI@AEXXZ" )

#define T1Derived_005E6760_SLOTS \
	BFME_TABLE_SLOT( a0, T1P0_005E3A20, "??_GRva005E67F0@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, T1P0_005E3A20, "?Rva005E3AB0@@YAXXZ" ) \
	BFME_TABLE_SLOT( a2, T1P0_005E3A20, "?create@Host005ED460@@QAEPAVGen005ED4E0@@XZ" ) \
	BFME_TABLE_SLOT( a3, T1P0_005E3A20, "?bfmeSeed@Gen_005FA6D0@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( a4, T1P0_005E3A20, "?Rva005F9810Velocity@HemisphericalEmissionVelocityModule@FXParticleSystem@@UAE?AUCoord3D@2@II@Z" ) \
	BFME_TABLE_SLOT( b0, T1P1_005E3A20, "?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$03$E?HEMISPHERICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?HEMISPHERICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVHemisphericalEmissionVelocityModule@2@VHemisphericalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ" ) \
	BFME_TABLE_SLOT( c0, T1P2_005E3A20, "?handle@Rva005E67A0@@WBI@AEXXZ" ) \
	BFME_TABLE_SLOT( c1, T1P2_005E3A20, "?LoadPostProcess@EmissionVelocityInfo@FXParticleSystem@@UAEXXZ" ) \
	BFME_TABLE_SLOT( c2, T1P2_005E3A20, "?GetSnapshotName@EmissionVelocityInfo@FXParticleSystem@@UAEPBDXZ" ) \
	BFME_TABLE_SLOT( c3, T1P2_005E3A20, "?handle@Rva005E3AC0@@WBI@AEXXZ" )

#define T1Derived_005E6850_SLOTS \
	BFME_TABLE_SLOT( a0, T1P0_005E3B90, "??_GRva005E68E0@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, T1P0_005E3B90, "?Rva005E3C30Noop@@YAXXZ" ) \
	BFME_TABLE_SLOT( a2, T1P0_005E3B90, "?create@HostX005ED510@@QAEPAVGenX005ED510@@XZ" ) \
	BFME_TABLE_SLOT( a3, T1P0_005E3B90, "?bfmeSeed@Gen_005F8F70@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( a4, T1P0_005E3B90, "?getVelocity@CylindricalEmissionVelocityModule@FXParticleSystem@@QAE?AUCoord3D@2@HH@Z" ) \
	BFME_TABLE_SLOT( b0, T1P1_005E3B90, "?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$03$E?CYLINDRICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?CYLINDRICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVCylindricalEmissionVelocityModule@2@VCylindricalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ" ) \
	BFME_TABLE_SLOT( c0, T1P2_005E3B90, "?handle@Rva005E6890@@WBI@AEXXZ" ) \
	BFME_TABLE_SLOT( c1, T1P2_005E3B90, "?LoadPostProcess@EmissionVelocityInfo@FXParticleSystem@@UAEXXZ" ) \
	BFME_TABLE_SLOT( c2, T1P2_005E3B90, "?GetSnapshotName@EmissionVelocityInfo@FXParticleSystem@@UAEPBDXZ" ) \
	BFME_TABLE_SLOT( c3, T1P2_005E3B90, "?handle@Rva005E3C40@@WBI@AEXXZ" )

#define T1Derived_005E6940_SLOTS \
	BFME_TABLE_SLOT( a0, T1P0_005E3C90, "??_GRva005E69D0@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, T1P0_005E3C90, "?Rva005E3D30Noop@@YAXXZ" ) \
	BFME_TABLE_SLOT( a2, T1P0_005E3C90, "?create@HostX005ED630@@QAEPAVGenX005ED630@@XZ" ) \
	BFME_TABLE_SLOT( a3, T1P0_005E3C90, "?bfmeSeed@Gen_005FA160@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( a4, T1P0_005E3C90, "?bfmeMake1285@BfmeA1285@@QAEPAXPAXHPAVBfmeSink1285@@@Z" ) \
	BFME_TABLE_SLOT( b0, T1P1_005E3C90, "?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$03$E?OUTWARD_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?OUTWARD_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVOutwardEmissionVelocityModule@2@VOutwardEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ" ) \
	BFME_TABLE_SLOT( c0, T1P2_005E3C90, "?handle@Rva005E6980@@WBI@AEXXZ" ) \
	BFME_TABLE_SLOT( c1, T1P2_005E3C90, "?LoadPostProcess@EmissionVelocityInfo@FXParticleSystem@@UAEXXZ" ) \
	BFME_TABLE_SLOT( c2, T1P2_005E3C90, "?GetSnapshotName@EmissionVelocityInfo@FXParticleSystem@@UAEPBDXZ" ) \
	BFME_TABLE_SLOT( c3, T1P2_005E3C90, "?handle@Rva005E3D40@@WBI@AEXXZ" )

#define T1Derived_005E2EF0_SLOTS \
	BFME_TABLE_SLOT( a0, T1P0_005EFD60, "??_GGen_dtor_005e4de0@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, T1P0_005EFD60, "?Rva005E2F50NoOp@@YAXXZ" ) \
	virtual void a2() = 0; \
	BFME_TABLE_SLOT( a3, T1P0_005EFD60, "?bfmeRefresh@Gen_005ef8b0@@QAEXPAVBfmeFlagTarget@@@Z" ) \
	BFME_TABLE_SLOT( a4, T1P0_005EFD60, "?invoke@Rva005E2F40@@QAEXXZ" ) \
	BFME_TABLE_SLOT( b0, T1P1_005EFD60, "?create@HostY005E5D90@@QAEPAVGenY005E5D90@@XZ" ) \
	BFME_TABLE_SLOT( d0, T1P3_005EFD60, "?handle@Rva005E2F90@@WBM@AEXXZ" ) \
	BFME_TABLE_SLOT( d1, T1P3_005EFD60, "?Rva005E2F60NoOp@@YAXXZ" ) \
	BFME_TABLE_SLOT( d2, T1P3_005EFD60, "?name@Rva005E2F70Named@@QBEPBDXZ" ) \
	BFME_TABLE_SLOT( d3, T1P3_005EFD60, "?handle@Rva005E2F80@@WBM@AEXXZ" )

#define T1Derived_005E2FA0_SLOTS \
	BFME_TABLE_SLOT( a0, T1P0_005FDE80, "??_GGen_dtor_005e4e10@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, T1P0_005FDE80, "?d_005E2FF0@@YAXXZ" ) \
	virtual void a2() = 0; \
	BFME_TABLE_SLOT( a3, T1P0_005FDE80, "?bfmeSeed@Gen_005FDAC0@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( a4, T1P0_005FDE80, "?get@Rva005E3000FloatField@@QBEMXZ" ) \
	BFME_TABLE_SLOT( a5, T1P0_005FDE80, "?get@Rva005E3010Offset20@@QBEPAXXZ" ) \
	BFME_TABLE_SLOT( b0, T1P1_005FDE80, "?create@HostY005E6030@@QAEPAVGenY005E6030@@XZ" ) \
	BFME_TABLE_SLOT( d0, T1P3_005FDE80, "?handle@Rva005E3050@@WBM@AEXXZ" ) \
	BFME_TABLE_SLOT( d1, T1P3_005FDE80, "?Rva005E3020Noop@@YAXXZ" ) \
	BFME_TABLE_SLOT( d2, T1P3_005FDE80, "?m@Gen_005e3030@@QAEIXZ" ) \
	BFME_TABLE_SLOT( d3, T1P3_005FDE80, "?handle@Rva005E3040@@WBM@AEXXZ" )

#define T1Derived_005E3060_SLOTS \
	BFME_TABLE_SLOT( a0, T1P0_005FEAD0, "?destroy@?$Rva005E4EA0Deleting@$0A@@@QAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, T1P0_005FEAD0, "?update@Rva005FE480Owner@@QAEXXZ" ) \
	virtual void a2() = 0; \
	BFME_TABLE_SLOT( a3, T1P0_005FEAD0, "?bfmeRefresh@Gen_005fe880@@QAEXPAVBfmeFlagTarget@@@Z" ) \
	BFME_TABLE_SLOT( b0, T1P1_005FEAD0, "?create@HostY005E6160@@QAEPAVGenY005E6160@@XZ" ) \
	BFME_TABLE_SLOT( d0, T1P3_005FEAD0, "?handle@Rva005E30D0@@WBM@AEXXZ" ) \
	BFME_TABLE_SLOT( d1, T1P3_005FEAD0, "?Rva005E30B0Noop@@YAXXZ" ) \
	BFME_TABLE_SLOT( d2, T1P3_005FEAD0, "?name@Rva005E30C0Named@@QBEPBDXZ" ) \
	BFME_TABLE_SLOT( d3, T1P3_005FEAD0, "?handle@Rva005E30E0@@WBM@AEXXZ" )

#define T1Derived_005E30F0_SLOTS \
	BFME_TABLE_SLOT( a0, T1P0_005FC920, "??_GGen_dtor_005e4ed0@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, T1P0_005FC920, "?slot01@Rva005FC450LifeEventFamily@@UAEXXZ" ) \
	virtual void a2() = 0; \
	BFME_TABLE_SLOT( a3, T1P0_005FC920, "?bfmeSeed@Gen_005FC540@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( b0, T1P1_005FC920, "?create@HostY005E6290@@QAEPAVGenY005E6290@@XZ" ) \
	BFME_TABLE_SLOT( d0, T1P3_005FC920, "?handle@Rva005E3170@@WCA@AEXXZ" ) \
	BFME_TABLE_SLOT( d1, T1P3_005FC920, "?Rva005E3140Noop@@YAXXZ" ) \
	BFME_TABLE_SLOT( d2, T1P3_005FC920, "?name@Rva005E3150Named@@QBEPBDXZ" ) \
	BFME_TABLE_SLOT( d3, T1P3_005FC920, "?handle@Rva005E3160@@WCA@AEXXZ" )

#define T1Derived_005E3180_SLOTS \
	BFME_TABLE_SLOT( a0, T1P0_005FD550, "??_GGen_dtor_005e4f00@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, T1P0_005FD550, "?slot1@Rva005FCF70TerrainCollisionFamily@@UAEXXZ" ) \
	virtual void a2() = 0; \
	BFME_TABLE_SLOT( a3, T1P0_005FD550, "?DoXfer@TerrainCollisionModule@FXParticleSystem@@UAEXAAVXfer@@@Z" ) \
	BFME_TABLE_SLOT( b0, T1P1_005FD550, "?create@HostY005E4C10@@QAEPAVGenY005E4C10@@XZ" ) \
	BFME_TABLE_SLOT( d0, T1P3_005FD550, "?handle@Rva005E3200@@WCA@AEXXZ" ) \
	BFME_TABLE_SLOT( d1, T1P3_005FD550, "?Rva005E31D0NoOp@@YAXXZ" ) \
	BFME_TABLE_SLOT( d2, T1P3_005FD550, "?name@Rva005E31E0Named@@QBEPBDXZ" ) \
	BFME_TABLE_SLOT( d3, T1P3_005FD550, "?handle@Rva005E31F0@@WCA@AEXXZ" )

#define T1Derived_005E3210_SLOTS \
	BFME_TABLE_SLOT( a0, T1P0_005FBBE0, "??_GGen_dtor_005e4f30@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, T1P0_005FBBE0, "?Rva005E3260Noop@@YAXXZ" ) \
	virtual void a2() = 0; \
	BFME_TABLE_SLOT( a3, T1P0_005FBBE0, "?bfmeSeed@Gen_005FB150@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( a4, T1P0_005FBBE0, "?bfmePlotBounds1283@BfmeA1283@@QAEXUBfmeVec1283@@@Z" ) \
	BFME_TABLE_SLOT( a5, T1P0_005FBBE0, "?get@Rva005E3270Bool@@QBE_NXZ" ) \
	BFME_TABLE_SLOT( a6, T1P0_005FBBE0, "?rva005FB530@LightningEmissionModule@FXParticleSystem@@UAE?AVCoord3D@@MMHH@Z" ) \
	BFME_TABLE_SLOT( c0, T1P2_005FBBE0, "?getVelocity@LightningEmissionModule@FXParticleSystem@@UAE?AVCoord3D@@PBV3@MM@Z" ) \
	BFME_TABLE_SLOT( d0, T1P3_005FBBE0, "?handle@Rva005E3290@@WBM@AEXXZ" ) \
	BFME_TABLE_SLOT( d1, T1P3_005FBBE0, "?LoadPostProcess@EmissionVolumeInfo@FXParticleSystem@@UAEXXZ" ) \
	BFME_TABLE_SLOT( d2, T1P3_005FBBE0, "?GetSnapshotName@EmissionVolumeInfo@FXParticleSystem@@UAEPBDXZ" ) \
	BFME_TABLE_SLOT( d3, T1P3_005FBBE0, "?handle@Rva005E3280@@WBM@AEXXZ" )

#define T1Derived_005E51E0_SLOTS \
	BFME_TABLE_SLOT( a0, T1P0_005E3390, "??_GGen_dtor_005e5240@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, T1P0_005E3390, "?Rva005E3420Noop@@YAXXZ" ) \
	virtual void a2() = 0; \
	BFME_TABLE_SLOT( a3, T1P0_005E3390, "?bfmeSeed@Gen_005FA3C0@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( a4, T1P0_005E3390, "?Rva005FA450Draw@PointEmissionVolumeModule@FXParticleSystem@@UAEXMMM@Z" ) \
	BFME_TABLE_SLOT( a5, T1P0_005E3390, "?get@Rva005E3350Bool@@QBE_NXZ" ) \
	BFME_TABLE_SLOT( a6, T1P0_005E3390, "?t4Zero005FA4C0@@YGXPAUT4Triple3@@HHHH@Z" ) \
	BFME_TABLE_SLOT( c0, T1P2_005E3390, "?Rva005FA400Velocity@PointEmissionVolumeModule@FXParticleSystem@@QAE?AUCoord3D@2@IMI@Z" ) \
	BFME_TABLE_SLOT( d0, T1P3_005E3390, "?handle@Rva005E5230@@WBM@AEXXZ" ) \
	BFME_TABLE_SLOT( d1, T1P3_005E3390, "?LoadPostProcess@EmissionVolumeInfo@FXParticleSystem@@UAEXXZ" ) \
	BFME_TABLE_SLOT( d2, T1P3_005E3390, "?GetSnapshotName@EmissionVolumeInfo@FXParticleSystem@@UAEPBDXZ" ) \
	BFME_TABLE_SLOT( d3, T1P3_005E3390, "?handle@Rva005E3440@@WBM@AEXXZ" )

#define T1Derived_005E5270_SLOTS \
	BFME_TABLE_SLOT( a0, T1P0_005E3480, "??_GGen_dtor_005e52d0@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, T1P0_005E3480, "?Rva005E3540Noop@@YAXXZ" ) \
	virtual void a2() = 0; \
	BFME_TABLE_SLOT( a3, T1P0_005E3480, "?bfmeSeed@Gen_005F9890@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( a4, T1P0_005E3480, "?bfmePlotBounds1283@BfmeA1283@@QAEXUBfmeVec1283@@@Z" ) \
	BFME_TABLE_SLOT( a5, T1P0_005E3480, "?get@Rva005E3550Bool@@QBE_NXZ" ) \
	BFME_TABLE_SLOT( a6, T1P0_005E3480, "?getPosition@LineEmissionVolumeModule@FXParticleSystem@@UAE?AVCoord3D@@MMMM@Z" ) \
	BFME_TABLE_SLOT( c0, T1P2_005E3480, "?getVelocity@LineEmissionVolumeModule@FXParticleSystem@@UAE?AVCoord3D@@PBV3@MM@Z" ) \
	BFME_TABLE_SLOT( d0, T1P3_005E3480, "?handle@Rva005E52C0@@WBM@AEXXZ" ) \
	BFME_TABLE_SLOT( d1, T1P3_005E3480, "?LoadPostProcess@EmissionVolumeInfo@FXParticleSystem@@UAEXXZ" ) \
	BFME_TABLE_SLOT( d2, T1P3_005E3480, "?GetSnapshotName@EmissionVolumeInfo@FXParticleSystem@@UAEPBDXZ" ) \
	BFME_TABLE_SLOT( d3, T1P3_005E3480, "?handle@Rva005E3570@@WBM@AEXXZ" )

#define T1Derived_005E5300_SLOTS \
	BFME_TABLE_SLOT( a0, T1P0_005E35B0, "??_GGen_dtor_005e5360@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, T1P0_005E35B0, "?Rva005E3660Noop@@YAXXZ" ) \
	virtual void a2() = 0; \
	BFME_TABLE_SLOT( a3, T1P0_005E35B0, "?bfmeSeed@Gen_005F8670@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( a4, T1P0_005E35B0, "?Rva005F8770Draw@Rva005F8770BoxCallbackView@@UAEXMMM@Z" ) \
	BFME_TABLE_SLOT( a5, T1P0_005E35B0, "?get@Rva005E3350Bool@@QBE_NXZ" ) \
	BFME_TABLE_SLOT( a6, T1P0_005E35B0, "?Rva005F8890Sample@Rva005F8890BoxEmissionVolumeModule@FXParticleSystem@@UAE?AURva005F8890Coord3D@2@IIII@Z" ) \
	BFME_TABLE_SLOT( c0, T1P2_005E35B0, "?Rva005F86C0Velocity@Rva005F86C0BoxCallbackView@@UAE?AVRva005F86C0Coord3D@@PBV2@MI@Z" ) \
	BFME_TABLE_SLOT( d0, T1P3_005E35B0, "?handle@Rva005E5350@@WBM@AEXXZ" ) \
	BFME_TABLE_SLOT( d1, T1P3_005E35B0, "?LoadPostProcess@EmissionVolumeInfo@FXParticleSystem@@UAEXXZ" ) \
	BFME_TABLE_SLOT( d2, T1P3_005E35B0, "?GetSnapshotName@EmissionVolumeInfo@FXParticleSystem@@UAEPBDXZ" ) \
	BFME_TABLE_SLOT( d3, T1P3_005E35B0, "?handle@Rva005E3680@@WBM@AEXXZ" )

#define T1Derived_005E5390_SLOTS \
	BFME_TABLE_SLOT( a0, T1P0_005E36C0, "??_GGen_dtor_005e53f0@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, T1P0_005E36C0, "?Rva005E3760Noop@@YAXXZ" ) \
	virtual void a2() = 0; \
	BFME_TABLE_SLOT( a3, T1P0_005E36C0, "?bfmeSeed@Gen_005FA8D0@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( a4, T1P0_005E36C0, "?bfmeDraw1257@BfmeA1257@@QAEXUBfmeVec1257@@@Z" ) \
	BFME_TABLE_SLOT( a5, T1P0_005E36C0, "?get@Rva005E3350Bool@@QBE_NXZ" ) \
	BFME_TABLE_SLOT( a6, T1P0_005E36C0, "?getPosition@SphereEmissionVolumeModule@FXParticleSystem@@UAE?AVCoord3D@@MMMM@Z" ) \
	BFME_TABLE_SLOT( c0, T1P2_005E36C0, "?getVelocity@SphereEmissionVolumeModule@FXParticleSystem@@UAE?AVCoord3D@@PBV3@MM@Z" ) \
	BFME_TABLE_SLOT( d0, T1P3_005E36C0, "?handle@Rva005E53E0@@WBM@AEXXZ" ) \
	BFME_TABLE_SLOT( d1, T1P3_005E36C0, "?LoadPostProcess@EmissionVolumeInfo@FXParticleSystem@@UAEXXZ" ) \
	BFME_TABLE_SLOT( d2, T1P3_005E36C0, "?GetSnapshotName@EmissionVolumeInfo@FXParticleSystem@@UAEPBDXZ" ) \
	BFME_TABLE_SLOT( d3, T1P3_005E36C0, "?handle@Rva005E3780@@WBM@AEXXZ" )

#define T1Derived_005E5420_SLOTS \
	BFME_TABLE_SLOT( a0, T1P0_005E37C0, "??_GGen_dtor_005e5480@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, T1P0_005E37C0, "?Rva005E3880Noop@@YAXXZ" ) \
	virtual void a2() = 0; \
	BFME_TABLE_SLOT( a3, T1P0_005E37C0, "?bfmeSeed@Gen_005F9380@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( a4, T1P0_005E37C0, "?bfmeDraw1253@BfmeA1253@@QAEXUBfmeVec1253@@@Z" ) \
	BFME_TABLE_SLOT( a5, T1P0_005E37C0, "?get@Rva005E3350Bool@@QBE_NXZ" ) \
	BFME_TABLE_SLOT( a6, T1P0_005E37C0, "?getPosition@CylinderEmissionVolumeModule@FXParticleSystem@@QAE?AUCoord3D@2@MMMM@Z" ) \
	BFME_TABLE_SLOT( c0, T1P2_005E37C0, "?Rva005F93F0CylinderCallback@Rva005F93F0CylinderCallbackView@FXParticleSystem@@UAE?AURva005F93F0Coord3D@2@PBURva005F93F0Input@2@MI@Z" ) \
	BFME_TABLE_SLOT( d0, T1P3_005E37C0, "?handle@Rva005E5470@@WBM@AEXXZ" ) \
	BFME_TABLE_SLOT( d1, T1P3_005E37C0, "?LoadPostProcess@EmissionVolumeInfo@FXParticleSystem@@UAEXXZ" ) \
	BFME_TABLE_SLOT( d2, T1P3_005E37C0, "?GetSnapshotName@EmissionVolumeInfo@FXParticleSystem@@UAEPBDXZ" ) \
	BFME_TABLE_SLOT( d3, T1P3_005E37C0, "?handle@Rva005E38A0@@WBM@AEXXZ" )

#define T1Derived_005E6A30_SLOTS \
	BFME_TABLE_SLOT( a0, T1P0_005E3390, "??_GRva005E6AD0@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, T1P0_005E3390, "?Rva005E3420Noop@@YAXXZ" ) \
	BFME_TABLE_SLOT( a2, T1P0_005E3390, "?create@Host005ED750@@QAEPAVGen005ED7D0@@XZ" ) \
	BFME_TABLE_SLOT( a3, T1P0_005E3390, "?bfmeSeed@Gen_005FA3C0@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( a4, T1P0_005E3390, "?Rva005FA450Draw@PointEmissionVolumeModule@FXParticleSystem@@UAEXMMM@Z" ) \
	BFME_TABLE_SLOT( a5, T1P0_005E3390, "?get@Rva005E3350Bool@@QBE_NXZ" ) \
	BFME_TABLE_SLOT( a6, T1P0_005E3390, "?t4Zero005FA4C0@@YGXPAUT4Triple3@@HHHH@Z" ) \
	BFME_TABLE_SLOT( b0, T1P1_005E3390, "?getInstance@?$ConcreteModuleClass@UPointEmissionVolumeModuleTag@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ" ) \
	BFME_TABLE_SLOT( c0, T1P2_005E3390, "?Rva005FA400Velocity@PointEmissionVolumeModule@FXParticleSystem@@QAE?AUCoord3D@2@IMI@Z" ) \
	BFME_TABLE_SLOT( d0, T1P3_005E3390, "?handle@Rva005E6A80@@WBM@AEXXZ" ) \
	BFME_TABLE_SLOT( d1, T1P3_005E3390, "?LoadPostProcess@EmissionVolumeInfo@FXParticleSystem@@UAEXXZ" ) \
	BFME_TABLE_SLOT( d2, T1P3_005E3390, "?GetSnapshotName@EmissionVolumeInfo@FXParticleSystem@@UAEPBDXZ" ) \
	BFME_TABLE_SLOT( d3, T1P3_005E3390, "?handle@Rva005E3440@@WBM@AEXXZ" )

#define T1Derived_005E6B30_SLOTS \
	BFME_TABLE_SLOT( a0, T1P0_005E3480, "??_GRva005E6BD0@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, T1P0_005E3480, "?Rva005E3540Noop@@YAXXZ" ) \
	BFME_TABLE_SLOT( a2, T1P0_005E3480, "?create@Host005ED900@@QAEPAVGen005ED980@@XZ" ) \
	BFME_TABLE_SLOT( a3, T1P0_005E3480, "?bfmeSeed@Gen_005F9890@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( a4, T1P0_005E3480, "?bfmePlotBounds1283@BfmeA1283@@QAEXUBfmeVec1283@@@Z" ) \
	BFME_TABLE_SLOT( a5, T1P0_005E3480, "?get@Rva005E3550Bool@@QBE_NXZ" ) \
	BFME_TABLE_SLOT( a6, T1P0_005E3480, "?getPosition@LineEmissionVolumeModule@FXParticleSystem@@UAE?AVCoord3D@@MMMM@Z" ) \
	BFME_TABLE_SLOT( b0, T1P1_005E3480, "?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$04$E?LINE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?LINE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVLineEmissionVolumeModule@2@VLineEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ" ) \
	BFME_TABLE_SLOT( c0, T1P2_005E3480, "?getVelocity@LineEmissionVolumeModule@FXParticleSystem@@UAE?AVCoord3D@@PBV3@MM@Z" ) \
	BFME_TABLE_SLOT( d0, T1P3_005E3480, "?handle@Rva005E6B80@@WBM@AEXXZ" ) \
	BFME_TABLE_SLOT( d1, T1P3_005E3480, "?LoadPostProcess@EmissionVolumeInfo@FXParticleSystem@@UAEXXZ" ) \
	BFME_TABLE_SLOT( d2, T1P3_005E3480, "?GetSnapshotName@EmissionVolumeInfo@FXParticleSystem@@UAEPBDXZ" ) \
	BFME_TABLE_SLOT( d3, T1P3_005E3480, "?handle@Rva005E3570@@WBM@AEXXZ" )

#define T1Derived_005E6C30_SLOTS \
	BFME_TABLE_SLOT( a0, T1P0_005E35B0, "??_GRva005E6CD0@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, T1P0_005E35B0, "?Rva005E3660Noop@@YAXXZ" ) \
	BFME_TABLE_SLOT( a2, T1P0_005E35B0, "?create@Host005EDA90@@QAEPAVGen005EDB10@@XZ" ) \
	BFME_TABLE_SLOT( a3, T1P0_005E35B0, "?bfmeSeed@Gen_005F8670@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( a4, T1P0_005E35B0, "?Rva005F8770Draw@Rva005F8770BoxCallbackView@@UAEXMMM@Z" ) \
	BFME_TABLE_SLOT( a5, T1P0_005E35B0, "?get@Rva005E3350Bool@@QBE_NXZ" ) \
	BFME_TABLE_SLOT( a6, T1P0_005E35B0, "?Rva005F8890Sample@Rva005F8890BoxEmissionVolumeModule@FXParticleSystem@@UAE?AURva005F8890Coord3D@2@IIII@Z" ) \
	BFME_TABLE_SLOT( b0, T1P1_005E35B0, "?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$04$E?BOX_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?BOX_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVBoxEmissionVolumeModule@2@VBoxEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ" ) \
	BFME_TABLE_SLOT( c0, T1P2_005E35B0, "?Rva005F86C0Velocity@Rva005F86C0BoxCallbackView@@UAE?AVRva005F86C0Coord3D@@PBV2@MI@Z" ) \
	BFME_TABLE_SLOT( d0, T1P3_005E35B0, "?handle@Rva005E6C80@@WBM@AEXXZ" ) \
	BFME_TABLE_SLOT( d1, T1P3_005E35B0, "?LoadPostProcess@EmissionVolumeInfo@FXParticleSystem@@UAEXXZ" ) \
	BFME_TABLE_SLOT( d2, T1P3_005E35B0, "?GetSnapshotName@EmissionVolumeInfo@FXParticleSystem@@UAEPBDXZ" ) \
	BFME_TABLE_SLOT( d3, T1P3_005E35B0, "?handle@Rva005E3680@@WBM@AEXXZ" )

#define T1Derived_005E6D30_SLOTS \
	BFME_TABLE_SLOT( a0, T1P0_005E36C0, "??_GRva005E6DD0@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, T1P0_005E36C0, "?Rva005E3760Noop@@YAXXZ" ) \
	BFME_TABLE_SLOT( a2, T1P0_005E36C0, "?create@Host005EDC00@@QAEPAVGen005EDC80@@XZ" ) \
	BFME_TABLE_SLOT( a3, T1P0_005E36C0, "?bfmeSeed@Gen_005FA8D0@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( a4, T1P0_005E36C0, "?bfmeDraw1257@BfmeA1257@@QAEXUBfmeVec1257@@@Z" ) \
	BFME_TABLE_SLOT( a5, T1P0_005E36C0, "?get@Rva005E3350Bool@@QBE_NXZ" ) \
	BFME_TABLE_SLOT( a6, T1P0_005E36C0, "?getPosition@SphereEmissionVolumeModule@FXParticleSystem@@UAE?AVCoord3D@@MMMM@Z" ) \
	BFME_TABLE_SLOT( b0, T1P1_005E36C0, "?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$04$E?SPHERE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVSphereEmissionVolumeModule@2@VSphereEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ" ) \
	BFME_TABLE_SLOT( c0, T1P2_005E36C0, "?getVelocity@SphereEmissionVolumeModule@FXParticleSystem@@UAE?AVCoord3D@@PBV3@MM@Z" ) \
	BFME_TABLE_SLOT( d0, T1P3_005E36C0, "?handle@Rva005E6D80@@WBM@AEXXZ" ) \
	BFME_TABLE_SLOT( d1, T1P3_005E36C0, "?LoadPostProcess@EmissionVolumeInfo@FXParticleSystem@@UAEXXZ" ) \
	BFME_TABLE_SLOT( d2, T1P3_005E36C0, "?GetSnapshotName@EmissionVolumeInfo@FXParticleSystem@@UAEPBDXZ" ) \
	BFME_TABLE_SLOT( d3, T1P3_005E36C0, "?handle@Rva005E3780@@WBM@AEXXZ" )

#define T1Derived_005E6E30_SLOTS \
	BFME_TABLE_SLOT( a0, T1P0_005E37C0, "??_GRva005E6ED0@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, T1P0_005E37C0, "?Rva005E3880Noop@@YAXXZ" ) \
	BFME_TABLE_SLOT( a2, T1P0_005E37C0, "?create@Host005EDD60@@QAEPAVGen005EDDE0@@XZ" ) \
	BFME_TABLE_SLOT( a3, T1P0_005E37C0, "?bfmeSeed@Gen_005F9380@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( a4, T1P0_005E37C0, "?bfmeDraw1253@BfmeA1253@@QAEXUBfmeVec1253@@@Z" ) \
	BFME_TABLE_SLOT( a5, T1P0_005E37C0, "?get@Rva005E3350Bool@@QBE_NXZ" ) \
	BFME_TABLE_SLOT( a6, T1P0_005E37C0, "?getPosition@CylinderEmissionVolumeModule@FXParticleSystem@@QAE?AUCoord3D@2@MMMM@Z" ) \
	BFME_TABLE_SLOT( b0, T1P1_005E37C0, "?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$04$E?CYLINDER_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?CYLINDER_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVCylinderEmissionVolumeModule@2@VCylinderEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ" ) \
	BFME_TABLE_SLOT( c0, T1P2_005E37C0, "?Rva005F93F0CylinderCallback@Rva005F93F0CylinderCallbackView@FXParticleSystem@@UAE?AURva005F93F0Coord3D@2@PBURva005F93F0Input@2@MI@Z" ) \
	BFME_TABLE_SLOT( d0, T1P3_005E37C0, "?handle@Rva005E6E80@@WBM@AEXXZ" ) \
	BFME_TABLE_SLOT( d1, T1P3_005E37C0, "?LoadPostProcess@EmissionVolumeInfo@FXParticleSystem@@UAEXXZ" ) \
	BFME_TABLE_SLOT( d2, T1P3_005E37C0, "?GetSnapshotName@EmissionVolumeInfo@FXParticleSystem@@UAEPBDXZ" ) \
	BFME_TABLE_SLOT( d3, T1P3_005E37C0, "?handle@Rva005E38A0@@WBM@AEXXZ" )

#define T1Derived_005E72C0_SLOTS \
	BFME_TABLE_SLOT( a0, T1P0_005EEBC0, "??_GGen_dtor_005e9250@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, T1P0_005EEBC0, "?dup_005e7310@@YAXXZ" ) \
	virtual void a2() = 0; \
	BFME_TABLE_SLOT( a3, T1P0_005EEBC0, "?bfmeRefresh@Gen_005ee5a0@@QAEXPAVBfmeFlagTarget@@@Z" ) \
	BFME_TABLE_SLOT( b0, T1P1_005EEBC0, "?create@HostY005E7360@@QAEPAVGenY005E7360@@XZ" ) \
	BFME_TABLE_SLOT( d0, T1P3_005EEBC0, "?handle@Rva005E7350@@WBM@AEXXZ" ) \
	BFME_TABLE_SLOT( d1, T1P3_005EEBC0, "?Rva005E7320Empty@@YAXXZ" ) \
	BFME_TABLE_SLOT( d2, T1P3_005EEBC0, "?name@Rva005E7330Named@@QBEPBDXZ" ) \
	BFME_TABLE_SLOT( d3, T1P3_005EEBC0, "?handle@Rva005E7340@@WBM@AEXXZ" )

#define T1Derived_005E7580_SLOTS \
	BFME_TABLE_SLOT( a0, T1P0_005FFDB0, "??_GGen_dtor_005e9280@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, T1P0_005FFDB0, "?Rva005E75D0Noop@@YAXXZ" ) \
	virtual void a2() = 0; \
	BFME_TABLE_SLOT( a3, T1P0_005FFDB0, "?bfmeRefresh@Gen_005ff8d0@@QAEXPAVBfmeFlagTarget@@@Z" ) \
	BFME_TABLE_SLOT( b0, T1P1_005FFDB0, "?create@HostY005E7620@@QAEPAVGenY005E7620@@XZ" ) \
	BFME_TABLE_SLOT( d0, T1P3_005FFDB0, "?handle@Rva005E7610@@WBM@AEXXZ" ) \
	BFME_TABLE_SLOT( d1, T1P3_005FFDB0, "?Rva005E75E0Noop@@YAXXZ" ) \
	BFME_TABLE_SLOT( d2, T1P3_005FFDB0, "?name@Rva005E75F0Named@@QBEPBDXZ" ) \
	BFME_TABLE_SLOT( d3, T1P3_005FFDB0, "?handle@Rva005E7600@@WBM@AEXXZ" )

#define T1Derived_005E78A0_SLOTS \
	BFME_TABLE_SLOT( a0, T1P0_00600BE0, "??_GGen_dtor_005e92b0@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( a1, T1P0_00600BE0, "?Rva005E78F0Noop@@YAXXZ" ) \
	virtual void a2() = 0; \
	BFME_TABLE_SLOT( a3, T1P0_00600BE0, "?bfmeRefresh@Gen_00600710@@QAEXPAVBfmeFlagTarget@@@Z" ) \
	BFME_TABLE_SLOT( b0, T1P1_00600BE0, "?create@HostY005E7940@@QAEPAVGenY005E7940@@XZ" ) \
	BFME_TABLE_SLOT( d0, T1P3_00600BE0, "?handle@Rva005E7930@@WBM@AEXXZ" ) \
	BFME_TABLE_SLOT( d1, T1P3_00600BE0, "?Rva005E7900Noop@@YAXXZ" ) \
	BFME_TABLE_SLOT( d2, T1P3_00600BE0, "?name@Rva005E7910Named@@QBEPBDXZ" ) \
	BFME_TABLE_SLOT( d3, T1P3_00600BE0, "?handle@Rva005E7920@@WBM@AEXXZ" )

#define T1Derived_005DEC00_SLOTS \
	BFME_TABLE_SLOT( a0, T1A1_005DD290, "?destroy@?$Rva005DEC80Deleting@$0A@@@QAEPAXI@Z" ) \
	virtual void a1() = 0; \
	virtual void a2() = 0; \
	virtual void a3() = 0;

#define T1Derived_005DEC40_SLOTS \
	BFME_TABLE_SLOT( a0, T1A1_005DD290, "?destroy@?$Rva005DECB0Deleting@$0A@@@QAEPAXI@Z" ) \
	virtual void a1() = 0; \
	virtual void a2() = 0; \
	virtual void a3() = 0;

#define T1Derived_005E38E0_SLOTS \
	BFME_TABLE_SLOT( a0, T1A1_005DD290, "??_G?$DefaultParticleModule@$03@FXParticleSystem@@UAEPAXI@Z" ) \
	virtual void a1() = 0; \
	virtual void a2() = 0; \
	virtual void a3() = 0; \
	virtual void a4() = 0;

#define T1_BASE_3( BASE )                                                     \
	class T1P0_##BASE { public: __forceinline void *tableSelf() { return this; } virtual void a0() = 0; int m_pad[ 4 ]; };         \
	class T1P1_##BASE { public: __forceinline void *tableSelf() { return this; } virtual void b0() = 0; };                         \
	class T1P2_##BASE { public: __forceinline void *tableSelf() { return this; } virtual void c0() = 0; virtual void c1() = 0; virtual void c2() = 0; virtual void c3() = 0; };                         \
	class T1Base_##BASE                                                       \
		: public T1P0_##BASE, public T1P1_##BASE, public T1P2_##BASE          \
	{                                                                         \
	public:                                                                   \
		T1Base_##BASE( void *a, void *b );                                    \
	};

// ---------------------------------------------------------------- four vptrs

#define T1_BASE_4( BASE )                                                     \
	class T1P0_##BASE { public: __forceinline void *tableSelf() { return this; } virtual void a0() = 0; int m_pad[ 4 ]; };         \
	class T1P1_##BASE { public: __forceinline void *tableSelf() { return this; } virtual void b0() = 0; };                         \
	class T1P2_##BASE { public: __forceinline void *tableSelf() { return this; } virtual void c0() = 0; virtual void c1() = 0; virtual void c2() = 0; virtual void c3() = 0; };                         \
	class T1P3_##BASE { public: __forceinline void *tableSelf() { return this; } virtual void d0() = 0; virtual void d1() = 0; virtual void d2() = 0; virtual void d3() = 0; };                         \
	class T1Base_##BASE                                                       \
		: public T1P0_##BASE, public T1P1_##BASE,                             \
		  public T1P2_##BASE, public T1P3_##BASE                              \
	{                                                                         \
	public:                                                                   \
		T1Base_##BASE( void *a, void *b );                                    \
	};

// four vptrs, third subobject one dword wider, so the fourth lands at 0x20

#define T1_BASE_4W( BASE )                                                    \
	class T1P0_##BASE { public: __forceinline void *tableSelf() { return this; } virtual void a0() = 0; int m_pad[ 4 ]; };         \
	class T1P1_##BASE { public: __forceinline void *tableSelf() { return this; } virtual void b0() = 0; };                         \
	class T1P2_##BASE { public: __forceinline void *tableSelf() { return this; } virtual void c0() = 0; virtual void c1() = 0; virtual void c2() = 0; virtual void c3() = 0; int m_extra; };            \
	class T1P3_##BASE { public: __forceinline void *tableSelf() { return this; } virtual void d0() = 0; virtual void d1() = 0; virtual void d2() = 0; virtual void d3() = 0; };                         \
	class T1Base_##BASE                                                       \
		: public T1P0_##BASE, public T1P1_##BASE,                             \
		  public T1P2_##BASE, public T1P3_##BASE                              \
	{                                                                         \
	public:                                                                   \
		T1Base_##BASE( void *a, void *b );                                    \
	};

#define T1_FORWARDING_CTOR( ROW, BASE )                                       \
	class T1Derived_##ROW : public T1Base_##BASE                              \
	{                                                                         \
	public:                                                                   \
		T1Derived_##ROW( void *a, void *b );                                  \
		T1Derived_##ROW##_SLOTS                                               \
	};                                                                        \
	T1Derived_##ROW::T1Derived_##ROW( void *a, void *b )                      \
		: T1Base_##BASE( a, b )                                               \
	{                                                                         \
	}

T1_BASE_3( 005E3950 )
T1_BASE_3( 005E3A20 )
T1_BASE_3( 005E3B90 )
T1_BASE_3( 005E3C90 )
T1_BASE_3( 005F2D20 )
T1_BASE_3( 005F3750 )
T1_BASE_3( 005F4E90 )
T1_BASE_3( 005F6530 )
T1_BASE_3( 005F7820 )
T1_BASE_3( 005F84E0 )

T1_FORWARDING_CTOR( 005E24B0, 005F3750 )
T1_FORWARDING_CTOR( 005E2530, 005F84E0 )
T1_FORWARDING_CTOR( 005E25B0, 005F6530 )
T1_FORWARDING_CTOR( 005E2630, 005F2D20 )
T1_FORWARDING_CTOR( 005E26B0, 005F7820 )
T1_FORWARDING_CTOR( 005E2740, 005F4E90 )
T1_FORWARDING_CTOR( 005E3B10, 005E3A20 )
T1_FORWARDING_CTOR( 005E4F60, 005E3950 )
T1_FORWARDING_CTOR( 005E4FE0, 005E3A20 )
T1_FORWARDING_CTOR( 005E5060, 005E3A20 )
T1_FORWARDING_CTOR( 005E50E0, 005E3B90 )
T1_FORWARDING_CTOR( 005E5160, 005E3C90 )
T1_FORWARDING_CTOR( 005E6580, 005E3950 )
T1_FORWARDING_CTOR( 005E6670, 005E3A20 )
T1_FORWARDING_CTOR( 005E6760, 005E3A20 )
T1_FORWARDING_CTOR( 005E6850, 005E3B90 )
T1_FORWARDING_CTOR( 005E6940, 005E3C90 )

T1_BASE_4( 005E3390 )
T1_BASE_4( 005E3480 )
T1_BASE_4( 005E35B0 )
T1_BASE_4( 005E36C0 )
T1_BASE_4( 005E37C0 )
T1_BASE_4( 005EEBC0 )
T1_BASE_4( 005EFD60 )
T1_BASE_4( 005FBBE0 )
T1_BASE_4( 005FDE80 )
T1_BASE_4( 005FEAD0 )
T1_BASE_4( 005FFDB0 )
// 0x00600BE0 is a constructor of class Rva005ECFA0 (stamps its dir32 vftables;
// identity_evidence/00600be0-rva005ecfa0-two-arg-ctor.md); only the four-vptr
// view is modelled here.
class T1P0_00600BE0 { public: __forceinline void *tableSelf() { return this; } virtual void a0() = 0; int m_pad[ 4 ]; };
class T1P1_00600BE0 { public: __forceinline void *tableSelf() { return this; } virtual void b0() = 0; };
class T1P2_00600BE0 { public: __forceinline void *tableSelf() { return this; } virtual void c0() = 0; virtual void c1() = 0; virtual void c2() = 0; virtual void c3() = 0; };
class T1P3_00600BE0 { public: __forceinline void *tableSelf() { return this; } virtual void d0() = 0; virtual void d1() = 0; virtual void d2() = 0; virtual void d3() = 0; };
class Rva005ECFA0
	: public T1P0_00600BE0, public T1P1_00600BE0,
	  public T1P2_00600BE0, public T1P3_00600BE0
{
public:
	Rva005ECFA0( void *a, void *b );
};
#define T1Base_00600BE0 Rva005ECFA0

T1_BASE_4W( 005FC920 )
T1_BASE_4W( 005FD550 )

T1_FORWARDING_CTOR( 005E2EF0, 005EFD60 )
T1_FORWARDING_CTOR( 005E2FA0, 005FDE80 )
T1_FORWARDING_CTOR( 005E3060, 005FEAD0 )
T1_FORWARDING_CTOR( 005E30F0, 005FC920 )
T1_FORWARDING_CTOR( 005E3180, 005FD550 )
T1_FORWARDING_CTOR( 005E3210, 005FBBE0 )
T1_FORWARDING_CTOR( 005E51E0, 005E3390 )
T1_FORWARDING_CTOR( 005E5270, 005E3480 )
T1_FORWARDING_CTOR( 005E5300, 005E35B0 )
T1_FORWARDING_CTOR( 005E5390, 005E36C0 )
T1_FORWARDING_CTOR( 005E5420, 005E37C0 )
T1_FORWARDING_CTOR( 005E6A30, 005E3390 )
T1_FORWARDING_CTOR( 005E6B30, 005E3480 )
T1_FORWARDING_CTOR( 005E6C30, 005E35B0 )
T1_FORWARDING_CTOR( 005E6D30, 005E36C0 )
T1_FORWARDING_CTOR( 005E6E30, 005E37C0 )
T1_FORWARDING_CTOR( 005E72C0, 005EEBC0 )
T1_FORWARDING_CTOR( 005E7580, 005FFDB0 )
T1_FORWARDING_CTOR( 005E78A0, 00600BE0 )

// ------------------------------------------ two bases, the second's own vptr

// The 0x005DD290 base constructor, spelled as its matched defining name
// (targets/game/reverse/functions.csv: ??0BfmeHolderCU@@QAE@PAPAVBfmeListCU@@PAX@Z,
// 109 bytes, vtable 0x00D1126C).  Declaration only: retail's `call` proves it is
// defined in another translation unit.
class BfmeListCU;

class BfmeHolderCU
{
public:
	BfmeHolderCU( BfmeListCU **list, void *b );
	__forceinline void *tableSelf() { return this; }
	virtual void a0() = 0;
	int m_pad[ 4 ];
};

#define T1_SECOND_BASE( VT )                                                  \
	class T1A2_##VT { public: __forceinline void *tableSelf() { return this; } virtual void c0() = 0; };

// The three rows below stamp a primary vftable that dir32_addresses.csv owns as
// `??_7T1Derived_<row>@@6BT1A1_005DD290@@@`, spelled after the 0x005DD290
// constructor's ADDRESS -- the spelling T4BaseForwardingCtors3.cpp and
// V3CopyCtorForwarders.cpp already use for the same base class.  An empty level
// with an inline forwarding constructor adds no member and no byte: the `call`
// still resolves to the matched ??0BfmeHolderCU@@QAE@PAPAVBfmeListCU@@PAX@Z,
// and the only thing that changes is which class name the base subobject's
// vftable is emitted under.
class T1A1_005DD290 : public BfmeHolderCU
{
public:
	T1A1_005DD290( BfmeListCU **list, void *b ) : BfmeHolderCU( list, b ) {}
};

#define T1_FORWARDING_CTOR_2( ROW, VT )                                       \
	class T1Derived_##ROW : public T1A1_005DD290, public T1A2_##VT             \
	{                                                                         \
	public:                                                                   \
		T1Derived_##ROW( void *a, void *b );                                  \
		T1Derived_##ROW##_SLOTS                                               \
	};                                                                        \
	T1Derived_##ROW::T1Derived_##ROW( void *a, void *b )                      \
		: T1A1_005DD290( reinterpret_cast<BfmeListCU **>( a ), b )           \
	{                                                                         \
	}

// retired debt: ??_7T1Derived_005DEC00@@6BBfmeHolderCU@@@ -> ??_7T1Derived_005DEC00@@6BT1A1_005DD290@@@
// retired debt: ??_7T1Derived_005DEC40@@6BBfmeHolderCU@@@ -> ??_7T1Derived_005DEC40@@6BT1A1_005DD290@@@
// retired debt: ??_7T1Derived_005E38E0@@6BBfmeHolderCU@@@ -> ??_7T1Derived_005E38E0@@6BT1A1_005DD290@@@

T1_SECOND_BASE( 0110F9AC )
T1_SECOND_BASE( 0110F9CC )

T1_FORWARDING_CTOR_2( 005DEC00, 0110F9AC )
T1_FORWARDING_CTOR_2( 005DEC40, 0110F9CC )
T1_FORWARDING_CTOR_2( 005E38E0, 0110F9CC )

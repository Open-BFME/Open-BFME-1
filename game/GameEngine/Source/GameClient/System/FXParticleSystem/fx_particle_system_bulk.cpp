// cl: /EHsc /Igame/GameEngine/Source/Common/System /Igame/GameEngine/Include/Common /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWLib
// readable body of ?freeZones@ZoneBlock@@IAEXXZ: game/GameEngine/Source/GameLogic/AI/AIPathfind.cpp
#include "fx_particle_system.h"
#include "fx_particle_system_category.h"

extern template FXParticleSystem::CategoryModuleClass<0> *
    FXParticleSystem::CategoryModuleClassBase<0>::s_defaultModule;
extern template FXParticleSystem::CategoryModuleClass<1> *
    FXParticleSystem::CategoryModuleClassBase<1>::s_defaultModule;
extern template FXParticleSystem::CategoryModuleClass<2> *
    FXParticleSystem::CategoryModuleClassBase<2>::s_defaultModule;
extern template FXParticleSystem::CategoryModuleClass<3> *
    FXParticleSystem::CategoryModuleClassBase<3>::s_defaultModule;
extern template FXParticleSystem::CategoryModuleClass<4> *
    FXParticleSystem::CategoryModuleClassBase<4>::s_defaultModule;
extern template FXParticleSystem::CategoryModuleClass<5> *
    FXParticleSystem::CategoryModuleClassBase<5>::s_defaultModule;
extern template FXParticleSystem::CategoryModuleClass<6> *
    FXParticleSystem::CategoryModuleClassBase<6>::s_defaultModule;
extern template FXParticleSystem::CategoryModuleClass<7> *
    FXParticleSystem::CategoryModuleClassBase<7>::s_defaultModule;
#include <memory.h>
#include <memory>

// Category 5's destructor (retail 0x005BFB80) is owned by
// CategoryModuleTemplate04DestructorThunk.cpp.
template<> FXParticleSystem::CategoryModuleTemplate<5>::~CategoryModuleTemplate();

// The category accessor TU owns these nine four-byte registry heads.
extern template FXParticleSystem::CategoryModuleClass<0> *
    FXParticleSystem::CategoryModuleClass<0>::s_firstList;
extern template FXParticleSystem::CategoryModuleClass<1> *
    FXParticleSystem::CategoryModuleClass<1>::s_firstList;
extern template FXParticleSystem::CategoryModuleClass<2> *
    FXParticleSystem::CategoryModuleClass<2>::s_firstList;
extern template FXParticleSystem::CategoryModuleClass<3> *
    FXParticleSystem::CategoryModuleClass<3>::s_firstList;
extern template FXParticleSystem::CategoryModuleClass<4> *
    FXParticleSystem::CategoryModuleClass<4>::s_firstList;
extern template FXParticleSystem::CategoryModuleClass<5> *
    FXParticleSystem::CategoryModuleClass<5>::s_firstList;
extern template FXParticleSystem::CategoryModuleClass<6> *
    FXParticleSystem::CategoryModuleClass<6>::s_firstList;
extern template FXParticleSystem::CategoryModuleClass<7> *
    FXParticleSystem::CategoryModuleClass<7>::s_firstList;
extern template FXParticleSystem::CategoryModuleClass<8> *
    FXParticleSystem::CategoryModuleClass<8>::s_firstList;

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern "C" int __cdecl atexit(void (__cdecl *function)());

// Retail vtable heads use recorded C names where available.
// The remaining heads retain address-derived array declarations.
// Address-derived names whose address dir32_addresses.csv already records: bind each
// to the recorded symbol so the linked build resolves one object, not two.
#pragma comment(linker, "/alternatename:?g_vtbl_01110DF4@@3PAPAXA=_DefaultModuleTemplate6Concrete_vtbl8")
#pragma comment(linker, "/alternatename:?g_vtbl_01110E08@@3PAPAXA=_DefaultModuleTemplate6Concrete_vtbl4")
#pragma comment(linker, "/alternatename:?g_vtbl_01110E0C@@3PAPAXA=_DefaultModuleTemplate6Concrete_vtbl0")
// ?g_vtbl_01110EA4@@3PAPAXA: reference the recorded retail vtable directly.
// ?g_vtbl_01110EBC@@3PAPAXA now references its recorded retail vtable directly.
#pragma comment(linker, "/alternatename:?g_vtbl_01110FC0@@3PAPAXA=_DefaultModuleTemplate3Concrete_vtbl4")
#pragma comment(linker, "/alternatename:?g_vtbl_01110FC4@@3PAPAXA=_DefaultModuleTemplate3Concrete_vtbl0")
#pragma comment(linker, "/alternatename:?g_vtbl_01110FD8@@3PAPAXA=_DefaultModuleTemplate2Concrete_vtbl8")
#pragma comment(linker, "/alternatename:?g_vtbl_01110FEC@@3PAPAXA=_DefaultModuleTemplate2Concrete_vtbl4")
#pragma comment(linker, "/alternatename:?g_vtbl_01110FF0@@3PAPAXA=_DefaultModuleTemplate2Concrete_vtbl0")
#pragma comment(linker, "/alternatename:?g_vtbl_01111030@@3PAPAXA=_DefaultModuleTemplate7Concrete_vtbl8")
#pragma comment(linker, "/alternatename:?g_vtbl_01111044@@3PAPAXA=_DefaultModuleTemplate7Concrete_vtbl4")
#pragma comment(linker, "/alternatename:?g_vtbl_01111048@@3PAPAXA=_DefaultModuleTemplate7Concrete_vtbl0")
#pragma comment(linker, "/alternatename:?g_vtbl_01111190@@3PAPAXA=_LineEmissionVolumeConcrete_vtbl8")
#pragma comment(linker, "/alternatename:?g_vtbl_011111A4@@3PAPAXA=_LineEmissionVolumeConcrete_vtbl4")
#pragma comment(linker, "/alternatename:?g_vtbl_011111A8@@3PAPAXA=_LineEmissionVolumeConcrete_vtbl0")
#pragma comment(linker, "/alternatename:?g_vtbl_011111BC@@3PAPAXA=_BoxEmissionVolumeConcrete_vtbl8")
#pragma comment(linker, "/alternatename:?g_vtbl_011111D0@@3PAPAXA=_BoxEmissionVolumeConcrete_vtbl4")
#pragma comment(linker, "/alternatename:?g_vtbl_011111D4@@3PAPAXA=_BoxEmissionVolumeConcrete_vtbl0")
#pragma comment(linker, "/alternatename:?g_vtbl_01111214@@3PAPAXA=_CylinderEmissionVolumeConcrete_vtbl8")
#pragma comment(linker, "/alternatename:?g_vtbl_01111228@@3PAPAXA=_CylinderEmissionVolumeConcrete_vtbl4")
#pragma comment(linker, "/alternatename:?g_vtbl_0111122C@@3PAPAXA=_CylinderEmissionVolumeConcrete_vtbl0")
#pragma comment(linker, "/alternatename:?g_vtbl_01111380@@3PAPAXA=_RenderObjectDrawConcrete_vtbl8")
#pragma comment(linker, "/alternatename:?g_vtbl_01111394@@3PAPAXA=_RenderObjectDrawConcrete_vtbl4")
#pragma comment(linker, "/alternatename:?g_vtbl_01111398@@3PAPAXA=_RenderObjectDrawConcrete_vtbl0")
// ?g_vtbl_01111D9C@@3PAPAXA now references its recorded retail vtable directly.
// Gate debt ?g_vtbl_01111DB0@@3PAPAXA: reference the recorded retail vtable directly.
// ?g_vtbl_01111DB4@@3PAPAXA: reference the recorded retail vtable directly.
// Gate debt ?g_vtbl_01111DD8@@3PAPAXA: reference the recorded retail vtable directly.
// ?g_vtbl_01111DEC@@3PAPAXA: reference the recorded retail vtable directly.
// ?g_vtbl_01111DF0@@3PAPAXA: reference the recorded retail vtable directly.
// Gate debt ?g_vtbl_01111E14@@3PAPAXA: reference the recorded retail vtable directly.
// Gate debt ?g_vtbl_01111E28@@3PAPAXA: reference the recorded retail vtable directly.
// Gate debt ?g_vtbl_01111E2C@@3PAPAXA: reference the recorded retail vtable directly.
// ?g_vtbl_01111E50@@3PAPAXA: reference the recorded retail vtable directly.
// ?g_vtbl_01111E64@@3PAPAXA: reference the recorded retail vtable directly.
// ?g_vtbl_01111E68@@3PAPAXA: reference the recorded retail vtable directly.
// ?g_vtbl_01111EC8@@3PAPAXA now references its recorded retail vtable directly.
// Gate debt ?g_vtbl_01111EE0@@3PAPAXA: reference the recorded retail vtable directly.
// Gate debt ?g_vtbl_01111FB0@@3PAPAXA: reference the recorded retail vtable directly.
// ?g_vtbl_01111FC4@@3PAPAXA: reference the recorded retail vtable directly.
// Gate debt ?g_vtbl_01111FC8@@3PAPAXA: reference the recorded retail vtable directly.
// Gate debt ?g_vtbl_01111FCC@@3PAPAXA: reference the recorded retail vtable directly.
// ?g_vtbl_01112034@@3PAPAXA: reference the recorded retail vtable directly.
// Gate debt ?g_vtbl_01112048@@3PAPAXA: reference the recorded retail vtable directly.
// Gate debt ?g_vtbl_011120C8@@3PAPAXA: reference the recorded retail vtable directly.
// ?g_vtbl_01112174@@3PAPAXA: reference the recorded retail vtable directly.
// Gate debt ?g_vtbl_0111218C@@3PAPAXA: reference the recorded retail vtable directly.
// Gate debt ?g_vtbl_011121B8@@3PAPAXA: reference the recorded retail vtable directly.
// ?g_vtbl_011121C0@@3PAPAXA: reference the recorded retail vtable directly.
// ?g_vtbl_01112DE4@@3PAPAXA: reference the recorded retail vtable directly.
// ?g_vtbl_01112DEC@@3PAPAXA: reference the recorded retail vtable directly.
// ?g_vtbl_01112E00@@3PAPAXA: reference the recorded retail vtable directly.
// ?g_vtbl_01112E14@@3PAPAXA: reference the recorded retail vtable directly.
// Gate debt ?g_vtbl_01112E18@@3PAPAXA: reference the recorded retail vtable directly.
// Gate debt ?g_vtbl_01112E1C@@3PAPAXA: reference the recorded retail vtable directly.

// retired debt ?g_vtbl_01073744@@3PAPAXA: use recorded owner ??_7?$BasicTimerClass@VSystemTimerClass@@@@6B@
// (one #define covers all 27 use sites; the emitted reference is the recorded name)
extern "C" void *__identifier("??_7?$BasicTimerClass@VSystemTimerClass@@@@6B@")[];
#define g_vtbl_01073744 __identifier("??_7?$BasicTimerClass@VSystemTimerClass@@@@6B@")
// retired debt ?g_vtbl_01073758@@3PAPAXA: use recorded owner ??_7ModuleTemplate@FXParticleSystem@@6B@
// (one #define covers all 28 use sites; the emitted reference is the recorded name)
extern "C" void *__identifier("??_7ModuleTemplate@FXParticleSystem@@6B@")[];
#define g_vtbl_01073758 __identifier("??_7ModuleTemplate@FXParticleSystem@@6B@")
// retired debt ?g_vtbl_01073760@@3PAPAXA: use recorded owner ??_7?$CategoryModuleInfo@$0A@@FXParticleSystem@@6B@
extern "C" void *__identifier("??_7?$CategoryModuleInfo@$0A@@FXParticleSystem@@6B@")[];
// retired debt ?g_vtbl_0110F978@@3PAPAXA: use recorded owner ??_7BaseY005E7360Secondary@@6B@
extern "C" void *__identifier("??_7BaseY005E7360Secondary@@6B@")[];
// ?g_vtbl_0110F97C@@3PAPAXA: use recorded owner ??_7?$CategoryModuleInfo@$05@FXParticleSystem@@6B@
extern "C" void *__identifier("??_7?$CategoryModuleInfo@$05@FXParticleSystem@@6B@")[];
// ?g_vtbl_0110F980@@3PAPAXA: use recorded owner ??_7EmissionVolumeInfo@FXParticleSystem@@6B@
extern "C" void *__identifier("??_7EmissionVolumeInfo@FXParticleSystem@@6B@")[];
// Gate debt ?g_vtbl_0110F9AC@@3PAPAXA: use the owner recorded at 0x0110F9AC.
extern "C" void *__identifier("??_7?$CategoryModuleInfo@$04@FXParticleSystem@@6B@")[];
// ?g_vtbl_0110F9CC@@3PAPAXA: use recorded owner ??_7?$CategoryModuleInfo@$03@FXParticleSystem@@6B@
extern "C" void *__identifier("??_7?$CategoryModuleInfo@$03@FXParticleSystem@@6B@")[];
extern "C" void *__identifier("??_7?$CategoryModuleClass@$05@FXParticleSystem@@6B@")[];
extern "C" void *__identifier("??_7?$CategoryModuleClass@$04@FXParticleSystem@@6B@")[];
// ?g_vtbl_0110F9E4@@3PAPAXA: use recorded owner ??_7?$CategoryModuleInfo@$02@FXParticleSystem@@6B@
extern "C" void *__identifier("??_7?$CategoryModuleInfo@$02@FXParticleSystem@@6B@")[];
// ?g_vtbl_0110F9E8@@3PAPAXA: use the owner recorded at 0x0110F9E8.
extern "C" void *__identifier("??_7?$CategoryModuleInfo@$01@FXParticleSystem@@6B@")[];
// ?g_vtbl_0110FA14@@3PAPAXA: use recorded owner ??_7?$CategoryModuleInfo@$06@FXParticleSystem@@6B@
extern "C" void *__identifier("??_7?$CategoryModuleInfo@$06@FXParticleSystem@@6B@")[];
// ?g_vtbl_0111098C@@3PAPAXA: use recorded owner ??_7LineEmissionVolumeInfo@FXParticleSystem@@6B@
extern "C" void *__identifier("??_7LineEmissionVolumeInfo@FXParticleSystem@@6B@")[];
// ?g_vtbl_011109CC@@3PAPAXA: use recorded owner ??_7BoxEmissionVolumeInfo@FXParticleSystem@@6B@
extern "C" void *__identifier("??_7BoxEmissionVolumeInfo@FXParticleSystem@@6B@")[];
#define g_vtbl_011109CC __identifier("??_7BoxEmissionVolumeInfo@FXParticleSystem@@6B@")
extern "C" void *__identifier("??_7SphereEmissionVolumeInfo@FXParticleSystem@@6B@")[];
extern "C" void *__identifier("??_7CylinderEmissionVolumeInfo@FXParticleSystem@@6B@")[]; // ?g_vtbl_01110A4C@@3PAPAXA
extern "C" char DefaultModuleTemplate6Concrete_vtbl8;
extern "C" char DefaultModuleTemplate6Concrete_vtbl4;
extern "C" char DefaultModuleTemplate6Concrete_vtbl0;
extern void *g_vtbl_01110E20[4];
void j_00022a6b();
void j_0003d88e();
void j_0004009d();
void j_0001b1a3();
extern "C" void *__identifier("?g_vtbl_01110E20@@3PAPAXA")[4] =
{
    (void *)j_00022a6b, (void *)j_0003d88e, (void *)j_0004009d, (void *)j_0001b1a3
};
extern void *g_vtbl_01110E34[1];
void j_00002dc9();
extern "C" void *__identifier("?g_vtbl_01110E34@@3PAPAXA")[1] =
{
    (void *)j_00002dc9
};
extern void *g_vtbl_01110E38[4];
void j_0000173f();
void j_0004183f();
void j_0001da7a();
void j_00042465();
extern "C" void *__identifier("?g_vtbl_01110E38@@3PAPAXA")[4] =
{
    (void *)j_0000173f, (void *)j_0004183f, (void *)j_0001da7a, (void *)j_00042465
};
extern void *g_vtbl_01110E4C[4];
void j_0002507c();
void j_000205e5();
void j_00024839();
void j_0001b3ab();
extern "C" void *__identifier("?g_vtbl_01110E4C@@3PAPAXA")[4] =
{
    (void *)j_0002507c, (void *)j_000205e5, (void *)j_00024839, (void *)j_0001b3ab
};
extern void *g_vtbl_01110E60[];
extern void *g_vtbl_01110E64[];
extern void *g_Va01110E78[];
extern void *g_vtbl_01110E8C[];
extern void *g_Va01110E90[];
// ?g_vtbl_01110EA4@@3PAPAXA: use the owner recorded at 0x01110EA4.
extern "C" void *__identifier("??_7?$DefaultParticleModuleTemplate@$05@FXParticleSystem@@6B@")[];
// ?g_vtbl_01110EB8@@3PAPAXA: use the owner recorded at 0x01110EB8.
extern "C" void *__identifier("??_7?$DefaultParticleModuleTemplate@$05@FXParticleSystem@@6B?$CategoryModuleInfo@$05@1@@")[];
extern "C" void *__identifier("??_7?$DefaultParticleModuleTemplate@$05@FXParticleSystem@@6BModuleTemplate@1@@")[];
extern "C" char DefaultModuleTemplate1Concrete_vtbl8;
extern "C" char DefaultModuleTemplate1Concrete_vtbl4;
extern "C" char DefaultModuleTemplate1Concrete_vtbl0;
extern "C" char DefaultModuleTemplate0Concrete_vtbl8;
extern "C" char DefaultModuleTemplate0Concrete_vtbl4;
extern "C" char DefaultModuleTemplate0Concrete_vtbl0;
extern "C" char DefaultModuleTemplate3Concrete_vtbl8;
extern "C" char DefaultModuleTemplate3Concrete_vtbl4;
extern "C" char DefaultModuleTemplate3Concrete_vtbl0;
extern "C" char DefaultModuleTemplate2Concrete_vtbl8;
extern "C" char DefaultModuleTemplate2Concrete_vtbl4;
extern "C" char DefaultModuleTemplate2Concrete_vtbl0;
extern "C" char DefaultModuleTemplate7Concrete_vtbl8;
extern "C" char DefaultModuleTemplate7Concrete_vtbl4;
extern "C" char DefaultModuleTemplate7Concrete_vtbl0;
extern void *g_Va0111105C[];
extern void *g_Va01111070[];
extern void *g_Va01111074[];
extern void *g_Va01111088[];
extern void *g_Va0111109C[];
extern void *g_Va011110A0[];
extern void *g_Va011110B4[];
extern void *g_Va011110C8[];
extern void *g_Va011110CC[];
extern void *g_Va011110E0[];
extern void *g_Va011110F4[];
extern void *g_Va011110F8[];
extern void *g_Va0111110C[];
extern void *g_Va01111120[];
extern void *g_Va01111124[];
extern void *g_Va01111138[];
extern void *g_Va0111114C[];
extern void *g_Va01111150[];
extern void *g_Va01111164[];
extern void *g_Va01111178[];
extern void *g_Va0111117C[];
extern "C" char LineEmissionVolumeConcrete_vtbl8;
extern "C" char LineEmissionVolumeConcrete_vtbl4;
extern "C" char LineEmissionVolumeConcrete_vtbl0;
extern "C" char BoxEmissionVolumeConcrete_vtbl8;
extern "C" char BoxEmissionVolumeConcrete_vtbl4;
extern "C" char BoxEmissionVolumeConcrete_vtbl0;
extern void *g_Va011111E8[];
extern void *g_Va011111FC[];
extern void *g_Va01111200[];
extern "C" char CylinderEmissionVolumeConcrete_vtbl8;
extern "C" char CylinderEmissionVolumeConcrete_vtbl4;
extern "C" char CylinderEmissionVolumeConcrete_vtbl0;
// Former ?g_vtbl_01111240@@3PAPAXA: retail 0x01111240 is recorded vtable ??_7?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?LIGHTNING_EMISSION_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIGHTNING_EMISSION_MODULE_NAME@2@3QBDBVLightningEmissionModule@2@VLightningEmissionModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@6B@.
extern "C" void *__identifier("??_7?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?LIGHTNING_EMISSION_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIGHTNING_EMISSION_MODULE_NAME@2@3QBDBVLightningEmissionModule@2@VLightningEmissionModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@6B@")[];
// Former ?g_vtbl_01111254@@3PAPAXA: retail 0x01111254 is recorded vtable ??_7?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?LIGHTNING_EMISSION_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIGHTNING_EMISSION_MODULE_NAME@2@3QBDBVLightningEmissionModule@2@VLightningEmissionModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@6BLEMCT_VtblBaseB@@@.
extern "C" void *__identifier("??_7?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?LIGHTNING_EMISSION_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIGHTNING_EMISSION_MODULE_NAME@2@3QBDBVLightningEmissionModule@2@VLightningEmissionModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@6BLEMCT_VtblBaseB@@@")[];
// Former ?g_vtbl_01111258@@3PAPAXA: retail 0x01111258 is recorded vtable ??_7?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?LIGHTNING_EMISSION_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIGHTNING_EMISSION_MODULE_NAME@2@3QBDBVLightningEmissionModule@2@VLightningEmissionModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@6BLEMCT_VtblBaseA@@@.
extern "C" void *__identifier("??_7?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?LIGHTNING_EMISSION_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIGHTNING_EMISSION_MODULE_NAME@2@3QBDBVLightningEmissionModule@2@VLightningEmissionModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@6BLEMCT_VtblBaseA@@@")[];
extern "C" char RenderObjectDrawConcrete_vtbl8;
extern "C" char RenderObjectDrawConcrete_vtbl4;
extern "C" char RenderObjectDrawConcrete_vtbl0;
// ?g_vtbl_0111140C@@3PAPAXA: use the owner recorded at 0x0111140C.
extern "C" void *__identifier("??_7ParticleLifeEventModuleTemplate@FXParticleSystem@@6BPLEMT_IfaceB@1@@")[];
// ?g_vtbl_01111420@@3PAPAXA: use the owner recorded at 0x01111420.
extern "C" void *__identifier("??_7ParticleLifeEventModuleTemplate@FXParticleSystem@@6BPLEMT_IfaceA@1@@")[];
// ?g_vtbl_01111424@@3PAPAXA: use the owner recorded at 0x01111424.
extern "C" void *__identifier("??_7ParticleLifeEventModuleTemplate@FXParticleSystem@@6BPLEMT_Base@1@@")[];
// Gate debt ?g_vtbl_01111438@@3PAPAXA: use the owner recorded at 0x01111438.
extern "C" void *__identifier("??_7ParticleTerrainCollisionModuleTemplate@FXParticleSystem@@6BTerrainCollisionTemplateIfaceB@1@@")[];
// ?g_vtbl_0111144C@@3PAPAXA: use the owner recorded at 0x0111144C.
extern "C" void *__identifier("??_7ParticleTerrainCollisionModuleTemplate@FXParticleSystem@@6BTerrainCollisionTemplateIfaceA@1@@")[];
// ?g_vtbl_01111450@@3PAPAXA: use the owner recorded at 0x01111450.
extern "C" void *__identifier("??_7ParticleTerrainCollisionModuleTemplate@FXParticleSystem@@6BTerrainCollisionModuleTemplate@1@@")[];
extern "C" void *__identifier("??_7TailX005EB6B0@@6B@")[];
extern "C" void *__identifier("??_7MidX005EB6B0@@6B@")[];
// ?g_vtbl_01111DB4@@3PAPAXA: use the owner recorded at 0x01111DB4.
extern "C" void *__identifier("??_7GenX005EB6B0@@6B@")[];
// ?g_vtbl_01111DD8@@3PAPAXA: use the owner recorded at 0x01111DD8.
extern "C" void *__identifier("??_7TailX005EB830@@6B@")[];
#define g_vtbl_01111DD8 __identifier("??_7TailX005EB830@@6B@")
// ?g_vtbl_01111DEC@@3PAPAXA: use the owner recorded at 0x01111DEC.
extern "C" void *__identifier("??_7MidX005EB830@@6B@")[];
// ?g_vtbl_01111DF0@@3PAPAXA: use the owner recorded at 0x01111DF0.
extern "C" void *__identifier("??_7GenX005EB830@@6B@")[];
extern "C" void *__identifier("??_7TailX005EB930@@6B@")[];
extern "C" void *__identifier("??_7MidX005EB930@@6B@")[];
extern "C" void *__identifier("??_7GenX005EB930@@6B@")[];
// ?g_vtbl_01111E50@@3PAPAXA: use the owner recorded at 0x01111E50.
extern "C" void *__identifier("??_7TailX005EBA30@@6B@")[];
// ?g_vtbl_01111E64@@3PAPAXA: use the owner recorded at 0x01111E64.
extern "C" void *__identifier("??_7MidX005EBA30@@6B@")[];
// ?g_vtbl_01111E68@@3PAPAXA: use the owner recorded at 0x01111E68.
extern "C" void *__identifier("??_7GenX005EBA30@@6B@")[];
extern "C" void *__identifier("??_7Rva005EBCC0Object@@6BV3Slot2@@@")[];
// ?g_vtbl_01111EDC@@3PAPAXA: use the owner recorded at 0x01111EDC.
extern "C" void *__identifier("??_7Rva005EBCC0Object@@6BV3Slot1@@@")[];
extern "C" void *__identifier("??_7Rva005EBCC0Object@@6BV3Slot0@@@")[];
extern "C" void *__identifier("??_7BFMEDistLODClass@@6BRefCountClass@@@")[];
// ?g_vtbl_01111FC4@@3PAPAXA: use the owner recorded at 0x01111FC4.
extern "C" void *__identifier("??_7BFMEDistLODClass@@6BPersistClass@@@")[];
// ?g_vtbl_01111FC8@@3PAPAXA: use the owner recorded at 0x01111FC8.
extern "C" void *__identifier("??_7BFMEDistLODClass@@6BMultiListObjectClass@@@")[];
#define g_vtbl_01111FC8 __identifier("??_7BFMEDistLODClass@@6BMultiListObjectClass@@@")
// ?g_vtbl_01111FCC@@3PAPAXA: use the owner recorded at 0x01111FCC.
extern "C" void *__identifier("??_7BFMEDistLODClass@@6BCompositeRenderObjClassPrimary@@@")[];
#define g_vtbl_01111FCC __identifier("??_7BFMEDistLODClass@@6BCompositeRenderObjClassPrimary@@@")
// ?g_vtbl_01112034@@3PAPAXA: use the owner recorded at 0x01112034.
extern "C" void *__identifier("??_7Rva005EC600@@6BV3Slot3@@@")[];
extern "C" void *__identifier("??_7Rva005EC600@@6BV3Slot2@@@")[];
// ?g_vtbl_0111204C@@3PAPAXA: use the owner recorded at 0x0111204C.
extern "C" void *__identifier("??_7Rva005EC600@@6BV3Slot1@@@")[];
// ?g_vtbl_01112050@@3PAPAXA now references its recorded retail vtable directly.
extern "C" void *__identifier("??_7Rva005EC600@@6BV3Slot0@@@")[];
// ?g_vtbl_011120B0@@3PAPAXA: use the owner recorded at 0x011120B0.
extern "C" void *__identifier("??_7Rva005ECA20Object@@6BV3Slot3@@@")[];
// ?g_vtbl_011120C4@@3PAPAXA: use the owner recorded at 0x011120C4.
extern "C" void *__identifier("??_7Rva005ECA20Object@@6BV3Slot2@@@")[];
extern "C" void *__identifier("??_7Rva005ECA20Object@@6BV3Slot1@@@")[];
// ?g_vtbl_011120CC@@3PAPAXA now references its recorded retail vtable directly.
extern "C" void *__identifier("??_7Rva005ECA20Object@@6BV3Slot0@@@")[];
// ?g_vtbl_01112174@@3PAPAXA: use the owner recorded at 0x01112174.
extern "C" void *__identifier("??_7Rva005ECCC0@@6BV3Slot3@@@")[];
// ?g_vtbl_01112188@@3PAPAXA now references its recorded retail vtable directly.
extern "C" void *__identifier("??_7Rva005ECCC0@@6BV3Slot2W@@@")[];
extern "C" void *__identifier("??_7Rva005ECCC0@@6BV3Slot1@@@")[];
// ?g_vtbl_01112190@@3PAPAXA: use the owner recorded at 0x01112190.
extern "C" void *__identifier("??_7Rva005ECCC0@@6BV3Slot0@@@")[];
// ?g_vtbl_011121A4@@3PAPAXA: use the owner recorded at 0x011121A4.
extern "C" void *__identifier("??_7Rva005ED0D0@@6BV3Slot3@@@")[];
extern "C" void *__identifier("??_7Rva005ED0D0@@6BV3Slot2W@@@")[];
// ?g_vtbl_011121BC@@3PAPAXA now references its recorded retail vtable directly.
extern "C" void *__identifier("??_7Rva005ED0D0@@6BV3Slot1@@@")[];
// ?g_vtbl_011121C0@@3PAPAXA: use the owner recorded at 0x011121C0.
extern "C" void *__identifier("??_7Rva005ED0D0@@6BV3Slot0@@@")[];
// ?g_vtbl_011121D4@@3PAPAXA: use the owner recorded at 0x011121D4.
extern "C" void *__identifier("??_7T1Derived_005E6580@@6BT1P2_005E3950@@@")[];
// ?g_vtbl_011121E8@@3PAPAXA: use the owner recorded at 0x011121E8.
extern "C" void *__identifier("??_7MidX005ED230@@6B@")[];
// ?g_vtbl_011121EC@@3PAPAXA: use the owner recorded at 0x011121EC.
extern "C" void *__identifier("??_7GenX005ED230@@6B@")[];
// ?g_vtbl_01112204@@3PAPAXA now references its recorded retail vtable directly.
extern "C" void *__identifier("??_7T1Derived_005E6670@@6BT1P2_005E3A20@@@")[];
// ?g_vtbl_01112218@@3PAPAXA: use recorded owner ??_7MidX005ED360@@6B@
extern "C" void *__identifier("??_7MidX005ED360@@6B@")[];
// ?g_vtbl_0111221C@@3PAPAXA now references its recorded retail vtable directly.
extern "C" void *__identifier("??_7GenX005ED360@@6B@")[];
// ?g_vtbl_01112234@@3PAPAXA: use the owner recorded at 0x01112234.
extern "C" void *__identifier("??_7Rva005ED4E0@@6BV3Slot2@@@")[];
// ?g_vtbl_01112248@@3PAPAXA now references its recorded retail vtable directly.
extern "C" void *__identifier("??_7Rva005ED4E0@@6BV3Slot1@@@")[];
// ?g_vtbl_0111224C@@3PAPAXA: use the owner recorded at 0x0111224C.
extern "C" void *__identifier("??_7Rva005ED4E0@@6BV3Slot0@@@")[];
// ?g_vtbl_01112264@@3PAPAXA: use the owner recorded at 0x01112264.
extern "C" void *__identifier("??_7T1Derived_005E6850@@6BT1P2_005E3B90@@@")[];
// ?g_vtbl_01112278@@3PAPAXA now references its recorded retail vtable directly.
extern "C" void *__identifier("??_7MidX005ED510@@6B@")[];
// Former ?g_vtbl_0111227C@@3PAPAXA: retail 0x0111227C is recorded vtable ??_7GenX005ED510@@6B@.
extern "C" void *__identifier("??_7GenX005ED510@@6B@")[];
// ?g_vtbl_01112294@@3PAPAXA: use the owner recorded at 0x01112294.
extern "C" void *__identifier("??_7T1Derived_005E6940@@6BT1P2_005E3C90@@@")[];
// ?g_vtbl_011122A8@@3PAPAXA: use the owner recorded at 0x011122A8.
extern "C" void *__identifier("??_7MidX005ED630@@6B@")[];
// Former ?g_vtbl_011122AC@@3PAPAXA: retail 0x011122AC is recorded vtable
// ??_7T1Derived_005E6940@@6BT1P0_005E3C90@@@ (beside ??_7GenX005ED630@@6B@), the
// T1P0 slot of the class whose T1P2 slot the 0x01112294 row above already uses.
extern "C" void *__identifier("??_7T1Derived_005E6940@@6BT1P0_005E3C90@@@")[];
// ?g_vtbl_011122C4@@3PAPAXA: use the owner recorded at 0x011122C4.
extern "C" void *__identifier("??_7Rva005ED7D0@@6BV3Slot3@@@")[];
// ?g_vtbl_011122D8@@3PAPAXA now references its recorded retail vtable directly.
extern "C" void *__identifier("??_7Rva005ED7D0@@6BV3Slot2@@@")[];
// ?g_vtbl_011122DC@@3PAPAXA: use the owner recorded at 0x011122DC.
extern "C" void *__identifier("??_7Rva005ED7D0@@6BV3Slot1@@@")[];
// ?g_vtbl_011122E0@@3PAPAXA now references its recorded retail vtable directly.
extern "C" void *__identifier("??_7Rva005ED7D0@@6BV3Slot0@@@")[];
// ?g_vtbl_01112304@@3PAPAXA: use recorded owner ??_7Rva005ED980@@6BV3Slot3@@@
extern "C" void *__identifier("??_7Rva005ED980@@6BV3Slot3@@@")[];
// ?g_vtbl_01112318@@3PAPAXA: use the owner recorded at 0x01112318.
extern "C" void *__identifier("??_7Rva005ED980@@6BV3Slot2@@@")[];
// ?g_vtbl_0111231C@@3PAPAXA: use the owner recorded at 0x0111231C.
extern "C" void *__identifier("??_7Rva005ED980@@6BV3Slot1@@@")[];
// ?g_vtbl_01112320@@3PAPAXA now references its recorded retail vtable directly.
extern "C" void *__identifier("??_7Rva005ED980@@6BV3Slot0@@@")[];
// ?g_vtbl_01112344@@3PAPAXA: use the owner recorded at 0x01112344.
extern "C" void *__identifier("??_7Rva005EDB10@@6BV3Slot3@@@")[];
// ?g_vtbl_01112358@@3PAPAXA: use the owner recorded at 0x01112358.
extern "C" void *__identifier("??_7Rva005EDB10@@6BV3Slot2@@@")[];
// ?g_vtbl_0111235C@@3PAPAXA: reference the recorded retail owner.
extern "C" void *__identifier("??_7Rva005EDB10@@6BV3Slot1@@@")[];
// ?g_vtbl_01112360@@3PAPAXA: use the owner recorded at 0x01112360.
extern "C" void *__identifier("??_7Rva005EDB10@@6BV3Slot0@@@")[];
// ?g_vtbl_01112384@@3PAPAXA: use the owner recorded at 0x01112384.
extern "C" void *__identifier("??_7Rva005EDC80@@6BV3Slot3@@@")[];
// ?g_vtbl_01112398@@3PAPAXA: use the owner recorded at 0x01112398.
extern "C" void *__identifier("??_7Rva005EDC80@@6BV3Slot2@@@")[];
// ?g_vtbl_0111239C@@3PAPAXA: use the owner recorded at 0x0111239C.
extern "C" void *__identifier("??_7Rva005EDC80@@6BV3Slot1@@@")[];
// ?g_vtbl_011123A0@@3PAPAXA: use the owner recorded at 0x011123A0.
extern "C" void *__identifier("??_7Rva005EDC80@@6BV3Slot0@@@")[];
// ?g_vtbl_011123C4@@3PAPAXA: use the owner recorded at 0x011123C4.
extern "C" void *__identifier("??_7Rva005EDDE0@@6BV3Slot3@@@")[];
// ?g_vtbl_011123D8@@3PAPAXA: use the owner recorded at 0x011123D8.
extern "C" void *__identifier("??_7Rva005EDDE0@@6BV3Slot2@@@")[];
// ?g_vtbl_011123DC@@3PAPAXA: use the owner recorded at 0x011123DC.
extern "C" void *__identifier("??_7Rva005EDDE0@@6BV3Slot1@@@")[];
// ?g_vtbl_011123E0@@3PAPAXA: use the owner recorded at 0x011123E0.
extern "C" void *__identifier("??_7Rva005EDDE0@@6BV3Slot0@@@")[];
extern void *g_vtbl_01112404[4];
extern void *g_Va01112418[];
extern void *g_Va0111241C[];
extern void *g_Va01112420[];
// ?g_vtbl_01112DD0@@3PAPAXA: use the owner recorded at 0x01112DD0.
extern "C" void *__identifier("??_7Rva005EC160@@6BV3Slot3@@@")[];
// ?g_vtbl_01112DE4@@3PAPAXA: use the owner recorded at 0x01112DE4.
extern "C" void *__identifier("??_7Rva005EC160@@6BV3Slot2@@@")[];
// ?g_vtbl_01112DE8@@3PAPAXA: use the owner recorded at 0x01112DE8.
extern "C" void *__identifier("??_7Rva005EC160@@6BV3Slot1@@@")[];
// ?g_vtbl_01112DEC@@3PAPAXA: use the owner recorded at 0x01112DEC.
extern "C" void *__identifier("??_7Rva005EC160@@6BV3Slot0@@@")[];
// ?g_vtbl_01112E00@@3PAPAXA: use the owner recorded at 0x01112E00.
extern "C" void *__identifier("??_7Rva005EC870@@6BV3Slot3@@@")[];
// ?g_vtbl_01112E14@@3PAPAXA: use the owner recorded at 0x01112E14.
extern "C" void *__identifier("??_7Rva005EC870@@6BV3Slot2@@@")[];
extern "C" void *__identifier("??_7Rva005EC870@@6BV3Slot1@@@")[];
extern "C" void *__identifier("??_7Rva005EC870@@6BV3Slot0@@@")[];
// ?g_vtbl_01112E30@@3PAPAXA: use the owner recorded at 0x01112E30.
extern "C" void *__identifier("??_7Rva005ECF60@@6BV3Slot3@@@")[];
// ?g_vtbl_01112E44@@3PAPAXA: use the owner recorded at 0x01112E44.
extern "C" void *__identifier("??_7Rva005ECF60@@6BV3Slot2@@@")[];
// ?g_vtbl_01112E48@@3PAPAXA: use the owner recorded at 0x01112E48.
extern "C" void *__identifier("??_7Rva005ECF60@@6BV3Slot1@@@")[];
// ?g_vtbl_01112E4C@@3PAPAXA: use the owner recorded at 0x01112E4C.
extern "C" void *__identifier("??_7Rva005ECF60@@6BV3Slot0@@@")[];


namespace _STL
{

template <class T> class char_traits {};
template <class T> class allocator {};

// The node allocator's pool entry points are private STLport members
// (_STL::__node_alloc<true, 0>::_M_allocate at 0x0082E540, _M_deallocate at
// 0x0082E5F0); these TU-local helpers reach them under their real names.
template <bool __threads, int __inst> class __node_alloc;
static void nodePoolDeallocate(void *block, unsigned int bytes);
template <bool __threads, int __inst>
class __node_alloc
{
	friend void nodePoolDeallocate(void *, unsigned int);
	static void *__cdecl _M_allocate(unsigned int __n);
	static void __cdecl _M_deallocate(void *__p, unsigned int __n);
};
static inline void nodePoolDeallocate(void *block, unsigned int bytes) { __node_alloc<true, 0>::_M_deallocate(block, bytes); }

template <class CharT, class Traits, class Allocator>
class basic_string
{
public:
	~basic_string()
	{
		const unsigned int bytes =
			(unsigned int)(m_storageEnd - m_start) * sizeof(CharT);
		if (m_start)
		{
			if (bytes > 128)
				::operator delete(m_start);
			else
				_STL::nodePoolDeallocate(m_start, bytes);
		}
	}

	CharT *m_start;
	CharT *m_finish;
	CharT *m_storageEnd;
};

class ios_base
{
protected:
	ios_base();

public:
	virtual ~ios_base();
};

template <class CharT, class Traits>
class basic_streambuf
{
public:
	virtual ~basic_streambuf();
};

template <class CharT, class Traits>
class basic_ios : public ios_base
{
public:
	basic_ios();
	virtual ~basic_ios() {}

protected:
	void init(basic_streambuf<CharT, Traits> *streambuf);

private:
	char padding_[0x50];
	CharT fill_;
	basic_streambuf<CharT, Traits> *streambuf_;
	basic_ios<CharT, Traits> *tie_;
};

template <class CharT, class Traits>
class basic_ostream : virtual public basic_ios<CharT, Traits>
{
public:
	basic_ostream(basic_streambuf<CharT, Traits> *streambuf);
	virtual ~basic_ostream();
};

template <class CharT, class Traits, class Alloc>
class basic_stringbuf : public basic_streambuf<CharT, Traits>
{
public:
	basic_stringbuf(int mode);
	virtual ~basic_stringbuf();

private:
	char padding_[0x68];
};

template <class CharT, class Traits, class Alloc>
class basic_ostringstream : public basic_ostream<CharT, Traits>
{
public:
	basic_ostringstream(int mode);
	virtual ~basic_ostringstream();

private:
	basic_stringbuf<CharT, Traits, Alloc> buf_;
};

}

typedef _STL::basic_string<char, _STL::char_traits<char>, _STL::allocator<char> >
	BfmeNarrowStreamText;

class Rva005CB9F0StreamText
{
public:
    BfmeNarrowStreamText getText();
};

class U1ByteFlagged
{
public:
	bool m_flag;
};

class U1Pair
{
public:
    unsigned char m_pad[4];
    float m_x;
    float m_y;
};

class U1Counted
{
public:
    unsigned char m_pad[4];
    unsigned short m_count;
};

class U1CountedHolder
{
public:
    U1Counted *m_item;
};


// The shared header's INI view lacks these statics. Reference the recorded
// parseIndexList symbol directly instead of the old _bfmeINIParseIndexList alias.
extern "C" void __identifier("?parseIndexList@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
// Likewise replace _bfmeINIParseBool with its recorded static parser identity.
extern "C" void __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
extern "C" void __identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
// Gate debt _bfmeINIParseAsciiString: use the recorded INI static function directly.
extern "C" void __identifier("?parseCoord3D@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
// Gate debt _bfmeINIParseUnsignedInt: use the recorded INI static function directly.
extern "C" void __identifier("?parseUnsignedInt@INI@@SAXPAV1@PAX1PBX@Z")(INI *, void *, void *, const void *);
void j_00036615();
// Zero comparisons read retail float 0.0f at VA 0x01075350.

void b_005f8b40();
// Index-list keyword tables at retail VAs 0x01110180, 0x011101B0 and
// 0x01110208; their data rows live in Rva00D10180.cpp.
extern const char *const g_rva01110180Names[];
extern const char *const g_rva011101B0Names[];
extern const char *const g_rva01110208Names[];
namespace FXParticleSystem {
void Rva005F8FC0WriteVelocityHeader(const void *self, File *file,
    unsigned int *flags);
}
void Rva005FCB60WriteBase(const void *self, File *file, unsigned int *flags);
void b_005fff00();
void b_005ee1d0();
void b_005cb9f0();
void u1Do_005C7410(void *ini, void *instance, void *store, U1ByteFlagged *value);
void u1Do_005C71F0(void *ini, void *instance, void *store, U1CountedHolder *value);
void u1Do_005C9030(void *ini, void *instance, void *store, U1Pair *value);
void u1Call_005C7110(void *ini, void *instance, void *store, void **value);
void u4Next005F5120(INI *ini, void *instance, void *store, const void *value);
void u4Next005F8AE0(INI *ini, void *instance, void *store, const void *value);
void u4Then005F7A30(INI *ini, void *instance, void *store, const void *value);

// The tail member assignment this TU calls (the call at the end of
// ParticleSystemTemplateTailAssignShim::operator=, row 0x005CF100) is retail's
// body at 0x005CE550, which game/GameEngine/Source/Common/Y3CloneAssignPairs.cpp
// defines as `Y3Assign_005CE550`.  Declared here under that name, and never
// defined, so the reference carries the same mangled symbol retail linked.
class Y3Assign_005CE550 {
public:
    Y3Assign_005CE550 &operator=(const Y3Assign_005CE550 &that);
};

// GameClientRandomVariable xfer helper (version + distribution/min/max); lives in
// another translation unit, resolved via targets/game/reverse/symbols.csv.
void xferRandomVariable(Xfer &xfer, GameClientRandomVariable &v);
void xferInteger(Xfer &xfer, int &value);
void xferRandomVariable_4570F(Xfer &xfer, GameClientRandomVariable &v);
void xferInteger_4570F(Xfer &xfer, int &value);
void xferInteger_272CD(Xfer &xfer, int &value);
void xferInteger_44FD0(Xfer &xfer, int &value);
void xferInteger_48851(Xfer &xfer, int &value);
void parseFXList_851EE0(INI *ini, void *data, void *store, const void *userData);

// The store global: ?TheFXListStore@@3PAVFXListStore@@A @ 0x012F144C, defined in
// game/GameEngine/Source/GameClient/FXList.cpp. Forward declaration only; the
// lookup itself goes through the pinned thunk declared further down.
class FXListStore;
extern FXListStore *TheFXListStore;

namespace FXParticleSystem {

// CategoryModuleTemplate<6>'s destructor (0x005BFDD0) is defined in
// CategoryModuleTemplate06DestructorThunk.cpp.
template<> CategoryModuleTemplate<6>::~CategoryModuleTemplate();

void writeDrawTemplateBase(const void *self, File &file, const unsigned int *flags);
void writeDrawInfo(File &file, const unsigned int *flags);

class FileWriteShim
{
public:
	virtual ~FileWriteShim();
	virtual void open();
	virtual void close();
	virtual void read();
	virtual int write(const void *buffer, int bytes);
};

__forceinline void writeStreamText(File &file, const BfmeNarrowStreamText &text)
{
	((FileWriteShim *)&file)->write(text.m_start, (int)(text.m_finish - text.m_start));
}

class LifeEventAsciiStringAssignShim {
public:
    void assign(const void *source);
};

class RenderObjectUpdateModuleCtorShim {
public:
    void construct(TrackingPtr<ParticleSystem> &sys, const void *source);
};

class RenderObjectUpdateModuleAllocation {
public:
    __forceinline RenderObjectUpdateModuleAllocation(TrackingPtr<ParticleSystem> &sys, const void *source)
    {
        ((RenderObjectUpdateModuleCtorShim *)this)->construct(sys, source);
        *(volatile unsigned int *)this = (unsigned int)__identifier("??_7Rva005ECF60@@6BV3Slot0@@@");
        *(volatile unsigned int *)((unsigned char *)this + 0x14) = (unsigned int)__identifier("??_7Rva005ECF60@@6BV3Slot1@@@");
        *(volatile unsigned int *)((unsigned char *)this + 0x18) = (unsigned int)__identifier("??_7Rva005ECF60@@6BV3Slot2@@@");
        *(volatile unsigned int *)((unsigned char *)this + 0x1c) = (unsigned int)__identifier("??_7Rva005ECF60@@6BV3Slot3@@@");
    }

private:
    unsigned char m_storage[0xb4];
};

class ParticleSystemTemplateTailAssignShim {
public:
    ParticleSystemTemplateTailAssignShim &operator=(const ParticleSystemTemplateTailAssignShim &that);

private:
    class Clonable {
    public:
        virtual ~Clonable();
        virtual Clonable *clone();
    };

    Clonable *m_first;
    Clonable *m_second;
    Y3Assign_005CE550 m_tail;
};

ParticleSystemTemplateTailAssignShim &ParticleSystemTemplateTailAssignShim::operator=(const ParticleSystemTemplateTailAssignShim &that)
{
    Clonable *sourceFirst = that.m_first;
    Clonable *copyFirst = sourceFirst ? sourceFirst->clone() : 0;
    delete m_first;
    m_first = copyFirst;
    Clonable *sourceSecond = that.m_second;
    Clonable *copySecond = sourceSecond ? sourceSecond->clone() : 0;
    delete m_second;
    m_second = copySecond;
    m_tail = that.m_tail;
    return *this;
}

class TerrainCollisionEventFXLookupShim {
public:
    const FXList *lookup(const char *name) const;
};

struct TerrainCollisionFXNameShim {
    const char *m_text;
};

struct TerrainCollisionInfoView {
    unsigned char padding[0x18];
    const FXList *cached;
};

struct LifeEventInfoView {
    unsigned char padding[0x14];
    const FXList *cached;
};

class PointEmissionVolumeTemplateCopyCtorShim {
public:
    void construct(const void *source);
};

class PointEmissionVolumeTemplateParseShim {
public:
    void parse(INI *ini);
};

class PointEmissionVolumeTemplateAllocation {
public:
    __forceinline PointEmissionVolumeTemplateAllocation()
    {
        volatile unsigned int *vtableSlots = (unsigned int *)this;
        vtableSlots[1] = (unsigned int)__identifier("??_7?$CategoryModuleInfo@$04@FXParticleSystem@@6B@");
        vtableSlots[2] = (unsigned int)__identifier("??_7EmissionVolumeInfo@FXParticleSystem@@6B@");
        *((volatile unsigned char *)this + 0x0c) = 0;
        vtableSlots[0] = (unsigned int)g_Va0111117C;
        vtableSlots[1] = (unsigned int)g_Va01111178;
        vtableSlots[2] = (unsigned int)g_Va01111164;
    }

private:
    unsigned char m_storage[0x10];
};

class BoxEmissionVolumeTemplateParseShim {
public:
    void parse(INI *ini);
};

class BoxEmissionVolumeTemplateAllocation {
public:
    __forceinline BoxEmissionVolumeTemplateAllocation()
    {
        volatile unsigned int *vtableSlots = (unsigned int *)this;
        vtableSlots[1] = (unsigned int)__identifier("??_7?$CategoryModuleInfo@$04@FXParticleSystem@@6B@");
        *((volatile unsigned char *)this + 0x0c) = 0;
        vtableSlots[2] = (unsigned int)g_vtbl_011109CC;
        vtableSlots[4] = 0;
        vtableSlots[5] = 0;
        vtableSlots[6] = 0;
        vtableSlots[0] = (unsigned int)&BoxEmissionVolumeConcrete_vtbl0;
        vtableSlots[1] = (unsigned int)&BoxEmissionVolumeConcrete_vtbl4;
        vtableSlots[2] = (unsigned int)&BoxEmissionVolumeConcrete_vtbl8;
    }

private:
    unsigned char m_storage[0x1c];
};

class PointEmissionVolumeModuleCtorShim {
public:
    void construct(TrackingPtr<ParticleSystem> &sys, const void *source);
};

__forceinline void initializePointEmissionVolumeModule(void *module)
{
    *(unsigned int *)module = (unsigned int)__identifier("??_7Rva005ED7D0@@6BV3Slot0@@@");
    *(unsigned int *)((unsigned char *)module + 0x14) = (unsigned int)__identifier("??_7Rva005ED7D0@@6BV3Slot1@@@");
    *(unsigned int *)((unsigned char *)module + 0x18) = (unsigned int)__identifier("??_7Rva005ED7D0@@6BV3Slot2@@@");
    *(unsigned int *)((unsigned char *)module + 0x1c) = (unsigned int)__identifier("??_7Rva005ED7D0@@6BV3Slot3@@@");
}

class DefaultModuleTemplate0CtorShim {
public:
    void construct();
};

class DefaultModuleTemplate0CopyCtorShim {
public:
    void construct(const void *source);
};

class DefaultModule0CtorShim {
public:
    void construct(TrackingPtr<ParticleSystem> &sys, const void *source);
};

class DefaultModule0Allocation {
public:
    __forceinline DefaultModule0Allocation(TrackingPtr<ParticleSystem> &sys, const void *source)
    {
        ((DefaultModule0CtorShim *)this)->construct(sys, source);
        *(volatile unsigned int *)this = (unsigned int)g_vtbl_01111FCC;
        *(volatile unsigned int *)((unsigned char *)this + 0x14) = (unsigned int)g_vtbl_01111FC8;
        *(volatile unsigned int *)((unsigned char *)this + 0x18) = (unsigned int)__identifier("??_7BFMEDistLODClass@@6BPersistClass@@@");
        *(volatile unsigned int *)((unsigned char *)this + 0x1c) = (unsigned int)__identifier("??_7BFMEDistLODClass@@6BRefCountClass@@@");
    }

private:
    unsigned char m_storage[0xac];
};

class DefaultModuleTemplate1CtorShim {
public:
    void construct();
};

class DefaultModuleTemplate1CopyCtorShim {
public:
    void construct(const void *source);
};

class DefaultModule1CtorShim {
public:
    void construct(TrackingPtr<ParticleSystem> &sys, const void *source);
};

class DefaultModule1Allocation {
public:
    __forceinline DefaultModule1Allocation(TrackingPtr<ParticleSystem> &sys, const void *source)
    {
        ((DefaultModule1CtorShim *)this)->construct(sys, source);
        *(volatile unsigned int *)this = (unsigned int)__identifier("??_7Rva005EC160@@6BV3Slot0@@@");
        *(volatile unsigned int *)((unsigned char *)this + 0x14) = (unsigned int)__identifier("??_7Rva005EC160@@6BV3Slot1@@@");
        *(volatile unsigned int *)((unsigned char *)this + 0x18) = (unsigned int)__identifier("??_7Rva005EC160@@6BV3Slot2@@@");
        *(volatile unsigned int *)((unsigned char *)this + 0x1c) = (unsigned int)__identifier("??_7Rva005EC160@@6BV3Slot3@@@");
    }

private:
    unsigned char m_storage[0xa0];
};

class DefaultModuleTemplate2CtorShim {
public:
    void construct();
};

class DefaultModuleTemplate2CopyCtorShim {
public:
    void construct(const void *source);
};

class DefaultModule2CtorShim {
public:
    void construct(TrackingPtr<ParticleSystem> &sys, const void *source);
};

class DefaultModule2Allocation {
public:
    __forceinline DefaultModule2Allocation(TrackingPtr<ParticleSystem> &sys, const void *source)
    {
        ((DefaultModule2CtorShim *)this)->construct(sys, source);
        *(volatile unsigned int *)this = (unsigned int)__identifier("??_7Rva005EC870@@6BV3Slot0@@@");
        *(volatile unsigned int *)((unsigned char *)this + 0x14) = (unsigned int)__identifier("??_7Rva005EC870@@6BV3Slot1@@@");
        *(volatile unsigned int *)((unsigned char *)this + 0x18) = (unsigned int)__identifier("??_7Rva005EC870@@6BV3Slot2@@@");
        *(volatile unsigned int *)((unsigned char *)this + 0x1c) = (unsigned int)__identifier("??_7Rva005EC870@@6BV3Slot3@@@");
    }

private:
    unsigned char m_storage[0x60];
};

class DefaultModuleTemplate3CtorShim {
public:
    void construct();
};

class DefaultModuleTemplate3CopyCtorShim {
public:
    void construct(const void *source);
};

class DefaultModule3CtorShim {
public:
    void construct(TrackingPtr<ParticleSystem> &sys, const void *source);
};

class DefaultModule3Allocation {
public:
    __forceinline DefaultModule3Allocation(TrackingPtr<ParticleSystem> &sys, const void *source)
    {
        ((DefaultModule3CtorShim *)this)->construct(sys, source);
        *(volatile unsigned int *)this = (unsigned int)__identifier("??_7Rva005EC600@@6BV3Slot0@@@");
        *(volatile unsigned int *)((unsigned char *)this + 0x14) = (unsigned int)__identifier("??_7Rva005EC600@@6BV3Slot1@@@");
        *(volatile unsigned int *)((unsigned char *)this + 0x18) = (unsigned int)__identifier("??_7Rva005EC600@@6BV3Slot2@@@");
        *(volatile unsigned int *)((unsigned char *)this + 0x1c) = (unsigned int)__identifier("??_7Rva005EC600@@6BV3Slot3@@@");
    }
private:
    unsigned char m_storage[0x3c];
};

class DefaultModuleTemplate6CtorShim {
public:
    void construct();
};

class DefaultModuleTemplate6CopyCtorShim {
public:
    void construct(const void *source);
};

class DefaultModule6CtorShim {
public:
    void construct(TrackingPtr<ParticleSystem> &sys, const void *source);
};

class DefaultModule6Allocation {
public:
    __forceinline DefaultModule6Allocation(TrackingPtr<ParticleSystem> &sys, const void *source)
    {
        ((DefaultModule6CtorShim *)this)->construct(sys, source);
        *(volatile unsigned int *)this = (unsigned int)__identifier("??_7GenX005EB6B0@@6B@");
        *(volatile unsigned int *)((unsigned char *)this + 0x14) = (unsigned int)__identifier("??_7MidX005EB6B0@@6B@");
        *(volatile unsigned int *)((unsigned char *)this + 0x18) = (unsigned int)__identifier("??_7TailX005EB6B0@@6B@");
    }
private:
    unsigned char m_storage[0x1c];
};

class DefaultModuleTemplate7CtorShim {
public:
    void construct();
};

class DefaultModuleTemplate7CopyCtorShim {
public:
    void construct(const void *source);
};

class DefaultModule7CtorShim {
public:
    void construct(TrackingPtr<ParticleSystem> &sys, const void *source);
};

class DefaultModule7Allocation {
public:
    __forceinline DefaultModule7Allocation(TrackingPtr<ParticleSystem> &sys, const void *source)
    {
        ((DefaultModule7CtorShim *)this)->construct(sys, source);
        *(volatile unsigned int *)this = (unsigned int)__identifier("??_7Rva005ECA20Object@@6BV3Slot0@@@");
        *(volatile unsigned int *)((unsigned char *)this + 0x14) = (unsigned int)__identifier("??_7Rva005ECA20Object@@6BV3Slot1@@@");
        *(volatile unsigned int *)((unsigned char *)this + 0x18) = (unsigned int)__identifier("??_7Rva005ECA20Object@@6BV3Slot2@@@");
        *(volatile unsigned int *)((unsigned char *)this + 0x1c) = (unsigned int)__identifier("??_7Rva005ECA20Object@@6BV3Slot3@@@");
    }

private:
    unsigned char m_storage[0x64];
};

class CylindricalEmissionVelocityTemplateCtorShim {
public:
    void construct();
};

class CylindricalEmissionVelocityTemplateParseShim {
public:
    void parse(INI *ini);
};

class CylindricalEmissionVelocityTemplateAllocation {
public:
    __forceinline CylindricalEmissionVelocityTemplateAllocation()
    {
        ((CylindricalEmissionVelocityTemplateCtorShim *)this)->construct();
        *(volatile unsigned int *)this = (unsigned int)g_Va01111124;
        *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)g_Va01111120;
        *(volatile unsigned int *)((unsigned char *)this + 8) = (unsigned int)g_Va0111110C;
    }

private:
    unsigned char m_storage[0x24];
};

class CylindricalEmissionVelocityTemplateCopyCtorShim {
public:
    void construct(const void *source);
};

class CylinderEmissionVolumeTemplateCopyCtorShim {
public:
    void construct(const void *source);
};

class CylinderEmissionVolumeTemplateParseShim {
public:
    void parse(INI *ini);
};

class CylinderEmissionVolumeTemplateAllocation {
public:
    __forceinline CylinderEmissionVolumeTemplateAllocation()
    {
        volatile unsigned int *vtableSlots = (unsigned int *)this;
        vtableSlots[1] = (unsigned int)__identifier("??_7?$CategoryModuleInfo@$04@FXParticleSystem@@6B@");
        *((volatile unsigned char *)this + 0x0c) = 0;
        vtableSlots[2] = (unsigned int)__identifier("??_7CylinderEmissionVolumeInfo@FXParticleSystem@@6B@");
        vtableSlots[4] = 0;
        vtableSlots[5] = 0;
        vtableSlots[6] = 0;
        vtableSlots[7] = 0;
        vtableSlots[8] = 0;
        vtableSlots[0] = (unsigned int)&CylinderEmissionVolumeConcrete_vtbl0;
        vtableSlots[1] = (unsigned int)&CylinderEmissionVolumeConcrete_vtbl4;
        vtableSlots[2] = (unsigned int)&CylinderEmissionVolumeConcrete_vtbl8;
    }

private:
    unsigned char m_storage[0x24];
};

class CylinderEmissionVolumeModuleCtorShim {
public:
    void construct(TrackingPtr<ParticleSystem> &sys, const void *source);
};

__forceinline void initializeCylinderEmissionVolumeModule(void *module)
{
    *(unsigned int *)module = (unsigned int)__identifier("??_7Rva005EDDE0@@6BV3Slot0@@@");
    *(unsigned int *)((unsigned char *)module + 0x14) = (unsigned int)__identifier("??_7Rva005EDDE0@@6BV3Slot1@@@");
    *(unsigned int *)((unsigned char *)module + 0x18) = (unsigned int)__identifier("??_7Rva005EDDE0@@6BV3Slot2@@@");
    *(unsigned int *)((unsigned char *)module + 0x1c) = (unsigned int)__identifier("??_7Rva005EDDE0@@6BV3Slot3@@@");
}

class OutwardEmissionVelocityTemplateCopyCtorShim {
public:
    void construct(const void *source);
};

class OutwardEmissionVelocityTemplateCtorShim {
public:
    void construct();
};

class OutwardEmissionVelocityTemplateParseShim {
public:
    void parse(INI *ini);
};

class OutwardEmissionVelocityTemplateAllocation
    : public ConcreteModuleTemplate<ModuleTag<4, OUTWARD_EMISSION_VELOCITY_MODULE_KEY, OUTWARD_EMISSION_VELOCITY_MODULE_NAME, OutwardEmissionVelocityModule, OutwardEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > > {
private:
    unsigned char m_storage[0x24];
};

class OutwardEmissionVelocityModuleCtorShim {
public:
    void construct(TrackingPtr<ParticleSystem> &sys, const void *source);
};

__forceinline void initializeOutwardEmissionVelocityModule(void *module)
{
    *(unsigned int *)module = (unsigned int)__identifier("??_7T1Derived_005E6940@@6BT1P0_005E3C90@@@");
    *(unsigned int *)((unsigned char *)module + 0x14) = (unsigned int)__identifier("??_7MidX005ED630@@6B@");
    *(unsigned int *)((unsigned char *)module + 0x18) = (unsigned int)__identifier("??_7T1Derived_005E6940@@6BT1P2_005E3C90@@@");
}

class CylindricalEmissionVelocityModuleCtorShim {
public:
    void construct(TrackingPtr<ParticleSystem> &sys, const void *source);
};

__forceinline void initializeCylindricalEmissionVelocityModule(void *module)
{
    *(unsigned int *)module = (unsigned int)__identifier("??_7GenX005ED510@@6B@");
    *(unsigned int *)((unsigned char *)module + 0x14) = (unsigned int)__identifier("??_7MidX005ED510@@6B@");
    *(unsigned int *)((unsigned char *)module + 0x18) = (unsigned int)__identifier("??_7T1Derived_005E6850@@6BT1P2_005E3B90@@@");
}

class SphericalEmissionVelocityModuleCtorShim {
public:
    void construct(TrackingPtr<ParticleSystem> &sys, const void *source);
};

__forceinline void initializeSphericalEmissionVelocityModule(void *module)
{
    *(unsigned int *)module = (unsigned int)__identifier("??_7GenX005ED360@@6B@");
    *(unsigned int *)((unsigned char *)module + 0x14) = (unsigned int)__identifier("??_7MidX005ED360@@6B@");
    *(unsigned int *)((unsigned char *)module + 0x18) = (unsigned int)__identifier("??_7T1Derived_005E6670@@6BT1P2_005E3A20@@@");
}

class HemisphericalEmissionVelocityModuleCtorShim {
public:
    void construct(TrackingPtr<ParticleSystem> &sys, const void *source);
};

__forceinline void initializeHemisphericalEmissionVelocityModule(void *module)
{
    *(unsigned int *)module = (unsigned int)__identifier("??_7Rva005ED4E0@@6BV3Slot0@@@");
    *(unsigned int *)((unsigned char *)module + 0x14) = (unsigned int)__identifier("??_7Rva005ED4E0@@6BV3Slot1@@@");
    *(unsigned int *)((unsigned char *)module + 0x18) = (unsigned int)__identifier("??_7Rva005ED4E0@@6BV3Slot2@@@");
}

class HemisphericalEmissionVelocityTemplateCopyCtorShim {
public:
    void construct(const void *source);
};

class HemisphericalEmissionVelocityTemplateCtorShim {
public:
    void construct();
};

class HemisphericalEmissionVelocityTemplateParseShim {
public:
    void parse(INI *ini);
};

class HemisphericalEmissionVelocityTemplateAllocation {
public:
    __forceinline HemisphericalEmissionVelocityTemplateAllocation()
    {
        ((HemisphericalEmissionVelocityTemplateCtorShim *)this)->construct();
        *(volatile unsigned int *)this = (unsigned int)g_Va011110F8;
        *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)g_Va011110F4;
        *(volatile unsigned int *)((unsigned char *)this + 8) = (unsigned int)g_Va011110E0;
    }

private:
    unsigned char m_storage[0x18];
};

class BoxEmissionVolumeModuleCtorShim {
public:
    void construct(TrackingPtr<ParticleSystem> &sys, const void *source);
};

__forceinline void initializeBoxEmissionVolumeModule(void *module)
{
    *(unsigned int *)module = (unsigned int)__identifier("??_7Rva005EDB10@@6BV3Slot0@@@");
    *(unsigned int *)((unsigned char *)module + 0x14) = (unsigned int)__identifier("??_7Rva005EDB10@@6BV3Slot1@@@");
    *(unsigned int *)((unsigned char *)module + 0x18) = (unsigned int)__identifier("??_7Rva005EDB10@@6BV3Slot2@@@");
    *(unsigned int *)((unsigned char *)module + 0x1c) = (unsigned int)__identifier("??_7Rva005EDB10@@6BV3Slot3@@@");
}

class LineEmissionVolumeModuleCtorShim {
public:
    void construct(TrackingPtr<ParticleSystem> &sys, const void *source);
};

__forceinline void initializeLineEmissionVolumeModule(void *module)
{
    *(unsigned int *)module = (unsigned int)__identifier("??_7Rva005ED980@@6BV3Slot0@@@");
    *(unsigned int *)((unsigned char *)module + 0x14) = (unsigned int)__identifier("??_7Rva005ED980@@6BV3Slot1@@@");
    *(unsigned int *)((unsigned char *)module + 0x18) = (unsigned int)__identifier("??_7Rva005ED980@@6BV3Slot2@@@");
    *(unsigned int *)((unsigned char *)module + 0x1c) = (unsigned int)__identifier("??_7Rva005ED980@@6BV3Slot3@@@");
}

class BoxEmissionVolumeTemplateCopyCtorShim {
public:
    void construct(const void *source);
};

class SphereEmissionVolumeTemplateCopyCtorShim {
public:
    void construct(const void *source);
};

class SphereEmissionVolumeTemplateParseShim {
public:
    void parse(INI *ini);
};

class SphereEmissionVolumeTemplateAllocation {
public:
    __forceinline SphereEmissionVolumeTemplateAllocation()
    {
        *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)__identifier("??_7?$CategoryModuleInfo@$04@FXParticleSystem@@6B@");
        *((volatile unsigned char *)this + 0x0c) = 0;
        *(volatile unsigned int *)((unsigned char *)this + 8) = (unsigned int)__identifier("??_7SphereEmissionVolumeInfo@FXParticleSystem@@6B@");
        *(volatile unsigned int *)((unsigned char *)this + 0x10) = 0;
        *(volatile unsigned int *)this = (unsigned int)g_Va01111200;
        *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)g_Va011111FC;
        *(volatile unsigned int *)((unsigned char *)this + 8) = (unsigned int)g_Va011111E8;
    }

private:
    unsigned char m_storage[0x14];
};

class SphereEmissionVolumeModuleCtorShim {
public:
    void construct(TrackingPtr<ParticleSystem> &sys, const void *source);
};

__forceinline void initializeSphereEmissionVolumeModule(void *module)
{
    *(unsigned int *)module = (unsigned int)__identifier("??_7Rva005EDC80@@6BV3Slot0@@@");
    *(unsigned int *)((unsigned char *)module + 0x14) = (unsigned int)__identifier("??_7Rva005EDC80@@6BV3Slot1@@@");
    *(unsigned int *)((unsigned char *)module + 0x18) = (unsigned int)__identifier("??_7Rva005EDC80@@6BV3Slot2@@@");
    *(unsigned int *)((unsigned char *)module + 0x1c) = (unsigned int)__identifier("??_7Rva005EDC80@@6BV3Slot3@@@");
}

class LineEmissionVolumeTemplateCopyCtorShim {
public:
    void construct(const void *source);
};

class LineEmissionVolumeTemplateParseShim {
public:
    void parse(INI *ini);
};

class LineEmissionVolumeTemplateAllocation {
public:
    __forceinline LineEmissionVolumeTemplateAllocation()
    {
        *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)__identifier("??_7?$CategoryModuleInfo@$04@FXParticleSystem@@6B@");
        *((volatile unsigned char *)this + 0x0c) = 0;
        *(volatile unsigned int *)((unsigned char *)this + 8) = (unsigned int)__identifier("??_7LineEmissionVolumeInfo@FXParticleSystem@@6B@");
        *(volatile unsigned int *)((unsigned char *)this + 0x10) = 0;
        *(volatile unsigned int *)((unsigned char *)this + 0x14) = 0;
        *(volatile unsigned int *)((unsigned char *)this + 0x18) = 0;
        *(volatile unsigned int *)((unsigned char *)this + 0x1c) = 0;
        *(volatile unsigned int *)((unsigned char *)this + 0x20) = 0;
        *(volatile unsigned int *)((unsigned char *)this + 0x24) = 0;
        *(volatile unsigned int *)this = (unsigned int)&LineEmissionVolumeConcrete_vtbl0;
        *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)&LineEmissionVolumeConcrete_vtbl4;
        *(volatile unsigned int *)((unsigned char *)this + 8) = (unsigned int)&LineEmissionVolumeConcrete_vtbl8;
    }

private:
    unsigned char m_storage[0x28];
};

class SphericalEmissionVelocityTemplateCopyCtorShim {
public:
    void construct(const void *source);
};

class SphericalEmissionVelocityTemplateCtorShim {
public:
    void construct();
};

class SphericalEmissionVelocityTemplateParseShim {
public:
    void parse(INI *ini);
};

class SphericalEmissionVelocityTemplateAllocation {
public:
    __forceinline SphericalEmissionVelocityTemplateAllocation()
    {
        ((SphericalEmissionVelocityTemplateCtorShim *)this)->construct();
        *(volatile unsigned int *)this = (unsigned int)g_Va011110CC;
        *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)g_Va011110C8;
        *(volatile unsigned int *)((unsigned char *)this + 8) = (unsigned int)g_Va011110B4;
    }

private:
    unsigned char m_storage[0x18];
};

class LightningEmissionTemplateCtorShim {
public:
    void construct();
};

class LightningEmissionTemplateAllocation {
public:
    __forceinline LightningEmissionTemplateAllocation()
    {
        ((LightningEmissionTemplateCtorShim *)this)->construct();
        *(volatile unsigned int *)this = (unsigned int)__identifier("??_7?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?LIGHTNING_EMISSION_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIGHTNING_EMISSION_MODULE_NAME@2@3QBDBVLightningEmissionModule@2@VLightningEmissionModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@6BLEMCT_VtblBaseA@@@");
        *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)__identifier("??_7?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?LIGHTNING_EMISSION_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIGHTNING_EMISSION_MODULE_NAME@2@3QBDBVLightningEmissionModule@2@VLightningEmissionModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@6BLEMCT_VtblBaseB@@@");
        *(volatile unsigned int *)((unsigned char *)this + 8) = (unsigned int)__identifier("??_7?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?LIGHTNING_EMISSION_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIGHTNING_EMISSION_MODULE_NAME@2@3QBDBVLightningEmissionModule@2@VLightningEmissionModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@6B@");
    }

private:
    unsigned char m_storage[0x94];
};

class LightningEmissionModuleCtorShim {
public:
    void construct(TrackingPtr<ParticleSystem> &sys, const void *source);
};

class LightningEmissionModuleAllocation {
public:
    __forceinline LightningEmissionModuleAllocation(TrackingPtr<ParticleSystem> &sys, const void *source)
    {
        ((LightningEmissionModuleCtorShim *)this)->construct(sys, source);
        *(volatile unsigned int *)this = (unsigned int)g_Va01112420;
        *(volatile unsigned int *)((unsigned char *)this + 0x14) = (unsigned int)g_Va0111241C;
        *(volatile unsigned int *)((unsigned char *)this + 0x18) = (unsigned int)g_Va01112418;
        *(volatile unsigned int *)((unsigned char *)this + 0x1c) = (unsigned int)g_vtbl_01112404;
    }

private:
    unsigned char m_storage[0xa8];
};

class LightningEmissionTemplateParseShim {
public:
    void parse(INI *ini);
};

// Open-BFME5: retail createTemplate(INI*) news up the tag's default template,
// which derives from the module template and adds nothing (size stays 0x94);
// its implicit ctor calls the base ctor, then stores its own three vtables.
template <int Category>
class DefaultParticleModuleTemplate : public LightningEmissionModuleTemplate {
};

class LightningDrawTemplateParseShim {
public:
    void parse(INI *ini);
};

template <>
class DefaultParticleModuleTemplate<6> : public LightningDrawModuleTemplate {
};

// Open-BFME5: the LifeEvent default template derives from the header's
// LifeEventModuleTemplate and adds the two interface subobjects retail shows
// (vptr slots at +0x04 and +0x0C); its implicit ctor calls the out-of-line
// base ctor, then stores its own three vtables.
// Open-BFME5: the LifeEvent default template. Retail's createTemplate() has an
// SEH new-guard, so the base-ctor call must go to an opaque (possibly
// throwing) ctor; the bulk file's own naked ??0LifeEventModuleTemplate is
// visibly nothrow to the compiler, so an invented opaque base is used and the
// result is cast. novtable ifaces keep their vptr stores out of the ctor.
class PLEMT_Base
{
public:
    PLEMT_Base();
    virtual ~PLEMT_Base();
};
class __declspec(novtable) PLEMT_IfaceA { public: virtual void slot(); private: unsigned int m_pad; };
class __declspec(novtable) PLEMT_IfaceB { public: virtual void slot(); };
class ParticleLifeEventModuleTemplate : public PLEMT_Base, public PLEMT_IfaceA, public PLEMT_IfaceB
{
public:
    ParticleLifeEventModuleTemplate() {}

private:
    unsigned char m_pad[0x14];
};

// Open-BFME5: retail createModule(sys) news up the tag's default module, which
// derives from the draw module and adds nothing (size stays 0x5C); its inline
// forwarding ctor calls the out-of-line base ctor, then stores its own three
// vtables (+0x00/+0x14/+0x18).
class RDM_Primary
{
public:
    virtual ~RDM_Primary();

private:
    unsigned char m_pad[0x10];
};
class RDM_Iface1 { public: virtual void slot(); };
class RDM_Iface2 { public: virtual void slot(); };
class RenderObjectDrawModule : public RDM_Primary, public RDM_Iface1, public RDM_Iface2
{
public:
    RenderObjectDrawModule(TrackingPtr<ParticleSystem> &sys, const void *source);

private:
    unsigned char m_pad[0x40];
};

template <int Category>
class DefaultParticleModule : public RenderObjectDrawModule
{
public:
    DefaultParticleModule(TrackingPtr<ParticleSystem> &sys, const void *source)
        : RenderObjectDrawModule(sys, source) {}
};

class ButterflyDrawTemplateCtorShim {
public:
    void construct();
};

class ButterflyDrawTemplateAllocation {
public:
    __forceinline ButterflyDrawTemplateAllocation()
    {
        ((ButterflyDrawTemplateCtorShim *)this)->construct();
        *(volatile unsigned int *)this = (unsigned int)g_Va01110E90;
        *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)g_vtbl_01110E8C;
        *(volatile unsigned int *)((unsigned char *)this + 8) = (unsigned int)g_Va01110E78;
    }

private:
    unsigned char m_storage[0x0c];
};

class ButterflyDrawTemplateCopyCtorShim {
public:
    void construct(const void *source);
};

class ButterflyDrawTemplateParseShim {
public:
    void parse(INI *ini);
};

class ButterflyDrawModuleCtorShim {
public:
    void construct(TrackingPtr<ParticleSystem> &sys, const void *source);
};

class ButterflyDrawModuleAllocation {
public:
    __forceinline ButterflyDrawModuleAllocation(TrackingPtr<ParticleSystem> &sys, const void *source)
    {
        ((ButterflyDrawModuleCtorShim *)this)->construct(sys, source);
        *(volatile unsigned int *)this = (unsigned int)__identifier("??_7GenX005EBA30@@6B@");
        *(volatile unsigned int *)((unsigned char *)this + 0x14) = (unsigned int)__identifier("??_7MidX005EBA30@@6B@");
        *(volatile unsigned int *)((unsigned char *)this + 0x18) = (unsigned int)__identifier("??_7TailX005EBA30@@6B@");
    }

private:
    unsigned char m_storage[0x1c];
};

class LightningDrawTemplateCtorShim {
public:
    void construct();
};

class LightningDrawTemplateAllocation {
public:
    __forceinline LightningDrawTemplateAllocation()
    {
        ((LightningDrawTemplateCtorShim *)this)->construct();
        *(volatile unsigned int *)this = (unsigned int)__identifier("??_7?$DefaultParticleModuleTemplate@$05@FXParticleSystem@@6BModuleTemplate@1@@");
        *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)__identifier("??_7?$DefaultParticleModuleTemplate@$05@FXParticleSystem@@6B?$CategoryModuleInfo@$05@1@@");
        *(volatile unsigned int *)((unsigned char *)this + 8) = (unsigned int)__identifier("??_7?$DefaultParticleModuleTemplate@$05@FXParticleSystem@@6B@");
    }

private:
    unsigned char m_storage[0x38];
};

class LightningDrawTemplateCopyCtorShim {
public:
    void construct(const void *source);
};

class LightningDrawModuleCtorShim {
public:
    void construct(TrackingPtr<ParticleSystem> &sys, const void *source);
};

class LightningDrawModuleAllocation {
public:
    __forceinline LightningDrawModuleAllocation(TrackingPtr<ParticleSystem> &sys, const void *source)
    {
        ((LightningDrawModuleCtorShim *)this)->construct(sys, source);
        *(volatile unsigned int *)this = (unsigned int)__identifier("??_7Rva005EBCC0Object@@6BV3Slot0@@@");
        *(volatile unsigned int *)((unsigned char *)this + 0x14) = (unsigned int)__identifier("??_7Rva005EBCC0Object@@6BV3Slot1@@@");
        *(volatile unsigned int *)((unsigned char *)this + 0x18) = (unsigned int)__identifier("??_7Rva005EBCC0Object@@6BV3Slot2@@@");
    }

private:
    unsigned char m_storage[0x8e4];
};

class QuadDrawTemplateCtorShim {
public:
    void construct();
};

class QuadDrawTemplateParseShim {
public:
    void parse(INI *ini);
};

class QuadDrawTemplateAllocation {
public:
    __forceinline QuadDrawTemplateAllocation()
    {
        ((QuadDrawTemplateCtorShim *)this)->construct();
        *(volatile unsigned int *)this = (unsigned int)g_vtbl_01110E64;
        *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)g_vtbl_01110E60;
        *(volatile unsigned int *)((unsigned char *)this + 8) = (unsigned int)g_vtbl_01110E4C;
    }

private:
    unsigned char m_storage[0x0c];
};

class QuadDrawTemplateCopyCtorShim {
public:
    void construct(const void *source);
};

class QuadDrawModuleCtorShim {
public:
    void construct(TrackingPtr<ParticleSystem> &sys, const void *source);
};

class QuadDrawModuleAllocation {
public:
    __forceinline QuadDrawModuleAllocation(TrackingPtr<ParticleSystem> &sys, const void *source)
    {
        ((QuadDrawModuleCtorShim *)this)->construct(sys, source);
        *(volatile unsigned int *)this = (unsigned int)__identifier("??_7GenX005EB930@@6B@");
        *(volatile unsigned int *)((unsigned char *)this + 0x14) = (unsigned int)__identifier("??_7MidX005EB930@@6B@");
        *(volatile unsigned int *)((unsigned char *)this + 0x18) = (unsigned int)__identifier("??_7TailX005EB930@@6B@");
    }

private:
    unsigned char m_storage[0x1c];
};

class RenderObjectDrawTemplateCtorShim {
public:
    void construct();
};

class RenderObjectDrawTemplateParseShim {
public:
    void parse(INI *ini);
};

class RenderObjectDrawTemplateAllocation {
public:
    __forceinline RenderObjectDrawTemplateAllocation()
    {
        ((RenderObjectDrawTemplateCtorShim *)this)->construct();
        *(volatile unsigned int *)this = (unsigned int)&RenderObjectDrawConcrete_vtbl0;
        *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)&RenderObjectDrawConcrete_vtbl4;
        *(volatile unsigned int *)((unsigned char *)this + 8) = (unsigned int)&RenderObjectDrawConcrete_vtbl8;
    }

private:
    unsigned char m_storage[0x48];
};

class RenderObjectDrawTemplateCopyCtorShim {
public:
    void construct(const void *source);
};

class StreakDrawTemplateCtorShim {
public:
    void construct();
};

class StreakDrawModuleCtorShim {
public:
    void construct(TrackingPtr<ParticleSystem> &sys, const void *source);
};

class StreakDrawModuleAllocation {
public:
    __forceinline StreakDrawModuleAllocation(TrackingPtr<ParticleSystem> &sys, const void *source)
    {
        ((StreakDrawModuleCtorShim *)this)->construct(sys, source);
        *(volatile unsigned int *)this = (unsigned int)__identifier("??_7GenX005EB830@@6B@");
        *(volatile unsigned int *)((unsigned char *)this + 0x14) = (unsigned int)__identifier("??_7MidX005EB830@@6B@");
        *(volatile unsigned int *)((unsigned char *)this + 0x18) = (unsigned int)g_vtbl_01111DD8;
    }

private:
    unsigned char m_storage[0x1c];
};

class StreakDrawTemplateParseShim {
public:
    void parse(INI *ini);
};

class StreakDrawTemplateCopyCtorShim {
public:
    void construct(const void *source);
};

class StreakDrawTemplateAllocation {
public:
    __forceinline StreakDrawTemplateAllocation()
    {
        ((StreakDrawTemplateCtorShim *)this)->construct();
        *(volatile unsigned int *)this = (unsigned int)g_vtbl_01110E38;
        *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)g_vtbl_01110E34;
        *(volatile unsigned int *)((unsigned char *)this + 8) = (unsigned int)g_vtbl_01110E20;
    }

private:
    unsigned char m_storage[0x0c];
};

class LifeEventTemplateCtorShim {
public:
    void construct();
};

class LifeEventTemplateParseShim {
public:
    void parse(INI *ini);
};

class LifeEventTemplateCopyCtorShim {
public:
    void construct(const void *source);
};

class LifeEventModuleCtorShim {
public:
    void construct(TrackingPtr<ParticleSystem> &sys, const void *source);
};

class LifeEventModuleAllocation {
public:
    __forceinline LifeEventModuleAllocation(TrackingPtr<ParticleSystem> &sys, const void *source)
    {
        ((LifeEventModuleCtorShim *)this)->construct(sys, source);
        *(volatile unsigned int *)this = (unsigned int)__identifier("??_7Rva005ECCC0@@6BV3Slot0@@@");
        *(volatile unsigned int *)((unsigned char *)this + 0x14) = (unsigned int)__identifier("??_7Rva005ECCC0@@6BV3Slot1@@@");
        *(volatile unsigned int *)((unsigned char *)this + 0x18) = (unsigned int)__identifier("??_7Rva005ECCC0@@6BV3Slot2W@@@");
        *(volatile unsigned int *)((unsigned char *)this + 0x20) = (unsigned int)__identifier("??_7Rva005ECCC0@@6BV3Slot3@@@");
    }

private:
    unsigned char m_storage[0x40];
};

class TerrainCollisionTemplateCtorShim {
public:
    void construct();
};

class TerrainCollisionTemplateCopyCtorShim {
public:
    void construct(const void *source);
};

class TerrainCollisionTemplateParseShim {
public:
    void parse(INI *ini);
};

class TerrainCollisionModuleCtorShim {
public:
    void construct(TrackingPtr<ParticleSystem> &sys, const void *source);
};

class TerrainCollisionModuleAllocation {
public:
    __forceinline TerrainCollisionModuleAllocation(TrackingPtr<ParticleSystem> &sys, const void *source)
    {
        ((TerrainCollisionModuleCtorShim *)this)->construct(sys, source);
        *(volatile unsigned int *)this = (unsigned int)__identifier("??_7Rva005ED0D0@@6BV3Slot0@@@");
        *(volatile unsigned int *)((unsigned char *)this + 0x14) = (unsigned int)__identifier("??_7Rva005ED0D0@@6BV3Slot1@@@");
        *(volatile unsigned int *)((unsigned char *)this + 0x18) = (unsigned int)__identifier("??_7Rva005ED0D0@@6BV3Slot2W@@@");
        *(volatile unsigned int *)((unsigned char *)this + 0x20) = (unsigned int)__identifier("??_7Rva005ED0D0@@6BV3Slot3@@@");
    }

private:
    unsigned char m_storage[0x44];
};

class TerrainCollisionTemplateAllocation {
public:
    __forceinline TerrainCollisionTemplateAllocation()
    {
        ((TerrainCollisionTemplateCtorShim *)this)->construct();
        *(volatile unsigned int *)this = (unsigned int)__identifier("??_7ParticleTerrainCollisionModuleTemplate@FXParticleSystem@@6BTerrainCollisionModuleTemplate@1@@");
        *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)__identifier("??_7ParticleTerrainCollisionModuleTemplate@FXParticleSystem@@6BTerrainCollisionTemplateIfaceA@1@@");
        *(volatile unsigned int *)((unsigned char *)this + 0x0c) = (unsigned int)__identifier("??_7ParticleTerrainCollisionModuleTemplate@FXParticleSystem@@6BTerrainCollisionTemplateIfaceB@1@@");
    }

private:
    unsigned char m_storage[0x28];
};

class __declspec(novtable) TerrainCollisionTemplateIfaceA {
public:
    virtual void slot();

private:
    unsigned int m_pad;
};

class __declspec(novtable) TerrainCollisionTemplateIfaceB {
public:
    virtual void slot();
};

class ParticleTerrainCollisionModuleTemplate : public TerrainCollisionModuleTemplate,
                                               public TerrainCollisionTemplateIfaceA,
                                               public TerrainCollisionTemplateIfaceB {
private:
    unsigned char m_pad[0x18];
};

class OrthoEmissionVelocityTemplateCtorShim {
public:
    void construct();
};

class OrthoEmissionVelocityTemplateParseShim {
public:
    void parse(INI *ini);
};

class OrthoEmissionVelocityTemplateAllocation {
public:
    __forceinline OrthoEmissionVelocityTemplateAllocation()
    {
        ((OrthoEmissionVelocityTemplateCtorShim *)this)->construct();
        *(volatile unsigned int *)this = (unsigned int)g_Va011110A0;
        *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)g_Va0111109C;
        *(volatile unsigned int *)((unsigned char *)this + 8) = (unsigned int)g_Va01111088;
    }

private:
    unsigned char m_storage[0x30];
};

class RenderObjectUpdateTemplateCtorShim {
public:
    void construct();
};

class RenderObjectUpdateTemplateParseShim {
public:
    void parse(INI *ini);
};

// Open-BFME5: createTemplate(INI*) allocates the 0xA0-byte particle-template
// object, constructs its RenderObjectUpdateModuleTemplate subobject, and then
// installs the particle-template vtables over the three retail subobjects.
class RenderObjectParticleUpdateModuleTemplateAllocation {
public:
    __forceinline RenderObjectParticleUpdateModuleTemplateAllocation()
    {
        ((RenderObjectUpdateTemplateCtorShim *)this)->construct();
        *(volatile unsigned int *)this = (unsigned int)g_Va01111074;
        *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)g_Va01111070;
        *(volatile unsigned int *)((unsigned char *)this + 8) = (unsigned int)g_Va0111105C;
    }

private:
    unsigned char m_storage[0xA0];
};

class RenderObjectUpdateTemplateCopyCtorShim {
public:
    void construct(const void *source);
};

class OrthoEmissionVelocityTemplateCopyCtorShim {
public:
    void construct(const void *source);
};

class OrthoEmissionVelocityModuleCtorShim {
public:
    void construct(TrackingPtr<ParticleSystem> &sys, const void *source);
};

__forceinline void initializeOrthoEmissionVelocityModule(void *module)
{
    *(unsigned int *)module = (unsigned int)__identifier("??_7GenX005ED230@@6B@");
    *(unsigned int *)((unsigned char *)module + 0x14) = (unsigned int)__identifier("??_7MidX005ED230@@6B@");
    *(unsigned int *)((unsigned char *)module + 0x18) = (unsigned int)__identifier("??_7T1Derived_005E6580@@6BT1P2_005E3950@@@");
}

extern const char BOX_EMISSION_VOLUME_MODULE_TEMPLATE_PARSE_TABLE[];
extern const char BUTTERFLY_DRAW_MODULE_TEMPLATE_PARSE_TABLE[];
extern const char CYLINDER_EMISSION_VOLUME_MODULE_TEMPLATE_PARSE_TABLE[];
extern const char CYLINDRICAL_EMISSION_VELOCITY_MODULE_TEMPLATE_PARSE_TABLE[];
extern const char LIFE_EVENT_MODULE_TEMPLATE_PARSE_TABLE[];
extern const char LIGHTNING_DRAW_MODULE_TEMPLATE_PARSE_TABLE[];
extern const char LIGHTNING_EMISSION_MODULE_TEMPLATE_PARSE_TABLE[];
extern const char LINE_EMISSION_VOLUME_MODULE_TEMPLATE_PARSE_TABLE[];
extern const char ORTHO_EMISSION_VELOCITY_MODULE_TEMPLATE_PARSE_TABLE[];
extern const char OUTWARD_EMISSION_VELOCITY_MODULE_TEMPLATE_PARSE_TABLE[];
extern const char POINT_EMISSION_VOLUME_MODULE_TEMPLATE_PARSE_TABLE[];
extern const char QUAD_DRAW_MODULE_TEMPLATE_PARSE_TABLE[];
extern const char RENDER_OBJECT_DRAW_MODULE_TEMPLATE_PARSE_TABLE[];
extern const char RENDER_OBJECT_UPDATE_MODULE_TEMPLATE_PARSE_TABLE[];
extern const char SPHERE_EMISSION_VOLUME_MODULE_TEMPLATE_PARSE_TABLE[];
extern const char SPHERICAL_EMISSION_VELOCITY_MODULE_TEMPLATE_PARSE_TABLE[];
extern const char STREAK_DRAW_MODULE_TEMPLATE_PARSE_TABLE[];
extern const char TERRAIN_COLLISION_MODULE_TEMPLATE_PARSE_TABLE[];
extern const void *CATEGORY_MODULE_CLASS_0_VTABLE;
// ?g_01113A7C@FXParticleSystem@@3QBDB: 9 retail bytes including the NUL.
extern const char g_01113A7C[] = "IsHollow";
// ?g_01113A70@FXParticleSystem@@3QBDB: twelve retail bytes including the NUL.
extern const char g_01113A70[] = "HalfSize";
// Former ?g_0108EE10@FXParticleSystem@@3QBDB: retail 0x0108EE10 is "Radius".
// ?g_01113C94@FXParticleSystem@@3QBDB: 7 retail bytes including the NUL.
extern const char g_01113C94[] = "Length";
// Former ?g_0109F2A4@FXParticleSystem@@3QBDB: retail 0x0109F2A4 is "Offset".
// ?g_010FA90C@FXParticleSystem@@3QBDB: 7 retail bytes including the NUL.
extern const char g_010FA90C[] = "Radial";
// ?g_01114440@FXParticleSystem@@3QBDB: 10 retail bytes including the NUL.
extern const char g_01114440[] = "EventTime";
// ?g_01114434@FXParticleSystem@@3QBDB: 8 retail bytes including the NUL.
extern const char g_01114434[] = "EventFX";
// Former ?g_01114424@FXParticleSystem@@3QBDB: retail 0x01114424 is "PerParticle".
// Former ?g_01114410@FXParticleSystem@@3QBDB: retail 0x01114410 is "KillAfterEvent".
// ?g_011136D8@FXParticleSystem@@3QBDB: 8 retail bytes including the NUL.
extern const char g_011136D8[] = "OffsetX";
// ?g_011136CC@FXParticleSystem@@3QBDB: 8 retail bytes including the NUL.
extern const char g_011136CC[] = "OffsetY";
// ?g_011136C0@FXParticleSystem@@3QBDB: eight retail bytes including the NUL.
extern const char g_011136C0[] = "OffsetZ";
// ?g_011136B0@FXParticleSystem@@3QBDB: twelve retail bytes including the NUL.
extern const char g_011136B0[] = "MultiChance";
// ?g_011136A0@FXParticleSystem@@3QBDB: 12 retail bytes including the NUL.
extern const char g_011136A0[] = "TileTexture";
// ?g_01113E20@FXParticleSystem@@3QBDB: 11 retail bytes including the NUL.
extern const char g_01113E20[] = "StartPoint";
// ?g_01113E14@FXParticleSystem@@3QBDB: 9 retail bytes including the NUL.
extern const char g_01113E14[] = "EndPoint";
// ?g_010F1A0C@FXParticleSystem@@3QBDB: 11 retail bytes including the NUL.
extern const char g_010F1A0C[] = "Amplitude1";
// ?g_011142EC@FXParticleSystem@@3QBDB: 11 retail bytes including the NUL.
extern const char g_011142EC[] = "Frequency1";
// ?g_011142E4@FXParticleSystem@@3QBDB: 7 retail bytes including the NUL.
extern const char g_011142E4[] = "Phase1";
// ?g_010F19FC@FXParticleSystem@@3QBDB: 11 retail bytes including the NUL.
extern const char g_010F19FC[] = "Amplitude2";
// ?g_011142D4@FXParticleSystem@@3QBDB: 11 retail bytes including the NUL.
extern const char g_011142D4[] = "Frequency2";
// Former ?g_011142CC@FXParticleSystem@@3QBDB: retail 0x011142CC is "Phase2".
// ?g_011142BC@FXParticleSystem@@3QBDB: 11 retail bytes including the NUL.
extern const char g_011142BC[] = "Amplitude3";
// ?g_011142AC@FXParticleSystem@@3QBDB: 11 retail bytes including the NUL.
extern const char g_011142AC[] = "Frequency3";
// ?g_011142A4@FXParticleSystem@@3QBDB: 7 retail bytes including the NUL.
extern const char g_011142A4[] = "Phase3";
// ?g_010A141C@FXParticleSystem@@3QBDB: 2 retail bytes including the NUL.
extern const char g_010A141C[] = "Y";
extern const char g_Va010AF400[];
// ?g_0109D84C@FXParticleSystem@@3QBDB: 6 retail bytes including the NUL.
extern const char g_0109D84C[] = "Speed";
// ?g_01113FD4@FXParticleSystem@@3QBDB: 11 retail bytes including the NUL.
extern const char g_01113FD4[] = "OtherSpeed";
extern const char g_01113894[] = "MultiRenderObjects";
extern const char g_01113884[] = "RenderGroup1";
extern const char g_01113874[] = "NumObjects1";
extern const char g_01113868[] = "Percent1";
// ?g_0111385C@FXParticleSystem@@3QBDB: 8 retail bytes including the NUL.
extern const char g_0111385C[] = "Shader1";
extern const char g_0111384C[] = "RenderGroup2";
extern const char g_0111383C[] = "NumObjects2";
extern const char g_01113830[] = "Percent2";
// ?g_01113824@FXParticleSystem@@3QBDB: 8 retail bytes including the NUL.
extern const char g_01113824[] = "Shader2";
extern const char g_01113814[] = "RenderGroup3";
extern const char g_01113804[] = "NumObjects3";
extern const char g_011137F8[];
extern const char g_011137EC[] = "Shader3";
// ?g_011137D0@FXParticleSystem@@3QBDB: 23 retail bytes including the NUL.
extern const char g_011137D0[] = "SinkOnTerrainCollision";
// Former ?g_010A6938@FXParticleSystem@@3QBDB: retail 0x010A6938 is "SinkRate".
// Former ?g_01114A90@FXParticleSystem@@3QBDB: retail 0x01114A90 is "StartSizeX".
// Former ?g_01114A80@FXParticleSystem@@3QBDB: retail 0x01114A80 is "StartSizeY".
// Former ?g_01114A70@FXParticleSystem@@3QBDB: retail 0x01114A70 is "StartSizeZ".
// Former ?g_01114A64@FXParticleSystem@@3QBDB: retail 0x01114A64 is "SizeRateX".
// Former ?g_01114A58@FXParticleSystem@@3QBDB: retail 0x01114A58 is "SizeRateY".
// Former ?g_01114A4C@FXParticleSystem@@3QBDB: retail 0x01114A4C is "SizeRateZ".
// Former ?g_01114A3C@FXParticleSystem@@3QBDB: retail 0x01114A3C is "SizeDampingX".
// Former ?g_01114A2C@FXParticleSystem@@3QBDB: retail 0x01114A2C is "SizeDampingY".
// Former ?g_01114A1C@FXParticleSystem@@3QBDB: retail 0x01114A1C is "SizeDampingZ".
// Former ?g_01114930@FXParticleSystem@@3QBDB: retail 0x01114930 is "AngleZ".
// Former ?g_01114920@FXParticleSystem@@3QBDB: retail 0x01114920 is "AngularRateZ".
// Former ?g_0111490C@FXParticleSystem@@3QBDB: retail 0x0111490C is "AngularDamping".
// Former ?g_01114900@FXParticleSystem@@3QBDB: retail 0x01114900 is "Rotation".
// ?g_01114504@FXParticleSystem@@3QBDB: 13 retail bytes including the NUL.
extern const char g_01114504[] = "HeightOffset";
// ?g_011144EC@FXParticleSystem@@3QBDB: 18 retail bytes including the NUL.
extern const char g_011144EC[] = "OrientFXToTerrain";
extern const char *const RotationTypeNames[];
// ?g_01110838@FXParticleSystem@@3QBDB: retail 0x01110838 is ??_7?$CategoryModuleClass@$00@FXParticleSystem@@6B@
#define g_01110838 __identifier("??_7?$CategoryModuleClass@$00@FXParticleSystem@@6B@")
// retired debt: ?g_0111085C@FXParticleSystem@@3QBDB replaced with ??_7?$CategoryModuleClass@$01@FXParticleSystem@@6B@
#define g_0111085C __identifier("??_7?$CategoryModuleClass@$01@FXParticleSystem@@6B@")
// retired debt ?g_01110850@FXParticleSystem@@3QBDB: retail 0x01110850 is ??_7?$CategoryModuleClass@$02@FXParticleSystem@@6B@
#define g_01110850 __identifier("??_7?$CategoryModuleClass@$02@FXParticleSystem@@6B@")
// ?g_01110820@FXParticleSystem@@3QBDB: retail 0x01110820 is ??_7?$CategoryModuleClass@$05@FXParticleSystem@@6B@
#define g_01110820 __identifier("??_7?$CategoryModuleClass@$05@FXParticleSystem@@6B@")
// ?g_01110868@FXParticleSystem@@3QBDB: retail 0x01110868 is ??_7?$CategoryModuleClass@$06@FXParticleSystem@@6B@
#define g_01110868 __identifier("??_7?$CategoryModuleClass@$06@FXParticleSystem@@6B@")
// retired debt ?g_01110880@FXParticleSystem@@3QBDB: retail 0x01110880 is ??_7?$CategoryModuleClass@$03@FXParticleSystem@@6B@
#define g_01110880 __identifier("??_7?$CategoryModuleClass@$03@FXParticleSystem@@6B@")
// ?g_0111088C@FXParticleSystem@@3QBDB: retail 0x0111088C is ??_7?$CategoryModuleClass@$04@FXParticleSystem@@6B@
#define g_0111088C __identifier("??_7?$CategoryModuleClass@$04@FXParticleSystem@@6B@")
// retired debt: ?g_01110874@FXParticleSystem@@3QBDB replaced with ??_7?$CategoryModuleClass@$07@FXParticleSystem@@6B@
#define g_01110874 __identifier("??_7?$CategoryModuleClass@$07@FXParticleSystem@@6B@")
extern void **defaultModuleTag0SourceAt8;
extern void **defaultModuleTag0SourceAt4;
extern void **defaultModuleTag1SourceAt8;
extern void **defaultModuleTag1SourceAt4;
extern void **defaultModuleTag2SourceAt8;
extern void **defaultModuleTag2SourceAt4;
extern void **defaultModuleTag3SourceAt8;
extern void **defaultModuleTag3SourceAt4;
extern void **defaultModuleTag6SourceAt8;
extern void **defaultModuleTag6SourceAt4;
extern void **defaultModuleTag7SourceAt8;
extern void **defaultModuleTag7SourceAt4;
extern void **renderObjectUpdateSourceAt4;
extern void **renderObjectUpdateSourceAt8;
extern void **cylindricalEmissionVelocitySourceAt4;
extern void **cylindricalEmissionVelocitySourceAt8;
extern void **hemisphericalEmissionVelocitySourceAt4;
extern void **hemisphericalEmissionVelocitySourceAt8;
extern void **outwardEmissionVelocitySourceAt4;
extern void **outwardEmissionVelocitySourceAt8;
extern void **sphericalEmissionVelocitySourceAt4;
extern void **sphericalEmissionVelocitySourceAt8;
extern void **boxEmissionVolumeSourceAt4;
extern void **boxEmissionVolumeSourceAt8;
extern void **cylinderEmissionVolumeSourceAt4;
extern void **cylinderEmissionVolumeSourceAt8;
extern void **lightningEmissionSourceAt4;
extern void **lightningEmissionSourceAt8;
extern void **lineEmissionVolumeSourceAt4;
extern void **lineEmissionVolumeSourceAt8;
extern void **sphereEmissionVolumeSourceAt4;
extern void **sphereEmissionVolumeSourceAt8;
extern void **butterflyDrawSourceAt4;
extern void **butterflyDrawSourceAt8;
extern void **lightningDrawSourceAt4;
extern void **lightningDrawSourceAt8;
extern void **quadDrawSourceAt4;
extern void **quadDrawSourceAt8;
extern void **renderObjectDrawSourceAt4;
extern void **renderObjectDrawSourceAt8;
extern void **streakDrawSourceAt4;
extern void **streakDrawSourceAt8;
extern void **lifeEventSourceAt4;
extern void **lifeEventSourceAt8;
extern void **terrainCollisionSourceAt4;
extern void **terrainCollisionSourceAt8;
extern void **orthoEmissionVelocitySourceAt8;
extern void **orthoEmissionVelocitySourceAt4;
extern void **pointEmissionVolumeSourceAt8;
extern void **pointEmissionVolumeSourceAt4;
// Link debt: the retail globals this TU addresses by name. Each name and
extern void *defaultModuleTag0Vtable[];
extern void *defaultModuleTag1Vtable[];
extern void *defaultModuleTag2Vtable[];
extern void *defaultModuleTag3Vtable[];
extern void *defaultModuleTag6Vtable[];
extern void *defaultModuleTag7Vtable[];
extern void *renderObjectUpdateVtable[];
extern void *cylindricalEmissionVelocityVtable[];
extern void *hemisphericalEmissionVelocityVtable[];
extern void *outwardEmissionVelocityVtable[];
extern void *sphericalEmissionVelocityVtable[];
extern void *boxEmissionVolumeVtable[];
extern void *cylinderEmissionVolumeVtable[];
extern void *lightningEmissionVtable[];
extern void *lineEmissionVolumeVtable[];
extern void *sphereEmissionVolumeVtable[];
extern void *butterflyDrawVtable[];
extern void *lightningDrawVtable[];
extern void *quadDrawVtable[];
extern void *renderObjectDrawVtable[];
extern void *streakDrawVtable[];
extern void *lifeEventVtable[];
extern void *terrainCollisionVtable[];
extern void *orthoEmissionVelocityVtable[];
extern void *pointEmissionVolumeVtable[];

// ??0?$ConcreteModuleClass@V?$DefaultModuleTag@$0A@@FXParticleSystem@@@FXParticleSystem@@AAE@XZ
ConcreteModuleClass<DefaultModuleTag<0> >::ConcreteModuleClass()
{
    const void *first = *reinterpret_cast<void **>(defaultModuleTag0SourceAt8);
    void **self = reinterpret_cast<void **>(this);
    const void *second = *reinterpret_cast<void **>(defaultModuleTag0SourceAt4);
    *reinterpret_cast<void **>(&CategoryModuleClass<0>::s_defaultModule) = this;
    self[0] = ( void *)&CATEGORY_MODULE_CLASS_0_VTABLE;
    self[1] = (void *)second;
    self[2] = (void *)first;
    self[3] = *reinterpret_cast<void **>(&CategoryModuleClass<0>::s_firstList);
    *reinterpret_cast<void **>(&CategoryModuleClass<0>::s_firstList) = this;
    self[0] = ( void *)defaultModuleTag0Vtable;
}

ConcreteModuleClass<DefaultModuleTag<0> >::~ConcreteModuleClass()
{
    *(const void **)this = &CATEGORY_MODULE_CLASS_0_VTABLE;
}

// ?getClass@?$ConcreteModuleTemplate@V?$DefaultModuleTag@$0A@@FXParticleSystem@@@FXParticleSystem@@UBEABV?$ConcreteModuleClass@V?$DefaultModuleTag@$0A@@FXParticleSystem@@@2@XZ
const ConcreteModuleClass<DefaultModuleTag<0> > &ConcreteModuleTemplate<DefaultModuleTag<0> >::getClass() const
{
    return ConcreteModuleClass<DefaultModuleTag<0> >::getInstance();
}

// ?getInstance@?$ConcreteModuleClass@V?$DefaultModuleTag@$0A@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ
// The named data-bearing definition lives in
// DefaultModuleTag0ConcreteModuleClassGetInstance.cpp; the constructor and destructor
// above remain here as independently matched bulk-TU members.

// ??0?$ConcreteModuleClass@V?$DefaultModuleTag@$00@FXParticleSystem@@@FXParticleSystem@@AAE@XZ
ConcreteModuleClass<DefaultModuleTag<1> >::ConcreteModuleClass()
{
    const void *first = *reinterpret_cast<void **>(defaultModuleTag1SourceAt8);
    void **self = reinterpret_cast<void **>(this);
    const void *second = *reinterpret_cast<void **>(defaultModuleTag1SourceAt4);
    *reinterpret_cast<void **>(&CategoryModuleClass<1>::s_defaultModule) = this;
    self[0] = ( void *)g_01110838;
    self[1] = (void *)second;
    self[2] = (void *)first;
    self[3] = *reinterpret_cast<void **>(&CategoryModuleClass<1>::s_firstList);
    *reinterpret_cast<void **>(&CategoryModuleClass<1>::s_firstList) = this;
    self[0] = ( void *)defaultModuleTag1Vtable;
}

// ??1?$ConcreteModuleClass@V?$DefaultModuleTag@$00@FXParticleSystem@@@FXParticleSystem@@QAE@XZ
ConcreteModuleClass<DefaultModuleTag<1> >::~ConcreteModuleClass()
{
    *(const void **)this = (const void *)g_01110838;
}

// ?getClass@?$ConcreteModuleTemplate@V?$DefaultModuleTag@$00@FXParticleSystem@@@FXParticleSystem@@UBEABV?$ConcreteModuleClass@V?$DefaultModuleTag@$00@FXParticleSystem@@@2@XZ
const ConcreteModuleClass<DefaultModuleTag<1> > &ConcreteModuleTemplate<DefaultModuleTag<1> >::getClass() const
{
    return ConcreteModuleClass<DefaultModuleTag<1> >::getInstance();
}

// ?getInstance@?$ConcreteModuleClass@V?$DefaultModuleTag@$00@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ
// The named data-bearing definition lives in
// DefaultModuleTag1ConcreteModuleClassGetInstance.cpp; the constructor and destructor
// above remain here as independently matched bulk-TU members.

// ??0?$ConcreteModuleClass@V?$DefaultModuleTag@$01@FXParticleSystem@@@FXParticleSystem@@AAE@XZ
ConcreteModuleClass<DefaultModuleTag<2> >::ConcreteModuleClass()
{
    const void *first = *reinterpret_cast<void **>(defaultModuleTag2SourceAt8);
    void **self = reinterpret_cast<void **>(this);
    const void *second = *reinterpret_cast<void **>(defaultModuleTag2SourceAt4);
    *reinterpret_cast<void **>(&CategoryModuleClass<2>::s_defaultModule) = this;
    self[0] = ( void *)g_0111085C;
    self[1] = (void *)second;
    self[2] = (void *)first;
    self[3] = *reinterpret_cast<void **>(&CategoryModuleClass<2>::s_firstList);
    *reinterpret_cast<void **>(&CategoryModuleClass<2>::s_firstList) = this;
    self[0] = ( void *)defaultModuleTag2Vtable;
}

// ??1?$ConcreteModuleClass@V?$DefaultModuleTag@$01@FXParticleSystem@@@FXParticleSystem@@QAE@XZ
ConcreteModuleClass<DefaultModuleTag<2> >::~ConcreteModuleClass()
{
    *(const void **)this = (const void *)g_0111085C;
}

// ?getClass@?$ConcreteModuleTemplate@V?$DefaultModuleTag@$01@FXParticleSystem@@@FXParticleSystem@@UBEABV?$ConcreteModuleClass@V?$DefaultModuleTag@$01@FXParticleSystem@@@2@XZ
const ConcreteModuleClass<DefaultModuleTag<2> > &ConcreteModuleTemplate<DefaultModuleTag<2> >::getClass() const
{
    return ConcreteModuleClass<DefaultModuleTag<2> >::getInstance();
}

// ?getInstance@?$ConcreteModuleClass@V?$DefaultModuleTag@$01@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ
// The named data-bearing definition lives in
// DefaultModuleTag2ConcreteModuleClassGetInstance.cpp; the constructor and destructor
// above remain here as independently matched bulk-TU members.

// ??0?$ConcreteModuleClass@V?$DefaultModuleTag@$02@FXParticleSystem@@@FXParticleSystem@@AAE@XZ
ConcreteModuleClass<DefaultModuleTag<3> >::ConcreteModuleClass()
{
    const void *first = *reinterpret_cast<void **>(defaultModuleTag3SourceAt8);
    void **self = reinterpret_cast<void **>(this);
    const void *second = *reinterpret_cast<void **>(defaultModuleTag3SourceAt4);
    *reinterpret_cast<void **>(&CategoryModuleClass<3>::s_defaultModule) = this;
    self[0] = ( void *)g_01110850;
    self[1] = (void *)second;
    self[2] = (void *)first;
    self[3] = *reinterpret_cast<void **>(&CategoryModuleClass<3>::s_firstList);
    *reinterpret_cast<void **>(&CategoryModuleClass<3>::s_firstList) = this;
    self[0] = ( void *)defaultModuleTag3Vtable;
}

// ??1?$ConcreteModuleClass@V?$DefaultModuleTag@$02@FXParticleSystem@@@FXParticleSystem@@QAE@XZ
ConcreteModuleClass<DefaultModuleTag<3> >::~ConcreteModuleClass()
{
    *(const void **)this = (const void *)g_01110850;
}

// ?getClass@?$ConcreteModuleTemplate@V?$DefaultModuleTag@$02@FXParticleSystem@@@FXParticleSystem@@UBEABV?$ConcreteModuleClass@V?$DefaultModuleTag@$02@FXParticleSystem@@@2@XZ
const ConcreteModuleClass<DefaultModuleTag<3> > &ConcreteModuleTemplate<DefaultModuleTag<3> >::getClass() const
{
    return ConcreteModuleClass<DefaultModuleTag<3> >::getInstance();
}

// ?getInstance@?$ConcreteModuleClass@V?$DefaultModuleTag@$02@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ
// The named data-bearing definition lives in
// DefaultModuleTag3ConcreteModuleClassGetInstance.cpp; the constructor and destructor
// above remain here as independently matched bulk-TU members.

// ??0?$ConcreteModuleClass@V?$DefaultModuleTag@$05@FXParticleSystem@@@FXParticleSystem@@AAE@XZ
ConcreteModuleClass<DefaultModuleTag<6> >::ConcreteModuleClass()
{
    const void *first = *reinterpret_cast<void **>(defaultModuleTag6SourceAt8);
    void **self = reinterpret_cast<void **>(this);
    const void *second = *reinterpret_cast<void **>(defaultModuleTag6SourceAt4);
    *reinterpret_cast<void **>(&CategoryModuleClass<6>::s_defaultModule) = this;
    self[0] = ( void *)g_01110820;
    self[1] = (void *)second;
    self[2] = (void *)first;
    self[3] = *reinterpret_cast<void **>(&CategoryModuleClass<6>::s_firstList);
    *reinterpret_cast<void **>(&CategoryModuleClass<6>::s_firstList) = this;
    self[0] = ( void *)defaultModuleTag6Vtable;
}

// ??1?$ConcreteModuleClass@V?$DefaultModuleTag@$05@FXParticleSystem@@@FXParticleSystem@@QAE@XZ
ConcreteModuleClass<DefaultModuleTag<6> >::~ConcreteModuleClass()
{
    *(const void **)this = (const void *)g_01110820;
}

// ?getClass@?$ConcreteModuleTemplate@V?$DefaultModuleTag@$05@FXParticleSystem@@@FXParticleSystem@@UBEABV?$ConcreteModuleClass@V?$DefaultModuleTag@$05@FXParticleSystem@@@2@XZ
const ConcreteModuleClass<DefaultModuleTag<6> > &ConcreteModuleTemplate<DefaultModuleTag<6> >::getClass() const
{
    return ConcreteModuleClass<DefaultModuleTag<6> >::getInstance();
}

// ?getInstance@?$ConcreteModuleClass@V?$DefaultModuleTag@$05@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ
// The named data-bearing definition lives in
// DefaultModuleTag6ConcreteModuleClassGetInstance.cpp; the constructor and destructor
// above remain here as independently matched bulk-TU members.

// ??0?$ConcreteModuleClass@V?$DefaultModuleTag@$06@FXParticleSystem@@@FXParticleSystem@@AAE@XZ
ConcreteModuleClass<DefaultModuleTag<7> >::ConcreteModuleClass()
{
    const void *first = *reinterpret_cast<void **>(defaultModuleTag7SourceAt8);
    void **self = reinterpret_cast<void **>(this);
    const void *second = *reinterpret_cast<void **>(defaultModuleTag7SourceAt4);
    *reinterpret_cast<void **>(&CategoryModuleClass<7>::s_defaultModule) = this;
    self[0] = ( void *)g_01110868;
    self[1] = (void *)second;
    self[2] = (void *)first;
    self[3] = *reinterpret_cast<void **>(&CategoryModuleClass<7>::s_firstList);
    *reinterpret_cast<void **>(&CategoryModuleClass<7>::s_firstList) = this;
    self[0] = ( void *)defaultModuleTag7Vtable;
}

// ??1?$ConcreteModuleClass@V?$DefaultModuleTag@$06@FXParticleSystem@@@FXParticleSystem@@QAE@XZ
ConcreteModuleClass<DefaultModuleTag<7> >::~ConcreteModuleClass()
{
    *(const void **)this = (const void *)g_01110868;
}

// ?getClass@?$ConcreteModuleTemplate@V?$DefaultModuleTag@$06@FXParticleSystem@@@FXParticleSystem@@UBEABV?$ConcreteModuleClass@V?$DefaultModuleTag@$06@FXParticleSystem@@@2@XZ
const ConcreteModuleClass<DefaultModuleTag<7> > &ConcreteModuleTemplate<DefaultModuleTag<7> >::getClass() const
{
    return ConcreteModuleClass<DefaultModuleTag<7> >::getInstance();
}

// ?getInstance@?$ConcreteModuleClass@V?$DefaultModuleTag@$06@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ
// The named data-bearing definition lives in
// DefaultModuleTag7ConcreteModuleClassGetInstance.cpp; the constructor and destructor
// above remain here as independently matched bulk-TU members.

// ??0?$ConcreteModuleClass@V?$ModuleTag@$01$E?RENDEROBJECT_UPDATE_MODULE_KEY@FXParticleSystem@@3QBDB$E?RENDEROBJECT_UPDATE_MODULE_NAME@2@3QBDBVRenderObjectUpdateModule@2@VRenderObjectUpdateModuleTemplate@2@VRenderObjectParticleUpdateModule@2@VRenderObjectParticleUpdateModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@AAE@XZ
ConcreteModuleClass<ModuleTag<2, RENDEROBJECT_UPDATE_MODULE_KEY, RENDEROBJECT_UPDATE_MODULE_NAME, RenderObjectUpdateModule, RenderObjectUpdateModuleTemplate, RenderObjectParticleUpdateModule, RenderObjectParticleUpdateModuleTemplate> >::ConcreteModuleClass()
{
    const void *first = *reinterpret_cast<void **>(renderObjectUpdateSourceAt4);
    void **slots = reinterpret_cast<void **>(this);
    const void *second = *reinterpret_cast<void **>(renderObjectUpdateSourceAt8);
    slots[0] = ( void *)g_0111085C;
    slots[1] = (void *)second;
    slots[2] = (void *)first;
    slots[3] = *reinterpret_cast<void **>(&CategoryModuleClass<2>::s_firstList);
    *reinterpret_cast<void **>(&CategoryModuleClass<2>::s_firstList) = this;
    slots[0] = ( void *)renderObjectUpdateVtable;
}

// ??1?$ConcreteModuleClass@V?$ModuleTag@$01$E?RENDEROBJECT_UPDATE_MODULE_KEY@FXParticleSystem@@3QBDB$E?RENDEROBJECT_UPDATE_MODULE_NAME@2@3QBDBVRenderObjectUpdateModule@2@VRenderObjectUpdateModuleTemplate@2@VRenderObjectParticleUpdateModule@2@VRenderObjectParticleUpdateModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@QAE@XZ
ConcreteModuleClass<ModuleTag<2, RENDEROBJECT_UPDATE_MODULE_KEY, RENDEROBJECT_UPDATE_MODULE_NAME, RenderObjectUpdateModule, RenderObjectUpdateModuleTemplate, RenderObjectParticleUpdateModule, RenderObjectParticleUpdateModuleTemplate> >::~ConcreteModuleClass()
{
    *(const void **)this = (const void *)g_0111085C;
}

// ?createTemplate@?$ConcreteModuleClass@V?$ModuleTag@$01$E?RENDEROBJECT_UPDATE_MODULE_KEY@FXParticleSystem@@3QBDB$E?RENDEROBJECT_UPDATE_MODULE_NAME@2@3QBDBVRenderObjectUpdateModule@2@VRenderObjectUpdateModuleTemplate@2@VRenderObjectParticleUpdateModule@2@VRenderObjectParticleUpdateModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVRenderObjectUpdateModuleTemplate@2@PAVINI@@@Z
RenderObjectUpdateModuleTemplate *ConcreteModuleClass<ModuleTag<2, RENDEROBJECT_UPDATE_MODULE_KEY, RENDEROBJECT_UPDATE_MODULE_NAME, RenderObjectUpdateModule, RenderObjectUpdateModuleTemplate, RenderObjectParticleUpdateModule, RenderObjectParticleUpdateModuleTemplate> >::createTemplate(INI *ini) const
{
    std::auto_ptr<RenderObjectUpdateModuleTemplate> moduleTemplate(
        (RenderObjectUpdateModuleTemplate *)new RenderObjectParticleUpdateModuleTemplateAllocation);
    ((RenderObjectUpdateTemplateParseShim *)moduleTemplate.get())->parse(ini);
    return moduleTemplate.release();
}

// ?createTemplate@?$ConcreteModuleClass@V?$ModuleTag@$01$E?RENDEROBJECT_UPDATE_MODULE_KEY@FXParticleSystem@@3QBDB$E?RENDEROBJECT_UPDATE_MODULE_NAME@2@3QBDBVRenderObjectUpdateModule@2@VRenderObjectUpdateModuleTemplate@2@VRenderObjectParticleUpdateModule@2@VRenderObjectParticleUpdateModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVRenderObjectUpdateModuleTemplate@2@XZ
RenderObjectUpdateModuleTemplate *ConcreteModuleClass<ModuleTag<2, RENDEROBJECT_UPDATE_MODULE_KEY, RENDEROBJECT_UPDATE_MODULE_NAME, RenderObjectUpdateModule, RenderObjectUpdateModuleTemplate, RenderObjectParticleUpdateModule, RenderObjectParticleUpdateModuleTemplate> >::createTemplate() const
{
    return (RenderObjectUpdateModuleTemplate *)new RenderObjectParticleUpdateModuleTemplateAllocation;
}

// ?getClass@?$ConcreteModuleTemplate@V?$ModuleTag@$01$E?RENDEROBJECT_UPDATE_MODULE_KEY@FXParticleSystem@@3QBDB$E?RENDEROBJECT_UPDATE_MODULE_NAME@2@3QBDBVRenderObjectUpdateModule@2@VRenderObjectUpdateModuleTemplate@2@VRenderObjectParticleUpdateModule@2@VRenderObjectParticleUpdateModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@UBEABV?$ConcreteModuleClass@V?$ModuleTag@$01$E?RENDEROBJECT_UPDATE_MODULE_KEY@FXParticleSystem@@3QBDB$E?RENDEROBJECT_UPDATE_MODULE_NAME@2@3QBDBVRenderObjectUpdateModule@2@VRenderObjectUpdateModuleTemplate@2@VRenderObjectParticleUpdateModule@2@VRenderObjectParticleUpdateModuleTemplate@2@@FXParticleSystem@@@2@XZ
const ConcreteModuleClass<ModuleTag<2, RENDEROBJECT_UPDATE_MODULE_KEY, RENDEROBJECT_UPDATE_MODULE_NAME, RenderObjectUpdateModule, RenderObjectUpdateModuleTemplate, RenderObjectParticleUpdateModule, RenderObjectParticleUpdateModuleTemplate> > &ConcreteModuleTemplate<ModuleTag<2, RENDEROBJECT_UPDATE_MODULE_KEY, RENDEROBJECT_UPDATE_MODULE_NAME, RenderObjectUpdateModule, RenderObjectUpdateModuleTemplate, RenderObjectParticleUpdateModule, RenderObjectParticleUpdateModuleTemplate> >::getClass() const
{
    return ConcreteModuleClass<ModuleTag<2, RENDEROBJECT_UPDATE_MODULE_KEY, RENDEROBJECT_UPDATE_MODULE_NAME, RenderObjectUpdateModule, RenderObjectUpdateModuleTemplate, RenderObjectParticleUpdateModule, RenderObjectParticleUpdateModuleTemplate> >::getInstance();
}

// The named data-bearing definition lives in
// RenderObjectUpdateConcreteModuleClassGetInstance.cpp; the constructor and
// destructor above remain here as independently matched bulk-TU members.

// ??0?$ConcreteModuleClass@V?$ModuleTag@$03$E?CYLINDRICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?CYLINDRICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVCylindricalEmissionVelocityModule@2@VCylindricalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@AAE@XZ
ConcreteModuleClass<ModuleTag<4, CYLINDRICAL_EMISSION_VELOCITY_MODULE_KEY, CYLINDRICAL_EMISSION_VELOCITY_MODULE_NAME, CylindricalEmissionVelocityModule, CylindricalEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > >::ConcreteModuleClass()
{
    const void *first = *reinterpret_cast<void **>(cylindricalEmissionVelocitySourceAt4);
    void **slots = reinterpret_cast<void **>(this);
    const void *second = *reinterpret_cast<void **>(cylindricalEmissionVelocitySourceAt8);
    slots[0] = ( void *)g_01110880;
    slots[1] = (void *)second;
    slots[2] = (void *)first;
    slots[3] = *reinterpret_cast<void **>(&CategoryModuleClass<4>::s_firstList);
    *reinterpret_cast<void **>(&CategoryModuleClass<4>::s_firstList) = this;
    slots[0] = ( void *)cylindricalEmissionVelocityVtable;
}

// ??1?$ConcreteModuleClass@V?$ModuleTag@$03$E?CYLINDRICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?CYLINDRICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVCylindricalEmissionVelocityModule@2@VCylindricalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@QAE@XZ
ConcreteModuleClass<ModuleTag<4, CYLINDRICAL_EMISSION_VELOCITY_MODULE_KEY, CYLINDRICAL_EMISSION_VELOCITY_MODULE_NAME, CylindricalEmissionVelocityModule, CylindricalEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > >::~ConcreteModuleClass()
{
    *(const void **)this = (const void *)g_01110880;
}

// ?createTemplate@?$ConcreteModuleClass@V?$ModuleTag@$03$E?CYLINDRICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?CYLINDRICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVCylindricalEmissionVelocityModule@2@VCylindricalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVCylindricalEmissionVelocityModuleTemplate@2@PAVINI@@@Z
CylindricalEmissionVelocityModuleTemplate *ConcreteModuleClass<ModuleTag<4, CYLINDRICAL_EMISSION_VELOCITY_MODULE_KEY, CYLINDRICAL_EMISSION_VELOCITY_MODULE_NAME, CylindricalEmissionVelocityModule, CylindricalEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > >::createTemplate(INI *ini) const
{
    std::auto_ptr<CylindricalEmissionVelocityModuleTemplate> moduleTemplate(
        (CylindricalEmissionVelocityModuleTemplate *)new CylindricalEmissionVelocityTemplateAllocation);
    ((CylindricalEmissionVelocityTemplateParseShim *)moduleTemplate.get())->parse(ini);
    return moduleTemplate.release();
}

// ?createTemplate@?$ConcreteModuleClass@V?$ModuleTag@$03$E?CYLINDRICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?CYLINDRICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVCylindricalEmissionVelocityModule@2@VCylindricalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVCylindricalEmissionVelocityModuleTemplate@2@XZ
CylindricalEmissionVelocityModuleTemplate *ConcreteModuleClass<ModuleTag<4, CYLINDRICAL_EMISSION_VELOCITY_MODULE_KEY, CYLINDRICAL_EMISSION_VELOCITY_MODULE_NAME, CylindricalEmissionVelocityModule, CylindricalEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > >::createTemplate() const
{
    return (CylindricalEmissionVelocityModuleTemplate *)new CylindricalEmissionVelocityTemplateAllocation;
}

// ?getClass@?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?CYLINDRICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?CYLINDRICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVCylindricalEmissionVelocityModule@2@VCylindricalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@UBEABV?$ConcreteModuleClass@V?$ModuleTag@$03$E?CYLINDRICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?CYLINDRICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVCylindricalEmissionVelocityModule@2@VCylindricalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@2@XZ
const ConcreteModuleClass<ModuleTag<4, CYLINDRICAL_EMISSION_VELOCITY_MODULE_KEY, CYLINDRICAL_EMISSION_VELOCITY_MODULE_NAME, CylindricalEmissionVelocityModule, CylindricalEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > > &ConcreteModuleTemplate<ModuleTag<4, CYLINDRICAL_EMISSION_VELOCITY_MODULE_KEY, CYLINDRICAL_EMISSION_VELOCITY_MODULE_NAME, CylindricalEmissionVelocityModule, CylindricalEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > >::getClass() const
{
    return ConcreteModuleClass<ModuleTag<4, CYLINDRICAL_EMISSION_VELOCITY_MODULE_KEY, CYLINDRICAL_EMISSION_VELOCITY_MODULE_NAME, CylindricalEmissionVelocityModule, CylindricalEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > >::getInstance();
}

// The named data-bearing definition lives in
// CylindricalEmissionVelocityConcreteModuleClassGetInstance.cpp; the
// constructor and destructor above remain here as independently matched
// bulk-TU members.

// ??0?$ConcreteModuleClass@V?$ModuleTag@$03$E?HEMISPHERICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?HEMISPHERICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVHemisphericalEmissionVelocityModule@2@VHemisphericalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@AAE@XZ
ConcreteModuleClass<ModuleTag<4, HEMISPHERICAL_EMISSION_VELOCITY_MODULE_KEY, HEMISPHERICAL_EMISSION_VELOCITY_MODULE_NAME, HemisphericalEmissionVelocityModule, HemisphericalEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > >::ConcreteModuleClass()
{
    const void *first = *reinterpret_cast<void **>(hemisphericalEmissionVelocitySourceAt4);
    void **slots = reinterpret_cast<void **>(this);
    const void *second = *reinterpret_cast<void **>(hemisphericalEmissionVelocitySourceAt8);
    slots[0] = ( void *)g_01110880;
    slots[1] = (void *)second;
    slots[2] = (void *)first;
    slots[3] = *reinterpret_cast<void **>(&CategoryModuleClass<4>::s_firstList);
    *reinterpret_cast<void **>(&CategoryModuleClass<4>::s_firstList) = this;
    slots[0] = ( void *)hemisphericalEmissionVelocityVtable;
}

// ??1?$ConcreteModuleClass@V?$ModuleTag@$03$E?HEMISPHERICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?HEMISPHERICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVHemisphericalEmissionVelocityModule@2@VHemisphericalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@QAE@XZ
ConcreteModuleClass<ModuleTag<4, HEMISPHERICAL_EMISSION_VELOCITY_MODULE_KEY, HEMISPHERICAL_EMISSION_VELOCITY_MODULE_NAME, HemisphericalEmissionVelocityModule, HemisphericalEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > >::~ConcreteModuleClass()
{
    *(const void **)this = (const void *)g_01110880;
}

// ?createTemplate@?$ConcreteModuleClass@V?$ModuleTag@$03$E?HEMISPHERICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?HEMISPHERICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVHemisphericalEmissionVelocityModule@2@VHemisphericalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVHemisphericalEmissionVelocityModuleTemplate@2@PAVINI@@@Z
HemisphericalEmissionVelocityModuleTemplate *ConcreteModuleClass<ModuleTag<4, HEMISPHERICAL_EMISSION_VELOCITY_MODULE_KEY, HEMISPHERICAL_EMISSION_VELOCITY_MODULE_NAME, HemisphericalEmissionVelocityModule, HemisphericalEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > >::createTemplate(INI *ini) const
{
    std::auto_ptr<HemisphericalEmissionVelocityModuleTemplate> moduleTemplate(
        (HemisphericalEmissionVelocityModuleTemplate *)new HemisphericalEmissionVelocityTemplateAllocation);
    ((HemisphericalEmissionVelocityTemplateParseShim *)moduleTemplate.get())->parse(ini);
    return moduleTemplate.release();
}

// ?createTemplate@?$ConcreteModuleClass@V?$ModuleTag@$03$E?HEMISPHERICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?HEMISPHERICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVHemisphericalEmissionVelocityModule@2@VHemisphericalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVHemisphericalEmissionVelocityModuleTemplate@2@XZ
HemisphericalEmissionVelocityModuleTemplate *ConcreteModuleClass<ModuleTag<4, HEMISPHERICAL_EMISSION_VELOCITY_MODULE_KEY, HEMISPHERICAL_EMISSION_VELOCITY_MODULE_NAME, HemisphericalEmissionVelocityModule, HemisphericalEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > >::createTemplate() const
{
    return (HemisphericalEmissionVelocityModuleTemplate *)new HemisphericalEmissionVelocityTemplateAllocation;
}

// ?getClass@?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?HEMISPHERICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?HEMISPHERICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVHemisphericalEmissionVelocityModule@2@VHemisphericalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@UBEABV?$ConcreteModuleClass@V?$ModuleTag@$03$E?HEMISPHERICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?HEMISPHERICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVHemisphericalEmissionVelocityModule@2@VHemisphericalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@2@XZ
const ConcreteModuleClass<ModuleTag<4, HEMISPHERICAL_EMISSION_VELOCITY_MODULE_KEY, HEMISPHERICAL_EMISSION_VELOCITY_MODULE_NAME, HemisphericalEmissionVelocityModule, HemisphericalEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > > &ConcreteModuleTemplate<ModuleTag<4, HEMISPHERICAL_EMISSION_VELOCITY_MODULE_KEY, HEMISPHERICAL_EMISSION_VELOCITY_MODULE_NAME, HemisphericalEmissionVelocityModule, HemisphericalEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > >::getClass() const
{
    return ConcreteModuleClass<ModuleTag<4, HEMISPHERICAL_EMISSION_VELOCITY_MODULE_KEY, HEMISPHERICAL_EMISSION_VELOCITY_MODULE_NAME, HemisphericalEmissionVelocityModule, HemisphericalEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > >::getInstance();
}

// The named data-bearing definition lives in
// HemisphericalEmissionVelocityConcreteModuleClassGetInstance.cpp; the
// constructor and destructor above remain here as independently matched
// bulk-TU members.

// ??0?$ConcreteModuleClass@V?$ModuleTag@$03$E?OUTWARD_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?OUTWARD_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVOutwardEmissionVelocityModule@2@VOutwardEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@AAE@XZ
ConcreteModuleClass<ModuleTag<4, OUTWARD_EMISSION_VELOCITY_MODULE_KEY, OUTWARD_EMISSION_VELOCITY_MODULE_NAME, OutwardEmissionVelocityModule, OutwardEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > >::ConcreteModuleClass()
{
    const void *first = *reinterpret_cast<void **>(outwardEmissionVelocitySourceAt4);
    void **slots = reinterpret_cast<void **>(this);
    const void *second = *reinterpret_cast<void **>(outwardEmissionVelocitySourceAt8);
    slots[0] = ( void *)g_01110880;
    slots[1] = (void *)second;
    slots[2] = (void *)first;
    slots[3] = *reinterpret_cast<void **>(&CategoryModuleClass<4>::s_firstList);
    *reinterpret_cast<void **>(&CategoryModuleClass<4>::s_firstList) = this;
    slots[0] = ( void *)outwardEmissionVelocityVtable;
}

// ??1?$ConcreteModuleClass@V?$ModuleTag@$03$E?OUTWARD_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?OUTWARD_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVOutwardEmissionVelocityModule@2@VOutwardEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@QAE@XZ
ConcreteModuleClass<ModuleTag<4, OUTWARD_EMISSION_VELOCITY_MODULE_KEY, OUTWARD_EMISSION_VELOCITY_MODULE_NAME, OutwardEmissionVelocityModule, OutwardEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > >::~ConcreteModuleClass()
{
    *(const void **)this = (const void *)g_01110880;
}

// ?createTemplate@?$ConcreteModuleClass@V?$ModuleTag@$03$E?OUTWARD_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?OUTWARD_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVOutwardEmissionVelocityModule@2@VOutwardEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVOutwardEmissionVelocityModuleTemplate@2@PAVINI@@@Z
OutwardEmissionVelocityModuleTemplate *ConcreteModuleClass<ModuleTag<4, OUTWARD_EMISSION_VELOCITY_MODULE_KEY, OUTWARD_EMISSION_VELOCITY_MODULE_NAME, OutwardEmissionVelocityModule, OutwardEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > >::createTemplate(INI *ini) const
{
    std::auto_ptr<OutwardEmissionVelocityModuleTemplate> moduleTemplate(
        (OutwardEmissionVelocityModuleTemplate *)new OutwardEmissionVelocityTemplateAllocation);
    ((OutwardEmissionVelocityTemplateParseShim *)moduleTemplate.get())->parse(ini);
    return moduleTemplate.release();
}

// ?createTemplate@?$ConcreteModuleClass@V?$ModuleTag@$03$E?OUTWARD_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?OUTWARD_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVOutwardEmissionVelocityModule@2@VOutwardEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVOutwardEmissionVelocityModuleTemplate@2@XZ
OutwardEmissionVelocityModuleTemplate *ConcreteModuleClass<ModuleTag<4, OUTWARD_EMISSION_VELOCITY_MODULE_KEY, OUTWARD_EMISSION_VELOCITY_MODULE_NAME, OutwardEmissionVelocityModule, OutwardEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > >::createTemplate() const
{
    return (OutwardEmissionVelocityModuleTemplate *)new OutwardEmissionVelocityTemplateAllocation;
}

// ?getClass@?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?OUTWARD_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?OUTWARD_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVOutwardEmissionVelocityModule@2@VOutwardEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@UBEABV?$ConcreteModuleClass@V?$ModuleTag@$03$E?OUTWARD_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?OUTWARD_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVOutwardEmissionVelocityModule@2@VOutwardEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@2@XZ
const ConcreteModuleClass<ModuleTag<4, OUTWARD_EMISSION_VELOCITY_MODULE_KEY, OUTWARD_EMISSION_VELOCITY_MODULE_NAME, OutwardEmissionVelocityModule, OutwardEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > > &ConcreteModuleTemplate<ModuleTag<4, OUTWARD_EMISSION_VELOCITY_MODULE_KEY, OUTWARD_EMISSION_VELOCITY_MODULE_NAME, OutwardEmissionVelocityModule, OutwardEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > >::getClass() const
{
    return ConcreteModuleClass<ModuleTag<4, OUTWARD_EMISSION_VELOCITY_MODULE_KEY, OUTWARD_EMISSION_VELOCITY_MODULE_NAME, OutwardEmissionVelocityModule, OutwardEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > >::getInstance();
}

// The named data-bearing definition lives in
// OutwardEmissionVelocityConcreteModuleClassGetInstance.cpp; the
// constructor and destructor above remain here as independently matched
// bulk-TU members.

// ??0?$ConcreteModuleClass@V?$ModuleTag@$03$E?SPHERICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVSphericalEmissionVelocityModule@2@VSphericalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@AAE@XZ
ConcreteModuleClass<ModuleTag<4, SPHERICAL_EMISSION_VELOCITY_MODULE_KEY, SPHERICAL_EMISSION_VELOCITY_MODULE_NAME, SphericalEmissionVelocityModule, SphericalEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > >::ConcreteModuleClass()
{
    const void *first = *reinterpret_cast<void **>(sphericalEmissionVelocitySourceAt4);
    void **slots = reinterpret_cast<void **>(this);
    const void *second = *reinterpret_cast<void **>(sphericalEmissionVelocitySourceAt8);
    slots[0] = ( void *)g_01110880;
    slots[1] = (void *)second;
    slots[2] = (void *)first;
    slots[3] = *reinterpret_cast<void **>(&CategoryModuleClass<4>::s_firstList);
    *reinterpret_cast<void **>(&CategoryModuleClass<4>::s_firstList) = this;
    slots[0] = ( void *)sphericalEmissionVelocityVtable;
}

// ??1?$ConcreteModuleClass@V?$ModuleTag@$03$E?SPHERICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVSphericalEmissionVelocityModule@2@VSphericalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@QAE@XZ
ConcreteModuleClass<ModuleTag<4, SPHERICAL_EMISSION_VELOCITY_MODULE_KEY, SPHERICAL_EMISSION_VELOCITY_MODULE_NAME, SphericalEmissionVelocityModule, SphericalEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > >::~ConcreteModuleClass()
{
    *(const void **)this = (const void *)g_01110880;
}

// ?createTemplate@?$ConcreteModuleClass@V?$ModuleTag@$03$E?SPHERICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVSphericalEmissionVelocityModule@2@VSphericalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVSphericalEmissionVelocityModuleTemplate@2@PAVINI@@@Z
SphericalEmissionVelocityModuleTemplate *ConcreteModuleClass<ModuleTag<4, SPHERICAL_EMISSION_VELOCITY_MODULE_KEY, SPHERICAL_EMISSION_VELOCITY_MODULE_NAME, SphericalEmissionVelocityModule, SphericalEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > >::createTemplate(INI *ini) const
{
    std::auto_ptr<SphericalEmissionVelocityModuleTemplate> moduleTemplate(
        (SphericalEmissionVelocityModuleTemplate *)new SphericalEmissionVelocityTemplateAllocation);
    ((SphericalEmissionVelocityTemplateParseShim *)moduleTemplate.get())->parse(ini);
    return moduleTemplate.release();
}

// ?createTemplate@?$ConcreteModuleClass@V?$ModuleTag@$03$E?SPHERICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVSphericalEmissionVelocityModule@2@VSphericalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVSphericalEmissionVelocityModuleTemplate@2@XZ
SphericalEmissionVelocityModuleTemplate *ConcreteModuleClass<ModuleTag<4, SPHERICAL_EMISSION_VELOCITY_MODULE_KEY, SPHERICAL_EMISSION_VELOCITY_MODULE_NAME, SphericalEmissionVelocityModule, SphericalEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > >::createTemplate() const
{
    return (SphericalEmissionVelocityModuleTemplate *)new SphericalEmissionVelocityTemplateAllocation;
}

// ?getClass@?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?SPHERICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVSphericalEmissionVelocityModule@2@VSphericalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@UBEABV?$ConcreteModuleClass@V?$ModuleTag@$03$E?SPHERICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVSphericalEmissionVelocityModule@2@VSphericalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@2@XZ
const ConcreteModuleClass<ModuleTag<4, SPHERICAL_EMISSION_VELOCITY_MODULE_KEY, SPHERICAL_EMISSION_VELOCITY_MODULE_NAME, SphericalEmissionVelocityModule, SphericalEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > > &ConcreteModuleTemplate<ModuleTag<4, SPHERICAL_EMISSION_VELOCITY_MODULE_KEY, SPHERICAL_EMISSION_VELOCITY_MODULE_NAME, SphericalEmissionVelocityModule, SphericalEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > >::getClass() const
{
    return ConcreteModuleClass<ModuleTag<4, SPHERICAL_EMISSION_VELOCITY_MODULE_KEY, SPHERICAL_EMISSION_VELOCITY_MODULE_NAME, SphericalEmissionVelocityModule, SphericalEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > >::getInstance();
}

// The named data-bearing definition lives in
// SphericalEmissionVelocityConcreteModuleClassGetInstance.cpp; the
// constructor and destructor above remain here as independently matched
// bulk-TU members.

// ??0?$ConcreteModuleClass@V?$ModuleTag@$04$E?BOX_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?BOX_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVBoxEmissionVolumeModule@2@VBoxEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@AAE@XZ
ConcreteModuleClass<ModuleTag<5, BOX_EMISSION_VOLUME_MODULE_KEY, BOX_EMISSION_VOLUME_MODULE_NAME, BoxEmissionVolumeModule, BoxEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::ConcreteModuleClass()
{
    const void *first = *reinterpret_cast<void **>(boxEmissionVolumeSourceAt4);
    void **slots = reinterpret_cast<void **>(this);
    const void *second = *reinterpret_cast<void **>(boxEmissionVolumeSourceAt8);
    slots[0] = ( void *)g_0111088C;
    slots[1] = (void *)second;
    slots[2] = (void *)first;
    slots[3] = *reinterpret_cast<void **>(&CategoryModuleClass<5>::s_firstList);
    *reinterpret_cast<void **>(&CategoryModuleClass<5>::s_firstList) = this;
    slots[0] = ( void *)boxEmissionVolumeVtable;
}

// ??1?$ConcreteModuleClass@V?$ModuleTag@$04$E?BOX_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?BOX_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVBoxEmissionVolumeModule@2@VBoxEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@QAE@XZ
ConcreteModuleClass<ModuleTag<5, BOX_EMISSION_VOLUME_MODULE_KEY, BOX_EMISSION_VOLUME_MODULE_NAME, BoxEmissionVolumeModule, BoxEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::~ConcreteModuleClass()
{
    *(const void **)this = (const void *)g_0111088C;
}

// ?createTemplate@?$ConcreteModuleClass@V?$ModuleTag@$04$E?BOX_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?BOX_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVBoxEmissionVolumeModule@2@VBoxEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVBoxEmissionVolumeModuleTemplate@2@PAVINI@@@Z
BoxEmissionVolumeModuleTemplate *ConcreteModuleClass<ModuleTag<5, BOX_EMISSION_VOLUME_MODULE_KEY, BOX_EMISSION_VOLUME_MODULE_NAME, BoxEmissionVolumeModule, BoxEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::createTemplate(INI *ini) const
{
    std::auto_ptr<BoxEmissionVolumeModuleTemplate> moduleTemplate(
        (BoxEmissionVolumeModuleTemplate *)new BoxEmissionVolumeTemplateAllocation);
    ((BoxEmissionVolumeTemplateParseShim *)moduleTemplate.get())->parse(ini);
    return moduleTemplate.release();
}

// ?createTemplate@?$ConcreteModuleClass@V?$ModuleTag@$04$E?BOX_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?BOX_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVBoxEmissionVolumeModule@2@VBoxEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVBoxEmissionVolumeModuleTemplate@2@XZ
BoxEmissionVolumeModuleTemplate *ConcreteModuleClass<ModuleTag<5, BOX_EMISSION_VOLUME_MODULE_KEY, BOX_EMISSION_VOLUME_MODULE_NAME, BoxEmissionVolumeModule, BoxEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::createTemplate() const
{
    BoxEmissionVolumeModuleTemplate *result =
        (BoxEmissionVolumeModuleTemplate *)::operator new(0x1c);
    if (result != 0) {
        *(volatile unsigned int *)((unsigned char *)result + 4) = (unsigned int)__identifier("??_7?$CategoryModuleInfo@$04@FXParticleSystem@@6B@");
        *((volatile unsigned char *)result + 0x0c) = 0;
        *(volatile unsigned int *)((unsigned char *)result + 8) = (unsigned int)g_vtbl_011109CC;
        *(volatile unsigned int *)((unsigned char *)result + 0x10) = 0;
        *(volatile unsigned int *)((unsigned char *)result + 0x14) = 0;
        *(volatile unsigned int *)((unsigned char *)result + 0x18) = 0;
        *(volatile unsigned int *)result = (unsigned int)&BoxEmissionVolumeConcrete_vtbl0;
        *(volatile unsigned int *)((unsigned char *)result + 4) = (unsigned int)&BoxEmissionVolumeConcrete_vtbl4;
        *(volatile unsigned int *)((unsigned char *)result + 8) = (unsigned int)&BoxEmissionVolumeConcrete_vtbl8;
        return result;
    }
    return 0;
}

// ?getClass@?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?BOX_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?BOX_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVBoxEmissionVolumeModule@2@VBoxEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UBEABV?$ConcreteModuleClass@V?$ModuleTag@$04$E?BOX_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?BOX_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVBoxEmissionVolumeModule@2@VBoxEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@2@XZ
const ConcreteModuleClass<ModuleTag<5, BOX_EMISSION_VOLUME_MODULE_KEY, BOX_EMISSION_VOLUME_MODULE_NAME, BoxEmissionVolumeModule, BoxEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > > &ConcreteModuleTemplate<ModuleTag<5, BOX_EMISSION_VOLUME_MODULE_KEY, BOX_EMISSION_VOLUME_MODULE_NAME, BoxEmissionVolumeModule, BoxEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::getClass() const
{
    return ConcreteModuleClass<ModuleTag<5, BOX_EMISSION_VOLUME_MODULE_KEY, BOX_EMISSION_VOLUME_MODULE_NAME, BoxEmissionVolumeModule, BoxEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::getInstance();
}

// The named data-bearing definition lives in
// BoxEmissionVolumeConcreteModuleClassGetInstance.cpp; the constructor and
// destructor above remain here as independently matched bulk-TU members.

// ??0?$ConcreteModuleClass@V?$ModuleTag@$04$E?CYLINDER_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?CYLINDER_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVCylinderEmissionVolumeModule@2@VCylinderEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@AAE@XZ
ConcreteModuleClass<ModuleTag<5, CYLINDER_EMISSION_VOLUME_MODULE_KEY, CYLINDER_EMISSION_VOLUME_MODULE_NAME, CylinderEmissionVolumeModule, CylinderEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::ConcreteModuleClass()
{
    const void *first = *reinterpret_cast<void **>(cylinderEmissionVolumeSourceAt4);
    void **self = reinterpret_cast<void **>(this);
    const void *second = *reinterpret_cast<void **>(cylinderEmissionVolumeSourceAt8);
    self[0] = ( void *)g_0111088C;
    self[1] = (void *)second;
    self[2] = (void *)first;
    self[3] = *reinterpret_cast<void **>(&CategoryModuleClass<5>::s_firstList);
    *reinterpret_cast<void **>(&CategoryModuleClass<5>::s_firstList) = this;
    self[0] = ( void *)cylinderEmissionVolumeVtable;
}

// ??1?$ConcreteModuleClass@V?$ModuleTag@$04$E?CYLINDER_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?CYLINDER_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVCylinderEmissionVolumeModule@2@VCylinderEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@QAE@XZ
ConcreteModuleClass<ModuleTag<5, CYLINDER_EMISSION_VOLUME_MODULE_KEY, CYLINDER_EMISSION_VOLUME_MODULE_NAME, CylinderEmissionVolumeModule, CylinderEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::~ConcreteModuleClass()
{
    *(const void **)this = (const void *)g_0111088C;
}

// ?createTemplate@?$ConcreteModuleClass@V?$ModuleTag@$04$E?CYLINDER_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?CYLINDER_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVCylinderEmissionVolumeModule@2@VCylinderEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVCylinderEmissionVolumeModuleTemplate@2@PAVINI@@@Z
CylinderEmissionVolumeModuleTemplate *ConcreteModuleClass<ModuleTag<5, CYLINDER_EMISSION_VOLUME_MODULE_KEY, CYLINDER_EMISSION_VOLUME_MODULE_NAME, CylinderEmissionVolumeModule, CylinderEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::createTemplate(INI *ini) const
{
    std::auto_ptr<CylinderEmissionVolumeModuleTemplate> moduleTemplate(
        (CylinderEmissionVolumeModuleTemplate *)new CylinderEmissionVolumeTemplateAllocation);
    ((CylinderEmissionVolumeTemplateParseShim *)moduleTemplate.get())->parse(ini);
    return moduleTemplate.release();
}

// ?createTemplate@?$ConcreteModuleClass@V?$ModuleTag@$04$E?CYLINDER_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?CYLINDER_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVCylinderEmissionVolumeModule@2@VCylinderEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVCylinderEmissionVolumeModuleTemplate@2@XZ
CylinderEmissionVolumeModuleTemplate *ConcreteModuleClass<ModuleTag<5, CYLINDER_EMISSION_VOLUME_MODULE_KEY, CYLINDER_EMISSION_VOLUME_MODULE_NAME, CylinderEmissionVolumeModule, CylinderEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::createTemplate() const
{
    CylinderEmissionVolumeModuleTemplate *result =
        (CylinderEmissionVolumeModuleTemplate *)::operator new(0x24);
    if (result != 0) {
        *(volatile unsigned int *)((unsigned char *)result + 4) = (unsigned int)__identifier("??_7?$CategoryModuleInfo@$04@FXParticleSystem@@6B@");
        *((volatile unsigned char *)result + 0x0c) = 0;
        *(volatile unsigned int *)((unsigned char *)result + 8) = (unsigned int)__identifier("??_7CylinderEmissionVolumeInfo@FXParticleSystem@@6B@");
        *(volatile unsigned int *)((unsigned char *)result + 0x10) = 0;
        *(volatile unsigned int *)((unsigned char *)result + 0x14) = 0;
        *(volatile unsigned int *)((unsigned char *)result + 0x18) = 0;
        *(volatile unsigned int *)((unsigned char *)result + 0x1c) = 0;
        *(volatile unsigned int *)((unsigned char *)result + 0x20) = 0;
        *(volatile unsigned int *)result = (unsigned int)&CylinderEmissionVolumeConcrete_vtbl0;
        *(volatile unsigned int *)((unsigned char *)result + 4) = (unsigned int)&CylinderEmissionVolumeConcrete_vtbl4;
        *(volatile unsigned int *)((unsigned char *)result + 8) = (unsigned int)&CylinderEmissionVolumeConcrete_vtbl8;
        return result;
    }
    return 0;
}

// ?getClass@?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?CYLINDER_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?CYLINDER_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVCylinderEmissionVolumeModule@2@VCylinderEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UBEABV?$ConcreteModuleClass@V?$ModuleTag@$04$E?CYLINDER_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?CYLINDER_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVCylinderEmissionVolumeModule@2@VCylinderEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@2@XZ
const ConcreteModuleClass<ModuleTag<5, CYLINDER_EMISSION_VOLUME_MODULE_KEY, CYLINDER_EMISSION_VOLUME_MODULE_NAME, CylinderEmissionVolumeModule, CylinderEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > > &ConcreteModuleTemplate<ModuleTag<5, CYLINDER_EMISSION_VOLUME_MODULE_KEY, CYLINDER_EMISSION_VOLUME_MODULE_NAME, CylinderEmissionVolumeModule, CylinderEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::getClass() const
{
    return ConcreteModuleClass<ModuleTag<5, CYLINDER_EMISSION_VOLUME_MODULE_KEY, CYLINDER_EMISSION_VOLUME_MODULE_NAME, CylinderEmissionVolumeModule, CylinderEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::getInstance();
}

// The named data-bearing definition lives in
// CylinderEmissionVolumeConcreteModuleClassGetInstance.cpp; the constructor
// and destructor above remain here as independently matched bulk-TU members.

// ??0?$ConcreteModuleClass@V?$ModuleTag@$04$E?LIGHTNING_EMISSION_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIGHTNING_EMISSION_MODULE_NAME@2@3QBDBVLightningEmissionModule@2@VLightningEmissionModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@AAE@XZ
ConcreteModuleClass<ModuleTag<5, LIGHTNING_EMISSION_MODULE_KEY, LIGHTNING_EMISSION_MODULE_NAME, LightningEmissionModule, LightningEmissionModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::ConcreteModuleClass()
{
    const void *first = *reinterpret_cast<void **>(lightningEmissionSourceAt4);
    void **slots = reinterpret_cast<void **>(this);
    const void *second = *reinterpret_cast<void **>(lightningEmissionSourceAt8);
    slots[0] = ( void *)g_0111088C;
    slots[1] = (void *)second;
    slots[2] = (void *)first;
    slots[3] = *reinterpret_cast<void **>(&CategoryModuleClass<5>::s_firstList);
    *reinterpret_cast<void **>(&CategoryModuleClass<5>::s_firstList) = this;
    slots[0] = ( void *)lightningEmissionVtable;
}

// ??1?$ConcreteModuleClass@V?$ModuleTag@$04$E?LIGHTNING_EMISSION_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIGHTNING_EMISSION_MODULE_NAME@2@3QBDBVLightningEmissionModule@2@VLightningEmissionModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@QAE@XZ
ConcreteModuleClass<ModuleTag<5, LIGHTNING_EMISSION_MODULE_KEY, LIGHTNING_EMISSION_MODULE_NAME, LightningEmissionModule, LightningEmissionModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::~ConcreteModuleClass()
{
    *(const void **)this = (const void *)g_0111088C;
}

// ?createTemplate@?$ConcreteModuleClass@V?$ModuleTag@$04$E?LIGHTNING_EMISSION_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIGHTNING_EMISSION_MODULE_NAME@2@3QBDBVLightningEmissionModule@2@VLightningEmissionModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVLightningEmissionModuleTemplate@2@PAVINI@@@Z
LightningEmissionModuleTemplate *ConcreteModuleClass<ModuleTag<5, LIGHTNING_EMISSION_MODULE_KEY, LIGHTNING_EMISSION_MODULE_NAME, LightningEmissionModule, LightningEmissionModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::createTemplate(INI *ini) const
{
    std::auto_ptr<LightningEmissionModuleTemplate> moduleTemplate(new DefaultParticleModuleTemplate<5>);
    ((LightningEmissionTemplateParseShim *)moduleTemplate.get())->parse(ini);
    return moduleTemplate.release();
}

// ?createTemplate@?$ConcreteModuleClass@V?$ModuleTag@$04$E?LIGHTNING_EMISSION_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIGHTNING_EMISSION_MODULE_NAME@2@3QBDBVLightningEmissionModule@2@VLightningEmissionModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVLightningEmissionModuleTemplate@2@XZ
LightningEmissionModuleTemplate *ConcreteModuleClass<ModuleTag<5, LIGHTNING_EMISSION_MODULE_KEY, LIGHTNING_EMISSION_MODULE_NAME, LightningEmissionModule, LightningEmissionModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::createTemplate() const
{
    return (LightningEmissionModuleTemplate *)new LightningEmissionTemplateAllocation;
}

// ?getClass@?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?LIGHTNING_EMISSION_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIGHTNING_EMISSION_MODULE_NAME@2@3QBDBVLightningEmissionModule@2@VLightningEmissionModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UBEABV?$ConcreteModuleClass@V?$ModuleTag@$04$E?LIGHTNING_EMISSION_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIGHTNING_EMISSION_MODULE_NAME@2@3QBDBVLightningEmissionModule@2@VLightningEmissionModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@2@XZ
const ConcreteModuleClass<ModuleTag<5, LIGHTNING_EMISSION_MODULE_KEY, LIGHTNING_EMISSION_MODULE_NAME, LightningEmissionModule, LightningEmissionModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > > &ConcreteModuleTemplate<ModuleTag<5, LIGHTNING_EMISSION_MODULE_KEY, LIGHTNING_EMISSION_MODULE_NAME, LightningEmissionModule, LightningEmissionModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::getClass() const
{
    return ConcreteModuleClass<ModuleTag<5, LIGHTNING_EMISSION_MODULE_KEY, LIGHTNING_EMISSION_MODULE_NAME, LightningEmissionModule, LightningEmissionModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::getInstance();
}

// The named data-bearing definition lives in
// LightningEmissionConcreteModuleClassGetInstance.cpp; the constructor and
// destructor above remain here as independently matched bulk-TU members.

// ??0?$ConcreteModuleClass@V?$ModuleTag@$04$E?LINE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?LINE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVLineEmissionVolumeModule@2@VLineEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@AAE@XZ
ConcreteModuleClass<ModuleTag<5, LINE_EMISSION_VOLUME_MODULE_KEY, LINE_EMISSION_VOLUME_MODULE_NAME, LineEmissionVolumeModule, LineEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::ConcreteModuleClass()
{
    const void *first = *reinterpret_cast<void **>(lineEmissionVolumeSourceAt4);
    void **slots = reinterpret_cast<void **>(this);
    const void *second = *reinterpret_cast<void **>(lineEmissionVolumeSourceAt8);
    slots[0] = ( void *)g_0111088C;
    slots[1] = (void *)second;
    slots[2] = (void *)first;
    slots[3] = *reinterpret_cast<void **>(&CategoryModuleClass<5>::s_firstList);
    *reinterpret_cast<void **>(&CategoryModuleClass<5>::s_firstList) = this;
    slots[0] = ( void *)lineEmissionVolumeVtable;
}

// ??1?$ConcreteModuleClass@V?$ModuleTag@$04$E?LINE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?LINE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVLineEmissionVolumeModule@2@VLineEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@QAE@XZ
ConcreteModuleClass<ModuleTag<5, LINE_EMISSION_VOLUME_MODULE_KEY, LINE_EMISSION_VOLUME_MODULE_NAME, LineEmissionVolumeModule, LineEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::~ConcreteModuleClass()
{
    *(const void **)this = (const void *)g_0111088C;
}

// ?createTemplate@?$ConcreteModuleClass@V?$ModuleTag@$04$E?LINE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?LINE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVLineEmissionVolumeModule@2@VLineEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVLineEmissionVolumeModuleTemplate@2@PAVINI@@@Z
LineEmissionVolumeModuleTemplate *ConcreteModuleClass<ModuleTag<5, LINE_EMISSION_VOLUME_MODULE_KEY, LINE_EMISSION_VOLUME_MODULE_NAME, LineEmissionVolumeModule, LineEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::createTemplate(INI *ini) const
{
    std::auto_ptr<LineEmissionVolumeModuleTemplate> moduleTemplate(
        (LineEmissionVolumeModuleTemplate *)new LineEmissionVolumeTemplateAllocation);
    ((LineEmissionVolumeTemplateParseShim *)moduleTemplate.get())->parse(ini);
    return moduleTemplate.release();
}

// ?createTemplate@?$ConcreteModuleClass@V?$ModuleTag@$04$E?LINE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?LINE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVLineEmissionVolumeModule@2@VLineEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVLineEmissionVolumeModuleTemplate@2@XZ
LineEmissionVolumeModuleTemplate *ConcreteModuleClass<ModuleTag<5, LINE_EMISSION_VOLUME_MODULE_KEY, LINE_EMISSION_VOLUME_MODULE_NAME, LineEmissionVolumeModule, LineEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::createTemplate() const
{
    LineEmissionVolumeModuleTemplate *result =
        (LineEmissionVolumeModuleTemplate *)::operator new(0x28);
    if (result != 0) {
        *(volatile unsigned int *)((unsigned char *)result + 4) = (unsigned int)__identifier("??_7?$CategoryModuleInfo@$04@FXParticleSystem@@6B@");
        *((volatile unsigned char *)result + 0x0c) = 0;
        *(volatile unsigned int *)((unsigned char *)result + 8) = (unsigned int)__identifier("??_7LineEmissionVolumeInfo@FXParticleSystem@@6B@");
        *(volatile unsigned int *)((unsigned char *)result + 0x10) = 0;
        *(volatile unsigned int *)((unsigned char *)result + 0x14) = 0;
        *(volatile unsigned int *)((unsigned char *)result + 0x18) = 0;
        *(volatile unsigned int *)((unsigned char *)result + 0x1c) = 0;
        *(volatile unsigned int *)((unsigned char *)result + 0x20) = 0;
        *(volatile unsigned int *)((unsigned char *)result + 0x24) = 0;
        *(volatile unsigned int *)result = (unsigned int)&LineEmissionVolumeConcrete_vtbl0;
        *(volatile unsigned int *)((unsigned char *)result + 4) = (unsigned int)&LineEmissionVolumeConcrete_vtbl4;
        *(volatile unsigned int *)((unsigned char *)result + 8) = (unsigned int)&LineEmissionVolumeConcrete_vtbl8;
        return result;
    }
    return 0;
}

// ?getClass@?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?LINE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?LINE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVLineEmissionVolumeModule@2@VLineEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UBEABV?$ConcreteModuleClass@V?$ModuleTag@$04$E?LINE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?LINE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVLineEmissionVolumeModule@2@VLineEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@2@XZ
const ConcreteModuleClass<ModuleTag<5, LINE_EMISSION_VOLUME_MODULE_KEY, LINE_EMISSION_VOLUME_MODULE_NAME, LineEmissionVolumeModule, LineEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > > &ConcreteModuleTemplate<ModuleTag<5, LINE_EMISSION_VOLUME_MODULE_KEY, LINE_EMISSION_VOLUME_MODULE_NAME, LineEmissionVolumeModule, LineEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::getClass() const
{
    return ConcreteModuleClass<ModuleTag<5, LINE_EMISSION_VOLUME_MODULE_KEY, LINE_EMISSION_VOLUME_MODULE_NAME, LineEmissionVolumeModule, LineEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::getInstance();
}

// The named data-bearing definition lives in
// LineEmissionVolumeConcreteModuleClassGetInstance.cpp; the constructor and
// destructor above remain here as independently matched bulk-TU members.

// ??0?$ConcreteModuleClass@V?$ModuleTag@$04$E?SPHERE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVSphereEmissionVolumeModule@2@VSphereEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@AAE@XZ
ConcreteModuleClass<ModuleTag<5, SPHERE_EMISSION_VOLUME_MODULE_KEY, SPHERE_EMISSION_VOLUME_MODULE_NAME, SphereEmissionVolumeModule, SphereEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::ConcreteModuleClass()
{
    const void *first = *reinterpret_cast<void **>(sphereEmissionVolumeSourceAt4);
    void **self = reinterpret_cast<void **>(this);
    const void *second = *reinterpret_cast<void **>(sphereEmissionVolumeSourceAt8);
    self[0] = ( void *)g_0111088C;
    self[1] = (void *)second;
    self[2] = (void *)first;
    self[3] = *reinterpret_cast<void **>(&CategoryModuleClass<5>::s_firstList);
    *reinterpret_cast<void **>(&CategoryModuleClass<5>::s_firstList) = this;
    self[0] = ( void *)sphereEmissionVolumeVtable;
}

// ??1?$ConcreteModuleClass@V?$ModuleTag@$04$E?SPHERE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVSphereEmissionVolumeModule@2@VSphereEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@QAE@XZ
ConcreteModuleClass<ModuleTag<5, SPHERE_EMISSION_VOLUME_MODULE_KEY, SPHERE_EMISSION_VOLUME_MODULE_NAME, SphereEmissionVolumeModule, SphereEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::~ConcreteModuleClass()
{
    *(const void **)this = (const void *)g_0111088C;
}

// ?createTemplate@?$ConcreteModuleClass@V?$ModuleTag@$04$E?SPHERE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVSphereEmissionVolumeModule@2@VSphereEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVSphereEmissionVolumeModuleTemplate@2@PAVINI@@@Z
SphereEmissionVolumeModuleTemplate *ConcreteModuleClass<ModuleTag<5, SPHERE_EMISSION_VOLUME_MODULE_KEY, SPHERE_EMISSION_VOLUME_MODULE_NAME, SphereEmissionVolumeModule, SphereEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::createTemplate(INI *ini) const
{
    std::auto_ptr<SphereEmissionVolumeModuleTemplate> moduleTemplate(
        (SphereEmissionVolumeModuleTemplate *)new SphereEmissionVolumeTemplateAllocation);
    ((SphereEmissionVolumeTemplateParseShim *)moduleTemplate.get())->parse(ini);
    return moduleTemplate.release();
}

// ?createTemplate@?$ConcreteModuleClass@V?$ModuleTag@$04$E?SPHERE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVSphereEmissionVolumeModule@2@VSphereEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVSphereEmissionVolumeModuleTemplate@2@XZ
SphereEmissionVolumeModuleTemplate *ConcreteModuleClass<ModuleTag<5, SPHERE_EMISSION_VOLUME_MODULE_KEY, SPHERE_EMISSION_VOLUME_MODULE_NAME, SphereEmissionVolumeModule, SphereEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::createTemplate() const
{
    SphereEmissionVolumeModuleTemplate *result =
        (SphereEmissionVolumeModuleTemplate *)::operator new(0x14);
    if (result != 0) {
        *(volatile unsigned int *)((unsigned char *)result + 4) = (unsigned int)__identifier("??_7?$CategoryModuleInfo@$04@FXParticleSystem@@6B@");
        *((volatile unsigned char *)result + 0x0c) = 0;
        *(volatile unsigned int *)((unsigned char *)result + 8) = (unsigned int)__identifier("??_7SphereEmissionVolumeInfo@FXParticleSystem@@6B@");
        *(volatile unsigned int *)((unsigned char *)result + 0x10) = 0;
        *(volatile unsigned int *)result = (unsigned int)g_Va01111200;
        *(volatile unsigned int *)((unsigned char *)result + 4) = (unsigned int)g_Va011111FC;
        *(volatile unsigned int *)((unsigned char *)result + 8) = (unsigned int)g_Va011111E8;
        return result;
    }
    return 0;
}

// ?getClass@?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?SPHERE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVSphereEmissionVolumeModule@2@VSphereEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UBEABV?$ConcreteModuleClass@V?$ModuleTag@$04$E?SPHERE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVSphereEmissionVolumeModule@2@VSphereEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@2@XZ
const ConcreteModuleClass<ModuleTag<5, SPHERE_EMISSION_VOLUME_MODULE_KEY, SPHERE_EMISSION_VOLUME_MODULE_NAME, SphereEmissionVolumeModule, SphereEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > > &ConcreteModuleTemplate<ModuleTag<5, SPHERE_EMISSION_VOLUME_MODULE_KEY, SPHERE_EMISSION_VOLUME_MODULE_NAME, SphereEmissionVolumeModule, SphereEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::getClass() const
{
    return ConcreteModuleClass<ModuleTag<5, SPHERE_EMISSION_VOLUME_MODULE_KEY, SPHERE_EMISSION_VOLUME_MODULE_NAME, SphereEmissionVolumeModule, SphereEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::getInstance();
}

// The named data-bearing definition lives in
// SphereEmissionVolumeConcreteModuleClassGetInstance.cpp; the constructor
// and destructor above remain here as independently matched bulk-TU members.

// ??0?$ConcreteModuleClass@V?$ModuleTag@$05$E?BUTTERFLY_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?BUTTERFLY_DRAW_MODULE_NAME@2@3QBDBVButterflyDrawModule@2@VButterflyDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@AAE@XZ
ConcreteModuleClass<ModuleTag<6, BUTTERFLY_DRAW_MODULE_KEY, BUTTERFLY_DRAW_MODULE_NAME, ButterflyDrawModule, ButterflyDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::ConcreteModuleClass()
{
    const void *first = *reinterpret_cast<void **>(butterflyDrawSourceAt4);
    void **slots = reinterpret_cast<void **>(this);
    const void *second = *reinterpret_cast<void **>(butterflyDrawSourceAt8);
    slots[0] = ( void *)g_01110820;
    slots[1] = (void *)second;
    slots[2] = (void *)first;
    slots[3] = *reinterpret_cast<void **>(&CategoryModuleClass<6>::s_firstList);
    *reinterpret_cast<void **>(&CategoryModuleClass<6>::s_firstList) = this;
    slots[0] = ( void *)butterflyDrawVtable;
}

// ??1?$ConcreteModuleClass@V?$ModuleTag@$05$E?BUTTERFLY_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?BUTTERFLY_DRAW_MODULE_NAME@2@3QBDBVButterflyDrawModule@2@VButterflyDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@QAE@XZ
ConcreteModuleClass<ModuleTag<6, BUTTERFLY_DRAW_MODULE_KEY, BUTTERFLY_DRAW_MODULE_NAME, ButterflyDrawModule, ButterflyDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::~ConcreteModuleClass()
{
    *(const void **)this = (const void *)g_01110820;
}

// ?createTemplate@?$ConcreteModuleClass@V?$ModuleTag@$05$E?BUTTERFLY_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?BUTTERFLY_DRAW_MODULE_NAME@2@3QBDBVButterflyDrawModule@2@VButterflyDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVButterflyDrawModuleTemplate@2@PAVINI@@@Z
ButterflyDrawModuleTemplate *ConcreteModuleClass<ModuleTag<6, BUTTERFLY_DRAW_MODULE_KEY, BUTTERFLY_DRAW_MODULE_NAME, ButterflyDrawModule, ButterflyDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::createTemplate(INI *ini) const
{
    std::auto_ptr<ButterflyDrawModuleTemplate> moduleTemplate(
        (ButterflyDrawModuleTemplate *)new ButterflyDrawTemplateAllocation);
    ((ButterflyDrawTemplateParseShim *)moduleTemplate.get())->parse(ini);
    return moduleTemplate.release();
}

// ?createTemplate@?$ConcreteModuleClass@V?$ModuleTag@$05$E?BUTTERFLY_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?BUTTERFLY_DRAW_MODULE_NAME@2@3QBDBVButterflyDrawModule@2@VButterflyDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVButterflyDrawModuleTemplate@2@XZ
ButterflyDrawModuleTemplate *ConcreteModuleClass<ModuleTag<6, BUTTERFLY_DRAW_MODULE_KEY, BUTTERFLY_DRAW_MODULE_NAME, ButterflyDrawModule, ButterflyDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::createTemplate() const
{
    return (ButterflyDrawModuleTemplate *)new ButterflyDrawTemplateAllocation;
}

// ?getClass@?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?BUTTERFLY_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?BUTTERFLY_DRAW_MODULE_NAME@2@3QBDBVButterflyDrawModule@2@VButterflyDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@UBEABV?$ConcreteModuleClass@V?$ModuleTag@$05$E?BUTTERFLY_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?BUTTERFLY_DRAW_MODULE_NAME@2@3QBDBVButterflyDrawModule@2@VButterflyDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@2@XZ
const ConcreteModuleClass<ModuleTag<6, BUTTERFLY_DRAW_MODULE_KEY, BUTTERFLY_DRAW_MODULE_NAME, ButterflyDrawModule, ButterflyDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > > &ConcreteModuleTemplate<ModuleTag<6, BUTTERFLY_DRAW_MODULE_KEY, BUTTERFLY_DRAW_MODULE_NAME, ButterflyDrawModule, ButterflyDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::getClass() const
{
    return ConcreteModuleClass<ModuleTag<6, BUTTERFLY_DRAW_MODULE_KEY, BUTTERFLY_DRAW_MODULE_NAME, ButterflyDrawModule, ButterflyDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::getInstance();
}

// The named data-bearing definition lives in
// ButterflyDrawConcreteModuleClassGetInstance.cpp; the constructor and
// destructor above remain here as independently matched bulk-TU members.

// ??0?$ConcreteModuleClass@V?$ModuleTag@$05$E?LIGHTNING_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIGHTNING_DRAW_MODULE_NAME@2@3QBDBVLightningDrawModule@2@VLightningDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@AAE@XZ
ConcreteModuleClass<ModuleTag<6, LIGHTNING_DRAW_MODULE_KEY, LIGHTNING_DRAW_MODULE_NAME, LightningDrawModule, LightningDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::ConcreteModuleClass()
{
    const void *first = *reinterpret_cast<void **>(lightningDrawSourceAt4);
    void **self = reinterpret_cast<void **>(this);
    const void *second = *reinterpret_cast<void **>(lightningDrawSourceAt8);
    self[0] = ( void *)g_01110820;
    self[1] = (void *)second;
    self[2] = (void *)first;
    self[3] = *reinterpret_cast<void **>(&CategoryModuleClass<6>::s_firstList);
    *reinterpret_cast<void **>(&CategoryModuleClass<6>::s_firstList) = this;
    self[0] = ( void *)lightningDrawVtable;
}

// ??1?$ConcreteModuleClass@V?$ModuleTag@$05$E?LIGHTNING_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIGHTNING_DRAW_MODULE_NAME@2@3QBDBVLightningDrawModule@2@VLightningDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@QAE@XZ
ConcreteModuleClass<ModuleTag<6, LIGHTNING_DRAW_MODULE_KEY, LIGHTNING_DRAW_MODULE_NAME, LightningDrawModule, LightningDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::~ConcreteModuleClass()
{
    *(const void **)this = (const void *)g_01110820;
}

// ?createTemplate@?$ConcreteModuleClass@V?$ModuleTag@$05$E?LIGHTNING_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIGHTNING_DRAW_MODULE_NAME@2@3QBDBVLightningDrawModule@2@VLightningDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVLightningDrawModuleTemplate@2@PAVINI@@@Z
LightningDrawModuleTemplate *ConcreteModuleClass<ModuleTag<6, LIGHTNING_DRAW_MODULE_KEY, LIGHTNING_DRAW_MODULE_NAME, LightningDrawModule, LightningDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::createTemplate(INI *ini) const
{
    std::auto_ptr<LightningDrawModuleTemplate> moduleTemplate(new DefaultParticleModuleTemplate<6>);
    ((LightningDrawTemplateParseShim *)moduleTemplate.get())->parse(ini);
    return moduleTemplate.release();
}

// ?createTemplate@?$ConcreteModuleClass@V?$ModuleTag@$05$E?LIGHTNING_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIGHTNING_DRAW_MODULE_NAME@2@3QBDBVLightningDrawModule@2@VLightningDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVLightningDrawModuleTemplate@2@XZ
LightningDrawModuleTemplate *ConcreteModuleClass<ModuleTag<6, LIGHTNING_DRAW_MODULE_KEY, LIGHTNING_DRAW_MODULE_NAME, LightningDrawModule, LightningDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::createTemplate() const
{
    return (LightningDrawModuleTemplate *)new LightningDrawTemplateAllocation;
}

// ?getClass@?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?LIGHTNING_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIGHTNING_DRAW_MODULE_NAME@2@3QBDBVLightningDrawModule@2@VLightningDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@UBEABV?$ConcreteModuleClass@V?$ModuleTag@$05$E?LIGHTNING_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIGHTNING_DRAW_MODULE_NAME@2@3QBDBVLightningDrawModule@2@VLightningDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@2@XZ
const ConcreteModuleClass<ModuleTag<6, LIGHTNING_DRAW_MODULE_KEY, LIGHTNING_DRAW_MODULE_NAME, LightningDrawModule, LightningDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > > &ConcreteModuleTemplate<ModuleTag<6, LIGHTNING_DRAW_MODULE_KEY, LIGHTNING_DRAW_MODULE_NAME, LightningDrawModule, LightningDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::getClass() const
{
    return ConcreteModuleClass<ModuleTag<6, LIGHTNING_DRAW_MODULE_KEY, LIGHTNING_DRAW_MODULE_NAME, LightningDrawModule, LightningDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::getInstance();
}

// ?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$05$E?LIGHTNING_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIGHTNING_DRAW_MODULE_NAME@2@3QBDBVLightningDrawModule@2@VLightningDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ
// The named data-bearing definition lives in
// LightningDrawConcreteModuleClassGetInstance.cpp; the constructor and
// destructor above remain here as independently matched bulk-TU members.

// ??0?$ConcreteModuleClass@V?$ModuleTag@$05$E?QUAD_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?QUAD_DRAW_MODULE_NAME@2@3QBDBVQuadDrawModule@2@VQuadDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@AAE@XZ
ConcreteModuleClass<ModuleTag<6, QUAD_DRAW_MODULE_KEY, QUAD_DRAW_MODULE_NAME, QuadDrawModule, QuadDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::ConcreteModuleClass()
{
    const void *first = *reinterpret_cast<void **>(quadDrawSourceAt4);
    void **slots = reinterpret_cast<void **>(this);
    const void *second = *reinterpret_cast<void **>(quadDrawSourceAt8);
    slots[0] = ( void *)g_01110820;
    slots[1] = (void *)second;
    slots[2] = (void *)first;
    slots[3] = *reinterpret_cast<void **>(&CategoryModuleClass<6>::s_firstList);
    *reinterpret_cast<void **>(&CategoryModuleClass<6>::s_firstList) = this;
    slots[0] = ( void *)quadDrawVtable;
}

// ??1?$ConcreteModuleClass@V?$ModuleTag@$05$E?QUAD_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?QUAD_DRAW_MODULE_NAME@2@3QBDBVQuadDrawModule@2@VQuadDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@QAE@XZ
ConcreteModuleClass<ModuleTag<6, QUAD_DRAW_MODULE_KEY, QUAD_DRAW_MODULE_NAME, QuadDrawModule, QuadDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::~ConcreteModuleClass()
{
    *(const void **)this = (const void *)g_01110820;
}

// ?createTemplate@?$ConcreteModuleClass@V?$ModuleTag@$05$E?QUAD_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?QUAD_DRAW_MODULE_NAME@2@3QBDBVQuadDrawModule@2@VQuadDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVQuadDrawModuleTemplate@2@PAVINI@@@Z
QuadDrawModuleTemplate *ConcreteModuleClass<ModuleTag<6, QUAD_DRAW_MODULE_KEY, QUAD_DRAW_MODULE_NAME, QuadDrawModule, QuadDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::createTemplate(INI *ini) const
{
    std::auto_ptr<QuadDrawModuleTemplate> moduleTemplate(
        (QuadDrawModuleTemplate *)new QuadDrawTemplateAllocation);
    ((QuadDrawTemplateParseShim *)moduleTemplate.get())->parse(ini);
    return moduleTemplate.release();
}

// ?createTemplate@?$ConcreteModuleClass@V?$ModuleTag@$05$E?QUAD_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?QUAD_DRAW_MODULE_NAME@2@3QBDBVQuadDrawModule@2@VQuadDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVQuadDrawModuleTemplate@2@XZ
QuadDrawModuleTemplate *ConcreteModuleClass<ModuleTag<6, QUAD_DRAW_MODULE_KEY, QUAD_DRAW_MODULE_NAME, QuadDrawModule, QuadDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::createTemplate() const
{
    return (QuadDrawModuleTemplate *)new QuadDrawTemplateAllocation;
}

// ?getClass@?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?QUAD_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?QUAD_DRAW_MODULE_NAME@2@3QBDBVQuadDrawModule@2@VQuadDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@UBEABV?$ConcreteModuleClass@V?$ModuleTag@$05$E?QUAD_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?QUAD_DRAW_MODULE_NAME@2@3QBDBVQuadDrawModule@2@VQuadDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@2@XZ
const ConcreteModuleClass<ModuleTag<6, QUAD_DRAW_MODULE_KEY, QUAD_DRAW_MODULE_NAME, QuadDrawModule, QuadDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > > &ConcreteModuleTemplate<ModuleTag<6, QUAD_DRAW_MODULE_KEY, QUAD_DRAW_MODULE_NAME, QuadDrawModule, QuadDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::getClass() const
{
    return ConcreteModuleClass<ModuleTag<6, QUAD_DRAW_MODULE_KEY, QUAD_DRAW_MODULE_NAME, QuadDrawModule, QuadDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::getInstance();
}

// ?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$05$E?QUAD_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?QUAD_DRAW_MODULE_NAME@2@3QBDBVQuadDrawModule@2@VQuadDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ
// The named data-bearing definition lives in
// QuadDrawConcreteModuleClassGetInstance.cpp; the constructor and destructor
// above remain here as independently matched bulk-TU members.

// ??0?$ConcreteModuleClass@V?$ModuleTag@$05$E?RENDEROBJECT_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?RENDEROBJECT_DRAW_MODULE_NAME@2@3QBDBVRenderObjectDrawModule@2@VRenderObjectDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@AAE@XZ
ConcreteModuleClass<ModuleTag<6, RENDEROBJECT_DRAW_MODULE_KEY, RENDEROBJECT_DRAW_MODULE_NAME, RenderObjectDrawModule, RenderObjectDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::ConcreteModuleClass()
{
    const void *first = *reinterpret_cast<void **>(renderObjectDrawSourceAt4);
    void **self = reinterpret_cast<void **>(this);
    const void *second = *reinterpret_cast<void **>(renderObjectDrawSourceAt8);
    self[0] = ( void *)g_01110820;
    self[1] = (void *)second;
    self[2] = (void *)first;
    self[3] = *reinterpret_cast<void **>(&CategoryModuleClass<6>::s_firstList);
    *reinterpret_cast<void **>(&CategoryModuleClass<6>::s_firstList) = this;
    self[0] = ( void *)renderObjectDrawVtable;
}

// ??1?$ConcreteModuleClass@V?$ModuleTag@$05$E?RENDEROBJECT_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?RENDEROBJECT_DRAW_MODULE_NAME@2@3QBDBVRenderObjectDrawModule@2@VRenderObjectDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@QAE@XZ
ConcreteModuleClass<ModuleTag<6, RENDEROBJECT_DRAW_MODULE_KEY, RENDEROBJECT_DRAW_MODULE_NAME, RenderObjectDrawModule, RenderObjectDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::~ConcreteModuleClass()
{
    *(const void **)this = (const void *)g_01110820;
}

// ?createTemplate@?$ConcreteModuleClass@V?$ModuleTag@$05$E?RENDEROBJECT_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?RENDEROBJECT_DRAW_MODULE_NAME@2@3QBDBVRenderObjectDrawModule@2@VRenderObjectDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVRenderObjectDrawModuleTemplate@2@PAVINI@@@Z
RenderObjectDrawModuleTemplate *ConcreteModuleClass<ModuleTag<6, RENDEROBJECT_DRAW_MODULE_KEY, RENDEROBJECT_DRAW_MODULE_NAME, RenderObjectDrawModule, RenderObjectDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::createTemplate(INI *ini) const
{
    std::auto_ptr<RenderObjectDrawModuleTemplate> moduleTemplate(
        (RenderObjectDrawModuleTemplate *)new RenderObjectDrawTemplateAllocation);
    ((RenderObjectDrawTemplateParseShim *)moduleTemplate.get())->parse(ini);
    return moduleTemplate.release();
}

// ?createTemplate@?$ConcreteModuleClass@V?$ModuleTag@$05$E?RENDEROBJECT_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?RENDEROBJECT_DRAW_MODULE_NAME@2@3QBDBVRenderObjectDrawModule@2@VRenderObjectDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVRenderObjectDrawModuleTemplate@2@XZ
RenderObjectDrawModuleTemplate *ConcreteModuleClass<ModuleTag<6, RENDEROBJECT_DRAW_MODULE_KEY, RENDEROBJECT_DRAW_MODULE_NAME, RenderObjectDrawModule, RenderObjectDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::createTemplate() const
{
    return (RenderObjectDrawModuleTemplate *)new RenderObjectDrawTemplateAllocation;
}

// ?getClass@?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?RENDEROBJECT_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?RENDEROBJECT_DRAW_MODULE_NAME@2@3QBDBVRenderObjectDrawModule@2@VRenderObjectDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@UBEABV?$ConcreteModuleClass@V?$ModuleTag@$05$E?RENDEROBJECT_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?RENDEROBJECT_DRAW_MODULE_NAME@2@3QBDBVRenderObjectDrawModule@2@VRenderObjectDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@2@XZ
const ConcreteModuleClass<ModuleTag<6, RENDEROBJECT_DRAW_MODULE_KEY, RENDEROBJECT_DRAW_MODULE_NAME, RenderObjectDrawModule, RenderObjectDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > > &ConcreteModuleTemplate<ModuleTag<6, RENDEROBJECT_DRAW_MODULE_KEY, RENDEROBJECT_DRAW_MODULE_NAME, RenderObjectDrawModule, RenderObjectDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::getClass() const
{
    return ConcreteModuleClass<ModuleTag<6, RENDEROBJECT_DRAW_MODULE_KEY, RENDEROBJECT_DRAW_MODULE_NAME, RenderObjectDrawModule, RenderObjectDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::getInstance();
}

// ?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$05$E?RENDEROBJECT_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?RENDEROBJECT_DRAW_MODULE_NAME@2@3QBDBVRenderObjectDrawModule@2@VRenderObjectDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ
// The named data-bearing definition lives in
// RenderObjectDrawConcreteModuleClassGetInstance.cpp; the constructor and
// destructor above remain here as independently matched bulk-TU members.

// ??0?$ConcreteModuleClass@V?$ModuleTag@$05$E?STREAK_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?STREAK_DRAW_MODULE_NAME@2@3QBDBVStreakDrawModule@2@VStreakDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@AAE@XZ
ConcreteModuleClass<ModuleTag<6, STREAK_DRAW_MODULE_KEY, STREAK_DRAW_MODULE_NAME, StreakDrawModule, StreakDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::ConcreteModuleClass()
{
    const void *first = *reinterpret_cast<void **>(streakDrawSourceAt4);
    void **slots = reinterpret_cast<void **>(this);
    const void *second = *reinterpret_cast<void **>(streakDrawSourceAt8);
    slots[0] = ( void *)g_01110820;
    slots[1] = (void *)second;
    slots[2] = (void *)first;
    slots[3] = *reinterpret_cast<void **>(&CategoryModuleClass<6>::s_firstList);
    *reinterpret_cast<void **>(&CategoryModuleClass<6>::s_firstList) = this;
    slots[0] = ( void *)streakDrawVtable;
}

// ??1?$ConcreteModuleClass@V?$ModuleTag@$05$E?STREAK_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?STREAK_DRAW_MODULE_NAME@2@3QBDBVStreakDrawModule@2@VStreakDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@QAE@XZ
ConcreteModuleClass<ModuleTag<6, STREAK_DRAW_MODULE_KEY, STREAK_DRAW_MODULE_NAME, StreakDrawModule, StreakDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::~ConcreteModuleClass()
{
    *(const void **)this = (const void *)g_01110820;
}

// ?createTemplate@?$ConcreteModuleClass@V?$ModuleTag@$05$E?STREAK_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?STREAK_DRAW_MODULE_NAME@2@3QBDBVStreakDrawModule@2@VStreakDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVStreakDrawModuleTemplate@2@PAVINI@@@Z
StreakDrawModuleTemplate *ConcreteModuleClass<ModuleTag<6, STREAK_DRAW_MODULE_KEY, STREAK_DRAW_MODULE_NAME, StreakDrawModule, StreakDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::createTemplate(INI *ini) const
{
    std::auto_ptr<StreakDrawModuleTemplate> moduleTemplate(
        (StreakDrawModuleTemplate *)new StreakDrawTemplateAllocation);
    ((StreakDrawTemplateParseShim *)moduleTemplate.get())->parse(ini);
    return moduleTemplate.release();
}

// ?createTemplate@?$ConcreteModuleClass@V?$ModuleTag@$05$E?STREAK_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?STREAK_DRAW_MODULE_NAME@2@3QBDBVStreakDrawModule@2@VStreakDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVStreakDrawModuleTemplate@2@XZ
StreakDrawModuleTemplate *ConcreteModuleClass<ModuleTag<6, STREAK_DRAW_MODULE_KEY, STREAK_DRAW_MODULE_NAME, StreakDrawModule, StreakDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::createTemplate() const
{
    return (StreakDrawModuleTemplate *)new StreakDrawTemplateAllocation;
}

// ?getClass@?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?STREAK_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?STREAK_DRAW_MODULE_NAME@2@3QBDBVStreakDrawModule@2@VStreakDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@UBEABV?$ConcreteModuleClass@V?$ModuleTag@$05$E?STREAK_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?STREAK_DRAW_MODULE_NAME@2@3QBDBVStreakDrawModule@2@VStreakDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@2@XZ
const ConcreteModuleClass<ModuleTag<6, STREAK_DRAW_MODULE_KEY, STREAK_DRAW_MODULE_NAME, StreakDrawModule, StreakDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > > &ConcreteModuleTemplate<ModuleTag<6, STREAK_DRAW_MODULE_KEY, STREAK_DRAW_MODULE_NAME, StreakDrawModule, StreakDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::getClass() const
{
    return ConcreteModuleClass<ModuleTag<6, STREAK_DRAW_MODULE_KEY, STREAK_DRAW_MODULE_NAME, StreakDrawModule, StreakDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::getInstance();
}

// ?getInstance@?$ConcreteModuleClass@V?$ModuleTag@$05$E?STREAK_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?STREAK_DRAW_MODULE_NAME@2@3QBDBVStreakDrawModule@2@VStreakDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ
// The named data-bearing definition lives in
// StreakDrawConcreteModuleClassGetInstance.cpp; the constructor and destructor
// above remain here as independently matched bulk-TU members.

// ??0?$ConcreteModuleClass@V?$ModuleTag@$07$E?LIFE_EVENT_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIFE_EVENT_MODULE_NAME@2@3QBDBVLifeEventModule@2@VLifeEventModuleTemplate@2@VParticleLifeEventModule@2@VParticleLifeEventModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@AAE@XZ
ConcreteModuleClass<ModuleTag<8, LIFE_EVENT_MODULE_KEY, LIFE_EVENT_MODULE_NAME, LifeEventModule, LifeEventModuleTemplate, ParticleLifeEventModule, ParticleLifeEventModuleTemplate> >::ConcreteModuleClass()
{
    const void *first = *reinterpret_cast<void **>(lifeEventSourceAt4);
    void **slots = reinterpret_cast<void **>(this);
    const void *second = *reinterpret_cast<void **>(lifeEventSourceAt8);
    slots[0] = ( void *)g_01110874;
    slots[1] = (void *)second;
    slots[2] = (void *)first;
    slots[3] = *reinterpret_cast<void **>(&CategoryModuleClass<8>::s_firstList);
    *reinterpret_cast<void **>(&CategoryModuleClass<8>::s_firstList) = this;
    slots[0] = ( void *)lifeEventVtable;
}

// ??1?$ConcreteModuleClass@V?$ModuleTag@$07$E?LIFE_EVENT_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIFE_EVENT_MODULE_NAME@2@3QBDBVLifeEventModule@2@VLifeEventModuleTemplate@2@VParticleLifeEventModule@2@VParticleLifeEventModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@QAE@XZ
ConcreteModuleClass<ModuleTag<8, LIFE_EVENT_MODULE_KEY, LIFE_EVENT_MODULE_NAME, LifeEventModule, LifeEventModuleTemplate, ParticleLifeEventModule, ParticleLifeEventModuleTemplate> >::~ConcreteModuleClass()
{
    *(const void **)this = (const void *)g_01110874;
}

// ?createTemplate@?$ConcreteModuleClass@V?$ModuleTag@$07$E?LIFE_EVENT_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIFE_EVENT_MODULE_NAME@2@3QBDBVLifeEventModule@2@VLifeEventModuleTemplate@2@VParticleLifeEventModule@2@VParticleLifeEventModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVLifeEventModuleTemplate@2@PAVINI@@@Z
LifeEventModuleTemplate *ConcreteModuleClass<ModuleTag<8, LIFE_EVENT_MODULE_KEY, LIFE_EVENT_MODULE_NAME, LifeEventModule, LifeEventModuleTemplate, ParticleLifeEventModule, ParticleLifeEventModuleTemplate> >::createTemplate(INI *ini) const
{
    std::auto_ptr<LifeEventModuleTemplate> moduleTemplate(
        (LifeEventModuleTemplate *)new ParticleLifeEventModuleTemplate);
    ((LifeEventTemplateParseShim *)moduleTemplate.get())->parse(ini);
    return moduleTemplate.release();
}

// ?createTemplate@?$ConcreteModuleClass@V?$ModuleTag@$07$E?LIFE_EVENT_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIFE_EVENT_MODULE_NAME@2@3QBDBVLifeEventModule@2@VLifeEventModuleTemplate@2@VParticleLifeEventModule@2@VParticleLifeEventModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVLifeEventModuleTemplate@2@XZ
LifeEventModuleTemplate *ConcreteModuleClass<ModuleTag<8, LIFE_EVENT_MODULE_KEY, LIFE_EVENT_MODULE_NAME, LifeEventModule, LifeEventModuleTemplate, ParticleLifeEventModule, ParticleLifeEventModuleTemplate> >::createTemplate() const
{
    return (LifeEventModuleTemplate *)new ParticleLifeEventModuleTemplate;
}
// ?getClass@?$ConcreteModuleTemplate@V?$ModuleTag@$07$E?LIFE_EVENT_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIFE_EVENT_MODULE_NAME@2@3QBDBVLifeEventModule@2@VLifeEventModuleTemplate@2@VParticleLifeEventModule@2@VParticleLifeEventModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@UBEABV?$ConcreteModuleClass@V?$ModuleTag@$07$E?LIFE_EVENT_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIFE_EVENT_MODULE_NAME@2@3QBDBVLifeEventModule@2@VLifeEventModuleTemplate@2@VParticleLifeEventModule@2@VParticleLifeEventModuleTemplate@2@@FXParticleSystem@@@2@XZ
const ConcreteModuleClass<ModuleTag<8, LIFE_EVENT_MODULE_KEY, LIFE_EVENT_MODULE_NAME, LifeEventModule, LifeEventModuleTemplate, ParticleLifeEventModule, ParticleLifeEventModuleTemplate> > &ConcreteModuleTemplate<ModuleTag<8, LIFE_EVENT_MODULE_KEY, LIFE_EVENT_MODULE_NAME, LifeEventModule, LifeEventModuleTemplate, ParticleLifeEventModule, ParticleLifeEventModuleTemplate> >::getClass() const
{
    return ConcreteModuleClass<ModuleTag<8, LIFE_EVENT_MODULE_KEY, LIFE_EVENT_MODULE_NAME, LifeEventModule, LifeEventModuleTemplate, ParticleLifeEventModule, ParticleLifeEventModuleTemplate> >::getInstance();
}

// The named data-bearing definition lives in
// LifeEventConcreteModuleClassGetInstance.cpp; the constructor and
// destructor above remain here as independently matched bulk-TU members.

// ??0?$ConcreteModuleClass@V?$ModuleTag@$07$E?TERRAIN_COLLISION_MODULE_KEY@FXParticleSystem@@3QBDB$E?TERRAIN_COLLISION_MODULE_NAME@2@3QBDBVTerrainCollisionModule@2@VTerrainCollisionModuleTemplate@2@VParticleTerrainCollisionModule@2@VParticleTerrainCollisionModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@AAE@XZ
ConcreteModuleClass<ModuleTag<8, TERRAIN_COLLISION_MODULE_KEY, TERRAIN_COLLISION_MODULE_NAME, TerrainCollisionModule, TerrainCollisionModuleTemplate, ParticleTerrainCollisionModule, ParticleTerrainCollisionModuleTemplate> >::ConcreteModuleClass()
{
    const void *first = *reinterpret_cast<void **>(terrainCollisionSourceAt4);
    void **slots = reinterpret_cast<void **>(this);
    const void *second = *reinterpret_cast<void **>(terrainCollisionSourceAt8);
    slots[0] = ( void *)g_01110874;
    slots[1] = (void *)second;
    slots[2] = (void *)first;
    slots[3] = *reinterpret_cast<void **>(&CategoryModuleClass<8>::s_firstList);
    *reinterpret_cast<void **>(&CategoryModuleClass<8>::s_firstList) = this;
    slots[0] = ( void *)terrainCollisionVtable;
}

// ??1?$ConcreteModuleClass@V?$ModuleTag@$07$E?TERRAIN_COLLISION_MODULE_KEY@FXParticleSystem@@3QBDB$E?TERRAIN_COLLISION_MODULE_NAME@2@3QBDBVTerrainCollisionModule@2@VTerrainCollisionModuleTemplate@2@VParticleTerrainCollisionModule@2@VParticleTerrainCollisionModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@QAE@XZ
ConcreteModuleClass<ModuleTag<8, TERRAIN_COLLISION_MODULE_KEY, TERRAIN_COLLISION_MODULE_NAME, TerrainCollisionModule, TerrainCollisionModuleTemplate, ParticleTerrainCollisionModule, ParticleTerrainCollisionModuleTemplate> >::~ConcreteModuleClass()
{
    *(const void **)this = (const void *)g_01110874;
}

// ?createTemplate@?$ConcreteModuleClass@V?$ModuleTag@$07$E?TERRAIN_COLLISION_MODULE_KEY@FXParticleSystem@@3QBDB$E?TERRAIN_COLLISION_MODULE_NAME@2@3QBDBVTerrainCollisionModule@2@VTerrainCollisionModuleTemplate@2@VParticleTerrainCollisionModule@2@VParticleTerrainCollisionModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVTerrainCollisionModuleTemplate@2@PAVINI@@@Z
TerrainCollisionModuleTemplate *ConcreteModuleClass<ModuleTag<8, TERRAIN_COLLISION_MODULE_KEY, TERRAIN_COLLISION_MODULE_NAME, TerrainCollisionModule, TerrainCollisionModuleTemplate, ParticleTerrainCollisionModule, ParticleTerrainCollisionModuleTemplate> >::createTemplate(INI *ini) const
{
    std::auto_ptr<TerrainCollisionModuleTemplate> moduleTemplate(new ParticleTerrainCollisionModuleTemplate);
    ((TerrainCollisionTemplateParseShim *)moduleTemplate.get())->parse(ini);
    return moduleTemplate.release();
}

// ?createTemplate@?$ConcreteModuleClass@V?$ModuleTag@$07$E?TERRAIN_COLLISION_MODULE_KEY@FXParticleSystem@@3QBDB$E?TERRAIN_COLLISION_MODULE_NAME@2@3QBDBVTerrainCollisionModule@2@VTerrainCollisionModuleTemplate@2@VParticleTerrainCollisionModule@2@VParticleTerrainCollisionModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVTerrainCollisionModuleTemplate@2@XZ
TerrainCollisionModuleTemplate *ConcreteModuleClass<ModuleTag<8, TERRAIN_COLLISION_MODULE_KEY, TERRAIN_COLLISION_MODULE_NAME, TerrainCollisionModule, TerrainCollisionModuleTemplate, ParticleTerrainCollisionModule, ParticleTerrainCollisionModuleTemplate> >::createTemplate() const
{
    return (TerrainCollisionModuleTemplate *)new TerrainCollisionTemplateAllocation;
}

// ?getClass@?$ConcreteModuleTemplate@V?$ModuleTag@$07$E?TERRAIN_COLLISION_MODULE_KEY@FXParticleSystem@@3QBDB$E?TERRAIN_COLLISION_MODULE_NAME@2@3QBDBVTerrainCollisionModule@2@VTerrainCollisionModuleTemplate@2@VParticleTerrainCollisionModule@2@VParticleTerrainCollisionModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@UBEABV?$ConcreteModuleClass@V?$ModuleTag@$07$E?TERRAIN_COLLISION_MODULE_KEY@FXParticleSystem@@3QBDB$E?TERRAIN_COLLISION_MODULE_NAME@2@3QBDBVTerrainCollisionModule@2@VTerrainCollisionModuleTemplate@2@VParticleTerrainCollisionModule@2@VParticleTerrainCollisionModuleTemplate@2@@FXParticleSystem@@@2@XZ
const ConcreteModuleClass<ModuleTag<8, TERRAIN_COLLISION_MODULE_KEY, TERRAIN_COLLISION_MODULE_NAME, TerrainCollisionModule, TerrainCollisionModuleTemplate, ParticleTerrainCollisionModule, ParticleTerrainCollisionModuleTemplate> > &ConcreteModuleTemplate<ModuleTag<8, TERRAIN_COLLISION_MODULE_KEY, TERRAIN_COLLISION_MODULE_NAME, TerrainCollisionModule, TerrainCollisionModuleTemplate, ParticleTerrainCollisionModule, ParticleTerrainCollisionModuleTemplate> >::getClass() const
{
    return ConcreteModuleClass<ModuleTag<8, TERRAIN_COLLISION_MODULE_KEY, TERRAIN_COLLISION_MODULE_NAME, TerrainCollisionModule, TerrainCollisionModuleTemplate, ParticleTerrainCollisionModule, ParticleTerrainCollisionModuleTemplate> >::getInstance();
}

// The named data-bearing definition lives in
// TerrainCollisionConcreteModuleClassGetInstance.cpp; the constructor and
// destructor above remain here as independently matched bulk-TU members.

// ??0?$ConcreteModuleClass@UOrthoEmissionVelocityModuleTag@FXParticleSystem@@@FXParticleSystem@@AAE@XZ
ConcreteModuleClass<OrthoEmissionVelocityModuleTag>::ConcreteModuleClass()
{
    const void *first = *reinterpret_cast<void **>(orthoEmissionVelocitySourceAt8);
    void **self = reinterpret_cast<void **>(this);
    const void *second = *reinterpret_cast<void **>(orthoEmissionVelocitySourceAt4);
    *reinterpret_cast<void **>(&CategoryModuleClass<4>::s_defaultModule) = this;
    self[0] = ( void *)g_01110880;
    self[1] = (void *)second;
    self[2] = (void *)first;
    self[3] = *reinterpret_cast<void **>(&CategoryModuleClass<4>::s_firstList);
    *reinterpret_cast<void **>(&CategoryModuleClass<4>::s_firstList) = this;
    self[0] = ( void *)orthoEmissionVelocityVtable;
}

// ??1?$ConcreteModuleClass@UOrthoEmissionVelocityModuleTag@FXParticleSystem@@@FXParticleSystem@@QAE@XZ
ConcreteModuleClass<OrthoEmissionVelocityModuleTag>::~ConcreteModuleClass()
{
    *(const void **)this = (const void *)g_01110880;
}

// ?createTemplate@?$ConcreteModuleClass@UOrthoEmissionVelocityModuleTag@FXParticleSystem@@@FXParticleSystem@@UBEPAVOrthoEmissionVelocityModuleTemplate@2@PAVINI@@@Z
OrthoEmissionVelocityModuleTemplate *ConcreteModuleClass<OrthoEmissionVelocityModuleTag>::createTemplate(INI *ini) const
{
    std::auto_ptr<OrthoEmissionVelocityModuleTemplate> moduleTemplate(
        (OrthoEmissionVelocityModuleTemplate *)new OrthoEmissionVelocityTemplateAllocation);
    ((OrthoEmissionVelocityTemplateParseShim *)moduleTemplate.get())->parse(ini);
    return moduleTemplate.release();
}

// ?createTemplate@?$ConcreteModuleClass@UOrthoEmissionVelocityModuleTag@FXParticleSystem@@@FXParticleSystem@@UBEPAVOrthoEmissionVelocityModuleTemplate@2@XZ
OrthoEmissionVelocityModuleTemplate *ConcreteModuleClass<OrthoEmissionVelocityModuleTag>::createTemplate() const
{
    return (OrthoEmissionVelocityModuleTemplate *)new OrthoEmissionVelocityTemplateAllocation;
}

// ?getClass@?$ConcreteModuleTemplate@UOrthoEmissionVelocityModuleTag@FXParticleSystem@@@FXParticleSystem@@UBEABV?$ConcreteModuleClass@UOrthoEmissionVelocityModuleTag@FXParticleSystem@@@2@XZ
const ConcreteModuleClass<OrthoEmissionVelocityModuleTag> &ConcreteModuleTemplate<OrthoEmissionVelocityModuleTag>::getClass() const
{
    return ConcreteModuleClass<OrthoEmissionVelocityModuleTag>::getInstance();
}

// ?getInstance@?$ConcreteModuleClass@UOrthoEmissionVelocityModuleTag@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ
// The named data-bearing definition lives in
// OrthoEmissionVelocityConcreteModuleClassGetInstance.cpp; the constructor and destructor
// above remain here as independently matched bulk-TU members.

// ??0?$ConcreteModuleClass@UPointEmissionVolumeModuleTag@FXParticleSystem@@@FXParticleSystem@@AAE@XZ
ConcreteModuleClass<PointEmissionVolumeModuleTag>::ConcreteModuleClass()
{
    const void *first = *reinterpret_cast<void **>(pointEmissionVolumeSourceAt8);
    void **self = reinterpret_cast<void **>(this);
    const void *second = *reinterpret_cast<void **>(pointEmissionVolumeSourceAt4);
    *reinterpret_cast<void **>(&CategoryModuleClass<5>::s_defaultModule) = this;
    self[0] = ( void *)g_0111088C;
    self[1] = (void *)second;
    self[2] = (void *)first;
    self[3] = *reinterpret_cast<void **>(&CategoryModuleClass<5>::s_firstList);
    *reinterpret_cast<void **>(&CategoryModuleClass<5>::s_firstList) = this;
    self[0] = ( void *)pointEmissionVolumeVtable;
}

// ??1?$ConcreteModuleClass@UPointEmissionVolumeModuleTag@FXParticleSystem@@@FXParticleSystem@@QAE@XZ
ConcreteModuleClass<PointEmissionVolumeModuleTag>::~ConcreteModuleClass()
{
    *(const void **)this = (const void *)g_0111088C;
}

// ?createTemplate@?$ConcreteModuleClass@UPointEmissionVolumeModuleTag@FXParticleSystem@@@FXParticleSystem@@UBEPAVPointEmissionVolumeModuleTemplate@2@PAVINI@@@Z
PointEmissionVolumeModuleTemplate *ConcreteModuleClass<PointEmissionVolumeModuleTag>::createTemplate(INI *ini) const
{
    std::auto_ptr<PointEmissionVolumeModuleTemplate> moduleTemplate(
        (PointEmissionVolumeModuleTemplate *)new PointEmissionVolumeTemplateAllocation);
    ((PointEmissionVolumeTemplateParseShim *)moduleTemplate.get())->parse(ini);
    return moduleTemplate.release();
}

// ?createTemplate@?$ConcreteModuleClass@UPointEmissionVolumeModuleTag@FXParticleSystem@@@FXParticleSystem@@UBEPAVPointEmissionVolumeModuleTemplate@2@XZ
PointEmissionVolumeModuleTemplate *ConcreteModuleClass<PointEmissionVolumeModuleTag>::createTemplate() const
{
    PointEmissionVolumeModuleTemplate *result =
        (PointEmissionVolumeModuleTemplate *)::operator new(0x10);
    if (result != 0) {
        *(volatile unsigned int *)((unsigned char *)result + 4) = (unsigned int)__identifier("??_7?$CategoryModuleInfo@$04@FXParticleSystem@@6B@");
        *(volatile unsigned int *)((unsigned char *)result + 8) = (unsigned int)__identifier("??_7EmissionVolumeInfo@FXParticleSystem@@6B@");
        *((volatile unsigned char *)result + 0x0c) = 0;
        *(volatile unsigned int *)result = (unsigned int)g_Va0111117C;
        *(volatile unsigned int *)((unsigned char *)result + 4) = (unsigned int)g_Va01111178;
        *(volatile unsigned int *)((unsigned char *)result + 8) = (unsigned int)g_Va01111164;
        return result;
    }
    return 0;
}

// ?getClass@?$ConcreteModuleTemplate@UPointEmissionVolumeModuleTag@FXParticleSystem@@@FXParticleSystem@@UBEABV?$ConcreteModuleClass@UPointEmissionVolumeModuleTag@FXParticleSystem@@@2@XZ
const ConcreteModuleClass<PointEmissionVolumeModuleTag> &ConcreteModuleTemplate<PointEmissionVolumeModuleTag>::getClass() const
{
    return ConcreteModuleClass<PointEmissionVolumeModuleTag>::getInstance();
}

// ?getInstance@?$ConcreteModuleClass@UPointEmissionVolumeModuleTag@FXParticleSystem@@@FXParticleSystem@@SAABV12@XZ
// The named data-bearing definition lives in
// PointEmissionVolumeConcreteModuleClassGetInstance.cpp; the constructor and destructor
// above remain here as independently matched bulk-TU members.

// ??0?$ConcreteModuleTemplate@V?$DefaultModuleTag@$0A@@FXParticleSystem@@@FXParticleSystem@@QAE@ABV01@@Z
ConcreteModuleTemplate<DefaultModuleTag<0> >::ConcreteModuleTemplate(const ConcreteModuleTemplate<DefaultModuleTag<0> > &that)
{
    ((DefaultModuleTemplate0CopyCtorShim *)this)->construct(&that);
    *(volatile unsigned int *)this = (unsigned int)&DefaultModuleTemplate0Concrete_vtbl0;
    *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)&DefaultModuleTemplate0Concrete_vtbl4;
    *(volatile unsigned int *)((unsigned char *)this + 8) = (unsigned int)&DefaultModuleTemplate0Concrete_vtbl8;
}

// ??0?$ConcreteModuleTemplate@V?$DefaultModuleTag@$0A@@FXParticleSystem@@@FXParticleSystem@@QAE@XZ
ConcreteModuleTemplate<DefaultModuleTag<0> >::ConcreteModuleTemplate()
{
    ((DefaultModuleTemplate0CtorShim *)this)->construct();
    *(volatile unsigned int *)this = (unsigned int)&DefaultModuleTemplate0Concrete_vtbl0;
    *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)&DefaultModuleTemplate0Concrete_vtbl4;
    *(volatile unsigned int *)((unsigned char *)this + 8) = (unsigned int)&DefaultModuleTemplate0Concrete_vtbl8;
}

// ??1?$ConcreteModuleTemplate@V?$DefaultModuleTag@$0A@@FXParticleSystem@@@FXParticleSystem@@UAE@XZ
ConcreteModuleTemplate<DefaultModuleTag<0> >::~ConcreteModuleTemplate()
{
    unsigned char *info = this ? (unsigned char *)this + 8 : 0;
    *(volatile unsigned int *)info = (unsigned int)g_vtbl_01073744;

    unsigned char *base = this ? (unsigned char *)this + 4 : 0;
    *(volatile unsigned int *)base = (unsigned int)__identifier("??_7?$CategoryModuleInfo@$0A@@FXParticleSystem@@6B@");
    *(volatile unsigned int *)this = (unsigned int)g_vtbl_01073758;
}

// ??4?$ConcreteModuleTemplate@V?$DefaultModuleTag@$0A@@FXParticleSystem@@@FXParticleSystem@@QAEAAV01@ABV01@@Z
ConcreteModuleTemplate<DefaultModuleTag<0> > &ConcreteModuleTemplate<DefaultModuleTag<0> >::operator=(const ConcreteModuleTemplate<DefaultModuleTag<0> > &that)
{
    const void *source = &that;
    const unsigned char *info = source ? (const unsigned char *)source + 8 : 0;
    ((DefaultColorModuleInfo *)((unsigned char *)this + 8))->operator=(
        *(const DefaultColorModuleInfo *)info);
    return *this;
}

// ?createModule@?$ConcreteModuleTemplate@V?$DefaultModuleTag@$0A@@FXParticleSystem@@@FXParticleSystem@@UAEPAV?$DefaultModule@$0A@@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z
DefaultModule<0> *ConcreteModuleTemplate<DefaultModuleTag<0> >::createModule(TrackingPtr<ParticleSystem> &sys)
{
    return (DefaultModule<0> *)new DefaultModule0Allocation(sys, this);
}

// ??0?$ConcreteModuleTemplate@V?$DefaultModuleTag@$00@FXParticleSystem@@@FXParticleSystem@@QAE@ABV01@@Z
ConcreteModuleTemplate<DefaultModuleTag<1> >::ConcreteModuleTemplate(const ConcreteModuleTemplate<DefaultModuleTag<1> > &that)
{
    ((DefaultModuleTemplate1CopyCtorShim *)this)->construct(&that);
    *(volatile unsigned int *)this = (unsigned int)&DefaultModuleTemplate1Concrete_vtbl0;
    *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)&DefaultModuleTemplate1Concrete_vtbl4;
    *(volatile unsigned int *)((unsigned char *)this + 8) = (unsigned int)&DefaultModuleTemplate1Concrete_vtbl8;
}

// ??0?$ConcreteModuleTemplate@V?$DefaultModuleTag@$00@FXParticleSystem@@@FXParticleSystem@@QAE@XZ
ConcreteModuleTemplate<DefaultModuleTag<1> >::ConcreteModuleTemplate()
{
    ((DefaultModuleTemplate1CtorShim *)this)->construct();
    *(volatile unsigned int *)this = (unsigned int)&DefaultModuleTemplate1Concrete_vtbl0;
    *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)&DefaultModuleTemplate1Concrete_vtbl4;
    *(volatile unsigned int *)((unsigned char *)this + 8) = (unsigned int)&DefaultModuleTemplate1Concrete_vtbl8;
}

// ??1?$ConcreteModuleTemplate@V?$DefaultModuleTag@$00@FXParticleSystem@@@FXParticleSystem@@UAE@XZ
ConcreteModuleTemplate<DefaultModuleTag<1> >::~ConcreteModuleTemplate()
{
    unsigned char *info = this ? (unsigned char *)this + 8 : 0;
    *(volatile unsigned int *)info = (unsigned int)g_vtbl_01073744;

    unsigned char *base = this ? (unsigned char *)this + 4 : 0;
    *(volatile unsigned int *)base = (unsigned int)__identifier("??_7BaseY005E7360Secondary@@6B@");
    *(volatile unsigned int *)this = (unsigned int)g_vtbl_01073758;
}

// ??4?$ConcreteModuleTemplate@V?$DefaultModuleTag@$00@FXParticleSystem@@@FXParticleSystem@@QAEAAV01@ABV01@@Z
ConcreteModuleTemplate<DefaultModuleTag<1> > &ConcreteModuleTemplate<DefaultModuleTag<1> >::operator=(const ConcreteModuleTemplate<DefaultModuleTag<1> > &that)
{
    const void *source = &that;
    const unsigned char *info = source ? (const unsigned char *)source + 8 : 0;
    ((DefaultAlphaModuleInfo *)((unsigned char *)this + 8))->operator=(
        *(const DefaultAlphaModuleInfo *)info);
    return *this;
}

// ?createModule@?$ConcreteModuleTemplate@V?$DefaultModuleTag@$00@FXParticleSystem@@@FXParticleSystem@@UAEPAV?$DefaultModule@$00@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z
DefaultModule<1> *ConcreteModuleTemplate<DefaultModuleTag<1> >::createModule(TrackingPtr<ParticleSystem> &sys)
{
    return (DefaultModule<1> *)new DefaultModule1Allocation(sys, this);
}

// ??0?$ConcreteModuleTemplate@V?$DefaultModuleTag@$01@FXParticleSystem@@@FXParticleSystem@@QAE@ABV01@@Z
ConcreteModuleTemplate<DefaultModuleTag<2> >::ConcreteModuleTemplate(const ConcreteModuleTemplate<DefaultModuleTag<2> > &that)
{
    ((DefaultModuleTemplate2CopyCtorShim *)this)->construct(&that);
    *(volatile unsigned int *)this = (unsigned int)&DefaultModuleTemplate2Concrete_vtbl0;
    *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)&DefaultModuleTemplate2Concrete_vtbl4;
    *(volatile unsigned int *)((unsigned char *)this + 8) = (unsigned int)&DefaultModuleTemplate2Concrete_vtbl8;
}

// ??0?$ConcreteModuleTemplate@V?$DefaultModuleTag@$01@FXParticleSystem@@@FXParticleSystem@@QAE@XZ
ConcreteModuleTemplate<DefaultModuleTag<2> >::ConcreteModuleTemplate()
{
    ((DefaultModuleTemplate2CtorShim *)this)->construct();
    *(volatile unsigned int *)this = (unsigned int)&DefaultModuleTemplate2Concrete_vtbl0;
    *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)&DefaultModuleTemplate2Concrete_vtbl4;
    *(volatile unsigned int *)((unsigned char *)this + 8) = (unsigned int)&DefaultModuleTemplate2Concrete_vtbl8;
}

// ??1?$ConcreteModuleTemplate@V?$DefaultModuleTag@$01@FXParticleSystem@@@FXParticleSystem@@UAE@XZ
ConcreteModuleTemplate<DefaultModuleTag<2> >::~ConcreteModuleTemplate()
{
    unsigned char *info = this ? (unsigned char *)this + 8 : 0;
    *(volatile unsigned int *)info = (unsigned int)g_vtbl_01073744;

    unsigned char *base = this ? (unsigned char *)this + 4 : 0;
    *(volatile unsigned int *)base = (unsigned int)__identifier("??_7?$CategoryModuleInfo@$01@FXParticleSystem@@6B@");
    *(volatile unsigned int *)this = (unsigned int)g_vtbl_01073758;
}

// ??4?$ConcreteModuleTemplate@V?$DefaultModuleTag@$01@FXParticleSystem@@@FXParticleSystem@@QAEAAV01@ABV01@@Z
ConcreteModuleTemplate<DefaultModuleTag<2> > &ConcreteModuleTemplate<DefaultModuleTag<2> >::operator=(const ConcreteModuleTemplate<DefaultModuleTag<2> > &that)
{
    const void *source = &that;
    const unsigned char *info = source ? (const unsigned char *)source + 8 : 0;
    ((DefaultUpdateModuleInfo *)((unsigned char *)this + 8))->operator=(
        *(const DefaultUpdateModuleInfo *)info);
    return *this;
}

// ?createModule@?$ConcreteModuleTemplate@V?$DefaultModuleTag@$01@FXParticleSystem@@@FXParticleSystem@@UAEPAV?$DefaultModule@$01@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z
DefaultModule<2> *ConcreteModuleTemplate<DefaultModuleTag<2> >::createModule(TrackingPtr<ParticleSystem> &sys)
{
    return (DefaultModule<2> *)new DefaultModule2Allocation(sys, this);
}

// ??0?$ConcreteModuleTemplate@V?$DefaultModuleTag@$02@FXParticleSystem@@@FXParticleSystem@@QAE@ABV01@@Z
ConcreteModuleTemplate<DefaultModuleTag<3> >::ConcreteModuleTemplate(const ConcreteModuleTemplate<DefaultModuleTag<3> > &that)
{
    ((DefaultModuleTemplate3CopyCtorShim *)this)->construct(&that);
    *(volatile unsigned int *)this = (unsigned int)&DefaultModuleTemplate3Concrete_vtbl0;
    *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)&DefaultModuleTemplate3Concrete_vtbl4;
    *(volatile unsigned int *)((unsigned char *)this + 8) = (unsigned int)&DefaultModuleTemplate3Concrete_vtbl8;
}

// ??0?$ConcreteModuleTemplate@V?$DefaultModuleTag@$02@FXParticleSystem@@@FXParticleSystem@@QAE@XZ
ConcreteModuleTemplate<DefaultModuleTag<3> >::ConcreteModuleTemplate()
{
    ((DefaultModuleTemplate3CtorShim *)this)->construct();
    *(volatile unsigned int *)this = (unsigned int)&DefaultModuleTemplate3Concrete_vtbl0;
    *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)&DefaultModuleTemplate3Concrete_vtbl4;
    *(volatile unsigned int *)((unsigned char *)this + 8) = (unsigned int)&DefaultModuleTemplate3Concrete_vtbl8;
}

// ??1?$ConcreteModuleTemplate@V?$DefaultModuleTag@$02@FXParticleSystem@@@FXParticleSystem@@UAE@XZ
ConcreteModuleTemplate<DefaultModuleTag<3> >::~ConcreteModuleTemplate()
{
    unsigned char *info = this ? (unsigned char *)this + 8 : 0;
    *(volatile unsigned int *)info = (unsigned int)g_vtbl_01073744;

    unsigned char *base = this ? (unsigned char *)this + 4 : 0;
    *(volatile unsigned int *)base = (unsigned int)__identifier("??_7?$CategoryModuleInfo@$02@FXParticleSystem@@6B@");
    *(volatile unsigned int *)this = (unsigned int)g_vtbl_01073758;
}

// ??4?$ConcreteModuleTemplate@V?$DefaultModuleTag@$02@FXParticleSystem@@@FXParticleSystem@@QAEAAV01@ABV01@@Z
ConcreteModuleTemplate<DefaultModuleTag<3> > &ConcreteModuleTemplate<DefaultModuleTag<3> >::operator=(const ConcreteModuleTemplate<DefaultModuleTag<3> > &that)
{
	struct VariableBlock {
		unsigned int value0;
		unsigned int value1;
		unsigned int value2;
	};

	const void *src = &that;
	const unsigned char *base = src ? (const unsigned char *)src + 8 : 0;
	memcpy((unsigned char *)this + 0x0c, base + 4, 12);
	*((unsigned int *)((unsigned char *)this + 0x18)) = *(const unsigned int *)(base + 0x10);
	base += 0x14;
	*(VariableBlock *)((unsigned char *)this + 0x1c) = *(const VariableBlock *)base;
	return *this;
}

// ?createModule@?$ConcreteModuleTemplate@V?$DefaultModuleTag@$02@FXParticleSystem@@@FXParticleSystem@@UAEPAV?$DefaultModule@$02@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z
DefaultModule<3> *ConcreteModuleTemplate<DefaultModuleTag<3> >::createModule(TrackingPtr<ParticleSystem> &sys)
{
    return (DefaultModule<3> *)new DefaultModule3Allocation(sys, this);
}

// ??0?$ConcreteModuleTemplate@V?$DefaultModuleTag@$05@FXParticleSystem@@@FXParticleSystem@@QAE@ABV01@@Z
ConcreteModuleTemplate<DefaultModuleTag<6> >::ConcreteModuleTemplate(const ConcreteModuleTemplate<DefaultModuleTag<6> > &that)
{
    ((DefaultModuleTemplate6CopyCtorShim *)this)->construct(&that);
    *(volatile unsigned int *)this = (unsigned int)&DefaultModuleTemplate6Concrete_vtbl0;
    *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)&DefaultModuleTemplate6Concrete_vtbl4;
    *(volatile unsigned int *)((unsigned char *)this + 8) = (unsigned int)&DefaultModuleTemplate6Concrete_vtbl8;
}

// ??0?$ConcreteModuleTemplate@V?$DefaultModuleTag@$05@FXParticleSystem@@@FXParticleSystem@@QAE@XZ
ConcreteModuleTemplate<DefaultModuleTag<6> >::ConcreteModuleTemplate()
{
    ((DefaultModuleTemplate6CtorShim *)this)->construct();
    *(volatile unsigned int *)this = (unsigned int)&DefaultModuleTemplate6Concrete_vtbl0;
    *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)&DefaultModuleTemplate6Concrete_vtbl4;
    *(volatile unsigned int *)((unsigned char *)this + 8) = (unsigned int)&DefaultModuleTemplate6Concrete_vtbl8;
}

// ??1?$ConcreteModuleTemplate@V?$DefaultModuleTag@$05@FXParticleSystem@@@FXParticleSystem@@UAE@XZ
ConcreteModuleTemplate<DefaultModuleTag<6> >::~ConcreteModuleTemplate()
{
    unsigned char *info = this ? (unsigned char *)this + 8 : 0;
    *(volatile unsigned int *)info = (unsigned int)g_vtbl_01073744;

    unsigned char *base = this ? (unsigned char *)this + 4 : 0;
    *(volatile unsigned int *)base = (unsigned int)__identifier("??_7?$CategoryModuleInfo@$05@FXParticleSystem@@6B@");
    *(volatile unsigned int *)this = (unsigned int)g_vtbl_01073758;
}

// ??4?$ConcreteModuleTemplate@V?$DefaultModuleTag@$05@FXParticleSystem@@@FXParticleSystem@@QAEAAV01@ABV01@@Z
ConcreteModuleTemplate<DefaultModuleTag<6> > &ConcreteModuleTemplate<DefaultModuleTag<6> >::operator=(const ConcreteModuleTemplate<DefaultModuleTag<6> > &that)
{
    return *this;
}

// ?createModule@?$ConcreteModuleTemplate@V?$DefaultModuleTag@$05@FXParticleSystem@@@FXParticleSystem@@UAEPAV?$DefaultModule@$05@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z
DefaultModule<6> *ConcreteModuleTemplate<DefaultModuleTag<6> >::createModule(TrackingPtr<ParticleSystem> &sys)
{
    return (DefaultModule<6> *)new DefaultModule6Allocation(sys, this);
}

// ??0?$ConcreteModuleTemplate@V?$DefaultModuleTag@$06@FXParticleSystem@@@FXParticleSystem@@QAE@ABV01@@Z
ConcreteModuleTemplate<DefaultModuleTag<7> >::ConcreteModuleTemplate(const ConcreteModuleTemplate<DefaultModuleTag<7> > &that)
{
    ((DefaultModuleTemplate7CopyCtorShim *)this)->construct(&that);
    *(volatile unsigned int *)this = (unsigned int)&DefaultModuleTemplate7Concrete_vtbl0;
    *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)&DefaultModuleTemplate7Concrete_vtbl4;
    *(volatile unsigned int *)((unsigned char *)this + 8) = (unsigned int)&DefaultModuleTemplate7Concrete_vtbl8;
}

// ??0?$ConcreteModuleTemplate@V?$DefaultModuleTag@$06@FXParticleSystem@@@FXParticleSystem@@QAE@XZ
ConcreteModuleTemplate<DefaultModuleTag<7> >::ConcreteModuleTemplate()
{
    ((DefaultModuleTemplate7CtorShim *)this)->construct();
    *(volatile unsigned int *)this = (unsigned int)&DefaultModuleTemplate7Concrete_vtbl0;
    *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)&DefaultModuleTemplate7Concrete_vtbl4;
    *(volatile unsigned int *)((unsigned char *)this + 8) = (unsigned int)&DefaultModuleTemplate7Concrete_vtbl8;
}

// ??1?$ConcreteModuleTemplate@V?$DefaultModuleTag@$06@FXParticleSystem@@@FXParticleSystem@@UAE@XZ
ConcreteModuleTemplate<DefaultModuleTag<7> >::~ConcreteModuleTemplate()
{
    unsigned char *info = this ? (unsigned char *)this + 8 : 0;
    *(volatile unsigned int *)info = (unsigned int)g_vtbl_01073744;

    unsigned char *base = this ? (unsigned char *)this + 4 : 0;
    *(volatile unsigned int *)base = (unsigned int)__identifier("??_7?$CategoryModuleInfo@$06@FXParticleSystem@@6B@");
    *(volatile unsigned int *)this = (unsigned int)g_vtbl_01073758;
}

// ??4?$ConcreteModuleTemplate@V?$DefaultModuleTag@$06@FXParticleSystem@@@FXParticleSystem@@QAEAAV01@ABV01@@Z
ConcreteModuleTemplate<DefaultModuleTag<7> > &ConcreteModuleTemplate<DefaultModuleTag<7> >::operator=(const ConcreteModuleTemplate<DefaultModuleTag<7> > &that)
{
    const void *source = &that;
    const unsigned char *info = source ? (const unsigned char *)source + 8 : 0;
    ((WindModuleInfo *)((unsigned char *)this + 8))->operator=(
        *(const WindModuleInfo *)info);
    return *this;
}

// ?createModule@?$ConcreteModuleTemplate@V?$DefaultModuleTag@$06@FXParticleSystem@@@FXParticleSystem@@UAEPAV?$DefaultModule@$06@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z
DefaultModule<7> *ConcreteModuleTemplate<DefaultModuleTag<7> >::createModule(TrackingPtr<ParticleSystem> &sys)
{
    return (DefaultModule<7> *)new DefaultModule7Allocation(sys, this);
}

// ??0?$ConcreteModuleTemplate@V?$ModuleTag@$01$E?RENDEROBJECT_UPDATE_MODULE_KEY@FXParticleSystem@@3QBDB$E?RENDEROBJECT_UPDATE_MODULE_NAME@2@3QBDBVRenderObjectUpdateModule@2@VRenderObjectUpdateModuleTemplate@2@VRenderObjectParticleUpdateModule@2@VRenderObjectParticleUpdateModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@QAE@ABV01@@Z
ConcreteModuleTemplate<ModuleTag<2, RENDEROBJECT_UPDATE_MODULE_KEY, RENDEROBJECT_UPDATE_MODULE_NAME, RenderObjectUpdateModule, RenderObjectUpdateModuleTemplate, RenderObjectParticleUpdateModule, RenderObjectParticleUpdateModuleTemplate> >::ConcreteModuleTemplate(const ConcreteModuleTemplate<ModuleTag<2, RENDEROBJECT_UPDATE_MODULE_KEY, RENDEROBJECT_UPDATE_MODULE_NAME, RenderObjectUpdateModule, RenderObjectUpdateModuleTemplate, RenderObjectParticleUpdateModule, RenderObjectParticleUpdateModuleTemplate> > &that)
{
    ((RenderObjectUpdateTemplateCopyCtorShim *)this)->construct(&that);
    *(volatile unsigned int *)this = (unsigned int)g_Va01111074;
    *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)g_Va01111070;
    *(volatile unsigned int *)((unsigned char *)this + 8) = (unsigned int)g_Va0111105C;
}

// ??0?$ConcreteModuleTemplate@V?$ModuleTag@$01$E?RENDEROBJECT_UPDATE_MODULE_KEY@FXParticleSystem@@3QBDB$E?RENDEROBJECT_UPDATE_MODULE_NAME@2@3QBDBVRenderObjectUpdateModule@2@VRenderObjectUpdateModuleTemplate@2@VRenderObjectParticleUpdateModule@2@VRenderObjectParticleUpdateModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@QAE@XZ
ConcreteModuleTemplate<ModuleTag<2, RENDEROBJECT_UPDATE_MODULE_KEY, RENDEROBJECT_UPDATE_MODULE_NAME, RenderObjectUpdateModule, RenderObjectUpdateModuleTemplate, RenderObjectParticleUpdateModule, RenderObjectParticleUpdateModuleTemplate> >::ConcreteModuleTemplate()
{
    ((RenderObjectUpdateTemplateCtorShim *)this)->construct();
    *(volatile unsigned int *)this = (unsigned int)g_Va01111074;
    *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)g_Va01111070;
    *(volatile unsigned int *)((unsigned char *)this + 8) = (unsigned int)g_Va0111105C;
}

// ??1?$ConcreteModuleTemplate@V?$ModuleTag@$01$E?RENDEROBJECT_UPDATE_MODULE_KEY@FXParticleSystem@@3QBDB$E?RENDEROBJECT_UPDATE_MODULE_NAME@2@3QBDBVRenderObjectUpdateModule@2@VRenderObjectUpdateModuleTemplate@2@VRenderObjectParticleUpdateModule@2@VRenderObjectParticleUpdateModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@UAE@XZ
ConcreteModuleTemplate<ModuleTag<2, RENDEROBJECT_UPDATE_MODULE_KEY, RENDEROBJECT_UPDATE_MODULE_NAME, RenderObjectUpdateModule, RenderObjectUpdateModuleTemplate, RenderObjectParticleUpdateModule, RenderObjectParticleUpdateModuleTemplate> >::~ConcreteModuleTemplate()
{
    unsigned char *info = this ? (unsigned char *)this + 8 : 0;
    *(volatile unsigned int *)info = (unsigned int)g_vtbl_01073744;

    unsigned char *base = this ? (unsigned char *)this + 4 : 0;
    *(volatile unsigned int *)base = (unsigned int)__identifier("??_7?$CategoryModuleInfo@$01@FXParticleSystem@@6B@");
    *(volatile unsigned int *)this = (unsigned int)g_vtbl_01073758;
}

// ??4?$ConcreteModuleTemplate@V?$ModuleTag@$01$E?RENDEROBJECT_UPDATE_MODULE_KEY@FXParticleSystem@@3QBDB$E?RENDEROBJECT_UPDATE_MODULE_NAME@2@3QBDBVRenderObjectUpdateModule@2@VRenderObjectUpdateModuleTemplate@2@VRenderObjectParticleUpdateModule@2@VRenderObjectParticleUpdateModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@QAEAAV01@ABV01@@Z
ConcreteModuleTemplate<ModuleTag<2, RENDEROBJECT_UPDATE_MODULE_KEY, RENDEROBJECT_UPDATE_MODULE_NAME, RenderObjectUpdateModule, RenderObjectUpdateModuleTemplate, RenderObjectParticleUpdateModule, RenderObjectParticleUpdateModuleTemplate> > &ConcreteModuleTemplate<ModuleTag<2, RENDEROBJECT_UPDATE_MODULE_KEY, RENDEROBJECT_UPDATE_MODULE_NAME, RenderObjectUpdateModule, RenderObjectUpdateModuleTemplate, RenderObjectParticleUpdateModule, RenderObjectParticleUpdateModuleTemplate> >::operator=(const ConcreteModuleTemplate<ModuleTag<2, RENDEROBJECT_UPDATE_MODULE_KEY, RENDEROBJECT_UPDATE_MODULE_NAME, RenderObjectUpdateModule, RenderObjectUpdateModuleTemplate, RenderObjectParticleUpdateModule, RenderObjectParticleUpdateModuleTemplate> > &that)
{
    const void *source = &that;
    const unsigned char *info = source ? (const unsigned char *)source + 8 : 0;
    ((RenderObjectUpdateModuleInfo *)((unsigned char *)this + 8))->operator=(
        *(const RenderObjectUpdateModuleInfo *)info);
    return *this;
}

// ?clone@?$ConcreteModuleTemplate@V?$ModuleTag@$01$E?RENDEROBJECT_UPDATE_MODULE_KEY@FXParticleSystem@@3QBDB$E?RENDEROBJECT_UPDATE_MODULE_NAME@2@3QBDBVRenderObjectUpdateModule@2@VRenderObjectUpdateModuleTemplate@2@VRenderObjectParticleUpdateModule@2@VRenderObjectParticleUpdateModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVRenderObjectUpdateModuleTemplate@2@XZ
// Converted to RenderObjectUpdateConcreteModuleTemplateCloneThunk.cpp.

// ?createModule@?$ConcreteModuleTemplate@V?$ModuleTag@$01$E?RENDEROBJECT_UPDATE_MODULE_KEY@FXParticleSystem@@3QBDB$E?RENDEROBJECT_UPDATE_MODULE_NAME@2@3QBDBVRenderObjectUpdateModule@2@VRenderObjectUpdateModuleTemplate@2@VRenderObjectParticleUpdateModule@2@VRenderObjectParticleUpdateModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAVRenderObjectUpdateModule@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z
__declspec(noinline) RenderObjectUpdateModule *ConcreteModuleTemplate<ModuleTag<2, RENDEROBJECT_UPDATE_MODULE_KEY, RENDEROBJECT_UPDATE_MODULE_NAME, RenderObjectUpdateModule, RenderObjectUpdateModuleTemplate, RenderObjectParticleUpdateModule, RenderObjectParticleUpdateModuleTemplate> >::createModule(TrackingPtr<ParticleSystem> &sys)
{
    return (RenderObjectUpdateModule *)new RenderObjectUpdateModuleAllocation(sys, this);
}

// ??0?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?CYLINDRICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?CYLINDRICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVCylindricalEmissionVelocityModule@2@VCylindricalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@QAE@ABV01@@Z
ConcreteModuleTemplate<ModuleTag<4, CYLINDRICAL_EMISSION_VELOCITY_MODULE_KEY, CYLINDRICAL_EMISSION_VELOCITY_MODULE_NAME, CylindricalEmissionVelocityModule, CylindricalEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > >::ConcreteModuleTemplate(const ConcreteModuleTemplate<ModuleTag<4, CYLINDRICAL_EMISSION_VELOCITY_MODULE_KEY, CYLINDRICAL_EMISSION_VELOCITY_MODULE_NAME, CylindricalEmissionVelocityModule, CylindricalEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > > &that)
{
    ((CylindricalEmissionVelocityTemplateCopyCtorShim *)this)->construct(&that);
    *(volatile unsigned int *)this = (unsigned int)g_Va01111124;
    *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)g_Va01111120;
    *(volatile unsigned int *)((unsigned char *)this + 8) = (unsigned int)g_Va0111110C;
}

// ??0?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?CYLINDRICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?CYLINDRICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVCylindricalEmissionVelocityModule@2@VCylindricalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@QAE@XZ
ConcreteModuleTemplate<ModuleTag<4, CYLINDRICAL_EMISSION_VELOCITY_MODULE_KEY, CYLINDRICAL_EMISSION_VELOCITY_MODULE_NAME, CylindricalEmissionVelocityModule, CylindricalEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > >::ConcreteModuleTemplate()
{
    ((CylindricalEmissionVelocityTemplateCtorShim *)this)->construct();
    *(volatile unsigned int *)this = (unsigned int)g_Va01111124;
    *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)g_Va01111120;
    *(volatile unsigned int *)((unsigned char *)this + 8) = (unsigned int)g_Va0111110C;
}

// ??1?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?CYLINDRICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?CYLINDRICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVCylindricalEmissionVelocityModule@2@VCylindricalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@UAE@XZ
ConcreteModuleTemplate<ModuleTag<4, CYLINDRICAL_EMISSION_VELOCITY_MODULE_KEY, CYLINDRICAL_EMISSION_VELOCITY_MODULE_NAME, CylindricalEmissionVelocityModule, CylindricalEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > >::~ConcreteModuleTemplate()
{
    unsigned char *info = this ? (unsigned char *)this + 8 : 0;
    *(volatile unsigned int *)info = (unsigned int)g_vtbl_01073744;

    unsigned char *base = this ? (unsigned char *)this + 4 : 0;
    *(volatile unsigned int *)base = (unsigned int)__identifier("??_7?$CategoryModuleInfo@$03@FXParticleSystem@@6B@");
    *(volatile unsigned int *)this = (unsigned int)g_vtbl_01073758;
}

// ??4?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?CYLINDRICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?CYLINDRICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVCylindricalEmissionVelocityModule@2@VCylindricalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@QAEAAV01@ABV01@@Z
ConcreteModuleTemplate<ModuleTag<4, CYLINDRICAL_EMISSION_VELOCITY_MODULE_KEY, CYLINDRICAL_EMISSION_VELOCITY_MODULE_NAME, CylindricalEmissionVelocityModule, CylindricalEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > > &ConcreteModuleTemplate<ModuleTag<4, CYLINDRICAL_EMISSION_VELOCITY_MODULE_KEY, CYLINDRICAL_EMISSION_VELOCITY_MODULE_NAME, CylindricalEmissionVelocityModule, CylindricalEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > >::operator=(const ConcreteModuleTemplate<ModuleTag<4, CYLINDRICAL_EMISSION_VELOCITY_MODULE_KEY, CYLINDRICAL_EMISSION_VELOCITY_MODULE_NAME, CylindricalEmissionVelocityModule, CylindricalEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > > &that)
{
	const void *src = &that;
	const unsigned char *base = src ? (const unsigned char *)src + 8 : 0;
	memcpy((unsigned char *)this + 0x0c, base + 4, 12);
	memcpy((unsigned char *)this + 0x18, base + 0x10, 12);
	return *this;
}

// ?clone@?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?CYLINDRICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?CYLINDRICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVCylindricalEmissionVelocityModule@2@VCylindricalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVCylindricalEmissionVelocityModuleTemplate@2@XZ
CylindricalEmissionVelocityModuleTemplate *ConcreteModuleTemplate<ModuleTag<4, CYLINDRICAL_EMISSION_VELOCITY_MODULE_KEY, CYLINDRICAL_EMISSION_VELOCITY_MODULE_NAME, CylindricalEmissionVelocityModule, CylindricalEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > >::clone() const
{
    return (CylindricalEmissionVelocityModuleTemplate *)new ConcreteModuleTemplate<ModuleTag<4, CYLINDRICAL_EMISSION_VELOCITY_MODULE_KEY, CYLINDRICAL_EMISSION_VELOCITY_MODULE_NAME, CylindricalEmissionVelocityModule, CylindricalEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > >(*this);
}

// ?createModule@?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?CYLINDRICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?CYLINDRICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVCylindricalEmissionVelocityModule@2@VCylindricalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAVCylindricalEmissionVelocityModule@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z
CylindricalEmissionVelocityModule *ConcreteModuleTemplate<ModuleTag<4, CYLINDRICAL_EMISSION_VELOCITY_MODULE_KEY, CYLINDRICAL_EMISSION_VELOCITY_MODULE_NAME, CylindricalEmissionVelocityModule, CylindricalEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > >::createModule(TrackingPtr<ParticleSystem> &sys)
{
    CylindricalEmissionVelocityModule *module =
        (CylindricalEmissionVelocityModule *)::operator new(0x34);
    if (module) {
        const void *source = this;
        ((CylindricalEmissionVelocityModuleCtorShim *)module)->construct(sys, source);
        initializeCylindricalEmissionVelocityModule(module);
        return module;
    }
    return 0;
}

// ??0?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?HEMISPHERICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?HEMISPHERICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVHemisphericalEmissionVelocityModule@2@VHemisphericalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@QAE@ABV01@@Z
ConcreteModuleTemplate<ModuleTag<4, HEMISPHERICAL_EMISSION_VELOCITY_MODULE_KEY, HEMISPHERICAL_EMISSION_VELOCITY_MODULE_NAME, HemisphericalEmissionVelocityModule, HemisphericalEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > >::ConcreteModuleTemplate(const ConcreteModuleTemplate<ModuleTag<4, HEMISPHERICAL_EMISSION_VELOCITY_MODULE_KEY, HEMISPHERICAL_EMISSION_VELOCITY_MODULE_NAME, HemisphericalEmissionVelocityModule, HemisphericalEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > > &that)
{
    ((HemisphericalEmissionVelocityTemplateCopyCtorShim *)this)->construct(&that);
    *(volatile unsigned int *)this = (unsigned int)g_Va011110F8;
    *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)g_Va011110F4;
    *(volatile unsigned int *)((unsigned char *)this + 8) = (unsigned int)g_Va011110E0;
}

// ??0?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?HEMISPHERICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?HEMISPHERICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVHemisphericalEmissionVelocityModule@2@VHemisphericalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@QAE@XZ
ConcreteModuleTemplate<ModuleTag<4, HEMISPHERICAL_EMISSION_VELOCITY_MODULE_KEY, HEMISPHERICAL_EMISSION_VELOCITY_MODULE_NAME, HemisphericalEmissionVelocityModule, HemisphericalEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > >::ConcreteModuleTemplate()
{
    ((HemisphericalEmissionVelocityTemplateCtorShim *)this)->construct();
    *(volatile unsigned int *)this = (unsigned int)g_Va011110F8;
    *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)g_Va011110F4;
    *(volatile unsigned int *)((unsigned char *)this + 8) = (unsigned int)g_Va011110E0;
}

// ??4?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?HEMISPHERICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?HEMISPHERICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVHemisphericalEmissionVelocityModule@2@VHemisphericalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@QAEAAV01@ABV01@@Z
ConcreteModuleTemplate<ModuleTag<4, HEMISPHERICAL_EMISSION_VELOCITY_MODULE_KEY, HEMISPHERICAL_EMISSION_VELOCITY_MODULE_NAME, HemisphericalEmissionVelocityModule, HemisphericalEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > > &ConcreteModuleTemplate<ModuleTag<4, HEMISPHERICAL_EMISSION_VELOCITY_MODULE_KEY, HEMISPHERICAL_EMISSION_VELOCITY_MODULE_NAME, HemisphericalEmissionVelocityModule, HemisphericalEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > >::operator=(const ConcreteModuleTemplate<ModuleTag<4, HEMISPHERICAL_EMISSION_VELOCITY_MODULE_KEY, HEMISPHERICAL_EMISSION_VELOCITY_MODULE_NAME, HemisphericalEmissionVelocityModule, HemisphericalEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > > &that)
{
	const void *src = &that;
	const unsigned char *base = src ? (const unsigned char *)src + 8 : 0;
	base += 4;
	memcpy((unsigned char *)this + 0x0c, base, 12);
	return *this;
}

// ?clone@?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?HEMISPHERICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?HEMISPHERICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVHemisphericalEmissionVelocityModule@2@VHemisphericalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVHemisphericalEmissionVelocityModuleTemplate@2@XZ
HemisphericalEmissionVelocityModuleTemplate *ConcreteModuleTemplate<ModuleTag<4, HEMISPHERICAL_EMISSION_VELOCITY_MODULE_KEY, HEMISPHERICAL_EMISSION_VELOCITY_MODULE_NAME, HemisphericalEmissionVelocityModule, HemisphericalEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > >::clone() const
{
    return (HemisphericalEmissionVelocityModuleTemplate *)new ConcreteModuleTemplate<ModuleTag<4, HEMISPHERICAL_EMISSION_VELOCITY_MODULE_KEY, HEMISPHERICAL_EMISSION_VELOCITY_MODULE_NAME, HemisphericalEmissionVelocityModule, HemisphericalEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > >(*this);
}

// ?createModule@?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?HEMISPHERICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?HEMISPHERICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVHemisphericalEmissionVelocityModule@2@VHemisphericalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAVHemisphericalEmissionVelocityModule@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z
HemisphericalEmissionVelocityModule *ConcreteModuleTemplate<ModuleTag<4, HEMISPHERICAL_EMISSION_VELOCITY_MODULE_KEY, HEMISPHERICAL_EMISSION_VELOCITY_MODULE_NAME, HemisphericalEmissionVelocityModule, HemisphericalEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > >::createModule(TrackingPtr<ParticleSystem> &sys)
{
    HemisphericalEmissionVelocityModule *module =
        (HemisphericalEmissionVelocityModule *)::operator new(0x28);
    if (module) {
        const void *source = this;
        ((HemisphericalEmissionVelocityModuleCtorShim *)module)->construct(sys, source);
        initializeHemisphericalEmissionVelocityModule(module);
        return module;
    }
    return 0;
}

// ??0?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?OUTWARD_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?OUTWARD_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVOutwardEmissionVelocityModule@2@VOutwardEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@QAE@ABV01@@Z
ConcreteModuleTemplate<ModuleTag<4, OUTWARD_EMISSION_VELOCITY_MODULE_KEY, OUTWARD_EMISSION_VELOCITY_MODULE_NAME, OutwardEmissionVelocityModule, OutwardEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > >::ConcreteModuleTemplate(const ConcreteModuleTemplate<ModuleTag<4, OUTWARD_EMISSION_VELOCITY_MODULE_KEY, OUTWARD_EMISSION_VELOCITY_MODULE_NAME, OutwardEmissionVelocityModule, OutwardEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > > &that)
{
    ((OutwardEmissionVelocityTemplateCopyCtorShim *)this)->construct(&that);
    *(volatile unsigned int *)this = (unsigned int)g_Va01111150;
    *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)g_Va0111114C;
    *(volatile unsigned int *)((unsigned char *)this + 8) = (unsigned int)g_Va01111138;
}

// ??0?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?OUTWARD_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?OUTWARD_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVOutwardEmissionVelocityModule@2@VOutwardEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@QAE@XZ
ConcreteModuleTemplate<ModuleTag<4, OUTWARD_EMISSION_VELOCITY_MODULE_KEY, OUTWARD_EMISSION_VELOCITY_MODULE_NAME, OutwardEmissionVelocityModule, OutwardEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > >::ConcreteModuleTemplate()
{
    ((OutwardEmissionVelocityTemplateCtorShim *)this)->construct();
    *(volatile unsigned int *)this = (unsigned int)g_Va01111150;
    *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)g_Va0111114C;
    *(volatile unsigned int *)((unsigned char *)this + 8) = (unsigned int)g_Va01111138;
}

// ??1?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?OUTWARD_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?OUTWARD_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVOutwardEmissionVelocityModule@2@VOutwardEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@UAE@XZ
ConcreteModuleTemplate<ModuleTag<4, OUTWARD_EMISSION_VELOCITY_MODULE_KEY, OUTWARD_EMISSION_VELOCITY_MODULE_NAME, OutwardEmissionVelocityModule, OutwardEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > >::~ConcreteModuleTemplate()
{
    unsigned char *info = this ? (unsigned char *)this + 8 : 0;
    *(volatile unsigned int *)info = (unsigned int)g_vtbl_01073744;

    unsigned char *base = this ? (unsigned char *)this + 4 : 0;
    *(volatile unsigned int *)base = (unsigned int)__identifier("??_7?$CategoryModuleInfo@$03@FXParticleSystem@@6B@");
    *(volatile unsigned int *)this = (unsigned int)g_vtbl_01073758;
}

// ??4?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?OUTWARD_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?OUTWARD_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVOutwardEmissionVelocityModule@2@VOutwardEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@QAEAAV01@ABV01@@Z
ConcreteModuleTemplate<ModuleTag<4, OUTWARD_EMISSION_VELOCITY_MODULE_KEY, OUTWARD_EMISSION_VELOCITY_MODULE_NAME, OutwardEmissionVelocityModule, OutwardEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > > &ConcreteModuleTemplate<ModuleTag<4, OUTWARD_EMISSION_VELOCITY_MODULE_KEY, OUTWARD_EMISSION_VELOCITY_MODULE_NAME, OutwardEmissionVelocityModule, OutwardEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > >::operator=(const ConcreteModuleTemplate<ModuleTag<4, OUTWARD_EMISSION_VELOCITY_MODULE_KEY, OUTWARD_EMISSION_VELOCITY_MODULE_NAME, OutwardEmissionVelocityModule, OutwardEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > > &that)
{
	const void *src = &that;
	const unsigned char *base = src ? (const unsigned char *)src + 8 : 0;
	memcpy((unsigned char *)this + 0x0c, base + 4, 12);
	memcpy((unsigned char *)this + 0x18, base + 0x10, 12);
	return *this;
}

// ?clone@?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?OUTWARD_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?OUTWARD_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVOutwardEmissionVelocityModule@2@VOutwardEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVOutwardEmissionVelocityModuleTemplate@2@XZ
OutwardEmissionVelocityModuleTemplate *ConcreteModuleTemplate<ModuleTag<4, OUTWARD_EMISSION_VELOCITY_MODULE_KEY, OUTWARD_EMISSION_VELOCITY_MODULE_NAME, OutwardEmissionVelocityModule, OutwardEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > >::clone() const
{
    return (OutwardEmissionVelocityModuleTemplate *)new ConcreteModuleTemplate<ModuleTag<4, OUTWARD_EMISSION_VELOCITY_MODULE_KEY, OUTWARD_EMISSION_VELOCITY_MODULE_NAME, OutwardEmissionVelocityModule, OutwardEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > >(*this);
}

// ?createModule@?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?OUTWARD_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?OUTWARD_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVOutwardEmissionVelocityModule@2@VOutwardEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAVOutwardEmissionVelocityModule@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z
OutwardEmissionVelocityModule *ConcreteModuleTemplate<ModuleTag<4, OUTWARD_EMISSION_VELOCITY_MODULE_KEY, OUTWARD_EMISSION_VELOCITY_MODULE_NAME, OutwardEmissionVelocityModule, OutwardEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > >::createModule(TrackingPtr<ParticleSystem> &sys)
{
    OutwardEmissionVelocityModule *module =
        (OutwardEmissionVelocityModule *)::operator new(0x34);
    if (module) {
        const void *source = this;
        ((OutwardEmissionVelocityModuleCtorShim *)module)->construct(sys, source);
        initializeOutwardEmissionVelocityModule(module);
        return module;
    }
    return 0;
}

// ??0?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?SPHERICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVSphericalEmissionVelocityModule@2@VSphericalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@QAE@ABV01@@Z
ConcreteModuleTemplate<ModuleTag<4, SPHERICAL_EMISSION_VELOCITY_MODULE_KEY, SPHERICAL_EMISSION_VELOCITY_MODULE_NAME, SphericalEmissionVelocityModule, SphericalEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > >::ConcreteModuleTemplate(const ConcreteModuleTemplate<ModuleTag<4, SPHERICAL_EMISSION_VELOCITY_MODULE_KEY, SPHERICAL_EMISSION_VELOCITY_MODULE_NAME, SphericalEmissionVelocityModule, SphericalEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > > &that)
{
    ((SphericalEmissionVelocityTemplateCopyCtorShim *)this)->construct(&that);
    *(volatile unsigned int *)this = (unsigned int)g_Va011110CC;
    *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)g_Va011110C8;
    *(volatile unsigned int *)((unsigned char *)this + 8) = (unsigned int)g_Va011110B4;
}

// ??0?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?SPHERICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVSphericalEmissionVelocityModule@2@VSphericalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@QAE@XZ
ConcreteModuleTemplate<ModuleTag<4, SPHERICAL_EMISSION_VELOCITY_MODULE_KEY, SPHERICAL_EMISSION_VELOCITY_MODULE_NAME, SphericalEmissionVelocityModule, SphericalEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > >::ConcreteModuleTemplate()
{
    ((SphericalEmissionVelocityTemplateCtorShim *)this)->construct();
    *(volatile unsigned int *)this = (unsigned int)g_Va011110CC;
    *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)g_Va011110C8;
    *(volatile unsigned int *)((unsigned char *)this + 8) = (unsigned int)g_Va011110B4;
}

// ??1?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?SPHERICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVSphericalEmissionVelocityModule@2@VSphericalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@UAE@XZ
ConcreteModuleTemplate<ModuleTag<4, SPHERICAL_EMISSION_VELOCITY_MODULE_KEY, SPHERICAL_EMISSION_VELOCITY_MODULE_NAME, SphericalEmissionVelocityModule, SphericalEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > >::~ConcreteModuleTemplate()
{
    unsigned char *info = this ? (unsigned char *)this + 8 : 0;
    *(volatile unsigned int *)info = (unsigned int)g_vtbl_01073744;

    unsigned char *base = this ? (unsigned char *)this + 4 : 0;
    *(volatile unsigned int *)base = (unsigned int)__identifier("??_7?$CategoryModuleInfo@$03@FXParticleSystem@@6B@");
    *(volatile unsigned int *)this = (unsigned int)g_vtbl_01073758;
}

// ??4?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?SPHERICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVSphericalEmissionVelocityModule@2@VSphericalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@QAEAAV01@ABV01@@Z
ConcreteModuleTemplate<ModuleTag<4, SPHERICAL_EMISSION_VELOCITY_MODULE_KEY, SPHERICAL_EMISSION_VELOCITY_MODULE_NAME, SphericalEmissionVelocityModule, SphericalEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > > &ConcreteModuleTemplate<ModuleTag<4, SPHERICAL_EMISSION_VELOCITY_MODULE_KEY, SPHERICAL_EMISSION_VELOCITY_MODULE_NAME, SphericalEmissionVelocityModule, SphericalEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > >::operator=(const ConcreteModuleTemplate<ModuleTag<4, SPHERICAL_EMISSION_VELOCITY_MODULE_KEY, SPHERICAL_EMISSION_VELOCITY_MODULE_NAME, SphericalEmissionVelocityModule, SphericalEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > > &that)
{
	const void *src = &that;
	const unsigned char *base = src ? (const unsigned char *)src + 8 : 0;
	base += 4;
	memcpy((unsigned char *)this + 0x0c, base, 12);
	return *this;
}

// ?clone@?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?SPHERICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVSphericalEmissionVelocityModule@2@VSphericalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVSphericalEmissionVelocityModuleTemplate@2@XZ
SphericalEmissionVelocityModuleTemplate *ConcreteModuleTemplate<ModuleTag<4, SPHERICAL_EMISSION_VELOCITY_MODULE_KEY, SPHERICAL_EMISSION_VELOCITY_MODULE_NAME, SphericalEmissionVelocityModule, SphericalEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > >::clone() const
{
    return (SphericalEmissionVelocityModuleTemplate *)new ConcreteModuleTemplate<ModuleTag<4, SPHERICAL_EMISSION_VELOCITY_MODULE_KEY, SPHERICAL_EMISSION_VELOCITY_MODULE_NAME, SphericalEmissionVelocityModule, SphericalEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > >(*this);
}

// ?createModule@?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?SPHERICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVSphericalEmissionVelocityModule@2@VSphericalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAVSphericalEmissionVelocityModule@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z
SphericalEmissionVelocityModule *ConcreteModuleTemplate<ModuleTag<4, SPHERICAL_EMISSION_VELOCITY_MODULE_KEY, SPHERICAL_EMISSION_VELOCITY_MODULE_NAME, SphericalEmissionVelocityModule, SphericalEmissionVelocityModuleTemplate, DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > >::createModule(TrackingPtr<ParticleSystem> &sys)
{
    SphericalEmissionVelocityModule *module =
        (SphericalEmissionVelocityModule *)::operator new(0x28);
    if (module) {
        const void *source = this;
        ((SphericalEmissionVelocityModuleCtorShim *)module)->construct(sys, source);
        initializeSphericalEmissionVelocityModule(module);
        return module;
    }
    return 0;
}

// ??0?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?BOX_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?BOX_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVBoxEmissionVolumeModule@2@VBoxEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@QAE@ABV01@@Z
ConcreteModuleTemplate<ModuleTag<5, BOX_EMISSION_VOLUME_MODULE_KEY, BOX_EMISSION_VOLUME_MODULE_NAME, BoxEmissionVolumeModule, BoxEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::ConcreteModuleTemplate(const ConcreteModuleTemplate<ModuleTag<5, BOX_EMISSION_VOLUME_MODULE_KEY, BOX_EMISSION_VOLUME_MODULE_NAME, BoxEmissionVolumeModule, BoxEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > > &that)
{
    ((BoxEmissionVolumeTemplateCopyCtorShim *)this)->construct(&that);
    *(volatile unsigned int *)this = (unsigned int)&BoxEmissionVolumeConcrete_vtbl0;
    *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)&BoxEmissionVolumeConcrete_vtbl4;
    *(volatile unsigned int *)((unsigned char *)this + 8) = (unsigned int)&BoxEmissionVolumeConcrete_vtbl8;
}

// ??0?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?BOX_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?BOX_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVBoxEmissionVolumeModule@2@VBoxEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@QAE@XZ
ConcreteModuleTemplate<ModuleTag<5, BOX_EMISSION_VOLUME_MODULE_KEY, BOX_EMISSION_VOLUME_MODULE_NAME, BoxEmissionVolumeModule, BoxEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::ConcreteModuleTemplate()
{
    volatile unsigned int *slots = (unsigned int *)this;
    slots[1] = (unsigned int)__identifier("??_7?$CategoryModuleInfo@$04@FXParticleSystem@@6B@");
    _ReadWriteBarrier();
    *((volatile unsigned char *)this + 0x0c) = 0;
    slots[2] = (unsigned int)g_vtbl_011109CC;
    slots[4] = 0;
    slots[5] = 0;
    slots[6] = 0;
    slots[0] = (unsigned int)&BoxEmissionVolumeConcrete_vtbl0;
    slots[1] = (unsigned int)&BoxEmissionVolumeConcrete_vtbl4;
    slots[2] = (unsigned int)&BoxEmissionVolumeConcrete_vtbl8;
}

// ??4?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?BOX_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?BOX_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVBoxEmissionVolumeModule@2@VBoxEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@QAEAAV01@ABV01@@Z
ConcreteModuleTemplate<ModuleTag<5, BOX_EMISSION_VOLUME_MODULE_KEY, BOX_EMISSION_VOLUME_MODULE_NAME, BoxEmissionVolumeModule, BoxEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > > &ConcreteModuleTemplate<ModuleTag<5, BOX_EMISSION_VOLUME_MODULE_KEY, BOX_EMISSION_VOLUME_MODULE_NAME, BoxEmissionVolumeModule, BoxEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::operator=(const ConcreteModuleTemplate<ModuleTag<5, BOX_EMISSION_VOLUME_MODULE_KEY, BOX_EMISSION_VOLUME_MODULE_NAME, BoxEmissionVolumeModule, BoxEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > > &that)
{
	const void *src = &that;
	const unsigned char *base = src ? (const unsigned char *)src + 8 : 0;
	*((unsigned char *)this + 0x0c) = base[4];
	base += 8;
	memcpy((unsigned char *)this + 0x10, base, 12);
	return *this;
}

// ?clone@?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?BOX_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?BOX_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVBoxEmissionVolumeModule@2@VBoxEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVBoxEmissionVolumeModuleTemplate@2@XZ
BoxEmissionVolumeModuleTemplate *ConcreteModuleTemplate<ModuleTag<5, BOX_EMISSION_VOLUME_MODULE_KEY, BOX_EMISSION_VOLUME_MODULE_NAME, BoxEmissionVolumeModule, BoxEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::clone() const
{
    return (BoxEmissionVolumeModuleTemplate *)new ConcreteModuleTemplate<ModuleTag<5, BOX_EMISSION_VOLUME_MODULE_KEY, BOX_EMISSION_VOLUME_MODULE_NAME, BoxEmissionVolumeModule, BoxEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >(*this);
}

// ?createModule@?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?BOX_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?BOX_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVBoxEmissionVolumeModule@2@VBoxEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAVBoxEmissionVolumeModule@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z
BoxEmissionVolumeModule *ConcreteModuleTemplate<ModuleTag<5, BOX_EMISSION_VOLUME_MODULE_KEY, BOX_EMISSION_VOLUME_MODULE_NAME, BoxEmissionVolumeModule, BoxEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::createModule(TrackingPtr<ParticleSystem> &sys)
{
    BoxEmissionVolumeModule *module =
        (BoxEmissionVolumeModule *)::operator new(0x30);
    if (module) {
        const void *source = this;
        ((BoxEmissionVolumeModuleCtorShim *)module)->construct(sys, source);
        initializeBoxEmissionVolumeModule(module);
        return module;
    }
    return 0;
}

// ??0?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?CYLINDER_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?CYLINDER_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVCylinderEmissionVolumeModule@2@VCylinderEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@QAE@ABV01@@Z
ConcreteModuleTemplate<ModuleTag<5, CYLINDER_EMISSION_VOLUME_MODULE_KEY, CYLINDER_EMISSION_VOLUME_MODULE_NAME, CylinderEmissionVolumeModule, CylinderEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::ConcreteModuleTemplate(const ConcreteModuleTemplate<ModuleTag<5, CYLINDER_EMISSION_VOLUME_MODULE_KEY, CYLINDER_EMISSION_VOLUME_MODULE_NAME, CylinderEmissionVolumeModule, CylinderEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > > &that)
{
    ((CylinderEmissionVolumeTemplateCopyCtorShim *)this)->construct(&that);
    *(volatile unsigned int *)this = (unsigned int)&CylinderEmissionVolumeConcrete_vtbl0;
    *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)&CylinderEmissionVolumeConcrete_vtbl4;
    *(volatile unsigned int *)((unsigned char *)this + 8) = (unsigned int)&CylinderEmissionVolumeConcrete_vtbl8;
}

// ??0?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?CYLINDER_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?CYLINDER_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVCylinderEmissionVolumeModule@2@VCylinderEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@QAE@XZ
ConcreteModuleTemplate<ModuleTag<5, CYLINDER_EMISSION_VOLUME_MODULE_KEY, CYLINDER_EMISSION_VOLUME_MODULE_NAME, CylinderEmissionVolumeModule, CylinderEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::ConcreteModuleTemplate()
{
    volatile unsigned int *slots = (unsigned int *)this;
    slots[1] = (unsigned int)__identifier("??_7?$CategoryModuleInfo@$04@FXParticleSystem@@6B@");
    _ReadWriteBarrier();
    *((volatile unsigned char *)this + 0x0c) = 0;
    slots[2] = (unsigned int)__identifier("??_7CylinderEmissionVolumeInfo@FXParticleSystem@@6B@");
    slots[4] = 0;
    slots[5] = 0;
    slots[6] = 0;
    slots[7] = 0;
    slots[8] = 0;
    slots[0] = (unsigned int)&CylinderEmissionVolumeConcrete_vtbl0;
    slots[1] = (unsigned int)&CylinderEmissionVolumeConcrete_vtbl4;
    slots[2] = (unsigned int)&CylinderEmissionVolumeConcrete_vtbl8;
}

// ??1?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?CYLINDER_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?CYLINDER_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVCylinderEmissionVolumeModule@2@VCylinderEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UAE@XZ
ConcreteModuleTemplate<ModuleTag<5, CYLINDER_EMISSION_VOLUME_MODULE_KEY, CYLINDER_EMISSION_VOLUME_MODULE_NAME, CylinderEmissionVolumeModule, CylinderEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::~ConcreteModuleTemplate()
{
    unsigned char *info = this ? (unsigned char *)this + 8 : 0;
    *(volatile unsigned int *)info = (unsigned int)g_vtbl_01073744;

    unsigned char *base = this ? (unsigned char *)this + 4 : 0;
    *(volatile unsigned int *)base = (unsigned int)__identifier("??_7?$CategoryModuleInfo@$04@FXParticleSystem@@6B@");
    *(volatile unsigned int *)this = (unsigned int)g_vtbl_01073758;
}

// ??4?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?CYLINDER_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?CYLINDER_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVCylinderEmissionVolumeModule@2@VCylinderEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@QAEAAV01@ABV01@@Z
ConcreteModuleTemplate<ModuleTag<5, CYLINDER_EMISSION_VOLUME_MODULE_KEY, CYLINDER_EMISSION_VOLUME_MODULE_NAME, CylinderEmissionVolumeModule, CylinderEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > > &ConcreteModuleTemplate<ModuleTag<5, CYLINDER_EMISSION_VOLUME_MODULE_KEY, CYLINDER_EMISSION_VOLUME_MODULE_NAME, CylinderEmissionVolumeModule, CylinderEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::operator=(const ConcreteModuleTemplate<ModuleTag<5, CYLINDER_EMISSION_VOLUME_MODULE_KEY, CYLINDER_EMISSION_VOLUME_MODULE_NAME, CylinderEmissionVolumeModule, CylinderEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > > &that)
{
	const void *src = &that;
	const unsigned char *base = src ? (const unsigned char *)src + 8 : 0;
	*((unsigned char *)this + 0x0c) = base[4];
	*((unsigned int *)((unsigned char *)this + 0x10)) = *(const unsigned int *)(base + 8);
	*((unsigned int *)((unsigned char *)this + 0x14)) = *(const unsigned int *)(base + 0x0c);
	base += 0x10;
	memcpy((unsigned char *)this + 0x18, base, 12);
	return *this;
}

// ?clone@?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?CYLINDER_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?CYLINDER_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVCylinderEmissionVolumeModule@2@VCylinderEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVCylinderEmissionVolumeModuleTemplate@2@XZ
CylinderEmissionVolumeModuleTemplate *ConcreteModuleTemplate<ModuleTag<5, CYLINDER_EMISSION_VOLUME_MODULE_KEY, CYLINDER_EMISSION_VOLUME_MODULE_NAME, CylinderEmissionVolumeModule, CylinderEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::clone() const
{
    return (CylinderEmissionVolumeModuleTemplate *)new ConcreteModuleTemplate<ModuleTag<5, CYLINDER_EMISSION_VOLUME_MODULE_KEY, CYLINDER_EMISSION_VOLUME_MODULE_NAME, CylinderEmissionVolumeModule, CylinderEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >(*this);
}

// ?createModule@?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?CYLINDER_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?CYLINDER_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVCylinderEmissionVolumeModule@2@VCylinderEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAVCylinderEmissionVolumeModule@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z
CylinderEmissionVolumeModule *ConcreteModuleTemplate<ModuleTag<5, CYLINDER_EMISSION_VOLUME_MODULE_KEY, CYLINDER_EMISSION_VOLUME_MODULE_NAME, CylinderEmissionVolumeModule, CylinderEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::createModule(TrackingPtr<ParticleSystem> &sys)
{
    CylinderEmissionVolumeModule *module =
        (CylinderEmissionVolumeModule *)::operator new(0x38);
    if (module) {
        const void *source = this;
        ((CylinderEmissionVolumeModuleCtorShim *)module)->construct(sys, source);
        initializeCylinderEmissionVolumeModule(module);
        return module;
    }
    return 0;
}

// ??0?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?LIGHTNING_EMISSION_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIGHTNING_EMISSION_MODULE_NAME@2@3QBDBVLightningEmissionModule@2@VLightningEmissionModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@QAE@ABV01@@Z
// Lightning emission concrete-template copy constructor is implemented in
// LightningEmissionConcreteModuleTemplateCopyCtorThunk.cpp.

// ??0?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?LIGHTNING_EMISSION_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIGHTNING_EMISSION_MODULE_NAME@2@3QBDBVLightningEmissionModule@2@VLightningEmissionModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@QAE@XZ
ConcreteModuleTemplate<ModuleTag<5, LIGHTNING_EMISSION_MODULE_KEY, LIGHTNING_EMISSION_MODULE_NAME, LightningEmissionModule, LightningEmissionModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::ConcreteModuleTemplate()
{
    ((LightningEmissionTemplateCtorShim *)this)->construct();
    *(volatile unsigned int *)this = (unsigned int)__identifier("??_7?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?LIGHTNING_EMISSION_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIGHTNING_EMISSION_MODULE_NAME@2@3QBDBVLightningEmissionModule@2@VLightningEmissionModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@6BLEMCT_VtblBaseA@@@");
    *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)__identifier("??_7?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?LIGHTNING_EMISSION_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIGHTNING_EMISSION_MODULE_NAME@2@3QBDBVLightningEmissionModule@2@VLightningEmissionModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@6BLEMCT_VtblBaseB@@@");
    *(volatile unsigned int *)((unsigned char *)this + 8) = (unsigned int)__identifier("??_7?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?LIGHTNING_EMISSION_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIGHTNING_EMISSION_MODULE_NAME@2@3QBDBVLightningEmissionModule@2@VLightningEmissionModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@6B@");
}

ConcreteModuleTemplate<ModuleTag<5, LIGHTNING_EMISSION_MODULE_KEY, LIGHTNING_EMISSION_MODULE_NAME, LightningEmissionModule, LightningEmissionModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::~ConcreteModuleTemplate()
{
    unsigned char *info = this ? (unsigned char *)this + 8 : 0;
    *(volatile unsigned int *)info = (unsigned int)g_vtbl_01073744;

    unsigned char *base = this ? (unsigned char *)this + 4 : 0;
    *(volatile unsigned int *)base = (unsigned int)__identifier("??_7?$CategoryModuleInfo@$04@FXParticleSystem@@6B@");
    *(volatile unsigned int *)this = (unsigned int)g_vtbl_01073758;
}

// ??4?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?LIGHTNING_EMISSION_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIGHTNING_EMISSION_MODULE_NAME@2@3QBDBVLightningEmissionModule@2@VLightningEmissionModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@QAEAAV01@ABV01@@Z
ConcreteModuleTemplate<ModuleTag<5, LIGHTNING_EMISSION_MODULE_KEY, LIGHTNING_EMISSION_MODULE_NAME, LightningEmissionModule, LightningEmissionModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > > &ConcreteModuleTemplate<ModuleTag<5, LIGHTNING_EMISSION_MODULE_KEY, LIGHTNING_EMISSION_MODULE_NAME, LightningEmissionModule, LightningEmissionModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::operator=(const ConcreteModuleTemplate<ModuleTag<5, LIGHTNING_EMISSION_MODULE_KEY, LIGHTNING_EMISSION_MODULE_NAME, LightningEmissionModule, LightningEmissionModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > > &that)
{
	const void *src = &that;
	const LightningEmissionInfo *info = src ? (const LightningEmissionInfo *)((const unsigned char *)src + 8) : 0;
	LightningEmissionInfo *dest = (LightningEmissionInfo *)((unsigned char *)this + 8);
	dest->operator=(*info);
	return *this;
}

// ?clone@?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?LIGHTNING_EMISSION_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIGHTNING_EMISSION_MODULE_NAME@2@3QBDBVLightningEmissionModule@2@VLightningEmissionModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVLightningEmissionModuleTemplate@2@XZ
LightningEmissionModuleTemplate *ConcreteModuleTemplate<ModuleTag<5, LIGHTNING_EMISSION_MODULE_KEY, LIGHTNING_EMISSION_MODULE_NAME, LightningEmissionModule, LightningEmissionModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::clone() const
{
    return (LightningEmissionModuleTemplate *)new ConcreteModuleTemplate<ModuleTag<5, LIGHTNING_EMISSION_MODULE_KEY, LIGHTNING_EMISSION_MODULE_NAME, LightningEmissionModule, LightningEmissionModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >(*this);
}

// ?createModule@?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?LIGHTNING_EMISSION_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIGHTNING_EMISSION_MODULE_NAME@2@3QBDBVLightningEmissionModule@2@VLightningEmissionModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAVLightningEmissionModule@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z
LightningEmissionModule *ConcreteModuleTemplate<ModuleTag<5, LIGHTNING_EMISSION_MODULE_KEY, LIGHTNING_EMISSION_MODULE_NAME, LightningEmissionModule, LightningEmissionModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::createModule(TrackingPtr<ParticleSystem> &sys)
{
    return (LightningEmissionModule *)new LightningEmissionModuleAllocation(sys, this);
}

// ??0?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?LINE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?LINE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVLineEmissionVolumeModule@2@VLineEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@QAE@ABV01@@Z
ConcreteModuleTemplate<ModuleTag<5, LINE_EMISSION_VOLUME_MODULE_KEY, LINE_EMISSION_VOLUME_MODULE_NAME, LineEmissionVolumeModule, LineEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::ConcreteModuleTemplate(const ConcreteModuleTemplate<ModuleTag<5, LINE_EMISSION_VOLUME_MODULE_KEY, LINE_EMISSION_VOLUME_MODULE_NAME, LineEmissionVolumeModule, LineEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > > &that)
{
    ((LineEmissionVolumeTemplateCopyCtorShim *)this)->construct(&that);
    *(volatile unsigned int *)this = (unsigned int)&LineEmissionVolumeConcrete_vtbl0;
    *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)&LineEmissionVolumeConcrete_vtbl4;
    *(volatile unsigned int *)((unsigned char *)this + 8) = (unsigned int)&LineEmissionVolumeConcrete_vtbl8;
}

// ??0?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?LINE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?LINE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVLineEmissionVolumeModule@2@VLineEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@QAE@XZ
ConcreteModuleTemplate<ModuleTag<5, LINE_EMISSION_VOLUME_MODULE_KEY, LINE_EMISSION_VOLUME_MODULE_NAME, LineEmissionVolumeModule, LineEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::ConcreteModuleTemplate()
{
    volatile unsigned int *slots = (unsigned int *)this;
    slots[1] = (unsigned int)__identifier("??_7?$CategoryModuleInfo@$04@FXParticleSystem@@6B@");
    _ReadWriteBarrier();
    *((volatile unsigned char *)this + 0x0c) = 0;
    slots[2] = (unsigned int)__identifier("??_7LineEmissionVolumeInfo@FXParticleSystem@@6B@");
    slots[4] = 0;
    slots[5] = 0;
    slots[6] = 0;
    slots[7] = 0;
    slots[8] = 0;
    slots[9] = 0;
    slots[0] = (unsigned int)&LineEmissionVolumeConcrete_vtbl0;
    slots[1] = (unsigned int)&LineEmissionVolumeConcrete_vtbl4;
    slots[2] = (unsigned int)&LineEmissionVolumeConcrete_vtbl8;
}

// ??1?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?LINE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?LINE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVLineEmissionVolumeModule@2@VLineEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UAE@XZ
ConcreteModuleTemplate<ModuleTag<5, LINE_EMISSION_VOLUME_MODULE_KEY, LINE_EMISSION_VOLUME_MODULE_NAME, LineEmissionVolumeModule, LineEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::~ConcreteModuleTemplate()
{
    unsigned char *info = this ? (unsigned char *)this + 8 : 0;
    *(volatile unsigned int *)info = (unsigned int)g_vtbl_01073744;

    unsigned char *base = this ? (unsigned char *)this + 4 : 0;
    *(volatile unsigned int *)base = (unsigned int)__identifier("??_7?$CategoryModuleInfo@$04@FXParticleSystem@@6B@");
    *(volatile unsigned int *)this = (unsigned int)g_vtbl_01073758;
}

// ??4?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?LINE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?LINE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVLineEmissionVolumeModule@2@VLineEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@QAEAAV01@ABV01@@Z
ConcreteModuleTemplate<ModuleTag<5, LINE_EMISSION_VOLUME_MODULE_KEY, LINE_EMISSION_VOLUME_MODULE_NAME, LineEmissionVolumeModule, LineEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > > &ConcreteModuleTemplate<ModuleTag<5, LINE_EMISSION_VOLUME_MODULE_KEY, LINE_EMISSION_VOLUME_MODULE_NAME, LineEmissionVolumeModule, LineEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::operator=(const ConcreteModuleTemplate<ModuleTag<5, LINE_EMISSION_VOLUME_MODULE_KEY, LINE_EMISSION_VOLUME_MODULE_NAME, LineEmissionVolumeModule, LineEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > > &that)
{
	const void *src = &that;
	const unsigned char *base = src ? (const unsigned char *)src + 8 : 0;
	*((unsigned char *)this + 0x0c) = base[4];
	memcpy((unsigned char *)this + 0x10, base + 8, 12);
	memcpy((unsigned char *)this + 0x1c, base + 0x14, 12);
	return *this;
}

// ?clone@?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?LINE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?LINE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVLineEmissionVolumeModule@2@VLineEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVLineEmissionVolumeModuleTemplate@2@XZ
LineEmissionVolumeModuleTemplate *ConcreteModuleTemplate<ModuleTag<5, LINE_EMISSION_VOLUME_MODULE_KEY, LINE_EMISSION_VOLUME_MODULE_NAME, LineEmissionVolumeModule, LineEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::clone() const
{
    return (LineEmissionVolumeModuleTemplate *)new ConcreteModuleTemplate<ModuleTag<5, LINE_EMISSION_VOLUME_MODULE_KEY, LINE_EMISSION_VOLUME_MODULE_NAME, LineEmissionVolumeModule, LineEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >(*this);
}

// ?createModule@?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?LINE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?LINE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVLineEmissionVolumeModule@2@VLineEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAVLineEmissionVolumeModule@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z
LineEmissionVolumeModule *ConcreteModuleTemplate<ModuleTag<5, LINE_EMISSION_VOLUME_MODULE_KEY, LINE_EMISSION_VOLUME_MODULE_NAME, LineEmissionVolumeModule, LineEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::createModule(TrackingPtr<ParticleSystem> &sys)
{
    LineEmissionVolumeModule *module =
        (LineEmissionVolumeModule *)::operator new(0x3c);
    if (module) {
        const void *source = this;
        ((LineEmissionVolumeModuleCtorShim *)module)->construct(sys, source);
        initializeLineEmissionVolumeModule(module);
        return module;
    }
    return 0;
}

// ??0?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?SPHERE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVSphereEmissionVolumeModule@2@VSphereEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@QAE@ABV01@@Z
ConcreteModuleTemplate<ModuleTag<5, SPHERE_EMISSION_VOLUME_MODULE_KEY, SPHERE_EMISSION_VOLUME_MODULE_NAME, SphereEmissionVolumeModule, SphereEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::ConcreteModuleTemplate(const ConcreteModuleTemplate<ModuleTag<5, SPHERE_EMISSION_VOLUME_MODULE_KEY, SPHERE_EMISSION_VOLUME_MODULE_NAME, SphereEmissionVolumeModule, SphereEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > > &that)
{
    ((SphereEmissionVolumeTemplateCopyCtorShim *)this)->construct(&that);
    *(volatile unsigned int *)this = (unsigned int)g_Va01111200;
    *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)g_Va011111FC;
    *(volatile unsigned int *)((unsigned char *)this + 8) = (unsigned int)g_Va011111E8;
}

// ??0?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?SPHERE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVSphereEmissionVolumeModule@2@VSphereEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@QAE@XZ
ConcreteModuleTemplate<ModuleTag<5, SPHERE_EMISSION_VOLUME_MODULE_KEY, SPHERE_EMISSION_VOLUME_MODULE_NAME, SphereEmissionVolumeModule, SphereEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::ConcreteModuleTemplate()
{
    volatile unsigned int *slots = (unsigned int *)this;
    slots[1] = (unsigned int)__identifier("??_7?$CategoryModuleInfo@$04@FXParticleSystem@@6B@");
    _ReadWriteBarrier();
    *((volatile unsigned char *)this + 0x0c) = 0;
    slots[2] = (unsigned int)__identifier("??_7SphereEmissionVolumeInfo@FXParticleSystem@@6B@");
    slots[4] = 0;
    slots[0] = (unsigned int)g_Va01111200;
    slots[1] = (unsigned int)g_Va011111FC;
    slots[2] = (unsigned int)g_Va011111E8;
}

// ??1?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?SPHERE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVSphereEmissionVolumeModule@2@VSphereEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UAE@XZ
ConcreteModuleTemplate<ModuleTag<5, SPHERE_EMISSION_VOLUME_MODULE_KEY, SPHERE_EMISSION_VOLUME_MODULE_NAME, SphereEmissionVolumeModule, SphereEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::~ConcreteModuleTemplate()
{
    unsigned char *info = this ? (unsigned char *)this + 8 : 0;
    *(volatile unsigned int *)info = (unsigned int)g_vtbl_01073744;

    unsigned char *base = this ? (unsigned char *)this + 4 : 0;
    *(volatile unsigned int *)base = (unsigned int)__identifier("??_7?$CategoryModuleInfo@$04@FXParticleSystem@@6B@");
    *(volatile unsigned int *)this = (unsigned int)g_vtbl_01073758;
}

// ??4?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?SPHERE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVSphereEmissionVolumeModule@2@VSphereEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@QAEAAV01@ABV01@@Z
// Naked→C++: copy +0x0c byte and +0x10 dword via (that? that+8 : 0) intermediates.
ConcreteModuleTemplate<ModuleTag<5, SPHERE_EMISSION_VOLUME_MODULE_KEY, SPHERE_EMISSION_VOLUME_MODULE_NAME, SphereEmissionVolumeModule, SphereEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > > &ConcreteModuleTemplate<ModuleTag<5, SPHERE_EMISSION_VOLUME_MODULE_KEY, SPHERE_EMISSION_VOLUME_MODULE_NAME, SphereEmissionVolumeModule, SphereEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::operator=(const ConcreteModuleTemplate<ModuleTag<5, SPHERE_EMISSION_VOLUME_MODULE_KEY, SPHERE_EMISSION_VOLUME_MODULE_NAME, SphereEmissionVolumeModule, SphereEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > > &that)
{
	const void *src = &that;
	unsigned char *base = src ? (unsigned char *)src + 8 : 0;
	*((unsigned char *)this + 0x0c) = base[4];
	*((unsigned int *)((unsigned char *)this + 0x10)) = *(unsigned int *)(base + 8);
	return *this;
}

// ?clone@?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?SPHERE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVSphereEmissionVolumeModule@2@VSphereEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVSphereEmissionVolumeModuleTemplate@2@XZ
SphereEmissionVolumeModuleTemplate *ConcreteModuleTemplate<ModuleTag<5, SPHERE_EMISSION_VOLUME_MODULE_KEY, SPHERE_EMISSION_VOLUME_MODULE_NAME, SphereEmissionVolumeModule, SphereEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::clone() const
{
    return (SphereEmissionVolumeModuleTemplate *)new ConcreteModuleTemplate<ModuleTag<5, SPHERE_EMISSION_VOLUME_MODULE_KEY, SPHERE_EMISSION_VOLUME_MODULE_NAME, SphereEmissionVolumeModule, SphereEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >(*this);
}

// ?createModule@?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?SPHERE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVSphereEmissionVolumeModule@2@VSphereEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAVSphereEmissionVolumeModule@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z
SphereEmissionVolumeModule *ConcreteModuleTemplate<ModuleTag<5, SPHERE_EMISSION_VOLUME_MODULE_KEY, SPHERE_EMISSION_VOLUME_MODULE_NAME, SphereEmissionVolumeModule, SphereEmissionVolumeModuleTemplate, DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > >::createModule(TrackingPtr<ParticleSystem> &sys)
{
    SphereEmissionVolumeModule *module =
        (SphereEmissionVolumeModule *)::operator new(0x28);
    if (module) {
        const void *source = this;
        ((SphereEmissionVolumeModuleCtorShim *)module)->construct(sys, source);
        initializeSphereEmissionVolumeModule(module);
        return module;
    }
    return 0;
}

// ??0?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?BUTTERFLY_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?BUTTERFLY_DRAW_MODULE_NAME@2@3QBDBVButterflyDrawModule@2@VButterflyDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@QAE@ABV01@@Z
ConcreteModuleTemplate<ModuleTag<6, BUTTERFLY_DRAW_MODULE_KEY, BUTTERFLY_DRAW_MODULE_NAME, ButterflyDrawModule, ButterflyDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::ConcreteModuleTemplate(const ConcreteModuleTemplate<ModuleTag<6, BUTTERFLY_DRAW_MODULE_KEY, BUTTERFLY_DRAW_MODULE_NAME, ButterflyDrawModule, ButterflyDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > > &that)
{
    ((ButterflyDrawTemplateCopyCtorShim *)this)->construct(&that);
    *(volatile unsigned int *)this = (unsigned int)g_Va01110E90;
    *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)g_vtbl_01110E8C;
    *(volatile unsigned int *)((unsigned char *)this + 8) = (unsigned int)g_Va01110E78;
}

// ??0?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?BUTTERFLY_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?BUTTERFLY_DRAW_MODULE_NAME@2@3QBDBVButterflyDrawModule@2@VButterflyDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@QAE@XZ
ConcreteModuleTemplate<ModuleTag<6, BUTTERFLY_DRAW_MODULE_KEY, BUTTERFLY_DRAW_MODULE_NAME, ButterflyDrawModule, ButterflyDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::ConcreteModuleTemplate()
{
    ((ButterflyDrawTemplateCtorShim *)this)->construct();
    *(volatile unsigned int *)this = (unsigned int)g_Va01110E90;
    *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)g_vtbl_01110E8C;
    *(volatile unsigned int *)((unsigned char *)this + 8) = (unsigned int)g_Va01110E78;
}

// ??1?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?BUTTERFLY_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?BUTTERFLY_DRAW_MODULE_NAME@2@3QBDBVButterflyDrawModule@2@VButterflyDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@UAE@XZ
ConcreteModuleTemplate<ModuleTag<6, BUTTERFLY_DRAW_MODULE_KEY, BUTTERFLY_DRAW_MODULE_NAME, ButterflyDrawModule, ButterflyDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::~ConcreteModuleTemplate()
{
    unsigned char *info = this ? (unsigned char *)this + 8 : 0;
    *(volatile unsigned int *)info = (unsigned int)g_vtbl_01073744;

    unsigned char *base = this ? (unsigned char *)this + 4 : 0;
    *(volatile unsigned int *)base = (unsigned int)__identifier("??_7?$CategoryModuleInfo@$05@FXParticleSystem@@6B@");
    *(volatile unsigned int *)this = (unsigned int)g_vtbl_01073758;
}

// ??4?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?BUTTERFLY_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?BUTTERFLY_DRAW_MODULE_NAME@2@3QBDBVButterflyDrawModule@2@VButterflyDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@QAEAAV01@ABV01@@Z
ConcreteModuleTemplate<ModuleTag<6, BUTTERFLY_DRAW_MODULE_KEY, BUTTERFLY_DRAW_MODULE_NAME, ButterflyDrawModule, ButterflyDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > > &ConcreteModuleTemplate<ModuleTag<6, BUTTERFLY_DRAW_MODULE_KEY, BUTTERFLY_DRAW_MODULE_NAME, ButterflyDrawModule, ButterflyDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::operator=(const ConcreteModuleTemplate<ModuleTag<6, BUTTERFLY_DRAW_MODULE_KEY, BUTTERFLY_DRAW_MODULE_NAME, ButterflyDrawModule, ButterflyDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > > &that)
{
    return *this;
}

// ?clone@?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?BUTTERFLY_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?BUTTERFLY_DRAW_MODULE_NAME@2@3QBDBVButterflyDrawModule@2@VButterflyDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVButterflyDrawModuleTemplate@2@XZ
ButterflyDrawModuleTemplate *ConcreteModuleTemplate<ModuleTag<6, BUTTERFLY_DRAW_MODULE_KEY, BUTTERFLY_DRAW_MODULE_NAME, ButterflyDrawModule, ButterflyDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::clone() const
{
    return (ButterflyDrawModuleTemplate *)new ConcreteModuleTemplate<ModuleTag<6, BUTTERFLY_DRAW_MODULE_KEY, BUTTERFLY_DRAW_MODULE_NAME, ButterflyDrawModule, ButterflyDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >(*this);
}

// ?createModule@?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?BUTTERFLY_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?BUTTERFLY_DRAW_MODULE_NAME@2@3QBDBVButterflyDrawModule@2@VButterflyDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAVButterflyDrawModule@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z
ButterflyDrawModule *ConcreteModuleTemplate<ModuleTag<6, BUTTERFLY_DRAW_MODULE_KEY, BUTTERFLY_DRAW_MODULE_NAME, ButterflyDrawModule, ButterflyDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::createModule(TrackingPtr<ParticleSystem> &sys)
{
    return (ButterflyDrawModule *)new ButterflyDrawModuleAllocation(sys, this);
}

// ??0?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?LIGHTNING_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIGHTNING_DRAW_MODULE_NAME@2@3QBDBVLightningDrawModule@2@VLightningDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@QAE@ABV01@@Z
ConcreteModuleTemplate<ModuleTag<6, LIGHTNING_DRAW_MODULE_KEY, LIGHTNING_DRAW_MODULE_NAME, LightningDrawModule, LightningDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::ConcreteModuleTemplate(const ConcreteModuleTemplate<ModuleTag<6, LIGHTNING_DRAW_MODULE_KEY, LIGHTNING_DRAW_MODULE_NAME, LightningDrawModule, LightningDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > > &that)
{
    ((LightningDrawTemplateCopyCtorShim *)this)->construct(&that);
    *(volatile unsigned int *)this = (unsigned int)__identifier("??_7?$DefaultParticleModuleTemplate@$05@FXParticleSystem@@6BModuleTemplate@1@@");
    *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)__identifier("??_7?$DefaultParticleModuleTemplate@$05@FXParticleSystem@@6B?$CategoryModuleInfo@$05@1@@");
    *(volatile unsigned int *)((unsigned char *)this + 8) = (unsigned int)__identifier("??_7?$DefaultParticleModuleTemplate@$05@FXParticleSystem@@6B@");
}

// ??0?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?LIGHTNING_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIGHTNING_DRAW_MODULE_NAME@2@3QBDBVLightningDrawModule@2@VLightningDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@QAE@XZ
ConcreteModuleTemplate<ModuleTag<6, LIGHTNING_DRAW_MODULE_KEY, LIGHTNING_DRAW_MODULE_NAME, LightningDrawModule, LightningDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::ConcreteModuleTemplate()
{
    ((LightningDrawTemplateCtorShim *)this)->construct();
    *(volatile unsigned int *)this = (unsigned int)__identifier("??_7?$DefaultParticleModuleTemplate@$05@FXParticleSystem@@6BModuleTemplate@1@@");
    *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)__identifier("??_7?$DefaultParticleModuleTemplate@$05@FXParticleSystem@@6B?$CategoryModuleInfo@$05@1@@");
    *(volatile unsigned int *)((unsigned char *)this + 8) = (unsigned int)__identifier("??_7?$DefaultParticleModuleTemplate@$05@FXParticleSystem@@6B@");
}

ConcreteModuleTemplate<ModuleTag<6, LIGHTNING_DRAW_MODULE_KEY, LIGHTNING_DRAW_MODULE_NAME, LightningDrawModule, LightningDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::~ConcreteModuleTemplate()
{
    unsigned char *info = this ? (unsigned char *)this + 8 : 0;
    *(volatile unsigned int *)info = (unsigned int)g_vtbl_01073744;

    unsigned char *base = this ? (unsigned char *)this + 4 : 0;
    *(volatile unsigned int *)base = (unsigned int)__identifier("??_7?$CategoryModuleInfo@$05@FXParticleSystem@@6B@");
    *(volatile unsigned int *)this = (unsigned int)g_vtbl_01073758;
}

// ??4?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?LIGHTNING_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIGHTNING_DRAW_MODULE_NAME@2@3QBDBVLightningDrawModule@2@VLightningDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@QAEAAV01@ABV01@@Z
ConcreteModuleTemplate<ModuleTag<6, LIGHTNING_DRAW_MODULE_KEY, LIGHTNING_DRAW_MODULE_NAME, LightningDrawModule, LightningDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > > &ConcreteModuleTemplate<ModuleTag<6, LIGHTNING_DRAW_MODULE_KEY, LIGHTNING_DRAW_MODULE_NAME, LightningDrawModule, LightningDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::operator=(const ConcreteModuleTemplate<ModuleTag<6, LIGHTNING_DRAW_MODULE_KEY, LIGHTNING_DRAW_MODULE_NAME, LightningDrawModule, LightningDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > > &that)
{
    const void *source = &that;
    const unsigned char *info = source ? (const unsigned char *)source + 8 : 0;
    ((LightningDrawModuleInfo *)((unsigned char *)this + 8))->operator=(
        *(const LightningDrawModuleInfo *)info);
    return *this;
}

// ?clone@?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?LIGHTNING_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIGHTNING_DRAW_MODULE_NAME@2@3QBDBVLightningDrawModule@2@VLightningDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVLightningDrawModuleTemplate@2@XZ
LightningDrawModuleTemplate *ConcreteModuleTemplate<ModuleTag<6, LIGHTNING_DRAW_MODULE_KEY, LIGHTNING_DRAW_MODULE_NAME, LightningDrawModule, LightningDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::clone() const
{
    return (LightningDrawModuleTemplate *)new ConcreteModuleTemplate<ModuleTag<6, LIGHTNING_DRAW_MODULE_KEY, LIGHTNING_DRAW_MODULE_NAME, LightningDrawModule, LightningDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >(*this);
}

// ?createModule@?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?LIGHTNING_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIGHTNING_DRAW_MODULE_NAME@2@3QBDBVLightningDrawModule@2@VLightningDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAVLightningDrawModule@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z
LightningDrawModule *ConcreteModuleTemplate<ModuleTag<6, LIGHTNING_DRAW_MODULE_KEY, LIGHTNING_DRAW_MODULE_NAME, LightningDrawModule, LightningDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::createModule(TrackingPtr<ParticleSystem> &sys)
{
    return (LightningDrawModule *)new LightningDrawModuleAllocation(sys, this);
}

// ??0?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?QUAD_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?QUAD_DRAW_MODULE_NAME@2@3QBDBVQuadDrawModule@2@VQuadDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@QAE@ABV01@@Z
ConcreteModuleTemplate<ModuleTag<6, QUAD_DRAW_MODULE_KEY, QUAD_DRAW_MODULE_NAME, QuadDrawModule, QuadDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::ConcreteModuleTemplate(const ConcreteModuleTemplate<ModuleTag<6, QUAD_DRAW_MODULE_KEY, QUAD_DRAW_MODULE_NAME, QuadDrawModule, QuadDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > > &that)
{
    ((QuadDrawTemplateCopyCtorShim *)this)->construct(&that);
    *(volatile unsigned int *)this = (unsigned int)g_vtbl_01110E64;
    *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)g_vtbl_01110E60;
    *(volatile unsigned int *)((unsigned char *)this + 8) = (unsigned int)g_vtbl_01110E4C;
}

// ??0?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?QUAD_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?QUAD_DRAW_MODULE_NAME@2@3QBDBVQuadDrawModule@2@VQuadDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@QAE@XZ
ConcreteModuleTemplate<ModuleTag<6, QUAD_DRAW_MODULE_KEY, QUAD_DRAW_MODULE_NAME, QuadDrawModule, QuadDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::ConcreteModuleTemplate()
{
    ((QuadDrawTemplateCtorShim *)this)->construct();
    *(volatile unsigned int *)this = (unsigned int)g_vtbl_01110E64;
    *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)g_vtbl_01110E60;
    *(volatile unsigned int *)((unsigned char *)this + 8) = (unsigned int)g_vtbl_01110E4C;
}

// ??1?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?QUAD_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?QUAD_DRAW_MODULE_NAME@2@3QBDBVQuadDrawModule@2@VQuadDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@UAE@XZ
ConcreteModuleTemplate<ModuleTag<6, QUAD_DRAW_MODULE_KEY, QUAD_DRAW_MODULE_NAME, QuadDrawModule, QuadDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::~ConcreteModuleTemplate()
{
    unsigned char *info = this ? (unsigned char *)this + 8 : 0;
    *(volatile unsigned int *)info = (unsigned int)g_vtbl_01073744;

    unsigned char *base = this ? (unsigned char *)this + 4 : 0;
    *(volatile unsigned int *)base = (unsigned int)__identifier("??_7?$CategoryModuleInfo@$05@FXParticleSystem@@6B@");
    *(volatile unsigned int *)this = (unsigned int)g_vtbl_01073758;
}

// ??4?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?QUAD_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?QUAD_DRAW_MODULE_NAME@2@3QBDBVQuadDrawModule@2@VQuadDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@QAEAAV01@ABV01@@Z
ConcreteModuleTemplate<ModuleTag<6, QUAD_DRAW_MODULE_KEY, QUAD_DRAW_MODULE_NAME, QuadDrawModule, QuadDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > > &ConcreteModuleTemplate<ModuleTag<6, QUAD_DRAW_MODULE_KEY, QUAD_DRAW_MODULE_NAME, QuadDrawModule, QuadDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::operator=(const ConcreteModuleTemplate<ModuleTag<6, QUAD_DRAW_MODULE_KEY, QUAD_DRAW_MODULE_NAME, QuadDrawModule, QuadDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > > &that)
{
    return *this;
}

// ?clone@?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?QUAD_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?QUAD_DRAW_MODULE_NAME@2@3QBDBVQuadDrawModule@2@VQuadDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVQuadDrawModuleTemplate@2@XZ
QuadDrawModuleTemplate *ConcreteModuleTemplate<ModuleTag<6, QUAD_DRAW_MODULE_KEY, QUAD_DRAW_MODULE_NAME, QuadDrawModule, QuadDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::clone() const
{
    return (QuadDrawModuleTemplate *)new ConcreteModuleTemplate<ModuleTag<6, QUAD_DRAW_MODULE_KEY, QUAD_DRAW_MODULE_NAME, QuadDrawModule, QuadDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >(*this);
}

// ?createModule@?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?QUAD_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?QUAD_DRAW_MODULE_NAME@2@3QBDBVQuadDrawModule@2@VQuadDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAVQuadDrawModule@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z
QuadDrawModule *ConcreteModuleTemplate<ModuleTag<6, QUAD_DRAW_MODULE_KEY, QUAD_DRAW_MODULE_NAME, QuadDrawModule, QuadDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::createModule(TrackingPtr<ParticleSystem> &sys)
{
    return (QuadDrawModule *)new QuadDrawModuleAllocation(sys, this);
}

// ??0?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?RENDEROBJECT_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?RENDEROBJECT_DRAW_MODULE_NAME@2@3QBDBVRenderObjectDrawModule@2@VRenderObjectDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@QAE@ABV01@@Z
ConcreteModuleTemplate<ModuleTag<6, RENDEROBJECT_DRAW_MODULE_KEY, RENDEROBJECT_DRAW_MODULE_NAME, RenderObjectDrawModule, RenderObjectDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::ConcreteModuleTemplate(const ConcreteModuleTemplate<ModuleTag<6, RENDEROBJECT_DRAW_MODULE_KEY, RENDEROBJECT_DRAW_MODULE_NAME, RenderObjectDrawModule, RenderObjectDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > > &that)
{
    ((RenderObjectDrawTemplateCopyCtorShim *)this)->construct(&that);
    *(volatile unsigned int *)this = (unsigned int)&RenderObjectDrawConcrete_vtbl0;
    *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)&RenderObjectDrawConcrete_vtbl4;
    *(volatile unsigned int *)((unsigned char *)this + 8) = (unsigned int)&RenderObjectDrawConcrete_vtbl8;
}

// ??0?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?RENDEROBJECT_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?RENDEROBJECT_DRAW_MODULE_NAME@2@3QBDBVRenderObjectDrawModule@2@VRenderObjectDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@QAE@XZ
ConcreteModuleTemplate<ModuleTag<6, RENDEROBJECT_DRAW_MODULE_KEY, RENDEROBJECT_DRAW_MODULE_NAME, RenderObjectDrawModule, RenderObjectDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::ConcreteModuleTemplate()
{
    ((RenderObjectDrawTemplateCtorShim *)this)->construct();
    *(volatile unsigned int *)this = (unsigned int)&RenderObjectDrawConcrete_vtbl0;
    *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)&RenderObjectDrawConcrete_vtbl4;
    *(volatile unsigned int *)((unsigned char *)this + 8) = (unsigned int)&RenderObjectDrawConcrete_vtbl8;
}

// ??1?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?RENDEROBJECT_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?RENDEROBJECT_DRAW_MODULE_NAME@2@3QBDBVRenderObjectDrawModule@2@VRenderObjectDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@UAE@XZ
ConcreteModuleTemplate<ModuleTag<6, RENDEROBJECT_DRAW_MODULE_KEY, RENDEROBJECT_DRAW_MODULE_NAME, RenderObjectDrawModule, RenderObjectDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::~ConcreteModuleTemplate()
{
}

// ??4?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?RENDEROBJECT_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?RENDEROBJECT_DRAW_MODULE_NAME@2@3QBDBVRenderObjectDrawModule@2@VRenderObjectDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@QAEAAV01@ABV01@@Z
ConcreteModuleTemplate<ModuleTag<6, RENDEROBJECT_DRAW_MODULE_KEY, RENDEROBJECT_DRAW_MODULE_NAME, RenderObjectDrawModule, RenderObjectDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > > &ConcreteModuleTemplate<ModuleTag<6, RENDEROBJECT_DRAW_MODULE_KEY, RENDEROBJECT_DRAW_MODULE_NAME, RenderObjectDrawModule, RenderObjectDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::operator=(const ConcreteModuleTemplate<ModuleTag<6, RENDEROBJECT_DRAW_MODULE_KEY, RENDEROBJECT_DRAW_MODULE_NAME, RenderObjectDrawModule, RenderObjectDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > > &that)
{
    const void *source = &that;
    const unsigned char *info = source ? (const unsigned char *)source + 8 : 0;
    ((RenderObjectDrawModuleInfo *)((unsigned char *)this + 8))->operator=(
        *(const RenderObjectDrawModuleInfo *)info);
    return *this;
}

// ?clone@?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?RENDEROBJECT_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?RENDEROBJECT_DRAW_MODULE_NAME@2@3QBDBVRenderObjectDrawModule@2@VRenderObjectDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVRenderObjectDrawModuleTemplate@2@XZ
RenderObjectDrawModuleTemplate *ConcreteModuleTemplate<ModuleTag<6, RENDEROBJECT_DRAW_MODULE_KEY, RENDEROBJECT_DRAW_MODULE_NAME, RenderObjectDrawModule, RenderObjectDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::clone() const
{
    return (RenderObjectDrawModuleTemplate *)new ConcreteModuleTemplate<ModuleTag<6, RENDEROBJECT_DRAW_MODULE_KEY, RENDEROBJECT_DRAW_MODULE_NAME, RenderObjectDrawModule, RenderObjectDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >(*this);
}

// ?createModule@?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?RENDEROBJECT_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?RENDEROBJECT_DRAW_MODULE_NAME@2@3QBDBVRenderObjectDrawModule@2@VRenderObjectDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAVRenderObjectDrawModule@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z
RenderObjectDrawModule *ConcreteModuleTemplate<ModuleTag<6, RENDEROBJECT_DRAW_MODULE_KEY, RENDEROBJECT_DRAW_MODULE_NAME, RenderObjectDrawModule, RenderObjectDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::createModule(TrackingPtr<ParticleSystem> &sys)
{
    return new DefaultParticleModule<6>(sys, (const void *)this);
}
// ??0?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?STREAK_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?STREAK_DRAW_MODULE_NAME@2@3QBDBVStreakDrawModule@2@VStreakDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@QAE@ABV01@@Z
ConcreteModuleTemplate<ModuleTag<6, STREAK_DRAW_MODULE_KEY, STREAK_DRAW_MODULE_NAME, StreakDrawModule, StreakDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::ConcreteModuleTemplate(const ConcreteModuleTemplate<ModuleTag<6, STREAK_DRAW_MODULE_KEY, STREAK_DRAW_MODULE_NAME, StreakDrawModule, StreakDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > > &that)
{
    ((StreakDrawTemplateCopyCtorShim *)this)->construct(&that);
    *(volatile unsigned int *)this = (unsigned int)g_vtbl_01110E38;
    *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)g_vtbl_01110E34;
    *(volatile unsigned int *)((unsigned char *)this + 8) = (unsigned int)g_vtbl_01110E20;
}

// ??0?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?STREAK_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?STREAK_DRAW_MODULE_NAME@2@3QBDBVStreakDrawModule@2@VStreakDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@QAE@XZ
ConcreteModuleTemplate<ModuleTag<6, STREAK_DRAW_MODULE_KEY, STREAK_DRAW_MODULE_NAME, StreakDrawModule, StreakDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::ConcreteModuleTemplate()
{
    ((StreakDrawTemplateCtorShim *)this)->construct();
    *(volatile unsigned int *)this = (unsigned int)g_vtbl_01110E38;
    *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)g_vtbl_01110E34;
    *(volatile unsigned int *)((unsigned char *)this + 8) = (unsigned int)g_vtbl_01110E20;
}

// ??1?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?STREAK_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?STREAK_DRAW_MODULE_NAME@2@3QBDBVStreakDrawModule@2@VStreakDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@UAE@XZ
ConcreteModuleTemplate<ModuleTag<6, STREAK_DRAW_MODULE_KEY, STREAK_DRAW_MODULE_NAME, StreakDrawModule, StreakDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::~ConcreteModuleTemplate()
{
    unsigned char *info = this ? (unsigned char *)this + 8 : 0;
    *(volatile unsigned int *)info = (unsigned int)g_vtbl_01073744;

    unsigned char *base = this ? (unsigned char *)this + 4 : 0;
    *(volatile unsigned int *)base = (unsigned int)__identifier("??_7?$CategoryModuleInfo@$05@FXParticleSystem@@6B@");
    *(volatile unsigned int *)this = (unsigned int)g_vtbl_01073758;
}

// ??4?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?STREAK_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?STREAK_DRAW_MODULE_NAME@2@3QBDBVStreakDrawModule@2@VStreakDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@QAEAAV01@ABV01@@Z
ConcreteModuleTemplate<ModuleTag<6, STREAK_DRAW_MODULE_KEY, STREAK_DRAW_MODULE_NAME, StreakDrawModule, StreakDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > > &ConcreteModuleTemplate<ModuleTag<6, STREAK_DRAW_MODULE_KEY, STREAK_DRAW_MODULE_NAME, StreakDrawModule, StreakDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::operator=(const ConcreteModuleTemplate<ModuleTag<6, STREAK_DRAW_MODULE_KEY, STREAK_DRAW_MODULE_NAME, StreakDrawModule, StreakDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > > &that)
{
    return *this;
}

// ?clone@?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?STREAK_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?STREAK_DRAW_MODULE_NAME@2@3QBDBVStreakDrawModule@2@VStreakDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVStreakDrawModuleTemplate@2@XZ
StreakDrawModuleTemplate *ConcreteModuleTemplate<ModuleTag<6, STREAK_DRAW_MODULE_KEY, STREAK_DRAW_MODULE_NAME, StreakDrawModule, StreakDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::clone() const
{
    return (StreakDrawModuleTemplate *)new ConcreteModuleTemplate<ModuleTag<6, STREAK_DRAW_MODULE_KEY, STREAK_DRAW_MODULE_NAME, StreakDrawModule, StreakDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >(*this);
}

// ?createModule@?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?STREAK_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?STREAK_DRAW_MODULE_NAME@2@3QBDBVStreakDrawModule@2@VStreakDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAVStreakDrawModule@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z
StreakDrawModule *ConcreteModuleTemplate<ModuleTag<6, STREAK_DRAW_MODULE_KEY, STREAK_DRAW_MODULE_NAME, StreakDrawModule, StreakDrawModuleTemplate, DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > >::createModule(TrackingPtr<ParticleSystem> &sys)
{
    return (StreakDrawModule *)new StreakDrawModuleAllocation(sys, this);
}

// ??0?$ConcreteModuleTemplate@V?$ModuleTag@$07$E?LIFE_EVENT_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIFE_EVENT_MODULE_NAME@2@3QBDBVLifeEventModule@2@VLifeEventModuleTemplate@2@VParticleLifeEventModule@2@VParticleLifeEventModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@QAE@ABV01@@Z
ConcreteModuleTemplate<ModuleTag<8, LIFE_EVENT_MODULE_KEY, LIFE_EVENT_MODULE_NAME, LifeEventModule, LifeEventModuleTemplate, ParticleLifeEventModule, ParticleLifeEventModuleTemplate> >::ConcreteModuleTemplate(const ConcreteModuleTemplate<ModuleTag<8, LIFE_EVENT_MODULE_KEY, LIFE_EVENT_MODULE_NAME, LifeEventModule, LifeEventModuleTemplate, ParticleLifeEventModule, ParticleLifeEventModuleTemplate> > &that)
{
    ((LifeEventTemplateCopyCtorShim *)this)->construct(&that);
    *(volatile unsigned int *)this = (unsigned int)__identifier("??_7ParticleLifeEventModuleTemplate@FXParticleSystem@@6BPLEMT_Base@1@@");
    *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)__identifier("??_7ParticleLifeEventModuleTemplate@FXParticleSystem@@6BPLEMT_IfaceA@1@@");
    *(volatile unsigned int *)((unsigned char *)this + 12) = (unsigned int)__identifier("??_7ParticleLifeEventModuleTemplate@FXParticleSystem@@6BPLEMT_IfaceB@1@@");
}

// ??0?$ConcreteModuleTemplate@V?$ModuleTag@$07$E?LIFE_EVENT_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIFE_EVENT_MODULE_NAME@2@3QBDBVLifeEventModule@2@VLifeEventModuleTemplate@2@VParticleLifeEventModule@2@VParticleLifeEventModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@QAE@XZ
ConcreteModuleTemplate<ModuleTag<8, LIFE_EVENT_MODULE_KEY, LIFE_EVENT_MODULE_NAME, LifeEventModule, LifeEventModuleTemplate, ParticleLifeEventModule, ParticleLifeEventModuleTemplate> >::ConcreteModuleTemplate()
{
    ((LifeEventTemplateCtorShim *)this)->construct();
    *(volatile unsigned int *)this = (unsigned int)__identifier("??_7ParticleLifeEventModuleTemplate@FXParticleSystem@@6BPLEMT_Base@1@@");
    *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)__identifier("??_7ParticleLifeEventModuleTemplate@FXParticleSystem@@6BPLEMT_IfaceA@1@@");
    *(volatile unsigned int *)((unsigned char *)this + 12) = (unsigned int)__identifier("??_7ParticleLifeEventModuleTemplate@FXParticleSystem@@6BPLEMT_IfaceB@1@@");
}

// ??1?$ConcreteModuleTemplate@V?$ModuleTag@$07$E?LIFE_EVENT_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIFE_EVENT_MODULE_NAME@2@3QBDBVLifeEventModule@2@VLifeEventModuleTemplate@2@VParticleLifeEventModule@2@VParticleLifeEventModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@UAE@XZ
ConcreteModuleTemplate<ModuleTag<8, LIFE_EVENT_MODULE_KEY, LIFE_EVENT_MODULE_NAME, LifeEventModule, LifeEventModuleTemplate, ParticleLifeEventModule, ParticleLifeEventModuleTemplate> >::~ConcreteModuleTemplate()
{
}

// ?clone@?$ConcreteModuleTemplate@V?$ModuleTag@$07$E?LIFE_EVENT_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIFE_EVENT_MODULE_NAME@2@3QBDBVLifeEventModule@2@VLifeEventModuleTemplate@2@VParticleLifeEventModule@2@VParticleLifeEventModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVLifeEventModuleTemplate@2@XZ
LifeEventModuleTemplate *ConcreteModuleTemplate<ModuleTag<8, LIFE_EVENT_MODULE_KEY, LIFE_EVENT_MODULE_NAME, LifeEventModule, LifeEventModuleTemplate, ParticleLifeEventModule, ParticleLifeEventModuleTemplate> >::clone() const
{
    return (LifeEventModuleTemplate *)new ConcreteModuleTemplate<ModuleTag<8, LIFE_EVENT_MODULE_KEY, LIFE_EVENT_MODULE_NAME, LifeEventModule, LifeEventModuleTemplate, ParticleLifeEventModule, ParticleLifeEventModuleTemplate> >(*this);
}

// ?createModule@?$ConcreteModuleTemplate@V?$ModuleTag@$07$E?LIFE_EVENT_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIFE_EVENT_MODULE_NAME@2@3QBDBVLifeEventModule@2@VLifeEventModuleTemplate@2@VParticleLifeEventModule@2@VParticleLifeEventModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAVLifeEventModule@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z
LifeEventModule *ConcreteModuleTemplate<ModuleTag<8, LIFE_EVENT_MODULE_KEY, LIFE_EVENT_MODULE_NAME, LifeEventModule, LifeEventModuleTemplate, ParticleLifeEventModule, ParticleLifeEventModuleTemplate> >::createModule(TrackingPtr<ParticleSystem> &sys)
{
    return (LifeEventModule *)new LifeEventModuleAllocation(sys, this);
}

// ??0?$ConcreteModuleTemplate@V?$ModuleTag@$07$E?TERRAIN_COLLISION_MODULE_KEY@FXParticleSystem@@3QBDB$E?TERRAIN_COLLISION_MODULE_NAME@2@3QBDBVTerrainCollisionModule@2@VTerrainCollisionModuleTemplate@2@VParticleTerrainCollisionModule@2@VParticleTerrainCollisionModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@QAE@ABV01@@Z
ConcreteModuleTemplate<ModuleTag<8, TERRAIN_COLLISION_MODULE_KEY, TERRAIN_COLLISION_MODULE_NAME, TerrainCollisionModule, TerrainCollisionModuleTemplate, ParticleTerrainCollisionModule, ParticleTerrainCollisionModuleTemplate> >::ConcreteModuleTemplate(const ConcreteModuleTemplate<ModuleTag<8, TERRAIN_COLLISION_MODULE_KEY, TERRAIN_COLLISION_MODULE_NAME, TerrainCollisionModule, TerrainCollisionModuleTemplate, ParticleTerrainCollisionModule, ParticleTerrainCollisionModuleTemplate> > &that)
{
    ((TerrainCollisionTemplateCopyCtorShim *)this)->construct(&that);
    *(volatile unsigned int *)this = (unsigned int)__identifier("??_7ParticleTerrainCollisionModuleTemplate@FXParticleSystem@@6BTerrainCollisionModuleTemplate@1@@");
    *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)__identifier("??_7ParticleTerrainCollisionModuleTemplate@FXParticleSystem@@6BTerrainCollisionTemplateIfaceA@1@@");
    *(volatile unsigned int *)((unsigned char *)this + 12) = (unsigned int)__identifier("??_7ParticleTerrainCollisionModuleTemplate@FXParticleSystem@@6BTerrainCollisionTemplateIfaceB@1@@");
}

// ??0?$ConcreteModuleTemplate@V?$ModuleTag@$07$E?TERRAIN_COLLISION_MODULE_KEY@FXParticleSystem@@3QBDB$E?TERRAIN_COLLISION_MODULE_NAME@2@3QBDBVTerrainCollisionModule@2@VTerrainCollisionModuleTemplate@2@VParticleTerrainCollisionModule@2@VParticleTerrainCollisionModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@QAE@XZ
ConcreteModuleTemplate<ModuleTag<8, TERRAIN_COLLISION_MODULE_KEY, TERRAIN_COLLISION_MODULE_NAME, TerrainCollisionModule, TerrainCollisionModuleTemplate, ParticleTerrainCollisionModule, ParticleTerrainCollisionModuleTemplate> >::ConcreteModuleTemplate()
{
    ((TerrainCollisionTemplateCtorShim *)this)->construct();
    *(volatile unsigned int *)this = (unsigned int)__identifier("??_7ParticleTerrainCollisionModuleTemplate@FXParticleSystem@@6BTerrainCollisionModuleTemplate@1@@");
    *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)__identifier("??_7ParticleTerrainCollisionModuleTemplate@FXParticleSystem@@6BTerrainCollisionTemplateIfaceA@1@@");
    *(volatile unsigned int *)((unsigned char *)this + 12) = (unsigned int)__identifier("??_7ParticleTerrainCollisionModuleTemplate@FXParticleSystem@@6BTerrainCollisionTemplateIfaceB@1@@");
}

// ??1?$ConcreteModuleTemplate@V?$ModuleTag@$07$E?TERRAIN_COLLISION_MODULE_KEY@FXParticleSystem@@3QBDB$E?TERRAIN_COLLISION_MODULE_NAME@2@3QBDBVTerrainCollisionModule@2@VTerrainCollisionModuleTemplate@2@VParticleTerrainCollisionModule@2@VParticleTerrainCollisionModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@UAE@XZ
ConcreteModuleTemplate<ModuleTag<8, TERRAIN_COLLISION_MODULE_KEY, TERRAIN_COLLISION_MODULE_NAME, TerrainCollisionModule, TerrainCollisionModuleTemplate, ParticleTerrainCollisionModule, ParticleTerrainCollisionModuleTemplate> >::~ConcreteModuleTemplate()
{
}

// ?clone@?$ConcreteModuleTemplate@V?$ModuleTag@$07$E?TERRAIN_COLLISION_MODULE_KEY@FXParticleSystem@@3QBDB$E?TERRAIN_COLLISION_MODULE_NAME@2@3QBDBVTerrainCollisionModule@2@VTerrainCollisionModuleTemplate@2@VParticleTerrainCollisionModule@2@VParticleTerrainCollisionModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVTerrainCollisionModuleTemplate@2@XZ
TerrainCollisionModuleTemplate *ConcreteModuleTemplate<ModuleTag<8, TERRAIN_COLLISION_MODULE_KEY, TERRAIN_COLLISION_MODULE_NAME, TerrainCollisionModule, TerrainCollisionModuleTemplate, ParticleTerrainCollisionModule, ParticleTerrainCollisionModuleTemplate> >::clone() const
{
    return (TerrainCollisionModuleTemplate *)new ConcreteModuleTemplate<ModuleTag<8, TERRAIN_COLLISION_MODULE_KEY, TERRAIN_COLLISION_MODULE_NAME, TerrainCollisionModule, TerrainCollisionModuleTemplate, ParticleTerrainCollisionModule, ParticleTerrainCollisionModuleTemplate> >(*this);
}

// ?createModule@?$ConcreteModuleTemplate@V?$ModuleTag@$07$E?TERRAIN_COLLISION_MODULE_KEY@FXParticleSystem@@3QBDB$E?TERRAIN_COLLISION_MODULE_NAME@2@3QBDBVTerrainCollisionModule@2@VTerrainCollisionModuleTemplate@2@VParticleTerrainCollisionModule@2@VParticleTerrainCollisionModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAVTerrainCollisionModule@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z
TerrainCollisionModule *ConcreteModuleTemplate<ModuleTag<8, TERRAIN_COLLISION_MODULE_KEY, TERRAIN_COLLISION_MODULE_NAME, TerrainCollisionModule, TerrainCollisionModuleTemplate, ParticleTerrainCollisionModule, ParticleTerrainCollisionModuleTemplate> >::createModule(TrackingPtr<ParticleSystem> &sys)
{
    return (TerrainCollisionModule *)new TerrainCollisionModuleAllocation(sys, this);
}

// ??0?$ConcreteModuleTemplate@UOrthoEmissionVelocityModuleTag@FXParticleSystem@@@FXParticleSystem@@QAE@ABV01@@Z
ConcreteModuleTemplate<OrthoEmissionVelocityModuleTag>::ConcreteModuleTemplate(const ConcreteModuleTemplate<OrthoEmissionVelocityModuleTag> &that)
{
    ((OrthoEmissionVelocityTemplateCopyCtorShim *)this)->construct(&that);
    *(volatile unsigned int *)this = (unsigned int)g_Va011110A0;
    *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)g_Va0111109C;
    *(volatile unsigned int *)((unsigned char *)this + 8) = (unsigned int)g_Va01111088;
}

// ??0?$ConcreteModuleTemplate@UOrthoEmissionVelocityModuleTag@FXParticleSystem@@@FXParticleSystem@@QAE@XZ
ConcreteModuleTemplate<OrthoEmissionVelocityModuleTag>::ConcreteModuleTemplate()
{
    ((OrthoEmissionVelocityTemplateCtorShim *)this)->construct();
    *(volatile unsigned int *)this = (unsigned int)g_Va011110A0;
    *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)g_Va0111109C;
    *(volatile unsigned int *)((unsigned char *)this + 8) = (unsigned int)g_Va01111088;
}

ConcreteModuleTemplate<OrthoEmissionVelocityModuleTag>::~ConcreteModuleTemplate()
{
    unsigned char *info = this ? (unsigned char *)this + 8 : 0;
    *(volatile unsigned int *)info = (unsigned int)g_vtbl_01073744;

    unsigned char *base = this ? (unsigned char *)this + 4 : 0;
    *(volatile unsigned int *)base = (unsigned int)__identifier("??_7?$CategoryModuleInfo@$03@FXParticleSystem@@6B@");
    *(volatile unsigned int *)this = (unsigned int)g_vtbl_01073758;
}

// ??4?$ConcreteModuleTemplate@UOrthoEmissionVelocityModuleTag@FXParticleSystem@@@FXParticleSystem@@QAEAAV01@ABV01@@Z
// Naked→C++: retail only calls OrthoEmissionVelocityModuleTemplate::operator= then returns *this.
ConcreteModuleTemplate<OrthoEmissionVelocityModuleTag> &ConcreteModuleTemplate<OrthoEmissionVelocityModuleTag>::operator=(const ConcreteModuleTemplate<OrthoEmissionVelocityModuleTag> &that)
{
	((OrthoEmissionVelocityModuleTemplate *)this)->operator=(*(const OrthoEmissionVelocityModuleTemplate *)&that);
	return *this;
}

// ?clone@?$ConcreteModuleTemplate@UOrthoEmissionVelocityModuleTag@FXParticleSystem@@@FXParticleSystem@@UBEPAVOrthoEmissionVelocityModuleTemplate@2@XZ
OrthoEmissionVelocityModuleTemplate *ConcreteModuleTemplate<OrthoEmissionVelocityModuleTag>::clone() const
{
    return (OrthoEmissionVelocityModuleTemplate *)new ConcreteModuleTemplate<OrthoEmissionVelocityModuleTag>(*this);
}

// ?createModule@?$ConcreteModuleTemplate@UOrthoEmissionVelocityModuleTag@FXParticleSystem@@@FXParticleSystem@@UAEPAVOrthoEmissionVelocityModule@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z
OrthoEmissionVelocityModule *ConcreteModuleTemplate<OrthoEmissionVelocityModuleTag>::createModule(TrackingPtr<ParticleSystem> &sys)
{
    OrthoEmissionVelocityModule *module =
        (OrthoEmissionVelocityModule *)::operator new(0x40);
    if (module) {
        const void *source = this;
        ((OrthoEmissionVelocityModuleCtorShim *)module)->construct(sys, source);
        initializeOrthoEmissionVelocityModule(module);
        return module;
    }
    return 0;
}

// ??0?$ConcreteModuleTemplate@UPointEmissionVolumeModuleTag@FXParticleSystem@@@FXParticleSystem@@QAE@ABV01@@Z
ConcreteModuleTemplate<PointEmissionVolumeModuleTag>::ConcreteModuleTemplate(const ConcreteModuleTemplate<PointEmissionVolumeModuleTag> &that)
{
    ((PointEmissionVolumeTemplateCopyCtorShim *)this)->construct(&that);
    *(volatile unsigned int *)this = (unsigned int)g_Va0111117C;
    *(volatile unsigned int *)((unsigned char *)this + 4) = (unsigned int)g_Va01111178;
    *(volatile unsigned int *)((unsigned char *)this + 8) = (unsigned int)g_Va01111164;
}

// ??0?$ConcreteModuleTemplate@UPointEmissionVolumeModuleTag@FXParticleSystem@@@FXParticleSystem@@QAE@XZ
ConcreteModuleTemplate<PointEmissionVolumeModuleTag>::ConcreteModuleTemplate()
{
	volatile unsigned int *vtableSlots = (unsigned int *)this;
	vtableSlots[1] = (unsigned int)__identifier("??_7?$CategoryModuleInfo@$04@FXParticleSystem@@6B@");
	vtableSlots[2] = (unsigned int)__identifier("??_7EmissionVolumeInfo@FXParticleSystem@@6B@");
	*((volatile unsigned char *)this + 0x0c) = 0;
	vtableSlots[0] = (unsigned int)g_Va0111117C;
	vtableSlots[1] = (unsigned int)g_Va01111178;
	vtableSlots[2] = (unsigned int)g_Va01111164;
}

ConcreteModuleTemplate<PointEmissionVolumeModuleTag>::~ConcreteModuleTemplate()
{
    unsigned char *info = this ? (unsigned char *)this + 8 : 0;
    *(volatile unsigned int *)info = (unsigned int)g_vtbl_01073744;

    unsigned char *base = this ? (unsigned char *)this + 4 : 0;
    *(volatile unsigned int *)base = (unsigned int)__identifier("??_7?$CategoryModuleInfo@$04@FXParticleSystem@@6B@");
    *(volatile unsigned int *)this = (unsigned int)g_vtbl_01073758;
}

// ??4?$ConcreteModuleTemplate@UPointEmissionVolumeModuleTag@FXParticleSystem@@@FXParticleSystem@@QAEAAV01@ABV01@@Z
// Naked→C++: copy byte at +0x0c via (that? that+8 : 0)[4] (MSVC 7.1 shape).
ConcreteModuleTemplate<PointEmissionVolumeModuleTag> &ConcreteModuleTemplate<PointEmissionVolumeModuleTag>::operator=(const ConcreteModuleTemplate<PointEmissionVolumeModuleTag> &that)
{
	const ConcreteModuleTemplate<PointEmissionVolumeModuleTag> *src = &that;
	unsigned char *base = src ? (unsigned char *)src + 8 : 0;
	*((unsigned char *)this + 0x0c) = base[4];
	return *this;
}

// ?clone@?$ConcreteModuleTemplate@UPointEmissionVolumeModuleTag@FXParticleSystem@@@FXParticleSystem@@UBEPAVPointEmissionVolumeModuleTemplate@2@XZ
PointEmissionVolumeModuleTemplate *ConcreteModuleTemplate<PointEmissionVolumeModuleTag>::clone() const
{
    return (PointEmissionVolumeModuleTemplate *)new ConcreteModuleTemplate<PointEmissionVolumeModuleTag>(*this);
}

// ?createModule@?$ConcreteModuleTemplate@UPointEmissionVolumeModuleTag@FXParticleSystem@@@FXParticleSystem@@UAEPAVPointEmissionVolumeModule@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z
PointEmissionVolumeModule *ConcreteModuleTemplate<PointEmissionVolumeModuleTag>::createModule(TrackingPtr<ParticleSystem> &sys)
{
    PointEmissionVolumeModule *module =
        (PointEmissionVolumeModule *)::operator new(0x24);
    if (module) {
        const void *source = this;
        ((PointEmissionVolumeModuleCtorShim *)module)->construct(sys, source);
        initializePointEmissionVolumeModule(module);
        return module;
    }
    return 0;
}

// ??0BoxEmissionVolumeModuleTemplate@FXParticleSystem@@QAE@XZ
BoxEmissionVolumeModuleTemplate::BoxEmissionVolumeModuleTemplate()
    : CategoryModuleTemplate<5>(), BoxEmissionVolumeInfo()
{}


// ??0ButterflyDrawModuleTemplate@FXParticleSystem@@QAE@ABV01@@Z
ButterflyDrawModuleTemplate::ButterflyDrawModuleTemplate(const ButterflyDrawModuleTemplate &that)
    : CategoryModuleTemplate<6>(that), ButterflyDrawModuleInfo(that)
{}

// ??0ButterflyDrawModuleTemplate@FXParticleSystem@@QAE@XZ
ButterflyDrawModuleTemplate::ButterflyDrawModuleTemplate() {}

// ??0CylinderEmissionVolumeModuleTemplate@FXParticleSystem@@QAE@XZ
CylinderEmissionVolumeModuleTemplate::CylinderEmissionVolumeModuleTemplate()
    : CategoryModuleTemplate<5>(), CylinderEmissionVolumeInfo()
{}


// EmissionVelocityInfo copy construction is emitted by EmissionVelocityModuleCtors.cpp.

// ??0CylindricalEmissionVelocityInfo@FXParticleSystem@@QAE@XZ
CylindricalEmissionVelocityInfo::CylindricalEmissionVelocityInfo()
    : EmissionVelocityInfo()
    , m_var0()
    , m_var1()
{
    m_var0.setRange(0.0f, 0.0f, GameClientRandomVariable::UNIFORM);
    m_var1.setRange(0.0f, 0.0f, GameClientRandomVariable::UNIFORM);
}

// ??0CylindricalEmissionVelocityModuleTemplate@FXParticleSystem@@QAE@ABV01@@Z
CylindricalEmissionVelocityModuleTemplate::CylindricalEmissionVelocityModuleTemplate(const CylindricalEmissionVelocityModuleTemplate &that)
    : CategoryModuleTemplate<4>(that), CylindricalEmissionVelocityInfo(that)
{}

// ??0CylindricalEmissionVelocityModuleTemplate@FXParticleSystem@@QAE@XZ
CylindricalEmissionVelocityModuleTemplate::CylindricalEmissionVelocityModuleTemplate()
    : CategoryModuleTemplate<4>(), CylindricalEmissionVelocityInfo()
{}


// ??0DefaultAlphaModuleInfo@FXParticleSystem@@QAE@ABV01@@Z
// compiler-generated: set vtable, rep movsd m_alphaKey[8]

// ??0DefaultAlphaModuleInfo@FXParticleSystem@@QAE@XZ
// Body in DefaultAlphaModuleInfoCtorThunk.cpp (SEH array-ctor; exact retail bytes).
// Keep RandomAlphaKeyframe default-ctor COMDAT in this TU (was only referenced
// by the old C++ DefaultAlphaModuleInfo default ctor).
void _force_RandomAlphaKeyframe_ctor(RandomAlphaKeyframe *p)
{
    RandomAlphaKeyframe tmp;
    *p = tmp;
}

// ??0DefaultColorModuleInfo@FXParticleSystem@@QAE@ABV01@@Z
// compiler-generated: set vtable, rep movsd m_colorKey[8], copy m_colorScale fields

// ??0DefaultColorModuleInfo@FXParticleSystem@@QAE@XZ
DefaultColorModuleInfo::DefaultColorModuleInfo()
{
}

// These functions force compiler-generated copy ctor COMDATs into this .obj.
// Non-static so MSVC cannot dead-code-eliminate them.
void _DefaultAlphaModuleInfo_copy(DefaultAlphaModuleInfo *dst, const DefaultAlphaModuleInfo &src) { DefaultAlphaModuleInfo copy(src); *dst = copy; }
void _DefaultColorModuleInfo_copy(DefaultColorModuleInfo *dst, const DefaultColorModuleInfo &src) { DefaultColorModuleInfo copy(src); *dst = copy; }

// ??0DefaultPhysicsModuleInfo@FXParticleSystem@@QAE@ABV01@@Z
DefaultPhysicsModuleInfo::DefaultPhysicsModuleInfo(const DefaultPhysicsModuleInfo &that)
    : m_coord(that.m_coord)
    , m_field3(that.m_field3)
    , m_var1(that.m_var1)
{
}

// ??0DefaultPhysicsModuleInfo@FXParticleSystem@@QAE@XZ
// Body in DefaultPhysicsModuleInfoCtorThunk.cpp (exact retail SEH bytes).

// ??0DefaultUpdateModuleInfo@FXParticleSystem@@QAE@ABV01@@Z
DefaultUpdateModuleInfo::DefaultUpdateModuleInfo(const DefaultUpdateModuleInfo &that)
    : m_var0(that.m_var0)
    , m_var1(that.m_var1)
    , m_var2(that.m_var2)
    , m_var3(that.m_var3)
    , m_var4(that.m_var4)
    , m_extra(that.m_extra)
{
}

// ??0DefaultUpdateModuleInfo@FXParticleSystem@@QAE@XZ
// Body in DefaultUpdateModuleInfoCtorThunk.cpp (exact retail SEH bytes).

// ??0LifeEventModuleInfo@FXParticleSystem@@QAE@ABV01@@Z
__declspec(naked) LifeEventModuleInfo::LifeEventModuleInfo(const LifeEventModuleInfo &that)
{
    __asm {
        __emit 0x6a
        __emit 0xff
        __emit 0x68
        __emit 0xb8
        __emit 0xad
        __emit 0x03
        __emit 0x01
        __emit 0x64
        __emit 0xa1
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x50
        __emit 0x64
        __emit 0x89
        __emit 0x25
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x51
        __emit 0x56
        __emit 0x8b
        __emit 0xf1
        __emit 0x57
        __emit 0x89
        __emit 0x74
        __emit 0x24
        __emit 0x08
        __emit 0x8b
        __emit 0x7c
        __emit 0x24
        __emit 0x1c
        __emit 0x8d
        __emit 0x47
        __emit 0x04
        __emit 0x50
        __emit 0x8d
        __emit 0x4e
        __emit 0x04
        __emit 0xc7
        __emit 0x44
        __emit 0x24
        __emit 0x18
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0xc7
        __emit 0x06
        __emit 0x78
        __emit 0x12
        __emit 0x11
        __emit 0x01
        __emit 0xe8
        __emit 0x04
        __emit 0x9d
        __emit 0x2a
        __emit 0x00
        __emit 0x8d
        __emit 0x4f
        __emit 0x08
        __emit 0x8b
        __emit 0x01
        __emit 0x8d
        __emit 0x56
        __emit 0x08
        __emit 0x89
        __emit 0x02
        __emit 0x8b
        __emit 0x41
        __emit 0x04
        __emit 0x89
        __emit 0x42
        __emit 0x04
        __emit 0x8b
        __emit 0x49
        __emit 0x08
        __emit 0x89
        __emit 0x4a
        __emit 0x08
        __emit 0x8b
        __emit 0x57
        __emit 0x14
        __emit 0x8b
        __emit 0x4c
        __emit 0x24
        __emit 0x0c
        __emit 0x89
        __emit 0x56
        __emit 0x14
        __emit 0x5f
        __emit 0x8b
        __emit 0xc6
        __emit 0x5e
        __emit 0x64
        __emit 0x89
        __emit 0x0d
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x83
        __emit 0xc4
        __emit 0x10
        __emit 0xc2
        __emit 0x04
        __emit 0x00
    }
}

// ??0LifeEventModuleInfo@FXParticleSystem@@QAE@XZ
__declspec(naked) LifeEventModuleInfo::LifeEventModuleInfo()
{
    __asm {
        __emit 0x6a
        __emit 0xff
        __emit 0x68
        __emit 0xe3
        __emit 0xc8
        __emit 0x03
        __emit 0x01
        __emit 0x64
        __emit 0xa1
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x50
        __emit 0x64
        __emit 0x89
        __emit 0x25
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x51
        __emit 0x56
        __emit 0x8b
        __emit 0xf1
        __emit 0x89
        __emit 0x74
        __emit 0x24
        __emit 0x04
        __emit 0x33
        __emit 0xc0
        __emit 0xc7
        __emit 0x06
        __emit 0x78
        __emit 0x12
        __emit 0x11
        __emit 0x01
        __emit 0x89
        __emit 0x44
        __emit 0x24
        __emit 0x10
        __emit 0x89
        __emit 0x46
        __emit 0x04
        __emit 0x6a
        __emit 0x01
        __emit 0x8d
        __emit 0x4e
        __emit 0x08
        __emit 0x50
        __emit 0x89
        __emit 0x01
        __emit 0x89
        __emit 0x41
        __emit 0x04
        __emit 0x89
        __emit 0x41
        __emit 0x08
        __emit 0x50
        __emit 0xc6
        __emit 0x44
        __emit 0x24
        __emit 0x1c
        __emit 0x01
        __emit 0x89
        __emit 0x46
        __emit 0x14
        __emit 0xe8
        __emit 0x00
        __emit 0xa5
        __emit 0xa0
        __emit 0xff
        __emit 0x8b
        __emit 0x4c
        __emit 0x24
        __emit 0x08
        __emit 0x8b
        __emit 0xc6
        __emit 0x5e
        __emit 0x64
        __emit 0x89
        __emit 0x0d
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x83
        __emit 0xc4
        __emit 0x10
        __emit 0xc3
    }
}

// ??0LifeEventModuleTemplate@FXParticleSystem@@QAE@ABV01@@Z
__declspec(naked) LifeEventModuleTemplate::LifeEventModuleTemplate(const LifeEventModuleTemplate &that)
{
    __asm {
        __emit 0x6a
        __emit 0xff
        __emit 0x68
        __emit 0x18
        __emit 0xae
        __emit 0x03
        __emit 0x01
        __emit 0x64
        __emit 0xa1
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x50
        __emit 0x64
        __emit 0x89
        __emit 0x25
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x51
        __emit 0x8b
        __emit 0x44
        __emit 0x24
        __emit 0x14
        __emit 0x85
        __emit 0xc0
        __emit 0x56
        __emit 0x8b
        __emit 0xf1
        __emit 0xc7
        __emit 0x46
        __emit 0x04
        __emit 0x5c
        __emit 0x37
        __emit 0x07
        __emit 0x01
        __emit 0x57
        __emit 0x89
        __emit 0x74
        __emit 0x24
        __emit 0x08
        __emit 0xc7
        __emit 0x06
        __emit 0x30
        __emit 0x38
        __emit 0x07
        __emit 0x01
        __emit 0xc7
        __emit 0x46
        __emit 0x04
        __emit 0x2c
        __emit 0x38
        __emit 0x07
        __emit 0x01
        __emit 0x74
        __emit 0x05
        __emit 0x8d
        __emit 0x48
        __emit 0x08
        __emit 0xeb
        __emit 0x02
        __emit 0x33
        __emit 0xc9
        __emit 0x66
        __emit 0x8b
        __emit 0x09
        __emit 0x66
        __emit 0x89
        __emit 0x4e
        __emit 0x08
        __emit 0xc7
        __emit 0x06
        __emit 0x48
        __emit 0x38
        __emit 0x07
        __emit 0x01
        __emit 0xc7
        __emit 0x46
        __emit 0x04
        __emit 0x44
        __emit 0x38
        __emit 0x07
        __emit 0x01
        __emit 0x85
        __emit 0xc0
        __emit 0xc7
        __emit 0x44
        __emit 0x24
        __emit 0x14
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x74
        __emit 0x05
        __emit 0x83
        __emit 0xc0
        __emit 0x0c
        __emit 0xeb
        __emit 0x02
        __emit 0x33
        __emit 0xc0
        __emit 0x8d
        __emit 0x7e
        __emit 0x0c
        __emit 0x50
        __emit 0x8b
        __emit 0xcf
        __emit 0xe8
        __emit 0xbd
        __emit 0x6a
        __emit 0xa2
        __emit 0xff
        __emit 0x8b
        __emit 0x4c
        __emit 0x24
        __emit 0x0c
        __emit 0xc7
        __emit 0x07
        __emit 0xa4
        __emit 0x12
        __emit 0x11
        __emit 0x01
        __emit 0xc7
        __emit 0x06
        __emit 0x90
        __emit 0x12
        __emit 0x11
        __emit 0x01
        __emit 0xc7
        __emit 0x46
        __emit 0x04
        __emit 0x8c
        __emit 0x12
        __emit 0x11
        __emit 0x01
        __emit 0x5f
        __emit 0x8b
        __emit 0xc6
        __emit 0x5e
        __emit 0x64
        __emit 0x89
        __emit 0x0d
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x83
        __emit 0xc4
        __emit 0x10
        __emit 0xc2
        __emit 0x04
        __emit 0x00
    }
}

// ??0LifeEventModuleTemplate@FXParticleSystem@@QAE@XZ
__declspec(naked) LifeEventModuleTemplate::LifeEventModuleTemplate()
{
    __asm {
        __emit 0x6a
        __emit 0xff
        __emit 0x68
        __emit 0xd8
        __emit 0xad
        __emit 0x03
        __emit 0x01
        __emit 0x64
        __emit 0xa1
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x50
        __emit 0x64
        __emit 0x89
        __emit 0x25
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x51
        __emit 0x56
        __emit 0x8b
        __emit 0xf1
        __emit 0xc7
        __emit 0x46
        __emit 0x04
        __emit 0x5c
        __emit 0x37
        __emit 0x07
        __emit 0x01
        __emit 0xb0
        __emit 0x01
        __emit 0x88
        __emit 0x46
        __emit 0x08
        __emit 0x88
        __emit 0x46
        __emit 0x09
        __emit 0x57
        __emit 0x89
        __emit 0x74
        __emit 0x24
        __emit 0x08
        __emit 0xc7
        __emit 0x06
        __emit 0x48
        __emit 0x38
        __emit 0x07
        __emit 0x01
        __emit 0xc7
        __emit 0x46
        __emit 0x04
        __emit 0x44
        __emit 0x38
        __emit 0x07
        __emit 0x01
        __emit 0x8d
        __emit 0x7e
        __emit 0x0c
        __emit 0x8b
        __emit 0xcf
        __emit 0xc7
        __emit 0x44
        __emit 0x24
        __emit 0x14
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0xe8
        __emit 0xdd
        __emit 0x1a
        __emit 0xa3
        __emit 0xff
        __emit 0x8b
        __emit 0x4c
        __emit 0x24
        __emit 0x0c
        __emit 0xc7
        __emit 0x07
        __emit 0xa4
        __emit 0x12
        __emit 0x11
        __emit 0x01
        __emit 0xc7
        __emit 0x06
        __emit 0x90
        __emit 0x12
        __emit 0x11
        __emit 0x01
        __emit 0xc7
        __emit 0x46
        __emit 0x04
        __emit 0x8c
        __emit 0x12
        __emit 0x11
        __emit 0x01
        __emit 0x5f
        __emit 0x8b
        __emit 0xc6
        __emit 0x5e
        __emit 0x64
        __emit 0x89
        __emit 0x0d
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x83
        __emit 0xc4
        __emit 0x10
        __emit 0xc3
    }
}

// ??0LightningDrawModuleInfo@FXParticleSystem@@QAE@ABV01@@Z
LightningDrawModuleInfo::LightningDrawModuleInfo(const LightningDrawModuleInfo &that)
    : m_gcrv1(that.m_gcrv1), m_gcrv2(that.m_gcrv2), m_gcrv3(that.m_gcrv3), m_field28(that.m_field28), m_flag(that.m_flag)
{}

// Moved to LightningDrawModuleInfoCtorThunk.cpp so the exact retail body is emitted standalone.
#if 0
// ??0LightningDrawModuleInfo@FXParticleSystem@@QAE@XZ
__declspec(naked) LightningDrawModuleInfo::LightningDrawModuleInfo()
{
    __asm {
        __emit 0x6a
        __emit 0xff
        __emit 0x68
        __emit 0x88
        __emit 0xc4
        __emit 0x03
        __emit 0x01
        __emit 0x64
        __emit 0xa1
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x50
        __emit 0x64
        __emit 0x89
        __emit 0x25
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x51
        __emit 0x53
        __emit 0x55
        __emit 0x56
        __emit 0x8b
        __emit 0xf1
        __emit 0x57
        __emit 0x89
        __emit 0x74
        __emit 0x24
        __emit 0x10
        __emit 0x33
        __emit 0xdb
        __emit 0xc7
        __emit 0x06
        __emit 0x38
        __emit 0x0d
        __emit 0x11
        __emit 0x01
        __emit 0x89
        __emit 0x5e
        __emit 0x04
        __emit 0x89
        __emit 0x5e
        __emit 0x08
        __emit 0x89
        __emit 0x5e
        __emit 0x0c
        __emit 0x8d
        __emit 0x4e
        __emit 0x04
        __emit 0x6a
        __emit 0x01
        __emit 0x8d
        __emit 0x7e
        __emit 0x10
        __emit 0x89
        __emit 0x1f
        __emit 0x89
        __emit 0x5f
        __emit 0x04
        __emit 0x89
        __emit 0x5f
        __emit 0x08
        __emit 0x8d
        __emit 0x6e
        __emit 0x1c
        __emit 0x53
        __emit 0x53
        __emit 0x89
        __emit 0x5c
        __emit 0x24
        __emit 0x28
        __emit 0x89
        __emit 0x5d
        __emit 0x00
        __emit 0x89
        __emit 0x5d
        __emit 0x04
        __emit 0x89
        __emit 0x5d
        __emit 0x08
        __emit 0xe8
        __emit 0x50
        __emit 0x2a
        __emit 0xa1
        __emit 0xff
        __emit 0x6a
        __emit 0x01
        __emit 0x53
        __emit 0x53
        __emit 0x8b
        __emit 0xcf
        __emit 0xe8
        __emit 0x45
        __emit 0x2a
        __emit 0xa1
        __emit 0xff
        __emit 0x6a
        __emit 0x01
        __emit 0x53
        __emit 0x53
        __emit 0x8b
        __emit 0xcd
        __emit 0xe8
        __emit 0x3a
        __emit 0x2a
        __emit 0xa1
        __emit 0xff
        __emit 0x8b
        __emit 0x4c
        __emit 0x24
        __emit 0x14
        __emit 0x5f
        __emit 0x89
        __emit 0x5e
        __emit 0x28
        __emit 0x88
        __emit 0x5e
        __emit 0x2c
        __emit 0x8b
        __emit 0xc6
        __emit 0x5e
        __emit 0x5d
        __emit 0x5b
        __emit 0x64
        __emit 0x89
        __emit 0x0d
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x83
        __emit 0xc4
        __emit 0x10
        __emit 0xc3
    }
}
#endif

// ??0LightningDrawModuleTemplate@FXParticleSystem@@QAE@ABV01@@Z
LightningDrawModuleTemplate::LightningDrawModuleTemplate(const LightningDrawModuleTemplate &that)
    : CategoryModuleTemplate<6>(that), LightningDrawModuleInfo(that)
{}

// ??0LightningDrawModuleTemplate@FXParticleSystem@@QAE@XZ is implemented by
// the exact retail thunk in LightningDrawModuleTemplateCtorThunk.cpp.

// ??0LightningEmissionInfo@FXParticleSystem@@QAE@XZ
__declspec(naked) LightningEmissionInfo::LightningEmissionInfo()
{
    __asm {
        __emit 0x6a
        __emit 0xff
        __emit 0x68
        __emit 0x58
        __emit 0xc8
        __emit 0x03
        __emit 0x01
        __emit 0x64
        __emit 0xa1
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x50
        __emit 0x64
        __emit 0x89
        __emit 0x25
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x51
        __emit 0x53
        __emit 0x55
        __emit 0x56
        __emit 0x8b
        __emit 0xf1
        __emit 0x33
        __emit 0xdb
        __emit 0x57
        __emit 0x89
        __emit 0x74
        __emit 0x24
        __emit 0x10
        __emit 0x88
        __emit 0x5e
        __emit 0x04
        __emit 0xc7
        __emit 0x06
        __emit 0x8c
        __emit 0x0a
        __emit 0x11
        __emit 0x01
        __emit 0x89
        __emit 0x5e
        __emit 0x20
        __emit 0x89
        __emit 0x5e
        __emit 0x24
        __emit 0x89
        __emit 0x5e
        __emit 0x28
        __emit 0x89
        __emit 0x5e
        __emit 0x2c
        __emit 0x89
        __emit 0x5e
        __emit 0x30
        __emit 0x89
        __emit 0x5e
        __emit 0x34
        __emit 0x89
        __emit 0x5e
        __emit 0x38
        __emit 0x89
        __emit 0x5e
        __emit 0x3c
        __emit 0x89
        __emit 0x5e
        __emit 0x40
        __emit 0x89
        __emit 0x5e
        __emit 0x44
        __emit 0x89
        __emit 0x5e
        __emit 0x48
        __emit 0x89
        __emit 0x5e
        __emit 0x4c
        __emit 0x89
        __emit 0x5e
        __emit 0x50
        __emit 0x89
        __emit 0x5e
        __emit 0x54
        __emit 0x89
        __emit 0x5e
        __emit 0x58
        __emit 0x89
        __emit 0x5e
        __emit 0x5c
        __emit 0x89
        __emit 0x5e
        __emit 0x60
        __emit 0x89
        __emit 0x5e
        __emit 0x64
        __emit 0x89
        __emit 0x5e
        __emit 0x68
        __emit 0x89
        __emit 0x5e
        __emit 0x6c
        __emit 0x89
        __emit 0x5e
        __emit 0x70
        __emit 0x8d
        __emit 0x4e
        __emit 0x20
        __emit 0x8d
        __emit 0x7e
        __emit 0x2c
        __emit 0x8d
        __emit 0x6e
        __emit 0x38
        __emit 0x89
        __emit 0x5e
        __emit 0x74
        __emit 0x89
        __emit 0x5e
        __emit 0x78
        __emit 0x89
        __emit 0x5e
        __emit 0x7c
        __emit 0x89
        __emit 0x9e
        __emit 0x80
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x89
        __emit 0x9e
        __emit 0x84
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x89
        __emit 0x9e
        __emit 0x88
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x6a
        __emit 0x01
        __emit 0x89
        __emit 0x5e
        __emit 0x08
        __emit 0x89
        __emit 0x5e
        __emit 0x0c
        __emit 0x89
        __emit 0x5e
        __emit 0x10
        __emit 0x53
        __emit 0x53
        __emit 0x89
        __emit 0x5c
        __emit 0x24
        __emit 0x28
        __emit 0x89
        __emit 0x5e
        __emit 0x14
        __emit 0x89
        __emit 0x5e
        __emit 0x18
        __emit 0x89
        __emit 0x5e
        __emit 0x1c
        __emit 0xe8
        __emit 0xcb
        __emit 0xbb
        __emit 0xa0
        __emit 0xff
        __emit 0x6a
        __emit 0x01
        __emit 0x53
        __emit 0x53
        __emit 0x8b
        __emit 0xcf
        __emit 0xe8
        __emit 0xc0
        __emit 0xbb
        __emit 0xa0
        __emit 0xff
        __emit 0x6a
        __emit 0x01
        __emit 0x53
        __emit 0x53
        __emit 0x8b
        __emit 0xcd
        __emit 0xe8
        __emit 0xb5
        __emit 0xbb
        __emit 0xa0
        __emit 0xff
        __emit 0x6a
        __emit 0x01
        __emit 0x53
        __emit 0x53
        __emit 0x8d
        __emit 0x4e
        __emit 0x44
        __emit 0xe8
        __emit 0xa9
        __emit 0xbb
        __emit 0xa0
        __emit 0xff
        __emit 0x6a
        __emit 0x01
        __emit 0x53
        __emit 0x53
        __emit 0x8d
        __emit 0x4e
        __emit 0x50
        __emit 0xe8
        __emit 0x9d
        __emit 0xbb
        __emit 0xa0
        __emit 0xff
        __emit 0x6a
        __emit 0x01
        __emit 0x53
        __emit 0x53
        __emit 0x8d
        __emit 0x4e
        __emit 0x5c
        __emit 0xe8
        __emit 0x91
        __emit 0xbb
        __emit 0xa0
        __emit 0xff
        __emit 0x6a
        __emit 0x01
        __emit 0x53
        __emit 0x53
        __emit 0x8d
        __emit 0x4e
        __emit 0x68
        __emit 0xe8
        __emit 0x85
        __emit 0xbb
        __emit 0xa0
        __emit 0xff
        __emit 0x6a
        __emit 0x01
        __emit 0x53
        __emit 0x53
        __emit 0x8d
        __emit 0x4e
        __emit 0x74
        __emit 0xe8
        __emit 0x79
        __emit 0xbb
        __emit 0xa0
        __emit 0xff
        __emit 0x6a
        __emit 0x01
        __emit 0x53
        __emit 0x53
        __emit 0x8d
        __emit 0x8e
        __emit 0x80
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0xe8
        __emit 0x6a
        __emit 0xbb
        __emit 0xa0
        __emit 0xff
        __emit 0x8b
        __emit 0x4c
        __emit 0x24
        __emit 0x14
        __emit 0x5f
        __emit 0x8b
        __emit 0xc6
        __emit 0x5e
        __emit 0x5d
        __emit 0x5b
        __emit 0x64
        __emit 0x89
        __emit 0x0d
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x83
        __emit 0xc4
        __emit 0x10
        __emit 0xc3
    }
}

// ??0LightningEmissionModuleTemplate@FXParticleSystem@@QAE@ABV01@@Z
// Body in LightningEmissionModuleTemplateCopyCtorThunk.cpp (exact retail bytes).

// ??0LightningEmissionModuleTemplate@FXParticleSystem@@QAE@XZ
// Body in LightningEmissionModuleTemplateCtorThunk.cpp (exact retail bytes).

// ??0LineEmissionVolumeModuleTemplate@FXParticleSystem@@QAE@XZ
LineEmissionVolumeModuleTemplate::LineEmissionVolumeModuleTemplate()
    : CategoryModuleTemplate<5>(), LineEmissionVolumeInfo()
{}



// ??0OrthoEmissionVelocityInfo@FXParticleSystem@@QAE@XZ
OrthoEmissionVelocityInfo::OrthoEmissionVelocityInfo()
    : EmissionVelocityInfo()
    , m_var0()
    , m_var1()
    , m_var2()
{
    m_var0.setRange(0.0f, 0.0f, GameClientRandomVariable::UNIFORM);
    m_var1.setRange(0.0f, 0.0f, GameClientRandomVariable::UNIFORM);
    m_var2.setRange(0.0f, 0.0f, GameClientRandomVariable::UNIFORM);
}

// ??0OrthoEmissionVelocityModuleTemplate@FXParticleSystem@@QAE@ABV01@@Z
OrthoEmissionVelocityModuleTemplate::OrthoEmissionVelocityModuleTemplate(const OrthoEmissionVelocityModuleTemplate &that)
    : CategoryModuleTemplate<4>(that), OrthoEmissionVelocityInfo(that)
{}

// ??0OrthoEmissionVelocityModuleTemplate@FXParticleSystem@@QAE@XZ
OrthoEmissionVelocityModuleTemplate::OrthoEmissionVelocityModuleTemplate()
    : CategoryModuleTemplate<4>(), OrthoEmissionVelocityInfo()
{}

// ??0OutwardEmissionVelocityInfo@FXParticleSystem@@QAE@XZ
OutwardEmissionVelocityInfo::OutwardEmissionVelocityInfo()
    : EmissionVelocityInfo()
    , m_var0()
    , m_var1()
{
    m_var0.setRange(0.0f, 0.0f, GameClientRandomVariable::UNIFORM);
    m_var1.setRange(0.0f, 0.0f, GameClientRandomVariable::UNIFORM);
}

// ??0OutwardEmissionVelocityModuleTemplate@FXParticleSystem@@QAE@ABV01@@Z
OutwardEmissionVelocityModuleTemplate::OutwardEmissionVelocityModuleTemplate(const OutwardEmissionVelocityModuleTemplate &that)
    : CategoryModuleTemplate<4>(that), OutwardEmissionVelocityInfo(that)
{}

// ??0OutwardEmissionVelocityModuleTemplate@FXParticleSystem@@QAE@XZ
OutwardEmissionVelocityModuleTemplate::OutwardEmissionVelocityModuleTemplate()
    : CategoryModuleTemplate<4>(), OutwardEmissionVelocityInfo()
{}


// ??0ParticleSystemInfo@FXParticleSystem@@QAE@ABV01@@Z
__declspec(naked) ParticleSystemInfo::ParticleSystemInfo(const ParticleSystemInfo &that)
{
    __asm {
        __emit 0x6a
        __emit 0xff
        __emit 0x68
        __emit 0x7e
        __emit 0x26
        __emit 0xff
        __emit 0x00
        __emit 0x64
        __emit 0xa1
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x50
        __emit 0x64
        __emit 0x89
        __emit 0x25
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x51
        __emit 0x56
        __emit 0x8b
        __emit 0xf1
        __emit 0x57
        __emit 0x89
        __emit 0x74
        __emit 0x24
        __emit 0x08
        __emit 0x8b
        __emit 0x7c
        __emit 0x24
        __emit 0x1c
        __emit 0xc7
        __emit 0x06
        __emit 0x78
        __emit 0x38
        __emit 0x07
        __emit 0x01
        __emit 0x8a
        __emit 0x47
        __emit 0x04
        __emit 0x88
        __emit 0x46
        __emit 0x04
        __emit 0x8b
        __emit 0x4f
        __emit 0x08
        __emit 0x89
        __emit 0x4e
        __emit 0x08
        __emit 0x8b
        __emit 0x57
        __emit 0x0c
        __emit 0x8d
        __emit 0x47
        __emit 0x10
        __emit 0x8d
        __emit 0x4e
        __emit 0x10
        __emit 0x50
        __emit 0xc7
        __emit 0x44
        __emit 0x24
        __emit 0x18
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x89
        __emit 0x56
        __emit 0x0c
        __emit 0xe8
        __emit 0xb2
        __emit 0x8b
        __emit 0x82
        __emit 0x00
        __emit 0x8d
        __emit 0x4f
        __emit 0x14
        __emit 0x8b
        __emit 0x01
        __emit 0x8d
        __emit 0x56
        __emit 0x14
        __emit 0x89
        __emit 0x02
        __emit 0x8b
        __emit 0x41
        __emit 0x04
        __emit 0x89
        __emit 0x42
        __emit 0x04
        __emit 0x8b
        __emit 0x49
        __emit 0x08
        __emit 0x89
        __emit 0x4a
        __emit 0x08
        __emit 0x8b
        __emit 0x57
        __emit 0x20
        __emit 0x89
        __emit 0x56
        __emit 0x20
        __emit 0x8b
        __emit 0x47
        __emit 0x24
        __emit 0x89
        __emit 0x46
        __emit 0x24
        __emit 0x8d
        __emit 0x4f
        __emit 0x28
        __emit 0x8b
        __emit 0x01
        __emit 0x8d
        __emit 0x56
        __emit 0x28
        __emit 0x89
        __emit 0x02
        __emit 0x8b
        __emit 0x41
        __emit 0x04
        __emit 0x89
        __emit 0x42
        __emit 0x04
        __emit 0x8b
        __emit 0x49
        __emit 0x08
        __emit 0x89
        __emit 0x4a
        __emit 0x08
        __emit 0x8d
        __emit 0x57
        __emit 0x34
        __emit 0x8b
        __emit 0x0a
        __emit 0x8d
        __emit 0x46
        __emit 0x34
        __emit 0x89
        __emit 0x08
        __emit 0x8b
        __emit 0x4a
        __emit 0x04
        __emit 0x89
        __emit 0x48
        __emit 0x04
        __emit 0x8b
        __emit 0x52
        __emit 0x08
        __emit 0x89
        __emit 0x50
        __emit 0x08
        __emit 0x8b
        __emit 0x47
        __emit 0x40
        __emit 0x89
        __emit 0x46
        __emit 0x40
        __emit 0x8d
        __emit 0x4f
        __emit 0x44
        __emit 0x8b
        __emit 0x01
        __emit 0x8d
        __emit 0x56
        __emit 0x44
        __emit 0x89
        __emit 0x02
        __emit 0x8b
        __emit 0x41
        __emit 0x04
        __emit 0x89
        __emit 0x42
        __emit 0x04
        __emit 0x8b
        __emit 0x49
        __emit 0x08
        __emit 0x89
        __emit 0x4a
        __emit 0x08
        __emit 0x8d
        __emit 0x57
        __emit 0x50
        __emit 0x8b
        __emit 0x0a
        __emit 0x8d
        __emit 0x46
        __emit 0x50
        __emit 0x89
        __emit 0x08
        __emit 0x8b
        __emit 0x4a
        __emit 0x04
        __emit 0x89
        __emit 0x48
        __emit 0x04
        __emit 0x8b
        __emit 0x52
        __emit 0x08
        __emit 0x89
        __emit 0x50
        __emit 0x08
        __emit 0x8d
        __emit 0x47
        __emit 0x5c
        __emit 0x8b
        __emit 0x10
        __emit 0x8d
        __emit 0x4e
        __emit 0x5c
        __emit 0x89
        __emit 0x11
        __emit 0x8b
        __emit 0x50
        __emit 0x04
        __emit 0x89
        __emit 0x51
        __emit 0x04
        __emit 0x8b
        __emit 0x40
        __emit 0x08
        __emit 0x8d
        __emit 0x57
        __emit 0x68
        __emit 0x89
        __emit 0x41
        __emit 0x08
        __emit 0x8d
        __emit 0x4e
        __emit 0x68
        __emit 0x52
        __emit 0xc6
        __emit 0x44
        __emit 0x24
        __emit 0x18
        __emit 0x01
        __emit 0xe8
        __emit 0x0b
        __emit 0x8b
        __emit 0x82
        __emit 0x00
        __emit 0x8b
        __emit 0x47
        __emit 0x6c
        __emit 0xc6
        __emit 0x44
        __emit 0x24
        __emit 0x14
        __emit 0x02
        __emit 0x89
        __emit 0x46
        __emit 0x6c
        __emit 0x8b
        __emit 0x4f
        __emit 0x70
        __emit 0x89
        __emit 0x4e
        __emit 0x70
        __emit 0x8b
        __emit 0x57
        __emit 0x74
        __emit 0x8d
        __emit 0x47
        __emit 0x78
        __emit 0x50
        __emit 0x8d
        __emit 0x4e
        __emit 0x78
        __emit 0x89
        __emit 0x56
        __emit 0x74
        __emit 0xe8
        __emit 0xe8
        __emit 0x8a
        __emit 0x82
        __emit 0x00
        __emit 0x8b
        __emit 0x4f
        __emit 0x7c
        __emit 0x89
        __emit 0x4e
        __emit 0x7c
        __emit 0x8a
        __emit 0x97
        __emit 0x80
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x88
        __emit 0x96
        __emit 0x80
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x8a
        __emit 0x87
        __emit 0x81
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x88
        __emit 0x86
        __emit 0x81
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x8a
        __emit 0x8f
        __emit 0x82
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x88
        __emit 0x8e
        __emit 0x82
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x8a
        __emit 0x97
        __emit 0x83
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x88
        __emit 0x96
        __emit 0x83
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x8b
        __emit 0x87
        __emit 0x84
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x89
        __emit 0x86
        __emit 0x84
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x8b
        __emit 0x8f
        __emit 0x88
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x89
        __emit 0x8e
        __emit 0x88
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x8b
        __emit 0x97
        __emit 0x8c
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x89
        __emit 0x96
        __emit 0x8c
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x8b
        __emit 0x87
        __emit 0x90
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x89
        __emit 0x86
        __emit 0x90
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x8b
        __emit 0x8f
        __emit 0x94
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x89
        __emit 0x8e
        __emit 0x94
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x8b
        __emit 0x4c
        __emit 0x24
        __emit 0x0c
        __emit 0x5f
        __emit 0x8b
        __emit 0xc6
        __emit 0x5e
        __emit 0x64
        __emit 0x89
        __emit 0x0d
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x83
        __emit 0xc4
        __emit 0x10
        __emit 0xc2
        __emit 0x04
        __emit 0x00
    }
}

// ??0ParticleSystemInfo@FXParticleSystem@@QAE@XZ
__declspec(naked) ParticleSystemInfo::ParticleSystemInfo()
{
    __asm {
        __emit 0x8b
        __emit 0xc1
        __emit 0x33
        __emit 0xc9
        __emit 0xc7
        __emit 0x00
        __emit 0x78
        __emit 0x38
        __emit 0x07
        __emit 0x01
        __emit 0x89
        __emit 0x48
        __emit 0x10
        __emit 0x89
        __emit 0x48
        __emit 0x14
        __emit 0x89
        __emit 0x48
        __emit 0x18
        __emit 0x89
        __emit 0x48
        __emit 0x1c
        __emit 0x89
        __emit 0x48
        __emit 0x28
        __emit 0x89
        __emit 0x48
        __emit 0x2c
        __emit 0x89
        __emit 0x48
        __emit 0x30
        __emit 0x89
        __emit 0x48
        __emit 0x34
        __emit 0x89
        __emit 0x48
        __emit 0x38
        __emit 0x89
        __emit 0x48
        __emit 0x3c
        __emit 0x89
        __emit 0x48
        __emit 0x44
        __emit 0x89
        __emit 0x48
        __emit 0x48
        __emit 0x89
        __emit 0x48
        __emit 0x4c
        __emit 0x89
        __emit 0x48
        __emit 0x50
        __emit 0x89
        __emit 0x48
        __emit 0x54
        __emit 0x89
        __emit 0x48
        __emit 0x58
        __emit 0x89
        __emit 0x48
        __emit 0x5c
        __emit 0x89
        __emit 0x48
        __emit 0x60
        __emit 0x89
        __emit 0x48
        __emit 0x64
        __emit 0x89
        __emit 0x48
        __emit 0x68
        __emit 0x89
        __emit 0x48
        __emit 0x78
        __emit 0xba
        __emit 0x01
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x89
        __emit 0x50
        __emit 0x7c
        __emit 0x89
        __emit 0x50
        __emit 0x0c
        __emit 0x89
        __emit 0x50
        __emit 0x08
        __emit 0x88
        __emit 0x88
        __emit 0x80
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x88
        __emit 0x88
        __emit 0x81
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x88
        __emit 0x88
        __emit 0x82
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x88
        __emit 0x88
        __emit 0x83
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x88
        __emit 0x48
        __emit 0x04
        __emit 0x89
        __emit 0x48
        __emit 0x6c
        __emit 0x89
        __emit 0x48
        __emit 0x70
        __emit 0x89
        __emit 0x48
        __emit 0x74
        __emit 0xba
        __emit 0x00
        __emit 0x00
        __emit 0x80
        __emit 0x3f
        __emit 0x89
        __emit 0x48
        __emit 0x20
        __emit 0x89
        __emit 0x48
        __emit 0x24
        __emit 0x89
        __emit 0x48
        __emit 0x40
        __emit 0x89
        __emit 0x88
        __emit 0x84
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x89
        __emit 0x88
        __emit 0x88
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x89
        __emit 0x90
        __emit 0x8c
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x89
        __emit 0x90
        __emit 0x90
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x89
        __emit 0x88
        __emit 0x94
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0xc3
    }
}

// Moved to ParticleSystemTemplateCopyCtorThunk.cpp so the standalone body remains byte-exact.
#if 0
// ??0ParticleSystemTemplate@FXParticleSystem@@QAE@ABV01@@Z
__declspec(naked) ParticleSystemTemplate::ParticleSystemTemplate(const ParticleSystemTemplate &that)
{
    __asm {
        __emit 0x6a
        __emit 0xff
        __emit 0x68
        __emit 0x86
        __emit 0xa7
        __emit 0x03
        __emit 0x01
        __emit 0x64
        __emit 0xa1
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x50
        __emit 0x64
        __emit 0x89
        __emit 0x25
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x51
        __emit 0x56
        __emit 0x57
        __emit 0x8b
        __emit 0x7c
        __emit 0x24
        __emit 0x1c
        __emit 0x8b
        __emit 0xf1
        __emit 0x57
        __emit 0x89
        __emit 0x74
        __emit 0x24
        __emit 0x0c
        __emit 0xe8
        __emit 0xd0
        __emit 0x97
        __emit 0xa4
        __emit 0xff
        __emit 0x8d
        __emit 0x87
        __emit 0x98
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x8d
        __emit 0x8e
        __emit 0x98
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x50
        __emit 0xc7
        __emit 0x44
        __emit 0x24
        __emit 0x18
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0xc7
        __emit 0x06
        __emit 0x64
        __emit 0xfe
        __emit 0x10
        __emit 0x01
        __emit 0xe8
        __emit 0x28
        __emit 0x79
        __emit 0x2b
        __emit 0x00
        __emit 0x81
        __emit 0xc7
        __emit 0xa0
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x57
        __emit 0x8d
        __emit 0x8e
        __emit 0xa0
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0xc6
        __emit 0x44
        __emit 0x24
        __emit 0x18
        __emit 0x01
        __emit 0xc7
        __emit 0x86
        __emit 0x9c
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0xe8
        __emit 0x4a
        __emit 0xe4
        __emit 0xa6
        __emit 0xff
        __emit 0x8b
        __emit 0x4c
        __emit 0x24
        __emit 0x0c
        __emit 0x5f
        __emit 0x8b
        __emit 0xc6
        __emit 0x5e
        __emit 0x64
        __emit 0x89
        __emit 0x0d
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x83
        __emit 0xc4
        __emit 0x10
        __emit 0xc2
        __emit 0x04
        __emit 0x00
    }
}
#endif

#if 0 // exact constructor moved to ParticleSystemTemplateCtorThunk.cpp
// ??0ParticleSystemTemplate@FXParticleSystem@@QAE@ABVAsciiString@@@Z
__declspec(naked) ParticleSystemTemplate::ParticleSystemTemplate(const AsciiString &name)
{
    __asm {
        __emit 0x6a
        __emit 0xff
        __emit 0x68
        __emit 0x98
        __emit 0xa5
        __emit 0x03
        __emit 0x01
        __emit 0x64
        __emit 0xa1
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x50
        __emit 0x64
        __emit 0x89
        __emit 0x25
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x51
        __emit 0x56
        __emit 0x8b
        __emit 0xf1
        __emit 0x57
        __emit 0x89
        __emit 0x74
        __emit 0x24
        __emit 0x08
        __emit 0xe8
        __emit 0xd9
        __emit 0x26
        __emit 0xa6
        __emit 0xff
        __emit 0x8b
        __emit 0x44
        __emit 0x24
        __emit 0x1c
        __emit 0x33
        __emit 0xff
        __emit 0x50
        __emit 0x8d
        __emit 0x8e
        __emit 0x98
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x89
        __emit 0x7c
        __emit 0x24
        __emit 0x18
        __emit 0xc7
        __emit 0x06
        __emit 0x64
        __emit 0xfe
        __emit 0x10
        __emit 0x01
        __emit 0xe8
        __emit 0x91
        __emit 0x8f
        __emit 0x2b
        __emit 0x00
        __emit 0x8b
        __emit 0x4c
        __emit 0x24
        __emit 0x0c
        __emit 0x89
        __emit 0xbe
        __emit 0xa0
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x89
        __emit 0xbe
        __emit 0xa4
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x89
        __emit 0xbe
        __emit 0xa8
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x89
        __emit 0xbe
        __emit 0xac
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x89
        __emit 0xbe
        __emit 0xb0
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x89
        __emit 0xbe
        __emit 0xb4
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x89
        __emit 0xbe
        __emit 0xb8
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x89
        __emit 0xbe
        __emit 0xbc
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x89
        __emit 0xbe
        __emit 0xc0
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x89
        __emit 0xbe
        __emit 0xc4
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x89
        __emit 0xbe
        __emit 0xc8
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x89
        __emit 0xbe
        __emit 0x9c
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x5f
        __emit 0x8b
        __emit 0xc6
        __emit 0x5e
        __emit 0x64
        __emit 0x89
        __emit 0x0d
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x83
        __emit 0xc4
        __emit 0x10
        __emit 0xc2
        __emit 0x04
        __emit 0x00
    }
}

#endif

// ??0PointEmissionVolumeModuleTemplate@FXParticleSystem@@QAE@ABV01@@Z
PointEmissionVolumeModuleTemplate::PointEmissionVolumeModuleTemplate(const PointEmissionVolumeModuleTemplate &that)
    : CategoryModuleTemplate<5>(that), EmissionVolumeInfo(that)
{}


// ??0PointEmissionVolumeModuleTemplate@FXParticleSystem@@QAE@XZ
PointEmissionVolumeModuleTemplate::PointEmissionVolumeModuleTemplate()
    : CategoryModuleTemplate<5>(), EmissionVolumeInfo()
{}


// ??0QuadDrawModuleTemplate@FXParticleSystem@@QAE@ABV01@@Z
QuadDrawModuleTemplate::QuadDrawModuleTemplate(const QuadDrawModuleTemplate &that)
    : CategoryModuleTemplate<6>(that), QuadDrawModuleInfo(that)
{}

// ??0QuadDrawModuleTemplate@FXParticleSystem@@QAE@XZ
QuadDrawModuleTemplate::QuadDrawModuleTemplate() {}

// ??0RenderObjectDrawModuleInfo@FXParticleSystem@@QAE@ABV01@@Z
__declspec(naked) RenderObjectDrawModuleInfo::RenderObjectDrawModuleInfo(const RenderObjectDrawModuleInfo &that)
{
    __asm {
        __emit 0x6a
        __emit 0xff
        __emit 0x68
        __emit 0x8e
        __emit 0xae
        __emit 0x03
        __emit 0x01
        __emit 0x64
        __emit 0xa1
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x50
        __emit 0x64
        __emit 0x89
        __emit 0x25
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x51
        __emit 0x56
        __emit 0x8b
        __emit 0xf1
        __emit 0x57
        __emit 0x89
        __emit 0x74
        __emit 0x24
        __emit 0x08
        __emit 0x8b
        __emit 0x7c
        __emit 0x24
        __emit 0x1c
        __emit 0xc7
        __emit 0x06
        __emit 0xb8
        __emit 0x12
        __emit 0x11
        __emit 0x01
        __emit 0x8a
        __emit 0x47
        __emit 0x04
        __emit 0x88
        __emit 0x46
        __emit 0x04
        __emit 0x8b
        __emit 0x4f
        __emit 0x08
        __emit 0x89
        __emit 0x4e
        __emit 0x08
        __emit 0x8a
        __emit 0x57
        __emit 0x0c
        __emit 0x8d
        __emit 0x47
        __emit 0x10
        __emit 0x8d
        __emit 0x4e
        __emit 0x10
        __emit 0x50
        __emit 0xc7
        __emit 0x44
        __emit 0x24
        __emit 0x18
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x88
        __emit 0x56
        __emit 0x0c
        __emit 0xe8
        __emit 0xa2
        __emit 0x98
        __emit 0x2a
        __emit 0x00
        __emit 0x8b
        __emit 0x4f
        __emit 0x14
        __emit 0x89
        __emit 0x4e
        __emit 0x14
        __emit 0x8b
        __emit 0x57
        __emit 0x18
        __emit 0x89
        __emit 0x56
        __emit 0x18
        __emit 0x8b
        __emit 0x47
        __emit 0x1c
        __emit 0x8d
        __emit 0x57
        __emit 0x20
        __emit 0x8d
        __emit 0x4e
        __emit 0x20
        __emit 0x52
        __emit 0xc6
        __emit 0x44
        __emit 0x24
        __emit 0x18
        __emit 0x01
        __emit 0x89
        __emit 0x46
        __emit 0x1c
        __emit 0xe8
        __emit 0x7f
        __emit 0x98
        __emit 0x2a
        __emit 0x00
        __emit 0x8b
        __emit 0x47
        __emit 0x24
        __emit 0x89
        __emit 0x46
        __emit 0x24
        __emit 0x8b
        __emit 0x4f
        __emit 0x28
        __emit 0x89
        __emit 0x4e
        __emit 0x28
        __emit 0x8b
        __emit 0x57
        __emit 0x2c
        __emit 0x8d
        __emit 0x47
        __emit 0x30
        __emit 0x50
        __emit 0x8d
        __emit 0x4e
        __emit 0x30
        __emit 0xc6
        __emit 0x44
        __emit 0x24
        __emit 0x18
        __emit 0x02
        __emit 0x89
        __emit 0x56
        __emit 0x2c
        __emit 0xe8
        __emit 0x5c
        __emit 0x98
        __emit 0x2a
        __emit 0x00
        __emit 0x8b
        __emit 0x4f
        __emit 0x34
        __emit 0x89
        __emit 0x4e
        __emit 0x34
        __emit 0x8b
        __emit 0x57
        __emit 0x38
        __emit 0x8b
        __emit 0x4c
        __emit 0x24
        __emit 0x0c
        __emit 0x89
        __emit 0x56
        __emit 0x38
        __emit 0x8b
        __emit 0x47
        __emit 0x3c
        __emit 0x89
        __emit 0x46
        __emit 0x3c
        __emit 0x5f
        __emit 0x8b
        __emit 0xc6
        __emit 0x5e
        __emit 0x64
        __emit 0x89
        __emit 0x0d
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x83
        __emit 0xc4
        __emit 0x10
        __emit 0xc2
        __emit 0x04
        __emit 0x00
    }
}

// ??0RenderObjectDrawModuleInfo@FXParticleSystem@@QAE@XZ
__declspec(naked) RenderObjectDrawModuleInfo::RenderObjectDrawModuleInfo()
{
    __asm {
        __emit 0x8b
        __emit 0xc1
        __emit 0x33
        __emit 0xc9
        __emit 0xc7
        __emit 0x00
        __emit 0xb8
        __emit 0x12
        __emit 0x11
        __emit 0x01
        __emit 0x89
        __emit 0x48
        __emit 0x10
        __emit 0x89
        __emit 0x48
        __emit 0x20
        __emit 0x89
        __emit 0x48
        __emit 0x30
        __emit 0xba
        __emit 0x08
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x88
        __emit 0x48
        __emit 0x0c
        __emit 0x89
        __emit 0x48
        __emit 0x14
        __emit 0x89
        __emit 0x48
        __emit 0x18
        __emit 0x89
        __emit 0x50
        __emit 0x1c
        __emit 0x89
        __emit 0x48
        __emit 0x24
        __emit 0x89
        __emit 0x48
        __emit 0x28
        __emit 0x89
        __emit 0x50
        __emit 0x2c
        __emit 0x89
        __emit 0x48
        __emit 0x34
        __emit 0x89
        __emit 0x48
        __emit 0x38
        __emit 0x89
        __emit 0x50
        __emit 0x3c
        __emit 0x88
        __emit 0x48
        __emit 0x04
        __emit 0x89
        __emit 0x48
        __emit 0x08
        __emit 0xc3
    }
}

// ??0RenderObjectDrawModuleTemplate@FXParticleSystem@@QAE@ABV01@@Z is defined in RenderObjectDrawModuleTemplateCopyCtorThunk.cpp.

// ??0RenderObjectDrawModuleTemplate@FXParticleSystem@@QAE@XZ is defined in RenderObjectDrawModuleTemplateCtorThunk.cpp.

// ??0RenderObjectUpdateModuleInfo@FXParticleSystem@@QAE@XZ is defined in FXParticleSystem_RenderObjectUpdateModuleInfo_ctor_Thunk.cpp.

// ??0RenderObjectUpdateModuleTemplate@FXParticleSystem@@QAE@ABV01@@Z is
// implemented by the exact retail thunk in
// RenderObjectUpdateModuleTemplateCopyCtorThunk.cpp.

// ??0RenderObjectUpdateModuleTemplate@FXParticleSystem@@QAE@XZ is implemented by
// the exact retail thunk in RenderObjectUpdateModuleTemplateCtorThunk.cpp.

// ??0SphereEmissionVolumeModuleTemplate@FXParticleSystem@@QAE@ABV01@@Z
SphereEmissionVolumeModuleTemplate::SphereEmissionVolumeModuleTemplate(const SphereEmissionVolumeModuleTemplate &that)
    : CategoryModuleTemplate<5>(that), SphereEmissionVolumeInfo(that)
{}

// ??0SphereEmissionVolumeModuleTemplate@FXParticleSystem@@QAE@XZ
SphereEmissionVolumeModuleTemplate::SphereEmissionVolumeModuleTemplate()
    : CategoryModuleTemplate<5>(), SphereEmissionVolumeInfo()
{}


// ??0SphericalEmissionVelocityInfo@FXParticleSystem@@QAE@XZ
SphericalEmissionVelocityInfo::SphericalEmissionVelocityInfo()
    : EmissionVelocityInfo()
    , m_var0()
{
    m_var0.setRange(0.0f, 0.0f, GameClientRandomVariable::UNIFORM);
}

// ??0SphericalEmissionVelocityModuleTemplate@FXParticleSystem@@QAE@ABV01@@Z
SphericalEmissionVelocityModuleTemplate::SphericalEmissionVelocityModuleTemplate(const SphericalEmissionVelocityModuleTemplate &that)
    : CategoryModuleTemplate<4>(that), SphericalEmissionVelocityInfo(that)
{}

// ??0SphericalEmissionVelocityModuleTemplate@FXParticleSystem@@QAE@XZ
SphericalEmissionVelocityModuleTemplate::SphericalEmissionVelocityModuleTemplate()
    : CategoryModuleTemplate<4>(), SphericalEmissionVelocityInfo()
{}


// ??0StreakDrawModuleTemplate@FXParticleSystem@@QAE@ABV01@@Z
StreakDrawModuleTemplate::StreakDrawModuleTemplate(const StreakDrawModuleTemplate &that)
    : CategoryModuleTemplate<6>(that), StreakDrawModuleInfo(that)
{}

// ??0StreakDrawModuleTemplate@FXParticleSystem@@QAE@XZ is implemented by
// the exact retail thunk in StreakDrawModuleTemplateCtorThunk.cpp.

// ??0TerrainCollisionModuleInfo@FXParticleSystem@@QAE@ABV01@@Z is defined in TerrainCollisionModuleInfoCopyCtorThunk.cpp.

// ??0TerrainCollisionModuleInfo@FXParticleSystem@@QAE@XZ is defined in TerrainCollisionModuleInfoCtorThunk.cpp.

#if 0 // exact copy constructor moved to TerrainCollisionModuleTemplateCopyCtorThunk.cpp
// ??0TerrainCollisionModuleTemplate@FXParticleSystem@@QAE@ABV01@@Z
__declspec(naked) TerrainCollisionModuleTemplate::TerrainCollisionModuleTemplate(const TerrainCollisionModuleTemplate &that)
{
    __asm {
        __emit 0x6a
        __emit 0xff
        __emit 0x68
        __emit 0x98
        __emit 0xaf
        __emit 0x03
        __emit 0x01
        __emit 0x64
        __emit 0xa1
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x50
        __emit 0x64
        __emit 0x89
        __emit 0x25
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x51
        __emit 0x8b
        __emit 0x44
        __emit 0x24
        __emit 0x14
        __emit 0x85
        __emit 0xc0
        __emit 0x56
        __emit 0x8b
        __emit 0xf1
        __emit 0xc7
        __emit 0x46
        __emit 0x04
        __emit 0x5c
        __emit 0x37
        __emit 0x07
        __emit 0x01
        __emit 0x57
        __emit 0x89
        __emit 0x74
        __emit 0x24
        __emit 0x08
        __emit 0xc7
        __emit 0x06
        __emit 0x30
        __emit 0x38
        __emit 0x07
        __emit 0x01
        __emit 0xc7
        __emit 0x46
        __emit 0x04
        __emit 0x2c
        __emit 0x38
        __emit 0x07
        __emit 0x01
        __emit 0x74
        __emit 0x05
        __emit 0x8d
        __emit 0x48
        __emit 0x08
        __emit 0xeb
        __emit 0x02
        __emit 0x33
        __emit 0xc9
        __emit 0x66
        __emit 0x8b
        __emit 0x09
        __emit 0x66
        __emit 0x89
        __emit 0x4e
        __emit 0x08
        __emit 0xc7
        __emit 0x06
        __emit 0x48
        __emit 0x38
        __emit 0x07
        __emit 0x01
        __emit 0xc7
        __emit 0x46
        __emit 0x04
        __emit 0x44
        __emit 0x38
        __emit 0x07
        __emit 0x01
        __emit 0x85
        __emit 0xc0
        __emit 0xc7
        __emit 0x44
        __emit 0x24
        __emit 0x14
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x74
        __emit 0x05
        __emit 0x83
        __emit 0xc0
        __emit 0x0c
        __emit 0xeb
        __emit 0x02
        __emit 0x33
        __emit 0xc0
        __emit 0x8d
        __emit 0x7e
        __emit 0x0c
        __emit 0x50
        __emit 0x8b
        __emit 0xcf
        __emit 0xe8
        __emit 0x63
        __emit 0x9f
        __emit 0xa2
        __emit 0xff
        __emit 0x8b
        __emit 0x4c
        __emit 0x24
        __emit 0x0c
        __emit 0xc7
        __emit 0x07
        __emit 0x24
        __emit 0x13
        __emit 0x11
        __emit 0x01
        __emit 0xc7
        __emit 0x06
        __emit 0x10
        __emit 0x13
        __emit 0x11
        __emit 0x01
        __emit 0xc7
        __emit 0x46
        __emit 0x04
        __emit 0x0c
        __emit 0x13
        __emit 0x11
        __emit 0x01
        __emit 0x5f
        __emit 0x8b
        __emit 0xc6
        __emit 0x5e
        __emit 0x64
        __emit 0x89
        __emit 0x0d
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x83
        __emit 0xc4
        __emit 0x10
        __emit 0xc2
        __emit 0x04
        __emit 0x00
    }
}

#endif

// ??0TerrainCollisionModuleTemplate@FXParticleSystem@@QAE@XZ is implemented by
// the exact retail thunk in TerrainCollisionModuleTemplateCtorThunk.cpp.

// ??0WindModuleInfo@FXParticleSystem@@QAE@ABV01@@Z
WindModuleInfo::WindModuleInfo(const WindModuleInfo &that)
    : m_type(that.m_type), m_f0(that.m_f0), m_f1(that.m_f1), m_f2(that.m_f2),
      m_f3(that.m_f3), m_f4(that.m_f4), m_f5(that.m_f5), m_f6(that.m_f6),
      m_f7(that.m_f7), m_f8(that.m_f8), m_f9(that.m_f9), m_f10(that.m_f10),
      m_f11(that.m_f11), m_f12(that.m_f12), m_flag(that.m_flag), m_i0(that.m_i0), m_i1(that.m_i1)
{}

// ??0WindModuleInfo@FXParticleSystem@@QAE@XZ is implemented by the exact
// retail thunk in WindModuleInfoCtorThunk.cpp.

// ??1BoxEmissionVolumeModuleTemplate@FXParticleSystem@@UAE@XZ
BoxEmissionVolumeModuleTemplate::~BoxEmissionVolumeModuleTemplate()
{
    unsigned char *info = this ? (unsigned char *)this + 8 : 0;
    *(volatile unsigned int *)info = (unsigned int)g_vtbl_01073744;

    unsigned char *base = this ? (unsigned char *)this + 4 : 0;
    *(volatile unsigned int *)base = (unsigned int)__identifier("??_7?$CategoryModuleInfo@$04@FXParticleSystem@@6B@");
    *(volatile unsigned int *)this = (unsigned int)g_vtbl_01073758;
}

// ??1ButterflyDrawModuleTemplate@FXParticleSystem@@UAE@XZ
// Body in ButterflyDrawModuleTemplate_dtor.asm (50B; ICF twin of Quad dtor).

// ??1CylinderEmissionVolumeModuleTemplate@FXParticleSystem@@UAE@XZ
CylinderEmissionVolumeModuleTemplate::~CylinderEmissionVolumeModuleTemplate()
{
    unsigned char *info = this ? (unsigned char *)this + 8 : 0;
    *(volatile unsigned int *)info = (unsigned int)g_vtbl_01073744;

    unsigned char *base = this ? (unsigned char *)this + 4 : 0;
    *(volatile unsigned int *)base = (unsigned int)__identifier("??_7?$CategoryModuleInfo@$04@FXParticleSystem@@6B@");
    *(volatile unsigned int *)this = (unsigned int)g_vtbl_01073758;
}

// ??1CylindricalEmissionVelocityModuleTemplate@FXParticleSystem@@UAE@XZ: retail body
// (0x005D78F0) in CylindricalEmissionVelocityModuleTemplateDestructorThunk.cpp.

// ??1HemisphericalEmissionVelocityModuleTemplate@FXParticleSystem@@UAE@XZ: retail body
// (0x005D7520) in HemisphericalEmissionVelocityModuleTemplateDestructorThunk.cpp.

// ??1LifeEventModuleInfo@FXParticleSystem@@UAE@XZ
__declspec(naked) LifeEventModuleInfo::~LifeEventModuleInfo()
{
    __asm {
        __emit 0x6a
        __emit 0xff
        __emit 0x68
        __emit 0x98
        __emit 0xad
        __emit 0x03
        __emit 0x01
        __emit 0x64
        __emit 0xa1
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x50
        __emit 0x64
        __emit 0x89
        __emit 0x25
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x51
        __emit 0x56
        __emit 0x8b
        __emit 0xf1
        __emit 0x89
        __emit 0x74
        __emit 0x24
        __emit 0x04
        __emit 0x8d
        __emit 0x4e
        __emit 0x04
        __emit 0xc7
        __emit 0x44
        __emit 0x24
        __emit 0x10
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0xe8
        __emit 0x53
        __emit 0x9b
        __emit 0x2a
        __emit 0x00
        __emit 0x8b
        __emit 0x4c
        __emit 0x24
        __emit 0x08
        __emit 0xc7
        __emit 0x06
        __emit 0x44
        __emit 0x37
        __emit 0x07
        __emit 0x01
        __emit 0x5e
        __emit 0x64
        __emit 0x89
        __emit 0x0d
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x83
        __emit 0xc4
        __emit 0x10
        __emit 0xc3
    }
}

// ??1LifeEventModuleTemplate@FXParticleSystem@@UAE@XZ
__declspec(naked) LifeEventModuleTemplate::~LifeEventModuleTemplate()
{
    __asm {
        __emit 0x6a
        __emit 0xff
        __emit 0x68
        __emit 0x00
        __emit 0xae
        __emit 0x03
        __emit 0x01
        __emit 0x64
        __emit 0xa1
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x50
        __emit 0x64
        __emit 0x89
        __emit 0x25
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x83
        __emit 0xec
        __emit 0x08
        __emit 0x56
        __emit 0x8b
        __emit 0xf1
        __emit 0x57
        __emit 0x89
        __emit 0x74
        __emit 0x24
        __emit 0x0c
        __emit 0x85
        __emit 0xf6
        __emit 0xc7
        __emit 0x44
        __emit 0x24
        __emit 0x18
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x74
        __emit 0x05
        __emit 0x8d
        __emit 0x7e
        __emit 0x0c
        __emit 0xeb
        __emit 0x02
        __emit 0x33
        __emit 0xff
        __emit 0x89
        __emit 0x7c
        __emit 0x24
        __emit 0x08
        __emit 0x8d
        __emit 0x4f
        __emit 0x04
        __emit 0xc6
        __emit 0x44
        __emit 0x24
        __emit 0x18
        __emit 0x01
        __emit 0xe8
        __emit 0x1c
        __emit 0x99
        __emit 0x2a
        __emit 0x00
        __emit 0x85
        __emit 0xf6
        __emit 0xc7
        __emit 0x07
        __emit 0x44
        __emit 0x37
        __emit 0x07
        __emit 0x01
        __emit 0x74
        __emit 0x09
        __emit 0xc7
        __emit 0x46
        __emit 0x04
        __emit 0x5c
        __emit 0x37
        __emit 0x07
        __emit 0x01
        __emit 0xeb
        __emit 0x08
        __emit 0x33
        __emit 0xc0
        __emit 0xc7
        __emit 0x00
        __emit 0x5c
        __emit 0x37
        __emit 0x07
        __emit 0x01
        __emit 0x8b
        __emit 0x4c
        __emit 0x24
        __emit 0x10
        __emit 0xc7
        __emit 0x06
        __emit 0x58
        __emit 0x37
        __emit 0x07
        __emit 0x01
        __emit 0x5f
        __emit 0x5e
        __emit 0x64
        __emit 0x89
        __emit 0x0d
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x83
        __emit 0xc4
        __emit 0x14
        __emit 0xc3
    }
}

// ??1LightningDrawModuleTemplate@FXParticleSystem@@UAE@XZ
LightningDrawModuleTemplate::~LightningDrawModuleTemplate()
{
    unsigned char *info = this ? (unsigned char *)this + 8 : 0;
    *(volatile unsigned int *)info = (unsigned int)g_vtbl_01073744;

    unsigned char *base = this ? (unsigned char *)this + 4 : 0;
    *(volatile unsigned int *)base = (unsigned int)__identifier("??_7?$CategoryModuleInfo@$05@FXParticleSystem@@6B@");
    *(volatile unsigned int *)this = (unsigned int)g_vtbl_01073758;
}

// ??1LightningEmissionModuleTemplate@FXParticleSystem@@UAE@XZ
LightningEmissionModuleTemplate::~LightningEmissionModuleTemplate()
{
    unsigned char *info = this ? (unsigned char *)this + 8 : 0;
    *(volatile unsigned int *)info = (unsigned int)g_vtbl_01073744;

    unsigned char *base = this ? (unsigned char *)this + 4 : 0;
    *(volatile unsigned int *)base = (unsigned int)__identifier("??_7?$CategoryModuleInfo@$04@FXParticleSystem@@6B@");
    *(volatile unsigned int *)this = (unsigned int)g_vtbl_01073758;
}

// ??1LineEmissionVolumeModuleTemplate@FXParticleSystem@@UAE@XZ
LineEmissionVolumeModuleTemplate::~LineEmissionVolumeModuleTemplate()
{
    unsigned char *info = this ? (unsigned char *)this + 8 : 0;
    *(volatile unsigned int *)info = (unsigned int)g_vtbl_01073744;

    unsigned char *base = this ? (unsigned char *)this + 4 : 0;
    *(volatile unsigned int *)base = (unsigned int)__identifier("??_7?$CategoryModuleInfo@$04@FXParticleSystem@@6B@");
    *(volatile unsigned int *)this = (unsigned int)g_vtbl_01073758;
}

// ??1OrthoEmissionVelocityModuleTemplate@FXParticleSystem@@UAE@XZ: retail body
// lives in OrthoEmissionVelocityModuleTemplateDestructorThunk.cpp.

// ??1OutwardEmissionVelocityModuleTemplate@FXParticleSystem@@UAE@XZ: retail
// 0x005D7D00, defined in OutwardEmissionVelocityModuleTemplateDestructorThunk.cpp.

// ??1ParticleSystemInfo@FXParticleSystem@@UAE@XZ
__declspec(naked) ParticleSystemInfo::~ParticleSystemInfo()
{
    __asm {
        __emit 0x6a
        __emit 0xff
        __emit 0x68
        __emit 0x3e
        __emit 0x26
        __emit 0xff
        __emit 0x00
        __emit 0x64
        __emit 0xa1
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x50
        __emit 0x64
        __emit 0x89
        __emit 0x25
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x51
        __emit 0x56
        __emit 0x8b
        __emit 0xf1
        __emit 0x89
        __emit 0x74
        __emit 0x24
        __emit 0x04
        __emit 0x8d
        __emit 0x4e
        __emit 0x78
        __emit 0xc7
        __emit 0x44
        __emit 0x24
        __emit 0x10
        __emit 0x02
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0xe8
        __emit 0x33
        __emit 0x8a
        __emit 0x82
        __emit 0x00
        __emit 0x8d
        __emit 0x4e
        __emit 0x68
        __emit 0xc6
        __emit 0x44
        __emit 0x24
        __emit 0x10
        __emit 0x01
        __emit 0xe8
        __emit 0x26
        __emit 0x8a
        __emit 0x82
        __emit 0x00
        __emit 0x8d
        __emit 0x4e
        __emit 0x10
        __emit 0xc6
        __emit 0x44
        __emit 0x24
        __emit 0x10
        __emit 0x00
        __emit 0xe8
        __emit 0x19
        __emit 0x8a
        __emit 0x82
        __emit 0x00
        __emit 0x8b
        __emit 0x4c
        __emit 0x24
        __emit 0x08
        __emit 0xc7
        __emit 0x06
        __emit 0x44
        __emit 0x37
        __emit 0x07
        __emit 0x01
        __emit 0x5e
        __emit 0x64
        __emit 0x89
        __emit 0x0d
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x83
        __emit 0xc4
        __emit 0x10
        __emit 0xc3
    }
}

// ??1ParticleSystemTemplate@FXParticleSystem@@UAE@XZ
__declspec(naked) ParticleSystemTemplate::~ParticleSystemTemplate()
{
    __asm {
        __emit 0x6a
        __emit 0xff
        __emit 0x68
        __emit 0xa6
        __emit 0xa4
        __emit 0x03
        __emit 0x01
        __emit 0x64
        __emit 0xa1
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x50
        __emit 0x64
        __emit 0x89
        __emit 0x25
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x51
        __emit 0x56
        __emit 0x8b
        __emit 0xf1
        __emit 0x89
        __emit 0x74
        __emit 0x24
        __emit 0x04
        __emit 0xc7
        __emit 0x06
        __emit 0x64
        __emit 0xfe
        __emit 0x10
        __emit 0x01
        __emit 0x8d
        __emit 0x8e
        __emit 0xa0
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0xc7
        __emit 0x44
        __emit 0x24
        __emit 0x10
        __emit 0x01
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0xe8
        __emit 0xb9
        __emit 0x5f
        __emit 0xa5
        __emit 0xff
        __emit 0x8d
        __emit 0x8e
        __emit 0x98
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0xc6
        __emit 0x44
        __emit 0x24
        __emit 0x10
        __emit 0x00
        __emit 0xe8
        __emit 0x2a
        __emit 0x94
        __emit 0x2b
        __emit 0x00
        __emit 0x8b
        __emit 0xce
        __emit 0xc7
        __emit 0x44
        __emit 0x24
        __emit 0x10
        __emit 0xff
        __emit 0xff
        __emit 0xff
        __emit 0xff
        __emit 0xe8
        __emit 0x39
        __emit 0x4a
        __emit 0xa3
        __emit 0xff
        __emit 0x8b
        __emit 0x4c
        __emit 0x24
        __emit 0x08
        __emit 0x5e
        __emit 0x64
        __emit 0x89
        __emit 0x0d
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x83
        __emit 0xc4
        __emit 0x10
        __emit 0xc3
    }
}

// ??1PointEmissionVolumeModuleTemplate@FXParticleSystem@@UAE@XZ: retail body
// (0x005D58F0) in PointEmissionVolumeModuleTemplateDestructorThunk.cpp.

// ??1QuadDrawModuleTemplate@FXParticleSystem@@UAE@XZ
struct QuadDrawDtorBody
{
    void destroy();
};

void QuadDrawDtorBody::destroy()
{
    unsigned char *info = this ? (unsigned char *)this + 8 : 0;
    *(volatile unsigned int *)info = (unsigned int)g_vtbl_01073744;

    unsigned char *base = this ? (unsigned char *)this + 4 : 0;
    *(volatile unsigned int *)base = (unsigned int)__identifier("??_7?$CategoryModuleInfo@$05@FXParticleSystem@@6B@");
    *(volatile unsigned int *)this = (unsigned int)g_vtbl_01073758;
}
#pragma comment(linker, "/alternatename:??1QuadDrawModuleTemplate@FXParticleSystem@@UAE@XZ=?destroy@QuadDrawDtorBody@FXParticleSystem@@QAEXXZ")
#pragma comment(linker, "/alternatename:??1ButterflyDrawModuleTemplate@FXParticleSystem@@UAE@XZ=?destroy@QuadDrawDtorBody@FXParticleSystem@@QAEXXZ")

// ??1RenderObjectDrawModuleInfo@FXParticleSystem@@UAE@XZ
__declspec(naked) RenderObjectDrawModuleInfo::~RenderObjectDrawModuleInfo()
{
    __asm {
        __emit 0x6a
        __emit 0xff
        __emit 0x68
        __emit 0x4e
        __emit 0xae
        __emit 0x03
        __emit 0x01
        __emit 0x64
        __emit 0xa1
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x50
        __emit 0x64
        __emit 0x89
        __emit 0x25
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x51
        __emit 0x56
        __emit 0x8b
        __emit 0xf1
        __emit 0x89
        __emit 0x74
        __emit 0x24
        __emit 0x04
        __emit 0x8d
        __emit 0x4e
        __emit 0x30
        __emit 0xc7
        __emit 0x44
        __emit 0x24
        __emit 0x10
        __emit 0x02
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0xe8
        __emit 0x23
        __emit 0x97
        __emit 0x2a
        __emit 0x00
        __emit 0x8d
        __emit 0x4e
        __emit 0x20
        __emit 0xc6
        __emit 0x44
        __emit 0x24
        __emit 0x10
        __emit 0x01
        __emit 0xe8
        __emit 0x16
        __emit 0x97
        __emit 0x2a
        __emit 0x00
        __emit 0x8d
        __emit 0x4e
        __emit 0x10
        __emit 0xc6
        __emit 0x44
        __emit 0x24
        __emit 0x10
        __emit 0x00
        __emit 0xe8
        __emit 0x09
        __emit 0x97
        __emit 0x2a
        __emit 0x00
        __emit 0x8b
        __emit 0x4c
        __emit 0x24
        __emit 0x08
        __emit 0xc7
        __emit 0x06
        __emit 0x44
        __emit 0x37
        __emit 0x07
        __emit 0x01
        __emit 0x5e
        __emit 0x64
        __emit 0x89
        __emit 0x0d
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x83
        __emit 0xc4
        __emit 0x10
        __emit 0xc3
    }
}

// ??1RenderObjectDrawModuleTemplate@FXParticleSystem@@UAE@XZ
__declspec(naked) RenderObjectDrawModuleTemplate::~RenderObjectDrawModuleTemplate()
{
    __asm {
        __emit 0x6a
        __emit 0xff
        __emit 0x68
        __emit 0xd8
        __emit 0xae
        __emit 0x03
        __emit 0x01
        __emit 0x64
        __emit 0xa1
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x50
        __emit 0x64
        __emit 0x89
        __emit 0x25
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x51
        __emit 0x56
        __emit 0x8b
        __emit 0xf1
        __emit 0x89
        __emit 0x74
        __emit 0x24
        __emit 0x04
        __emit 0x85
        __emit 0xf6
        __emit 0xc7
        __emit 0x44
        __emit 0x24
        __emit 0x10
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x74
        __emit 0x05
        __emit 0x8d
        __emit 0x4e
        __emit 0x08
        __emit 0xeb
        __emit 0x02
        __emit 0x33
        __emit 0xc9
        __emit 0xe8
        __emit 0x3e
        __emit 0x44
        __emit 0xa4
        __emit 0xff
        __emit 0x85
        __emit 0xf6
        __emit 0x74
        __emit 0x09
        __emit 0xc7
        __emit 0x46
        __emit 0x04
        __emit 0x7c
        __emit 0xf9
        __emit 0x10
        __emit 0x01
        __emit 0xeb
        __emit 0x08
        __emit 0x33
        __emit 0xc0
        __emit 0xc7
        __emit 0x00
        __emit 0x7c
        __emit 0xf9
        __emit 0x10
        __emit 0x01
        __emit 0x8b
        __emit 0x4c
        __emit 0x24
        __emit 0x08
        __emit 0xc7
        __emit 0x06
        __emit 0x58
        __emit 0x37
        __emit 0x07
        __emit 0x01
        __emit 0x5e
        __emit 0x64
        __emit 0x89
        __emit 0x0d
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x83
        __emit 0xc4
        __emit 0x10
        __emit 0xc3
    }
}

// ??1StreakDrawModuleTemplate@FXParticleSystem@@UAE@XZ
StreakDrawModuleTemplate::~StreakDrawModuleTemplate()
{
    unsigned char *info = this ? (unsigned char *)this + 8 : 0;
    *(volatile unsigned int *)info = (unsigned int)g_vtbl_01073744;

    unsigned char *base = this ? (unsigned char *)this + 4 : 0;
    *(volatile unsigned int *)base = (unsigned int)__identifier("??_7?$CategoryModuleInfo@$05@FXParticleSystem@@6B@");
    *(volatile unsigned int *)this = (unsigned int)g_vtbl_01073758;
}

// ??1TerrainCollisionModuleInfo@FXParticleSystem@@UAE@XZ
__declspec(naked) TerrainCollisionModuleInfo::~TerrainCollisionModuleInfo()
{
    __asm {
        __emit 0x6a
        __emit 0xff
        __emit 0x68
        __emit 0x18
        __emit 0xaf
        __emit 0x03
        __emit 0x01
        __emit 0x64
        __emit 0xa1
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x50
        __emit 0x64
        __emit 0x89
        __emit 0x25
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x51
        __emit 0x56
        __emit 0x8b
        __emit 0xf1
        __emit 0x89
        __emit 0x74
        __emit 0x24
        __emit 0x04
        __emit 0x8d
        __emit 0x4e
        __emit 0x04
        __emit 0xc7
        __emit 0x44
        __emit 0x24
        __emit 0x10
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0xe8
        __emit 0xc3
        __emit 0x92
        __emit 0x2a
        __emit 0x00
        __emit 0x8b
        __emit 0x4c
        __emit 0x24
        __emit 0x08
        __emit 0xc7
        __emit 0x06
        __emit 0x44
        __emit 0x37
        __emit 0x07
        __emit 0x01
        __emit 0x5e
        __emit 0x64
        __emit 0x89
        __emit 0x0d
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x83
        __emit 0xc4
        __emit 0x10
        __emit 0xc3
    }
}

// ??1TerrainCollisionModuleTemplate@FXParticleSystem@@UAE@XZ
__declspec(naked) TerrainCollisionModuleTemplate::~TerrainCollisionModuleTemplate()
{
    __asm {
        __emit 0x6a
        __emit 0xff
        __emit 0x68
        __emit 0x80
        __emit 0xaf
        __emit 0x03
        __emit 0x01
        __emit 0x64
        __emit 0xa1
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x50
        __emit 0x64
        __emit 0x89
        __emit 0x25
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x83
        __emit 0xec
        __emit 0x08
        __emit 0x56
        __emit 0x8b
        __emit 0xf1
        __emit 0x57
        __emit 0x89
        __emit 0x74
        __emit 0x24
        __emit 0x0c
        __emit 0x85
        __emit 0xf6
        __emit 0xc7
        __emit 0x44
        __emit 0x24
        __emit 0x18
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x74
        __emit 0x05
        __emit 0x8d
        __emit 0x7e
        __emit 0x0c
        __emit 0xeb
        __emit 0x02
        __emit 0x33
        __emit 0xff
        __emit 0x89
        __emit 0x7c
        __emit 0x24
        __emit 0x08
        __emit 0x8d
        __emit 0x4f
        __emit 0x04
        __emit 0xc6
        __emit 0x44
        __emit 0x24
        __emit 0x18
        __emit 0x01
        __emit 0xe8
        __emit 0x8c
        __emit 0x90
        __emit 0x2a
        __emit 0x00
        __emit 0x85
        __emit 0xf6
        __emit 0xc7
        __emit 0x07
        __emit 0x44
        __emit 0x37
        __emit 0x07
        __emit 0x01
        __emit 0x74
        __emit 0x09
        __emit 0xc7
        __emit 0x46
        __emit 0x04
        __emit 0x5c
        __emit 0x37
        __emit 0x07
        __emit 0x01
        __emit 0xeb
        __emit 0x08
        __emit 0x33
        __emit 0xc0
        __emit 0xc7
        __emit 0x00
        __emit 0x5c
        __emit 0x37
        __emit 0x07
        __emit 0x01
        __emit 0x8b
        __emit 0x4c
        __emit 0x24
        __emit 0x10
        __emit 0xc7
        __emit 0x06
        __emit 0x58
        __emit 0x37
        __emit 0x07
        __emit 0x01
        __emit 0x5f
        __emit 0x5e
        __emit 0x64
        __emit 0x89
        __emit 0x0d
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x83
        __emit 0xc4
        __emit 0x14
        __emit 0xc3
    }
}

// ??4BoxEmissionVolumeInfo@FXParticleSystem@@QAEAAV01@ABV01@@Z
BoxEmissionVolumeInfo &BoxEmissionVolumeInfo::operator=(const BoxEmissionVolumeInfo &that)
{
    struct Float3 {
        float x;
        float y;
        float z;
    };

    m_flag = that.m_flag;
    *(Float3 *)m_unk = *(const Float3 *)that.m_unk;
    return *this;
}

// ??4BoxEmissionVolumeModuleTemplate@FXParticleSystem@@QAEAAV01@ABV01@@Z
BoxEmissionVolumeModuleTemplate &BoxEmissionVolumeModuleTemplate::operator=(const BoxEmissionVolumeModuleTemplate &that)
{
    BoxEmissionVolumeInfo::operator=(that);
    return *this;
}

// ??4CylinderEmissionVolumeInfo@FXParticleSystem@@QAEAAV01@ABV01@@Z
CylinderEmissionVolumeInfo &CylinderEmissionVolumeInfo::operator=(const CylinderEmissionVolumeInfo &that)
{
    struct Float3 {
        float x;
        float y;
        float z;
    };

    m_flag = that.m_flag;
    m_unk[0] = that.m_unk[0];
    m_unk[1] = that.m_unk[1];
    *(Float3 *)&m_unk[2] = *(const Float3 *)&that.m_unk[2];
    return *this;
}

// ??4CylinderEmissionVolumeModuleTemplate@FXParticleSystem@@QAEAAV01@ABV01@@Z
CylinderEmissionVolumeModuleTemplate &CylinderEmissionVolumeModuleTemplate::operator=(const CylinderEmissionVolumeModuleTemplate &that)
{
    CylinderEmissionVolumeInfo::operator=(that);
    return *this;
}

CylindricalEmissionVelocityInfo &CylindricalEmissionVelocityInfo::operator=(const CylindricalEmissionVelocityInfo &that)
{
    struct VariableBlock {
        unsigned int value0;
        unsigned int value1;
        unsigned int value2;
    };

    *(VariableBlock *)&m_var0 = *(const VariableBlock *)&that.m_var0;
    *(VariableBlock *)&m_var1 = *(const VariableBlock *)&that.m_var1;
    return *this;
}

// ??4CylindricalEmissionVelocityModuleTemplate@FXParticleSystem@@QAEAAV01@ABV01@@Z
CylindricalEmissionVelocityModuleTemplate &CylindricalEmissionVelocityModuleTemplate::operator=(const CylindricalEmissionVelocityModuleTemplate &that)
{
    CylindricalEmissionVelocityInfo::operator=(that);
    return *this;
}

// ??4DefaultColorModuleInfo@FXParticleSystem@@QAEAAV01@ABV01@@Z
DefaultColorModuleInfo &DefaultColorModuleInfo::operator=(const DefaultColorModuleInfo &that)
{
    struct ColorKeyBlock {
        unsigned int value0;
        unsigned int value1;
        unsigned int value2;
        unsigned int value3;
    };
    struct VariableBlock {
        unsigned int value0;
        unsigned int value1;
        unsigned int value2;
    };

    *(ColorKeyBlock *)&m_colorKey[0] = *(const ColorKeyBlock *)&that.m_colorKey[0];
    *(ColorKeyBlock *)&m_colorKey[1] = *(const ColorKeyBlock *)&that.m_colorKey[1];
    *(ColorKeyBlock *)&m_colorKey[2] = *(const ColorKeyBlock *)&that.m_colorKey[2];
    *(ColorKeyBlock *)&m_colorKey[3] = *(const ColorKeyBlock *)&that.m_colorKey[3];
    *(ColorKeyBlock *)&m_colorKey[4] = *(const ColorKeyBlock *)&that.m_colorKey[4];
    *(ColorKeyBlock *)&m_colorKey[5] = *(const ColorKeyBlock *)&that.m_colorKey[5];
    *(ColorKeyBlock *)&m_colorKey[6] = *(const ColorKeyBlock *)&that.m_colorKey[6];
    *(ColorKeyBlock *)&m_colorKey[7] = *(const ColorKeyBlock *)&that.m_colorKey[7];
    *(VariableBlock *)&m_colorScale = *(const VariableBlock *)&that.m_colorScale;
    return *this;
}

// ??4DefaultPhysicsModuleInfo@FXParticleSystem@@QAEAAV01@ABV01@@Z
DefaultPhysicsModuleInfo &DefaultPhysicsModuleInfo::operator=(const DefaultPhysicsModuleInfo &that)
{
    struct Float3 {
        float x;
        float y;
        float z;
    };
    struct VariableBlock {
        unsigned int value0;
        unsigned int value1;
        unsigned int value2;
    };

    *(Float3 *)&m_coord.m_field0 = *(const Float3 *)&that.m_coord.m_field0;
    m_field3 = that.m_field3;
    *(VariableBlock *)&m_var1 = *(const VariableBlock *)&that.m_var1;
    return *this;
}

// ??4DefaultUpdateModuleInfo@FXParticleSystem@@QAEAAV01@ABV01@@Z
DefaultUpdateModuleInfo &DefaultUpdateModuleInfo::operator=(const DefaultUpdateModuleInfo &that)
{
    struct VariableBlock {
        unsigned int value0;
        unsigned int value1;
        unsigned int value2;
    };

    *(VariableBlock *)&m_var0 = *(const VariableBlock *)&that.m_var0;
    *(VariableBlock *)&m_var1 = *(const VariableBlock *)&that.m_var1;
    *(VariableBlock *)&m_var2 = *(const VariableBlock *)&that.m_var2;
    *(VariableBlock *)&m_var3 = *(const VariableBlock *)&that.m_var3;
    *(VariableBlock *)&m_var4 = *(const VariableBlock *)&that.m_var4;
    m_extra = that.m_extra;
    return *this;
}

EmissionVolumeInfo &EmissionVolumeInfo::operator=(const EmissionVolumeInfo &that)
{
    m_flag = that.m_flag;
    return *this;
}

// ??4HemisphericalEmissionVelocityModuleTemplate@FXParticleSystem@@QAEAAV01@ABV01@@Z
HemisphericalEmissionVelocityModuleTemplate &HemisphericalEmissionVelocityModuleTemplate::operator=(const HemisphericalEmissionVelocityModuleTemplate &that)
{
    SphericalEmissionVelocityInfo::operator=(that);
    return *this;
}

// ??4LifeEventModuleInfo@FXParticleSystem@@QAEAAV01@ABV01@@Z
LifeEventModuleInfo &LifeEventModuleInfo::operator=(const LifeEventModuleInfo &that)
{
    struct ThreeDwords {
        unsigned int value0;
        unsigned int value1;
        unsigned int value2;
    };

    unsigned char *destination = (unsigned char *)this;
    const unsigned char *source = (const unsigned char *)&that;
    ((LifeEventAsciiStringAssignShim *)(destination + 4))->assign(source + 4);
    *(ThreeDwords *)(destination + 8) = *(const ThreeDwords *)(source + 8);
    *(unsigned int *)(destination + 20) = *(const unsigned int *)(source + 20);
    return *this;
}

// ??4LifeEventModuleTemplate@FXParticleSystem@@QAEAAV01@ABV01@@Z
LifeEventModuleTemplate &LifeEventModuleTemplate::operator=(const LifeEventModuleTemplate &that)
{
    const void *src = &that;
    unsigned char *destination = (unsigned char *)this;
    const unsigned char *base = src ? (const unsigned char *)src + 8 : 0;
    *(unsigned short *)(destination + 8) = *(const unsigned short *)base;

    const unsigned char *info = src ? (const unsigned char *)src + 0x0c : 0;
    ((LifeEventAsciiStringAssignShim *)(destination + 0x10))->assign(info + 4);
    struct ThreeDwords {
        unsigned int value0;
        unsigned int value1;
        unsigned int value2;
    };
    *(ThreeDwords *)(destination + 0x14) = *(const ThreeDwords *)(info + 8);
    *(unsigned int *)(destination + 0x20) = *(const unsigned int *)(info + 0x14);
    return *this;
}

// ??4LightningDrawModuleInfo@FXParticleSystem@@QAEAAV01@ABV01@@Z
LightningDrawModuleInfo &LightningDrawModuleInfo::operator=(const LightningDrawModuleInfo &that)
{
    struct VariableBlock {
        unsigned int value0;
        unsigned int value1;
        unsigned int value2;
    };

    *(VariableBlock *)&m_gcrv1 = *(const VariableBlock *)&that.m_gcrv1;
    *(VariableBlock *)&m_gcrv2 = *(const VariableBlock *)&that.m_gcrv2;
    *(VariableBlock *)&m_gcrv3 = *(const VariableBlock *)&that.m_gcrv3;
    m_field28 = that.m_field28;
    m_flag = that.m_flag;
    return *this;
}

// ??4LightningDrawModuleTemplate@FXParticleSystem@@QAEAAV01@ABV01@@Z
LightningDrawModuleTemplate &LightningDrawModuleTemplate::operator=(const LightningDrawModuleTemplate &that)
{
    LightningDrawModuleInfo::operator=(that);
    return *this;
}

// ??4LightningEmissionModuleTemplate@FXParticleSystem@@QAEAAV01@ABV01@@Z
LightningEmissionModuleTemplate &LightningEmissionModuleTemplate::operator=(const LightningEmissionModuleTemplate &that)
{
    LightningEmissionInfo::operator=(that);
    return *this;
}

// ??4LineEmissionVolumeModuleTemplate@FXParticleSystem@@QAEAAV01@ABV01@@Z
LineEmissionVolumeModuleTemplate &LineEmissionVolumeModuleTemplate::operator=(const LineEmissionVolumeModuleTemplate &that)
{
	const void *src = &that;
	const unsigned char *base = src ? (const unsigned char *)src + 8 : 0;
	*((unsigned char *)this + 0x0c) = base[4];
	memcpy((unsigned char *)this + 0x10, base + 8, 12);
	memcpy((unsigned char *)this + 0x1c, base + 0x14, 12);
	return *this;
}

OrthoEmissionVelocityInfo &OrthoEmissionVelocityInfo::operator=(const OrthoEmissionVelocityInfo &that)
{
    struct VariableBlock {
        unsigned int value0;
        unsigned int value1;
        unsigned int value2;
    };

    *(VariableBlock *)&m_var0 = *(const VariableBlock *)&that.m_var0;
    *(VariableBlock *)&m_var1 = *(const VariableBlock *)&that.m_var1;
    *(VariableBlock *)&m_var2 = *(const VariableBlock *)&that.m_var2;
    return *this;
}

// ??4OrthoEmissionVelocityModuleTemplate@FXParticleSystem@@QAEAAV01@ABV01@@Z
OrthoEmissionVelocityModuleTemplate &OrthoEmissionVelocityModuleTemplate::operator=(const OrthoEmissionVelocityModuleTemplate &that)
{
    OrthoEmissionVelocityInfo::operator=(that);
    return *this;
}

OutwardEmissionVelocityInfo &OutwardEmissionVelocityInfo::operator=(const OutwardEmissionVelocityInfo &that)
{
    struct VariableBlock {
        unsigned int value0;
        unsigned int value1;
        unsigned int value2;
    };

    *(VariableBlock *)&m_var0 = *(const VariableBlock *)&that.m_var0;
    *(VariableBlock *)&m_var1 = *(const VariableBlock *)&that.m_var1;
    return *this;
}

// ??4OutwardEmissionVelocityModuleTemplate@FXParticleSystem@@QAEAAV01@ABV01@@Z
OutwardEmissionVelocityModuleTemplate &OutwardEmissionVelocityModuleTemplate::operator=(const OutwardEmissionVelocityModuleTemplate &that)
{
    OutwardEmissionVelocityInfo::operator=(that);
    return *this;
}

// ??4ParticleSystemInfo@FXParticleSystem@@QAEAAV01@ABV01@@Z
ParticleSystemInfo &ParticleSystemInfo::operator=(const ParticleSystemInfo &that)
{
    const unsigned char *source = (const unsigned char *)&that;
    unsigned char *destination = (unsigned char *)this;
    destination[4] = source[4];
    *(unsigned int *)(destination + 8) = *(const unsigned int *)(source + 8);
    *(unsigned int *)(destination + 0x0c) = *(const unsigned int *)(source + 0x0c);
    ((LifeEventAsciiStringAssignShim *)(destination + 0x10))->assign(source + 0x10);

    struct ThreeDwords {
        unsigned int value0;
        unsigned int value1;
        unsigned int value2;
    };

    *(ThreeDwords *)(destination + 0x14) = *(const ThreeDwords *)(source + 0x14);
    *(unsigned int *)(destination + 0x20) = *(const unsigned int *)(source + 0x20);
    *(unsigned int *)(destination + 0x24) = *(const unsigned int *)(source + 0x24);
    *(ThreeDwords *)(destination + 0x28) = *(const ThreeDwords *)(source + 0x28);
    *(ThreeDwords *)(destination + 0x34) = *(const ThreeDwords *)(source + 0x34);
    *(unsigned int *)(destination + 0x40) = *(const unsigned int *)(source + 0x40);
    *(ThreeDwords *)(destination + 0x44) = *(const ThreeDwords *)(source + 0x44);
    *(ThreeDwords *)(destination + 0x50) = *(const ThreeDwords *)(source + 0x50);
    *(ThreeDwords *)(destination + 0x5c) = *(const ThreeDwords *)(source + 0x5c);
    ((LifeEventAsciiStringAssignShim *)(destination + 0x68))->assign(source + 0x68);
    *(ThreeDwords *)(destination + 0x6c) = *(const ThreeDwords *)(source + 0x6c);
    ((LifeEventAsciiStringAssignShim *)(destination + 0x78))->assign(source + 0x78);
    *(unsigned int *)(destination + 0x7c) = *(const unsigned int *)(source + 0x7c);
    destination[0x80] = source[0x80];
    destination[0x81] = source[0x81];
    destination[0x82] = source[0x82];
    destination[0x83] = source[0x83];

    struct FourDwords {
        unsigned int value0;
        unsigned int value1;
        unsigned int value2;
        unsigned int value3;
    };

    *(FourDwords *)(destination + 0x84) = *(const FourDwords *)(source + 0x84);
    *(unsigned int *)(destination + 0x94) = *(const unsigned int *)(source + 0x94);
    return *this;
}

// ??4ParticleSystemTemplate@FXParticleSystem@@QAEAAV01@ABV01@@Z
ParticleSystemTemplate &ParticleSystemTemplate::operator=(const ParticleSystemTemplate &that)
{
    const unsigned char *source = (const unsigned char *)&that;
    ((ParticleSystemInfo *)this)->operator=(*(const ParticleSystemInfo *)source);
    ((LifeEventAsciiStringAssignShim *)((unsigned char *)this + 0x98))->assign(source + 0x98);
    unsigned char *tail = (unsigned char *)this + 0xa0;
    *(unsigned int *)((unsigned char *)this + 0x9c) = 0;
    *(ParticleSystemTemplateTailAssignShim *)tail = *(const ParticleSystemTemplateTailAssignShim *)(source + 0xa0);
    return *this;
}

// ??4PointEmissionVolumeModuleTemplate@FXParticleSystem@@QAEAAV01@ABV01@@Z
PointEmissionVolumeModuleTemplate &PointEmissionVolumeModuleTemplate::operator=(const PointEmissionVolumeModuleTemplate &that)
{
    const EmissionVolumeInfo *info = (&that != 0) ? (const EmissionVolumeInfo *)&that : 0;
    m_flag = info->m_flag;
    return *this;
}

RandomAlphaKeyframe &RandomAlphaKeyframe::operator=(const RandomAlphaKeyframe &that)
{
    struct KeyBlock {
        unsigned int value0;
        unsigned int value1;
        unsigned int value2;
        unsigned int value3;
    };

    *(KeyBlock *)this = *(const KeyBlock *)&that;
    return *this;
}

// ??4RenderObjectDrawModuleInfo@FXParticleSystem@@QAEAAV01@ABV01@@Z
RenderObjectDrawModuleInfo &RenderObjectDrawModuleInfo::operator=(const RenderObjectDrawModuleInfo &that)
{
    const unsigned char *source = (const unsigned char *)&that;
    unsigned char *destination = (unsigned char *)this;
    destination[4] = source[4];
    *(unsigned int *)(destination + 8) = *(const unsigned int *)(source + 8);
    destination[0x0c] = source[0x0c];
    ((LifeEventAsciiStringAssignShim *)(destination + 0x10))->assign(source + 0x10);
    *(unsigned int *)(destination + 0x14) = *(const unsigned int *)(source + 0x14);
    *(unsigned int *)(destination + 0x18) = *(const unsigned int *)(source + 0x18);
    *(unsigned int *)(destination + 0x1c) = *(const unsigned int *)(source + 0x1c);
    ((LifeEventAsciiStringAssignShim *)(destination + 0x20))->assign(source + 0x20);
    *(unsigned int *)(destination + 0x24) = *(const unsigned int *)(source + 0x24);
    *(unsigned int *)(destination + 0x28) = *(const unsigned int *)(source + 0x28);
    *(unsigned int *)(destination + 0x2c) = *(const unsigned int *)(source + 0x2c);
    ((LifeEventAsciiStringAssignShim *)(destination + 0x30))->assign(source + 0x30);
    *(unsigned int *)(destination + 0x34) = *(const unsigned int *)(source + 0x34);
    *(unsigned int *)(destination + 0x38) = *(const unsigned int *)(source + 0x38);
    *(unsigned int *)(destination + 0x3c) = *(const unsigned int *)(source + 0x3c);
    return *this;
}

// ??4RenderObjectDrawModuleTemplate@FXParticleSystem@@QAEAAV01@ABV01@@Z
RenderObjectDrawModuleTemplate &RenderObjectDrawModuleTemplate::operator=(const RenderObjectDrawModuleTemplate &that)
{
    const void *source = &that;
    const unsigned char *info = source ? (const unsigned char *)source + 8 : 0;
    ((RenderObjectDrawModuleInfo *)((unsigned char *)this + 8))->operator=(
        *(const RenderObjectDrawModuleInfo *)info);
    return *this;
}

// ??4RenderObjectUpdateModuleInfo@FXParticleSystem@@QAEAAV01@ABV01@@Z
RenderObjectUpdateModuleInfo &RenderObjectUpdateModuleInfo::operator=(const RenderObjectUpdateModuleInfo &that)
{
    struct VariableBlock {
        unsigned int value0;
        unsigned int value1;
        unsigned int value2;
    };

    *(VariableBlock *)((char *)this + 0x4) = *(const VariableBlock *)((const char *)&that + 0x4);
    *(VariableBlock *)((char *)this + 0x10) = *(const VariableBlock *)((const char *)&that + 0x10);
    *(VariableBlock *)((char *)this + 0x1c) = *(const VariableBlock *)((const char *)&that + 0x1c);
    *(VariableBlock *)((char *)this + 0x28) = *(const VariableBlock *)((const char *)&that + 0x28);
    *(VariableBlock *)((char *)this + 0x34) = *(const VariableBlock *)((const char *)&that + 0x34);
    *(VariableBlock *)((char *)this + 0x40) = *(const VariableBlock *)((const char *)&that + 0x40);
    *(VariableBlock *)((char *)this + 0x4c) = *(const VariableBlock *)((const char *)&that + 0x4c);
    *(VariableBlock *)((char *)this + 0x58) = *(const VariableBlock *)((const char *)&that + 0x58);
    *(VariableBlock *)((char *)this + 0x64) = *(const VariableBlock *)((const char *)&that + 0x64);
    *(VariableBlock *)((char *)this + 0x70) = *(const VariableBlock *)((const char *)&that + 0x70);
    *(VariableBlock *)((char *)this + 0x7c) = *(const VariableBlock *)((const char *)&that + 0x7c);
    *(VariableBlock *)((char *)this + 0x88) = *(const VariableBlock *)((const char *)&that + 0x88);
    *(unsigned int *)((char *)this + 0x94) = *(const unsigned int *)((const char *)&that + 0x94);
    return *this;
}

// ??4RenderObjectUpdateModuleTemplate@FXParticleSystem@@QAEAAV01@ABV01@@Z
RenderObjectUpdateModuleTemplate &RenderObjectUpdateModuleTemplate::operator=(const RenderObjectUpdateModuleTemplate &that)
{
    const void *source = &that;
    const unsigned char *info = source ? (const unsigned char *)source + 8 : 0;
    ((RenderObjectUpdateModuleInfo *)((unsigned char *)this + 8))->operator=(
        *(const RenderObjectUpdateModuleInfo *)info);
    return *this;
}

SphereEmissionVolumeInfo &SphereEmissionVolumeInfo::operator=(const SphereEmissionVolumeInfo &that)
{
    m_flag = that.m_flag;
    m_radius = that.m_radius;
    return *this;
}

// ??4SphereEmissionVolumeModuleTemplate@FXParticleSystem@@QAEAAV01@ABV01@@Z
SphereEmissionVolumeModuleTemplate &SphereEmissionVolumeModuleTemplate::operator=(const SphereEmissionVolumeModuleTemplate &that)
{
    SphereEmissionVolumeInfo::operator=(that);
    return *this;
}

SphericalEmissionVelocityInfo &SphericalEmissionVelocityInfo::operator=(const SphericalEmissionVelocityInfo &that)
{
    struct VariableBlock {
        unsigned int value0;
        unsigned int value1;
        unsigned int value2;
    };

    *(VariableBlock *)&m_var0 = *(const VariableBlock *)&that.m_var0;
    return *this;
}

// ??4SphericalEmissionVelocityModuleTemplate@FXParticleSystem@@QAEAAV01@ABV01@@Z
SphericalEmissionVelocityModuleTemplate &SphericalEmissionVelocityModuleTemplate::operator=(const SphericalEmissionVelocityModuleTemplate &that)
{
    SphericalEmissionVelocityInfo::operator=(that);
    return *this;
}

// ??4TerrainCollisionModuleInfo@FXParticleSystem@@QAEAAV01@ABV01@@Z
TerrainCollisionModuleInfo &TerrainCollisionModuleInfo::operator=(const TerrainCollisionModuleInfo &that)
{
    struct ThreeDwords {
        unsigned int value0;
        unsigned int value1;
        unsigned int value2;
    };

    unsigned char *destination = (unsigned char *)this;
    const unsigned char *source = (const unsigned char *)&that;
    ((LifeEventAsciiStringAssignShim *)(destination + 4))->assign(source + 4);
    *(ThreeDwords *)(destination + 8) = *(const ThreeDwords *)(source + 8);
    *(unsigned char *)(destination + 20) = *(const unsigned char *)(source + 20);
    *(unsigned int *)(destination + 24) = *(const unsigned int *)(source + 24);
    return *this;
}

// ??4TerrainCollisionModuleTemplate@FXParticleSystem@@QAEAAV01@ABV01@@Z
TerrainCollisionModuleTemplate &TerrainCollisionModuleTemplate::operator=(const TerrainCollisionModuleTemplate &that)
{
    const void *src = &that;
    unsigned char *destination = (unsigned char *)this;
    const unsigned char *base = src ? (const unsigned char *)src + 8 : 0;
    *(unsigned short *)(destination + 8) = *(const unsigned short *)base;

    const unsigned char *info = src ? (const unsigned char *)src + 0x0c : 0;
    ((LifeEventAsciiStringAssignShim *)(destination + 0x10))->assign(info + 4);
    struct ThreeDwords {
        unsigned int value0;
        unsigned int value1;
        unsigned int value2;
    };
    *(ThreeDwords *)(destination + 0x14) = *(const ThreeDwords *)(info + 8);
    *(unsigned char *)(destination + 0x20) = *(const unsigned char *)(info + 0x14);
    *(unsigned int *)(destination + 0x24) = *(const unsigned int *)(info + 0x18);
    return *this;
}

// ??4WindModuleInfo@FXParticleSystem@@QAEAAV01@ABV01@@Z
WindModuleInfo &WindModuleInfo::operator=(const WindModuleInfo &that)
{
    m_type = that.m_type;
    m_f0 = that.m_f0;
    m_f1 = that.m_f1;
    m_f2 = that.m_f2;
    m_f3 = that.m_f3;
    m_f4 = that.m_f4;
    m_f5 = that.m_f5;
    m_f6 = that.m_f6;
    m_f7 = that.m_f7;
    m_f8 = that.m_f8;
    m_f9 = that.m_f9;
    m_f10 = that.m_f10;
    m_f11 = that.m_f11;
    m_f12 = that.m_f12;
    m_flag = that.m_flag;
    m_i0 = that.m_i0;
    m_i1 = that.m_i1;
    return *this;
}

// ?DoXfer@ButterflyDrawModuleInfo@FXParticleSystem@@UAEXAAVXfer@@@Z
void ButterflyDrawModuleInfo::DoXfer(Xfer &xfer)
{
    Xfer::Version v;
    v.data[0] = 1;
    v.data[1] = 1;
    xfer == v;
}

// ?DoXfer@DefaultAlphaModuleInfo@FXParticleSystem@@UAEXAAVXfer@@@Z
void DefaultAlphaModuleInfo::DoXfer(Xfer &xfer)
{
    Xfer::Version v;
    v.data[0] = 1;
    v.data[1] = 1;
    xfer == v;
    for (int i = 0; i < 8; ++i) {
        xferRandomVariable(xfer, m_alphaKey[i].var);
        xfer == *(unsigned int *)&m_alphaKey[i].frame;
    }
}

// ?DoXfer@DefaultColorModuleInfo@FXParticleSystem@@UAEXAAVXfer@@@Z
void DefaultColorModuleInfo::DoXfer(Xfer &xfer)
{
    Xfer::Version v;
    v.data[0] = 1;
    v.data[1] = 1;
    xfer == v;
    for (int i = 0; i < 8; ++i) {
        xfer == *(RGBColor *)&m_colorKey[i].red;
        xfer == *(unsigned int *)&m_colorKey[i].frame;
    }
    xferRandomVariable(xfer, m_colorScale);
}

// ?DoXfer@DefaultDrawModuleInfo@FXParticleSystem@@UAEXAAVXfer@@@Z
void DefaultDrawModuleInfo::DoXfer(Xfer &xfer)
{
    Xfer::Version v;
    v.data[0] = 1;
    v.data[1] = 1;
    xfer == v;
}

// ?DoXfer@DefaultPhysicsModuleInfo@FXParticleSystem@@UAEXAAVXfer@@@Z
void DefaultPhysicsModuleInfo::DoXfer(Xfer &xfer)
{
    Xfer::Version v;
    v.data[0] = 1;
    v.data[1] = 1;
    xfer == v;
    xfer == *(float *)&m_field3;
    xfer == *(Coord3DBase *)&m_coord.m_field0;
    xferRandomVariable(xfer, m_var1);
}

// ?DoXfer@DefaultUpdateModuleInfo@FXParticleSystem@@UAEXAAVXfer@@@Z
void DefaultUpdateModuleInfo::DoXfer(Xfer &xfer)
{
    if (xfer.IsLightCRC()) {
        return;
    }

    Xfer::Version v;
    v.data[0] = 1;
    v.data[1] = 1;
    xfer == v;
    xferRandomVariable(xfer, m_var0);
    xferRandomVariable(xfer, m_var1);
    xferRandomVariable(xfer, m_var2);
    xferRandomVariable(xfer, m_var3);
    xferRandomVariable(xfer, m_var4);
    xferInteger_44FD0(xfer, m_extra);
}

// ?DoXfer@LifeEventModuleInfo@FXParticleSystem@@UAEXAAVXfer@@@Z
void LifeEventModuleInfo::DoXfer(Xfer &xfer)
{
    if (xfer.IsLightCRC()) {
        return;
    }

    Xfer::Version version;
    version.data[0] = 1;
    version.data[1] = 1;
    xfer == version;
    xferRandomVariable(xfer,
                       *(GameClientRandomVariable *)((unsigned char *)this + 8));
    xfer == *(AsciiString *)((unsigned char *)this + 4);
}

// ?DoXfer@LightningDrawModuleInfo@FXParticleSystem@@UAEXAAVXfer@@@Z
void LightningDrawModuleInfo::DoXfer(Xfer &xfer)
{
    Xfer::Version v;
    v.data[0] = 1;
    v.data[1] = 1;
    xfer == v;
    xferRandomVariable(xfer, m_gcrv1);
    xferRandomVariable(xfer, m_gcrv2);
    xferRandomVariable(xfer, m_gcrv3);
    xfer == *(float *)&m_field28;
    xfer == m_flag;
}

// ?DoXfer@ParticleSystemInfo@FXParticleSystem@@UAEXAAVXfer@@@Z
void ParticleSystemInfo::DoXfer(Xfer &xfer)
{
    if (xfer.IsLightCRC()) {
        return;
    }
    Xfer::Version v;
    v.data[0] = 1;
    v.data[1] = 2;
    xfer == v;
    xfer == *(bool *)((char *)this + 0x04);
    xferInteger_4570F(xfer, *(int *)((char *)this + 0x08));
    xferInteger(xfer, *(int *)((char *)this + 0x0c));
    xfer == *(AsciiString *)((char *)this + 0x10);
    xferRandomVariable(xfer, *(GameClientRandomVariable *)((char *)this + 0x14));
    xfer == *(unsigned int *)((char *)this + 0x20);
    xfer == *(unsigned int *)((char *)this + 0x24);
    xferRandomVariable(xfer, *(GameClientRandomVariable *)((char *)this + 0x28));
    xferRandomVariable(xfer, *(GameClientRandomVariable *)((char *)this + 0x34));
    xferRandomVariable(xfer, *(GameClientRandomVariable *)((char *)this + 0x44));
    xferRandomVariable(xfer, *(GameClientRandomVariable *)((char *)this + 0x50));
    xferRandomVariable(xfer, *(GameClientRandomVariable *)((char *)this + 0x5c));
    xfer == *(AsciiString *)((char *)this + 0x68);
    xfer == *(Coord3DBase *)((char *)this + 0x6c);
    xfer == *(AsciiString *)((char *)this + 0x78);
    xferInteger_272CD(xfer, *(int *)((char *)this + 0x7c));
    xfer == *(bool *)((char *)this + 0x80);
    xfer == *(bool *)((char *)this + 0x81);
    xfer == *(bool *)((char *)this + 0x82);
    xfer == *(bool *)((char *)this + 0x83);
    if (v.data[1] >= 2) {
        xfer == *(unsigned int *)((char *)this + 0x40);
        xfer.XferRawBytes((char *)this + 0x94, 4);
    }
}

// ?DoXfer@QuadDrawModuleInfo@FXParticleSystem@@UAEXAAVXfer@@@Z
void QuadDrawModuleInfo::DoXfer(Xfer &xfer)
{
    Xfer::Version v;
    v.data[0] = 1;
    v.data[1] = 1;
    xfer == v;
}

// ?DoXfer@RenderObjectDrawModuleInfo@FXParticleSystem@@UAEXAAVXfer@@@Z
void RenderObjectDrawModuleInfo::DoXfer(Xfer &xfer)
{
    Xfer::Version v;
    v.data[0] = 1;
    v.data[1] = 1;
    xfer == v;
    xfer == *(bool *)((char *)this + 0x0c);
    xfer == *(AsciiString *)((char *)this + 0x10);
    xfer == *(int *)((char *)this + 0x14);
    xfer == *(float *)((char *)this + 0x18);
    xferRandomVariable_4570F(xfer, *(GameClientRandomVariable *)((char *)this + 0x1c));
    xfer == *(AsciiString *)((char *)this + 0x20);
    xfer == *(int *)((char *)this + 0x24);
    xfer == *(float *)((char *)this + 0x28);
    xferRandomVariable_4570F(xfer, *(GameClientRandomVariable *)((char *)this + 0x2c));
    xfer == *(AsciiString *)((char *)this + 0x30);
    xfer == *(int *)((char *)this + 0x34);
    xfer == *(float *)((char *)this + 0x38);
    xferRandomVariable_4570F(xfer, *(GameClientRandomVariable *)((char *)this + 0x3c));
    xfer == *(bool *)((char *)this + 0x04);
    xfer == *(float *)((char *)this + 0x08);
}

// ?DoXfer@RenderObjectUpdateModuleInfo@FXParticleSystem@@UAEXAAVXfer@@@Z
void RenderObjectUpdateModuleInfo::DoXfer(Xfer &xfer)
{
    if (xfer.IsLightCRC()) {
        return;
    }
    Xfer::Version v;
    v.data[0] = 1;
    v.data[1] = 1;
    xfer == v;
    xferRandomVariable(xfer, *(GameClientRandomVariable *)((char *)this + 0x04));
    xferRandomVariable(xfer, *(GameClientRandomVariable *)((char *)this + 0x10));
    xferRandomVariable(xfer, *(GameClientRandomVariable *)((char *)this + 0x1c));
    xferRandomVariable(xfer, *(GameClientRandomVariable *)((char *)this + 0x28));
    xferRandomVariable(xfer, *(GameClientRandomVariable *)((char *)this + 0x34));
    xferRandomVariable(xfer, *(GameClientRandomVariable *)((char *)this + 0x40));
    xferRandomVariable(xfer, *(GameClientRandomVariable *)((char *)this + 0x4c));
    xferRandomVariable(xfer, *(GameClientRandomVariable *)((char *)this + 0x58));
    xferRandomVariable(xfer, *(GameClientRandomVariable *)((char *)this + 0x64));
    xferRandomVariable(xfer, *(GameClientRandomVariable *)((char *)this + 0x70));
    xferRandomVariable(xfer, *(GameClientRandomVariable *)((char *)this + 0x7c));
    xferRandomVariable(xfer, *(GameClientRandomVariable *)((char *)this + 0x88));
    xferInteger_44FD0(xfer, *(int *)((char *)this + 0x94));
}

// ?DoXfer@StreakDrawModuleInfo@FXParticleSystem@@UAEXAAVXfer@@@Z
void StreakDrawModuleInfo::DoXfer(Xfer &xfer)
{
    Xfer::Version v;
    v.data[0] = 1;
    v.data[1] = 1;
    xfer == v;
}

// ?DoXfer@TerrainCollisionModuleInfo@FXParticleSystem@@UAEXAAVXfer@@@Z
void TerrainCollisionModuleInfo::DoXfer(Xfer &xfer)
{
    Xfer::Version v;
    v.data[0] = 1;
    v.data[1] = 1;
    xfer == v;
    xferRandomVariable(xfer, *(GameClientRandomVariable *)((char *)this + 0x8));
    xfer == *(AsciiString *)((char *)this + 0x4);
    xfer == *(bool *)((char *)this + 0x14);
}

// ?DoXfer@WindModuleInfo@FXParticleSystem@@UAEXAAVXfer@@@Z
void WindModuleInfo::DoXfer(Xfer &xfer)
{
    if (xfer.IsLightCRC()) {
        return;
    }
    Xfer::Version v;
    v.data[0] = 1;
    v.data[1] = 1;
    xfer == v;
    xferInteger_48851(xfer, m_type);
    xfer == m_f0;
    xfer == m_f1;
    xfer == m_f2;
    xfer == m_f3;
    xfer == m_f4;
    xfer == m_f5;
    xfer == m_f6;
    xfer == m_f7;
    xfer == m_f8;
    xfer == m_f9;
    xfer == m_f10;
    xfer == m_f11;
    xfer == m_f12;
    xfer == *(char *)((char *)this + 0x3c);
    xfer == *(float *)((char *)this + 0x40);
    xfer == *(float *)((char *)this + 0x44);
}

// ?createSlaveSystem@ParticleSystemTemplate@FXParticleSystem@@QBE?AV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@_N@Z
#if 0 // Reconstructed as clean C++ in ParticleSystemTemplateCreateSlave.cpp.
__declspec(naked) TrackingPtr<ParticleSystem> ParticleSystemTemplate::createSlaveSystem(bool) const
{
    __asm {
        __emit 0x6a
        __emit 0xff
        __emit 0x68
        __emit 0x38
        __emit 0x9f
        __emit 0x03
        __emit 0x01
        __emit 0x64
        __emit 0xa1
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x50
        __emit 0x64
        __emit 0x89
        __emit 0x25
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x83
        __emit 0xec
        __emit 0x1c
        __emit 0x53
        __emit 0x33
        __emit 0xdb
        __emit 0x56
        __emit 0x33
        __emit 0xc0
        __emit 0x57
        __emit 0x8b
        __emit 0xf9
        __emit 0x89
        __emit 0x5c
        __emit 0x24
        __emit 0x0c
        __emit 0x89
        __emit 0x44
        __emit 0x24
        __emit 0x10
        __emit 0x89
        __emit 0x5c
        __emit 0x24
        __emit 0x14
        __emit 0x89
        __emit 0x5c
        __emit 0x24
        __emit 0x18
        __emit 0x39
        __emit 0x9f
        __emit 0x9c
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x89
        __emit 0x5c
        __emit 0x24
        __emit 0x30
        __emit 0x75
        __emit 0x62
        __emit 0x8b
        __emit 0x4f
        __emit 0x68
        __emit 0x3b
        __emit 0xcb
        __emit 0x8d
        __emit 0x57
        __emit 0x68
        __emit 0x74
        __emit 0x58
        __emit 0x66
        __emit 0x39
        __emit 0x59
        __emit 0x04
        __emit 0x74
        __emit 0x52
        __emit 0x8b
        __emit 0x0d
        __emit 0xbc
        __emit 0x64
        __emit 0x2f
        __emit 0x01
        __emit 0x81
        __emit 0xc1
        __emit 0x9c
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x52
        __emit 0x33
        __emit 0xf6
        __emit 0xe8
        __emit 0xa6
        __emit 0x44
        __emit 0xa4
        __emit 0xff
        __emit 0x3b
        __emit 0xc3
        __emit 0x74
        __emit 0x03
        __emit 0x8b
        __emit 0x70
        __emit 0x08
        __emit 0x3b
        __emit 0xf3
        __emit 0x89
        __emit 0xb7
        __emit 0x9c
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x74
        __emit 0x29
        __emit 0x8b
        __emit 0x44
        __emit 0x24
        __emit 0x3c
        __emit 0x50
        __emit 0x56
        __emit 0x8d
        __emit 0x4c
        __emit 0x24
        __emit 0x24
        __emit 0x51
        __emit 0x8b
        __emit 0x0d
        __emit 0xbc
        __emit 0x64
        __emit 0x2f
        __emit 0x01
        __emit 0xe8
        __emit 0x3f
        __emit 0x39
        __emit 0xa4
        __emit 0xff
        __emit 0x50
        __emit 0x8d
        __emit 0x4c
        __emit 0x24
        __emit 0x14
        __emit 0xe8
        __emit 0x8b
        __emit 0x47
        __emit 0xa4
        __emit 0xff
        __emit 0x8d
        __emit 0x4c
        __emit 0x24
        __emit 0x1c
        __emit 0xe8
        __emit 0xd9
        __emit 0x86
        __emit 0xa4
        __emit 0xff
        __emit 0x8b
        __emit 0x44
        __emit 0x24
        __emit 0x10
        __emit 0x3b
        __emit 0xc3
        __emit 0x8b
        __emit 0x74
        __emit 0x24
        __emit 0x38
        __emit 0x89
        __emit 0x06
        __emit 0x74
        __emit 0x28
        __emit 0x8b
        __emit 0x90
        __emit 0x9c
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x89
        __emit 0x56
        __emit 0x04
        __emit 0x89
        __emit 0x5e
        __emit 0x08
        __emit 0x89
        __emit 0xb0
        __emit 0x9c
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x8b
        __emit 0x46
        __emit 0x04
        __emit 0x3b
        __emit 0xc3
        __emit 0x74
        __emit 0x05
        __emit 0x89
        __emit 0x70
        __emit 0x08
        __emit 0xeb
        __emit 0x10
        __emit 0x8b
        __emit 0x06
        __emit 0x89
        __emit 0xb0
        __emit 0x98
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0xeb
        __emit 0x06
        __emit 0x89
        __emit 0x5e
        __emit 0x08
        __emit 0x89
        __emit 0x5e
        __emit 0x04
        __emit 0x8d
        __emit 0x4c
        __emit 0x24
        __emit 0x10
        __emit 0xe8
        __emit 0x94
        __emit 0x86
        __emit 0xa4
        __emit 0xff
        __emit 0x8b
        __emit 0x4c
        __emit 0x24
        __emit 0x28
        __emit 0x5f
        __emit 0x8b
        __emit 0xc6
        __emit 0x5e
        __emit 0x5b
        __emit 0x64
        __emit 0x89
        __emit 0x0d
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x83
        __emit 0xc4
        __emit 0x28
        __emit 0xc2
        __emit 0x08
        __emit 0x00
    }
}

#endif
// ?getEventFX@LifeEventModuleInfo@FXParticleSystem@@QAEPBVFXList@@XZ
const FXList *LifeEventModuleInfo::getEventFX()
{
    unsigned char *base = (unsigned char *)this;
    LifeEventInfoView *view = (LifeEventInfoView *)this;
    if (!view->cached) {
        TerrainCollisionFXNameShim *name = (TerrainCollisionFXNameShim *)(base + 4);
        // The lookup body is the pinned thunk
        // ?lookup@TerrainCollisionEventFXLookupShim@FXParticleSystem@@QBEPBVFXList@@PBD@Z
        // (0x0001669E); only the store global itself carries the defining name.
        view->cached = reinterpret_cast<TerrainCollisionEventFXLookupShim *>(TheFXListStore)->lookup(
            name->m_text ? name->m_text + 8 : DefaultModuleName<8>::VALUE);
    }
    return view->cached;
}

// ?getEventFX@TerrainCollisionModuleInfo@FXParticleSystem@@QAEPBVFXList@@XZ
const FXList *TerrainCollisionModuleInfo::getEventFX()
{
    unsigned char *base = (unsigned char *)this;
    TerrainCollisionInfoView *view = (TerrainCollisionInfoView *)this;
    if (!view->cached) {
        TerrainCollisionFXNameShim *name = (TerrainCollisionFXNameShim *)(base + 4);
        _ReadWriteBarrier();
        view->cached = reinterpret_cast<TerrainCollisionEventFXLookupShim *>(TheFXListStore)->lookup(
            name->m_text ? name->m_text + 8 : DefaultModuleName<8>::VALUE);
    }
    return view->cached;
}

// ?parse@BoxEmissionVolumeModuleTemplate@FXParticleSystem@@QAEXPAVINI@@@Z
void BoxEmissionVolumeModuleTemplate::parse(INI *ini)
{
    ini->initFromINI(this, BOX_EMISSION_VOLUME_MODULE_TEMPLATE_PARSE_TABLE);
}

// ?parse@ButterflyDrawModuleTemplate@FXParticleSystem@@QAEXPAVINI@@@Z
void ButterflyDrawModuleTemplate::parse(INI *ini)
{
    ini->initFromINI(this, BUTTERFLY_DRAW_MODULE_TEMPLATE_PARSE_TABLE);
}

// ?parse@CylinderEmissionVolumeModuleTemplate@FXParticleSystem@@QAEXPAVINI@@@Z
void CylinderEmissionVolumeModuleTemplate::parse(INI *ini)
{
    ini->initFromINI(this, CYLINDER_EMISSION_VOLUME_MODULE_TEMPLATE_PARSE_TABLE);
}

// ?parse@CylindricalEmissionVelocityModuleTemplate@FXParticleSystem@@QAEXPAVINI@@@Z
void CylindricalEmissionVelocityModuleTemplate::parse(INI *ini)
{
    ini->initFromINI(this, CYLINDRICAL_EMISSION_VELOCITY_MODULE_TEMPLATE_PARSE_TABLE);
}

// ?parse@LifeEventModuleTemplate@FXParticleSystem@@QAEXPAVINI@@@Z
void LifeEventModuleTemplate::parse(INI *ini)
{
    ini->initFromINI(this, LIFE_EVENT_MODULE_TEMPLATE_PARSE_TABLE);
}

// ?parse@LightningDrawModuleTemplate@FXParticleSystem@@QAEXPAVINI@@@Z
void LightningDrawModuleTemplate::parse(INI *ini)
{
    ini->initFromINI(this, LIGHTNING_DRAW_MODULE_TEMPLATE_PARSE_TABLE);
}

// ?parse@LightningEmissionModuleTemplate@FXParticleSystem@@QAEXPAVINI@@@Z
void LightningEmissionModuleTemplate::parse(INI *ini)
{
    ini->initFromINI(this, LIGHTNING_EMISSION_MODULE_TEMPLATE_PARSE_TABLE);
}

// ?parse@LineEmissionVolumeModuleTemplate@FXParticleSystem@@QAEXPAVINI@@@Z
void LineEmissionVolumeModuleTemplate::parse(INI *ini)
{
    ini->initFromINI(this, LINE_EMISSION_VOLUME_MODULE_TEMPLATE_PARSE_TABLE);
}

// ?parse@OrthoEmissionVelocityModuleTemplate@FXParticleSystem@@QAEXPAVINI@@@Z
void OrthoEmissionVelocityModuleTemplate::parse(INI *ini)
{
    ini->initFromINI(this, ORTHO_EMISSION_VELOCITY_MODULE_TEMPLATE_PARSE_TABLE);
}

// ?parse@OutwardEmissionVelocityModuleTemplate@FXParticleSystem@@QAEXPAVINI@@@Z
void OutwardEmissionVelocityModuleTemplate::parse(INI *ini)
{
    ini->initFromINI(this, OUTWARD_EMISSION_VELOCITY_MODULE_TEMPLATE_PARSE_TABLE);
}

// ?parse@ParticleSystemTemplate@FXParticleSystem@@SAXPAVINI@@PAX1PBX@Z
void ParticleSystemTemplate::parse(INI *ini, void *data, void *store, const void *userData)
{
    (void)store;
    (void)userData;

    typedef void (*ParseProc)(INI *, void *, void *, const void *);
    struct Field
    {
        const char *token;
        ParseProc parse;
        const void *userData;
        int offset;
    };

    // This is the retail callback table.  The random-variable parser is
    // reached through its retail ILT at 0x00436615 -> 0x004B8F60;
    // the other parser routes are their named INI bodies.
    Field fields[] = {
        { "Priority", __identifier("?parseIndexList@INI@@SAXPAV1@PAX1PBX@Z"), (const void *)&::g_rva01110208Names, 0x7c },
        { "IsOneShot", __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x04 },
        { "Shader", __identifier("?parseIndexList@INI@@SAXPAV1@PAX1PBX@Z"), (const void *)&::g_rva01110180Names, 0x08 },
        { "Type", __identifier("?parseIndexList@INI@@SAXPAV1@PAX1PBX@Z"), (const void *)&::g_rva011101B0Names, 0x0c },
        { "ParticleName", reinterpret_cast<ParseProc>(__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z")), 0, 0x10 },
        { "SlaveSystem", reinterpret_cast<ParseProc>(__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z")), 0, 0x68 },
        { "SlavePosOffset", reinterpret_cast<ParseProc>(__identifier("?parseCoord3D@INI@@SAXPAV1@PAX1PBX@Z")), 0, 0x6c },
        { "PerParticleAttachedSystem", reinterpret_cast<ParseProc>(__identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z")), 0, 0x78 },
        { "Lifetime", reinterpret_cast<ParseProc>(j_00036615), 0, 0x14 },
        { "SystemLifetime", reinterpret_cast<ParseProc>(__identifier("?parseUnsignedInt@INI@@SAXPAV1@PAX1PBX@Z")), 0, 0x20 },
        { "SortLevel", reinterpret_cast<ParseProc>(__identifier("?parseUnsignedInt@INI@@SAXPAV1@PAX1PBX@Z")), 0, 0x24 },
        { "Size", reinterpret_cast<ParseProc>(j_00036615), 0, 0x28 },
        { "StartSizeRate", reinterpret_cast<ParseProc>(j_00036615), 0, 0x34 },
        { "BurstDelay", reinterpret_cast<ParseProc>(j_00036615), 0, 0x44 },
        { "BurstCount", reinterpret_cast<ParseProc>(j_00036615), 0, 0x50 },
        { "InitialDelay", reinterpret_cast<ParseProc>(j_00036615), 0, 0x5c },
        { "IsGroundAligned", __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x80 },
        { "IsEmitAboveGroundOnly", __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x81 },
        { "IsParticleUpTowardsEmitter", __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x82 },
        { "UseMaximumHeight", __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x83 },
        { 0, 0, 0, 0 }
    };

    ini->initFromINI(data, fields);
}

// ?parse@PointEmissionVolumeModuleTemplate@FXParticleSystem@@QAEXPAVINI@@@Z
void PointEmissionVolumeModuleTemplate::parse(INI *ini)
{
    ini->initFromINI(this, POINT_EMISSION_VOLUME_MODULE_TEMPLATE_PARSE_TABLE);
}

// ?parse@QuadDrawModuleTemplate@FXParticleSystem@@QAEXPAVINI@@@Z
void QuadDrawModuleTemplate::parse(INI *ini)
{
    ini->initFromINI(this, QUAD_DRAW_MODULE_TEMPLATE_PARSE_TABLE);
}

// ?parse@RenderObjectDrawModuleTemplate@FXParticleSystem@@QAEXPAVINI@@@Z
void RenderObjectDrawModuleTemplate::parse(INI *ini)
{
    ini->initFromINI(this, RENDER_OBJECT_DRAW_MODULE_TEMPLATE_PARSE_TABLE);
}

// ?parse@RenderObjectUpdateModuleTemplate@FXParticleSystem@@QAEXPAVINI@@@Z
void RenderObjectUpdateModuleTemplate::parse(INI *ini)
{
    ini->initFromINI(this, RENDER_OBJECT_UPDATE_MODULE_TEMPLATE_PARSE_TABLE);
}

// ?parse@SphereEmissionVolumeModuleTemplate@FXParticleSystem@@QAEXPAVINI@@@Z
void SphereEmissionVolumeModuleTemplate::parse(INI *ini)
{
    ini->initFromINI(this, SPHERE_EMISSION_VOLUME_MODULE_TEMPLATE_PARSE_TABLE);
}

// ?parse@SphericalEmissionVelocityModuleTemplate@FXParticleSystem@@QAEXPAVINI@@@Z
void SphericalEmissionVelocityModuleTemplate::parse(INI *ini)
{
    ini->initFromINI(this, SPHERICAL_EMISSION_VELOCITY_MODULE_TEMPLATE_PARSE_TABLE);
}

// ?parse@StreakDrawModuleTemplate@FXParticleSystem@@QAEXPAVINI@@@Z
void StreakDrawModuleTemplate::parse(INI *ini)
{
    ini->initFromINI(this, STREAK_DRAW_MODULE_TEMPLATE_PARSE_TABLE);
}

// ?parse@TerrainCollisionModuleTemplate@FXParticleSystem@@QAEXPAVINI@@@Z
void TerrainCollisionModuleTemplate::parse(INI *ini)
{
    ini->initFromINI(this, TERRAIN_COLLISION_MODULE_TEMPLATE_PARSE_TABLE);
}

// ?parseEventFXListName@LifeEventModuleTemplate@FXParticleSystem@@SAXPAVINI@@PAX1PBX@Z
void LifeEventModuleTemplate::parseEventFXListName(INI *ini, void *data, void *store, const void *userData)
{
    parseFXList_851EE0(ini, data, store, 0);
}

// ?parseEventFXListName@TerrainCollisionModuleTemplate@FXParticleSystem@@SAXPAVINI@@PAX1PBX@Z
void TerrainCollisionModuleTemplate::parseEventFXListName(INI *ini, void *data, void *store, const void *userData)
{
    parseFXList_851EE0(ini, data, store, 0);
}

// ?tintAllColors@DefaultColorModuleInfo@FXParticleSystem@@QAEXH@Z
void DefaultColorModuleInfo::tintAllColors(int tint)
{
    RGBColor rgb;
    rgb.red = ((tint >> 16) & 0xff) / 255.0f;
    rgb.green = ((tint >> 8) & 0xff) / 255.0f;
    rgb.blue = (tint & 0xff) / 255.0f;

    for (int key = 1; key < 8; ++key) {
        m_colorKey[key].red *= rgb.red;
        m_colorKey[key].green *= rgb.green;
        m_colorKey[key].blue *= rgb.blue;
    }

    m_colorScale.setRange(0.0f, 0.0f, GameClientRandomVariable::UNIFORM);
}

// ?writeINI@BoxEmissionVolumeModuleTemplate@FXParticleSystem@@UBEXAAVFile@@I@Z
void BoxEmissionVolumeModuleTemplate::writeINI(File &file, unsigned int flags) const
{
    typedef _STL::basic_string<char, _STL::char_traits<char>, _STL::allocator<char> > StreamText;
    typedef BfmeNarrowStreamText StreamText;
    typedef void (__cdecl *BaseWriteFunction)(const void *self, File *file, unsigned int *flags);
    typedef void (__cdecl *FinishWriteFunction)(File *file, unsigned int *flags);

    reinterpret_cast<BaseWriteFunction>(b_005f8b40)(this, &file, &flags);

    _STL::basic_ostringstream<char, _STL::char_traits<char>, _STL::allocator<char> > stream(0x10);
    U1ByteFlagged *isHollowSetting = (U1ByteFlagged *)((unsigned char *)this + 0x0c);
    if (isHollowSetting->m_flag)
        u1Do_005C7410((void *)&stream, (void *)flags, ( void *)g_01113A7C, isHollowSetting);

    float *halfSize = (float *)((unsigned char *)this + 0x10);
    if (halfSize[0] != 0.0f || halfSize[1] != 0.0f ||
        halfSize[2] != 0.0f)
        u4Next005F8AE0((INI *)&stream, (void *)flags, ( void *)g_01113A70, halfSize);

    {
        writeStreamText(file,
            ((Rva005CB9F0StreamText *)((unsigned char *)&stream))->getText());
    }
    reinterpret_cast<FinishWriteFunction>(b_005ee1d0)(&file, &flags);
}
// ?writeINI@ButterflyDrawModuleTemplate@FXParticleSystem@@UBEXAAVFile@@I@Z
void ButterflyDrawModuleTemplate::writeINI(File &file, unsigned int flags) const
{
    writeDrawTemplateBase(this, file, &flags);
    writeDrawInfo(file, &flags);
}

// ?writeINI@CylinderEmissionVolumeModuleTemplate@FXParticleSystem@@UBEXAAVFile@@I@Z
void CylinderEmissionVolumeModuleTemplate::writeINI(File &file, unsigned int flags) const
{
    typedef _STL::basic_string<char, _STL::char_traits<char>, _STL::allocator<char> > StreamText;
    typedef BfmeNarrowStreamText StreamText;
    typedef void (__cdecl *BaseWriteFunction)(const void *self, File *file, unsigned int *flags);
    typedef void (__cdecl *FinishWriteFunction)(File *file, unsigned int *flags);

    reinterpret_cast<BaseWriteFunction>(b_005f8b40)(this, &file, &flags);

    _STL::basic_ostringstream<char, _STL::char_traits<char>, _STL::allocator<char> > stream(0x10);
    U1ByteFlagged *isHollowSetting = (U1ByteFlagged *)((unsigned char *)this + 0x0c);
    if (isHollowSetting->m_flag)
        u1Do_005C7410((void *)&stream, (void *)flags, ( void *)g_01113A7C, isHollowSetting);

    float *radius = (float *)((unsigned char *)this + 0x10);
    if (*radius != 0.0f)
        u4Next005F5120((INI *)&stream, (void *)flags, ( void *)"Radius", radius);

    float *length = (float *)((unsigned char *)this + 0x14);
    if (*length != 0.0f)
        u4Next005F5120((INI *)&stream, (void *)flags, ( void *)g_01113C94, length);

    float *offset = (float *)((unsigned char *)this + 0x18);
    if (*offset != 0.0f || offset[1] != 0.0f ||
        offset[2] != 0.0f)
        u4Next005F8AE0((INI *)&stream, (void *)flags, ( void *)"Offset", offset);

    {
        writeStreamText(file,
            ((Rva005CB9F0StreamText *)((unsigned char *)&stream))->getText());
    }
    reinterpret_cast<FinishWriteFunction>(b_005ee1d0)(&file, &flags);
}

// ?writeINI@CylindricalEmissionVelocityModuleTemplate@FXParticleSystem@@UBEXAAVFile@@I@Z
void CylindricalEmissionVelocityModuleTemplate::writeINI(File &file, unsigned int flags) const
{
    typedef _STL::basic_string<char, _STL::char_traits<char>, _STL::allocator<char> > StreamText;
    typedef BfmeNarrowStreamText StreamText;
    typedef void (__cdecl *BaseWriteFunction)(const void *self, File *file, unsigned int *flags);
    typedef void (__cdecl *FinishWriteFunction)(File *file, unsigned int *flags);

    FXParticleSystem::Rva005F8FC0WriteVelocityHeader(this, &file, &flags);

    _STL::basic_ostringstream<char, _STL::char_traits<char>, _STL::allocator<char> > stream(0x10);
    U1Pair *radial = (U1Pair *)((unsigned char *)this + 0x0c);
    if (radial->m_x != 0.0f || radial->m_y != 0.0f)
        u1Do_005C9030((void *)&stream, (void *)flags, ( void *)g_010FA90C, radial);

    U1Pair *normal = (U1Pair *)((unsigned char *)this + 0x18);
    if (normal->m_x != 0.0f || normal->m_y != 0.0f)
        u1Do_005C9030((void *)&stream, (void *)flags, ( void *)"Normal", normal);

    {
        writeStreamText(file,
            ((Rva005CB9F0StreamText *)((unsigned char *)&stream))->getText());
    }
    reinterpret_cast<FinishWriteFunction>(b_005ee1d0)(&file, &flags);
}
// ?writeINI@LifeEventModuleTemplate@FXParticleSystem@@UBEXAAVFile@@I@Z
void LifeEventModuleTemplate::writeINI(File &file, unsigned int flags) const
{
    typedef _STL::basic_string<char, _STL::char_traits<char>, _STL::allocator<char> > StreamText;
    typedef BfmeNarrowStreamText StreamText;
    typedef void (__cdecl *BaseWriteFunction)(const void *self, File *file, unsigned int *flags);
    typedef void (__cdecl *FinishWriteFunction)(File *file, unsigned int *flags);

    reinterpret_cast<BaseWriteFunction>(::Rva005FCB60WriteBase)(this, &file, &flags);

    _STL::basic_ostringstream<char, _STL::char_traits<char>, _STL::allocator<char> > stream(0x10);
    u1Do_005C9030((void *)&stream, (void *)flags, ( void *)g_01114440,
        (U1Pair *)((unsigned char *)this + 0x14));
    u1Do_005C71F0((void *)&stream, (void *)flags, ( void *)g_01114434,
        (U1CountedHolder *)((unsigned char *)this + 0x10));
    u1Do_005C7410((void *)&stream, (void *)flags, ( void *)"PerParticle",
        (U1ByteFlagged *)((unsigned char *)this + 0x08));
    u1Do_005C7410((void *)&stream, (void *)flags, ( void *)"KillAfterEvent",
        (U1ByteFlagged *)((unsigned char *)this + 0x09));

    {
        writeStreamText(file,
            ((Rva005CB9F0StreamText *)((unsigned char *)&stream))->getText());
    }
    reinterpret_cast<FinishWriteFunction>(b_005ee1d0)(&file, &flags);
}
// ?writeINI@LightningDrawModuleTemplate@FXParticleSystem@@UBEXAAVFile@@I@Z
void LightningDrawModuleTemplate::writeINI(File &file, unsigned int flags) const
{
    typedef _STL::basic_string<char, _STL::char_traits<char>, _STL::allocator<char> > StreamText;
    typedef BfmeNarrowStreamText StreamText;
    typedef void (__cdecl *FinishWriteFunction)(File *file, unsigned int *flags);

    writeDrawTemplateBase(this, file, &flags);

    _STL::basic_ostringstream<char, _STL::char_traits<char>, _STL::allocator<char> > stream(0x10);
    U1Pair *offsetX = (U1Pair *)((unsigned char *)this + 0x0c);
    if (offsetX->m_x != 0.0f || offsetX->m_y != 0.0f)
        u1Do_005C9030((void *)&stream, (void *)flags, ( void *)g_011136D8, offsetX);

    U1Pair *offsetY = (U1Pair *)((unsigned char *)this + 0x18);
    if (offsetY->m_x != 0.0f || offsetY->m_y != 0.0f)
        u1Do_005C9030((void *)&stream, (void *)flags, ( void *)g_011136CC, offsetY);

    U1Pair *offsetZ = (U1Pair *)((unsigned char *)this + 0x24);
    if (offsetZ->m_x != 0.0f || offsetZ->m_y != 0.0f)
        u1Do_005C9030((void *)&stream, (void *)flags, ( void *)g_011136C0, offsetZ);

    float *multiChance = (float *)((unsigned char *)this + 0x30);
    if (*multiChance != 0.0f)
        u4Next005F5120((INI *)&stream, (void *)flags, ( void *)g_011136B0, multiChance);

    U1ByteFlagged *tileTexture = (U1ByteFlagged *)((unsigned char *)this + 0x34);
    if (tileTexture->m_flag)
        u1Do_005C7410((void *)&stream, (void *)flags, ( void *)g_011136A0, tileTexture);

    {
        writeStreamText(file,
            ((Rva005CB9F0StreamText *)((unsigned char *)&stream))->getText());
    }
    reinterpret_cast<FinishWriteFunction>(b_005ee1d0)(&file, &flags);
}
// ?writeINI@LightningEmissionModuleTemplate@FXParticleSystem@@UBEXAAVFile@@I@Z
void LightningEmissionModuleTemplate::writeINI(File &file, unsigned int flags) const
{
    typedef _STL::basic_string<char, _STL::char_traits<char>, _STL::allocator<char> > StreamText;
    typedef BfmeNarrowStreamText StreamText;
    typedef void (__cdecl *BaseWriteFunction)(const void *self, File *file, unsigned int *flags);
    typedef void (__cdecl *FinishWriteFunction)(File *file, unsigned int *flags);

    reinterpret_cast<BaseWriteFunction>(b_005f8b40)(this, &file, &flags);

    _STL::basic_ostringstream<char, _STL::char_traits<char>, _STL::allocator<char> > stream(0x10);
    float *startPoint = (float *)((unsigned char *)this + 0x10);
    if (startPoint[0] != 0.0f || startPoint[1] != 0.0f ||
        startPoint[2] != 0.0f)
        u4Next005F8AE0((INI *)&stream, (void *)flags, ( void *)g_01113E20, startPoint);

    float *endPoint = (float *)((unsigned char *)this + 0x1c);
    if (endPoint[0] != 0.0f || endPoint[1] != 0.0f ||
        endPoint[2] != 0.0f)
        u4Next005F8AE0((INI *)&stream, (void *)flags, ( void *)g_01113E14, endPoint);

    U1Pair *amplitude1 = (U1Pair *)((unsigned char *)this + 0x28);
    if (amplitude1->m_x != 0.0f || amplitude1->m_y != 0.0f)
        u1Do_005C9030((void *)&stream, (void *)flags, ( void *)g_010F1A0C, amplitude1);

    U1Pair *frequency1 = (U1Pair *)((unsigned char *)this + 0x34);
    if (frequency1->m_x != 0.0f || frequency1->m_y != 0.0f)
        u1Do_005C9030((void *)&stream, (void *)flags, ( void *)g_011142EC, frequency1);

    U1Pair *phase1 = (U1Pair *)((unsigned char *)this + 0x40);
    if (phase1->m_x != 0.0f || phase1->m_y != 0.0f)
        u1Do_005C9030((void *)&stream, (void *)flags, ( void *)g_011142E4, phase1);

    U1Pair *amplitude2 = (U1Pair *)((unsigned char *)this + 0x4c);
    if (amplitude2->m_x != 0.0f || amplitude2->m_y != 0.0f)
        u1Do_005C9030((void *)&stream, (void *)flags, ( void *)g_010F19FC, amplitude2);

    U1Pair *frequency2 = (U1Pair *)((unsigned char *)this + 0x58);
    if (frequency2->m_x != 0.0f || frequency2->m_y != 0.0f)
        u1Do_005C9030((void *)&stream, (void *)flags, ( void *)g_011142D4, frequency2);

    U1Pair *phase2 = (U1Pair *)((unsigned char *)this + 0x64);
    if (phase2->m_x != 0.0f || phase2->m_y != 0.0f)
        u1Do_005C9030((void *)&stream, (void *)flags, ( void *)"Phase2", phase2);

    U1Pair *amplitude3 = (U1Pair *)((unsigned char *)this + 0x70);
    if (amplitude3->m_x != 0.0f || amplitude3->m_y != 0.0f)
        u1Do_005C9030((void *)&stream, (void *)flags, ( void *)g_011142BC, amplitude3);

    U1Pair *frequency3 = (U1Pair *)((unsigned char *)this + 0x7c);
    if (frequency3->m_x != 0.0f || frequency3->m_y != 0.0f)
        u1Do_005C9030((void *)&stream, (void *)flags, ( void *)g_011142AC, frequency3);

    U1Pair *phase3 = (U1Pair *)((unsigned char *)this + 0x88);
    if (phase3->m_x != 0.0f || phase3->m_y != 0.0f)
        u1Do_005C9030((void *)&stream, (void *)flags, ( void *)g_011142A4, phase3);

    {
        writeStreamText(file,
            ((Rva005CB9F0StreamText *)((unsigned char *)&stream))->getText());
    }
    reinterpret_cast<FinishWriteFunction>(b_005ee1d0)(&file, &flags);
}
// ?writeINI@LineEmissionVolumeModuleTemplate@FXParticleSystem@@UBEXAAVFile@@I@Z
void LineEmissionVolumeModuleTemplate::writeINI(File &file, unsigned int flags) const
{
    typedef _STL::basic_string<char, _STL::char_traits<char>, _STL::allocator<char> > StreamText;
    typedef BfmeNarrowStreamText StreamText;
    typedef void (__cdecl *BaseWriteFunction)(const void *self, File *file, unsigned int *flags);
    typedef void (__cdecl *FinishWriteFunction)(File *file, unsigned int *flags);

    reinterpret_cast<BaseWriteFunction>(b_005f8b40)(this, &file, &flags);

    _STL::basic_ostringstream<char, _STL::char_traits<char>, _STL::allocator<char> > stream(0x10);
    U1ByteFlagged *isHollowSetting = (U1ByteFlagged *)((unsigned char *)this + 0x0c);
    if (isHollowSetting->m_flag)
        u1Do_005C7410((void *)&stream, (void *)flags, ( void *)g_01113A7C, isHollowSetting);

    float *startPoint = (float *)((unsigned char *)this + 0x10);
    if (startPoint[0] != 0.0f || startPoint[1] != 0.0f ||
        startPoint[2] != 0.0f)
        u4Next005F8AE0((INI *)&stream, (void *)flags, ( void *)g_01113E20, startPoint);

    float *endPoint = (float *)((unsigned char *)this + 0x1c);
    if (endPoint[0] != 0.0f || endPoint[1] != 0.0f ||
        endPoint[2] != 0.0f)
        u4Next005F8AE0((INI *)&stream, (void *)flags, ( void *)g_01113E14, endPoint);

    {
        writeStreamText(file,
            ((Rva005CB9F0StreamText *)((unsigned char *)&stream))->getText());
    }
    reinterpret_cast<FinishWriteFunction>(b_005ee1d0)(&file, &flags);
}
// ?writeINI@OrthoEmissionVelocityModuleTemplate@FXParticleSystem@@UBEXAAVFile@@I@Z
void OrthoEmissionVelocityModuleTemplate::writeINI(File &file, unsigned int flags) const
{
    typedef _STL::basic_string<char, _STL::char_traits<char>, _STL::allocator<char> > StreamText;
    typedef BfmeNarrowStreamText StreamText;
    typedef void (__cdecl *BaseWriteFunction)(const void *self, File *file, unsigned int *flags);
    typedef void (__cdecl *FinishWriteFunction)(File *file, unsigned int *flags);

    FXParticleSystem::Rva005F8FC0WriteVelocityHeader(this, &file, &flags);

    _STL::basic_ostringstream<char, _STL::char_traits<char>, _STL::allocator<char> > stream(0x10);
    U1Pair *xComponent = (U1Pair *)((unsigned char *)this + 0x0c);
    if (xComponent->m_x != 0.0f || xComponent->m_y != 0.0f)
        u1Do_005C9030((void *)&stream, (void *)flags, ( void *)"X", xComponent);

    U1Pair *yComponent = (U1Pair *)((unsigned char *)this + 0x18);
    if (yComponent->m_x != 0.0f || yComponent->m_y != 0.0f)
        u1Do_005C9030((void *)&stream, (void *)flags, ( void *)g_010A141C, yComponent);

    U1Pair *zComponent = (U1Pair *)((unsigned char *)this + 0x24);
    if (zComponent->m_x != 0.0f || zComponent->m_y != 0.0f)
        u1Do_005C9030((void *)&stream, (void *)flags, ( void *)g_Va010AF400, zComponent);

    {
        writeStreamText(file,
            ((Rva005CB9F0StreamText *)((unsigned char *)&stream))->getText());
    }
    reinterpret_cast<FinishWriteFunction>(b_005ee1d0)(&file, &flags);
}
// ?writeINI@OutwardEmissionVelocityModuleTemplate@FXParticleSystem@@UBEXAAVFile@@I@Z
void OutwardEmissionVelocityModuleTemplate::writeINI(File &file, unsigned int flags) const
{
    typedef _STL::basic_string<char, _STL::char_traits<char>, _STL::allocator<char> > StreamText;
    typedef BfmeNarrowStreamText StreamText;
    typedef void (__cdecl *BaseWriteFunction)(const void *self, File *file, unsigned int *flags);
    typedef void (__cdecl *FinishWriteFunction)(File *file, unsigned int *flags);

    FXParticleSystem::Rva005F8FC0WriteVelocityHeader(this, &file, &flags);

    _STL::basic_ostringstream<char, _STL::char_traits<char>, _STL::allocator<char> > stream(0x10);
    U1Pair *speed = (U1Pair *)((unsigned char *)this + 0x0c);
    if (speed->m_x != 0.0f || speed->m_y != 0.0f)
        u1Do_005C9030((void *)&stream, (void *)flags, ( void *)g_0109D84C, speed);

    U1Pair *otherSpeed = (U1Pair *)((unsigned char *)this + 0x18);
    if (otherSpeed->m_x != 0.0f || otherSpeed->m_y != 0.0f)
        u1Do_005C9030((void *)&stream, (void *)flags, ( void *)g_01113FD4, otherSpeed);

    {
        writeStreamText(file,
            ((Rva005CB9F0StreamText *)((unsigned char *)&stream))->getText());
    }
    reinterpret_cast<FinishWriteFunction>(b_005ee1d0)(&file, &flags);
}
// ?writeINI@ParticleSystemTemplate@FXParticleSystem@@QBEXAAVFile@@I@Z
__declspec(naked) void ParticleSystemTemplate::writeINI(File &file, unsigned int flags) const
{
    __asm {
        __emit 0x6a
        __emit 0xff
        __emit 0x68
        __emit 0xb7
        __emit 0xa1
        __emit 0x03
        __emit 0x01
        __emit 0x64
        __emit 0xa1
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x50
        __emit 0x64
        __emit 0x89
        __emit 0x25
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x81
        __emit 0xec
        __emit 0x04
        __emit 0x01
        __emit 0x00
        __emit 0x00
        __emit 0x55
        __emit 0x56
        __emit 0x57
        __emit 0x8d
        __emit 0x44
        __emit 0x24
        __emit 0x0f
        __emit 0x50
        __emit 0x8b
        __emit 0xf1
        __emit 0x68
        __emit 0x24
        __emit 0x76
        __emit 0x0e
        __emit 0x01
        __emit 0x8d
        __emit 0x4c
        __emit 0x24
        __emit 0x24
        __emit 0xe8
        __emit 0x35
        __emit 0xe8
        __emit 0xa6
        __emit 0xff
        __emit 0x6a
        __emit 0x20
        __emit 0x50
        __emit 0x8d
        __emit 0x4c
        __emit 0x24
        __emit 0x18
        __emit 0x51
        __emit 0xc7
        __emit 0x84
        __emit 0x24
        __emit 0x24
        __emit 0x01
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0xe8
        __emit 0x22
        __emit 0x29
        __emit 0xa7
        __emit 0xff
        __emit 0x83
        __emit 0xc4
        __emit 0x0c
        __emit 0x8b
        __emit 0x8e
        __emit 0x98
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x85
        __emit 0xc9
        __emit 0xc6
        __emit 0x84
        __emit 0x24
        __emit 0x18
        __emit 0x01
        __emit 0x00
        __emit 0x00
        __emit 0x01
        __emit 0x74
        __emit 0x05
        __emit 0x83
        __emit 0xc1
        __emit 0x08
        __emit 0xeb
        __emit 0x05
        __emit 0xb9
        __emit 0x8b
        __emit 0x38
        __emit 0x07
        __emit 0x01
        __emit 0x51
        __emit 0x50
        __emit 0x8d
        __emit 0x54
        __emit 0x24
        __emit 0x3c
        __emit 0x52
        __emit 0xe8
        __emit 0x66
        __emit 0x2e
        __emit 0xa6
        __emit 0xff
        __emit 0x8b
        __emit 0xac
        __emit 0x24
        __emit 0x2c
        __emit 0x01
        __emit 0x00
        __emit 0x00
        __emit 0x8b
        __emit 0x00
        __emit 0x8d
        __emit 0x8c
        __emit 0x24
        __emit 0x30
        __emit 0x01
        __emit 0x00
        __emit 0x00
        __emit 0x51
        __emit 0x55
        __emit 0x50
        __emit 0xc6
        __emit 0x84
        __emit 0x24
        __emit 0x30
        __emit 0x01
        __emit 0x00
        __emit 0x00
        __emit 0x02
        __emit 0xe8
        __emit 0xeb
        __emit 0x3a
        __emit 0xa4
        __emit 0xff
        __emit 0x8b
        __emit 0x4c
        __emit 0x24
        __emit 0x4c
        __emit 0x8b
        __emit 0x44
        __emit 0x24
        __emit 0x54
        __emit 0x83
        __emit 0xc4
        __emit 0x18
        __emit 0x2b
        __emit 0xc1
        __emit 0x85
        __emit 0xc9
        __emit 0xc6
        __emit 0x84
        __emit 0x24
        __emit 0x18
        __emit 0x01
        __emit 0x00
        __emit 0x00
        __emit 0x01
        __emit 0x74
        __emit 0x1c
        __emit 0x3d
        __emit 0x80
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x76
        __emit 0x0b
        __emit 0x51
        __emit 0xe8
        __emit 0x44
        __emit 0x53
        __emit 0x2b
        __emit 0x00
        __emit 0x83
        __emit 0xc4
        __emit 0x04
        __emit 0xeb
        __emit 0x0a
        __emit 0x50
        __emit 0x51
        __emit 0xe8
        __emit 0x78
        __emit 0x1a
        __emit 0x26
        __emit 0x00
        __emit 0x83
        __emit 0xc4
        __emit 0x08
        __emit 0x8b
        __emit 0x4c
        __emit 0x24
        __emit 0x10
        __emit 0x8b
        __emit 0x44
        __emit 0x24
        __emit 0x18
        __emit 0x2b
        __emit 0xc1
        __emit 0x85
        __emit 0xc9
        __emit 0xc6
        __emit 0x84
        __emit 0x24
        __emit 0x18
        __emit 0x01
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x74
        __emit 0x1c
        __emit 0x3d
        __emit 0x80
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x76
        __emit 0x0b
        __emit 0x51
        __emit 0xe8
        __emit 0x12
        __emit 0x53
        __emit 0x2b
        __emit 0x00
        __emit 0x83
        __emit 0xc4
        __emit 0x04
        __emit 0xeb
        __emit 0x0a
        __emit 0x50
        __emit 0x51
        __emit 0xe8
        __emit 0x46
        __emit 0x1a
        __emit 0x26
        __emit 0x00
        __emit 0x83
        __emit 0xc4
        __emit 0x08
        __emit 0x8b
        __emit 0x4c
        __emit 0x24
        __emit 0x1c
        __emit 0x8b
        __emit 0x44
        __emit 0x24
        __emit 0x24
        __emit 0x2b
        __emit 0xc1
        __emit 0x85
        __emit 0xc9
        __emit 0xc7
        __emit 0x84
        __emit 0x24
        __emit 0x18
        __emit 0x01
        __emit 0x00
        __emit 0x00
        __emit 0xff
        __emit 0xff
        __emit 0xff
        __emit 0xff
        __emit 0x74
        __emit 0x1c
        __emit 0x3d
        __emit 0x80
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x76
        __emit 0x0b
        __emit 0x51
        __emit 0xe8
        __emit 0xdd
        __emit 0x52
        __emit 0x2b
        __emit 0x00
        __emit 0x83
        __emit 0xc4
        __emit 0x04
        __emit 0xeb
        __emit 0x0a
        __emit 0x50
        __emit 0x51
        __emit 0xe8
        __emit 0x11
        __emit 0x1a
        __emit 0x26
        __emit 0x00
        __emit 0x83
        __emit 0xc4
        __emit 0x08
        __emit 0x8d
        __emit 0x94
        __emit 0x24
        __emit 0x24
        __emit 0x01
        __emit 0x00
        __emit 0x00
        __emit 0x52
        __emit 0x55
        __emit 0x68
        __emit 0x54
        __emit 0xf9
        __emit 0x10
        __emit 0x01
        __emit 0xe8
        __emit 0x3c
        __emit 0x3a
        __emit 0xa4
        __emit 0xff
        __emit 0x83
        __emit 0xc4
        __emit 0x0c
        __emit 0x6a
        __emit 0x01
        __emit 0x6a
        __emit 0x10
        __emit 0x8d
        __emit 0x4c
        __emit 0x24
        __emit 0x48
        __emit 0xe8
        __emit 0xda
        __emit 0x16
        __emit 0xa6
        __emit 0xff
        __emit 0x8b
        __emit 0x46
        __emit 0x7c
        __emit 0x83
        __emit 0xf8
        __emit 0x01
        __emit 0xc7
        __emit 0x84
        __emit 0x24
        __emit 0x18
        __emit 0x01
        __emit 0x00
        __emit 0x00
        __emit 0x03
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x74
        __emit 0x22
        __emit 0x8b
        __emit 0x8c
        __emit 0x24
        __emit 0x24
        __emit 0x01
        __emit 0x00
        __emit 0x00
        __emit 0x8d
        __emit 0x04
        __emit 0x85
        __emit 0x08
        __emit 0x02
        __emit 0x11
        __emit 0x01
        __emit 0x50
        __emit 0x68
        __emit 0x40
        __emit 0x16
        __emit 0x08
        __emit 0x01
        __emit 0x51
        __emit 0x8d
        __emit 0x54
        __emit 0x24
        __emit 0x4c
        __emit 0x52
        __emit 0xe8
        __emit 0xcc
        __emit 0x34
        __emit 0xa5
        __emit 0xff
        __emit 0x83
        __emit 0xc4
        __emit 0x10
        __emit 0x8a
        __emit 0x4e
        __emit 0x04
        __emit 0x84
        __emit 0xc9
        __emit 0x8d
        __emit 0x46
        __emit 0x04
        __emit 0x74
        __emit 0x1b
        __emit 0x50
        __emit 0x8b
        __emit 0x84
        __emit 0x24
        __emit 0x28
        __emit 0x01
        __emit 0x00
        __emit 0x00
        __emit 0x68
        __emit 0x38
        __emit 0xfb
        __emit 0x10
        __emit 0x01
        __emit 0x50
        __emit 0x8d
        __emit 0x4c
        __emit 0x24
        __emit 0x4c
        __emit 0x51
        __emit 0xe8
        __emit 0x4f
        __emit 0x48
        __emit 0xa3
        __emit 0xff
        __emit 0x83
        __emit 0xc4
        __emit 0x10
        __emit 0x8b
        __emit 0x46
        __emit 0x08
        __emit 0x83
        __emit 0xf8
        __emit 0x01
        __emit 0x74
        __emit 0x22
        __emit 0x8d
        __emit 0x14
        __emit 0x85
        __emit 0x80
        __emit 0x01
        __emit 0x11
        __emit 0x01
        __emit 0x8b
        __emit 0x84
        __emit 0x24
        __emit 0x24
        __emit 0x01
        __emit 0x00
        __emit 0x00
        __emit 0x52
        __emit 0x68
        __emit 0x90
        __emit 0x27
        __emit 0x0f
        __emit 0x01
        __emit 0x50
        __emit 0x8d
        __emit 0x4c
        __emit 0x24
        __emit 0x4c
        __emit 0x51
        __emit 0xe8
        __emit 0x7d
        __emit 0x34
        __emit 0xa5
        __emit 0xff
        __emit 0x83
        __emit 0xc4
        __emit 0x10
        __emit 0x8b
        __emit 0x46
        __emit 0x0c
        __emit 0x83
        __emit 0xf8
        __emit 0x01
        __emit 0x74
        __emit 0x22
        __emit 0x8d
        __emit 0x14
        __emit 0x85
        __emit 0xb0
        __emit 0x01
        __emit 0x11
        __emit 0x01
        __emit 0x8b
        __emit 0x84
        __emit 0x24
        __emit 0x24
        __emit 0x01
        __emit 0x00
        __emit 0x00
        __emit 0x52
        __emit 0x68
        __emit 0xdc
        __emit 0x0d
        __emit 0x08
        __emit 0x01
        __emit 0x50
        __emit 0x8d
        __emit 0x4c
        __emit 0x24
        __emit 0x4c
        __emit 0x51
        __emit 0xe8
        __emit 0x53
        __emit 0x34
        __emit 0xa5
        __emit 0xff
        __emit 0x83
        __emit 0xc4
        __emit 0x10
        __emit 0x8b
        __emit 0x84
        __emit 0x24
        __emit 0x24
        __emit 0x01
        __emit 0x00
        __emit 0x00
        __emit 0x8d
        __emit 0x56
        __emit 0x10
        __emit 0x52
        __emit 0x68
        __emit 0x28
        __emit 0xfb
        __emit 0x10
        __emit 0x01
        __emit 0x50
        __emit 0x8d
        __emit 0x4c
        __emit 0x24
        __emit 0x4c
        __emit 0x51
        __emit 0xe8
        __emit 0x25
        __emit 0x89
        __emit 0xa6
        __emit 0xff
        __emit 0x8b
        __emit 0x46
        __emit 0x68
        __emit 0x8d
        __emit 0x4e
        __emit 0x68
        __emit 0x83
        __emit 0xc4
        __emit 0x10
        __emit 0x85
        __emit 0xc0
        __emit 0x74
        __emit 0x3d
        __emit 0x66
        __emit 0x83
        __emit 0x78
        __emit 0x04
        __emit 0x00
        __emit 0x74
        __emit 0x36
        __emit 0x8b
        __emit 0x94
        __emit 0x24
        __emit 0x24
        __emit 0x01
        __emit 0x00
        __emit 0x00
        __emit 0x51
        __emit 0x68
        __emit 0x18
        __emit 0xfb
        __emit 0x10
        __emit 0x01
        __emit 0x52
        __emit 0x8d
        __emit 0x44
        __emit 0x24
        __emit 0x4c
        __emit 0x50
        __emit 0xe8
        __emit 0xf9
        __emit 0x88
        __emit 0xa6
        __emit 0xff
        __emit 0x8b
        __emit 0x94
        __emit 0x24
        __emit 0x34
        __emit 0x01
        __emit 0x00
        __emit 0x00
        __emit 0x8d
        __emit 0x4e
        __emit 0x6c
        __emit 0x51
        __emit 0x68
        __emit 0x04
        __emit 0xfb
        __emit 0x10
        __emit 0x01
        __emit 0x52
        __emit 0x8d
        __emit 0x44
        __emit 0x24
        __emit 0x5c
        __emit 0x50
        __emit 0xe8
        __emit 0xcf
        __emit 0xb5
        __emit 0xa6
        __emit 0xff
        __emit 0x83
        __emit 0xc4
        __emit 0x20
        __emit 0x8b
        __emit 0x46
        __emit 0x78
        __emit 0x85
        __emit 0xc0
        __emit 0x8d
        __emit 0x4e
        __emit 0x78
        __emit 0x74
        __emit 0x22
        __emit 0x66
        __emit 0x83
        __emit 0x78
        __emit 0x04
        __emit 0x00
        __emit 0x74
        __emit 0x1b
        __emit 0x51
        __emit 0x8b
        __emit 0x8c
        __emit 0x24
        __emit 0x28
        __emit 0x01
        __emit 0x00
        __emit 0x00
        __emit 0x68
        __emit 0xe4
        __emit 0xfa
        __emit 0x10
        __emit 0x01
        __emit 0x51
        __emit 0x8d
        __emit 0x54
        __emit 0x24
        __emit 0x4c
        __emit 0x52
        __emit 0xe8
        __emit 0xb2
        __emit 0x88
        __emit 0xa6
        __emit 0xff
        __emit 0x83
        __emit 0xc4
        __emit 0x10
        __emit 0xd9
        __emit 0x05
        __emit 0x50
        __emit 0x53
        __emit 0x07
        __emit 0x01
        __emit 0x8d
        __emit 0x4e
        __emit 0x14
        __emit 0xd9
        __emit 0x41
        __emit 0x04
        __emit 0xda
        __emit 0xe9
        __emit 0xdf
        __emit 0xe0
        __emit 0xf6
        __emit 0xc4
        __emit 0x44
        __emit 0x7a
        __emit 0x12
        __emit 0xd9
        __emit 0x05
        __emit 0x50
        __emit 0x53
        __emit 0x07
        __emit 0x01
        __emit 0xd9
        __emit 0x41
        __emit 0x08
        __emit 0xda
        __emit 0xe9
        __emit 0xdf
        __emit 0xe0
        __emit 0xf6
        __emit 0xc4
        __emit 0x44
        __emit 0x7b
        __emit 0x1b
        __emit 0x8b
        __emit 0x84
        __emit 0x24
        __emit 0x24
        __emit 0x01
        __emit 0x00
        __emit 0x00
        __emit 0x51
        __emit 0x68
        __emit 0xec
        __emit 0x26
        __emit 0x0f
        __emit 0x01
        __emit 0x50
        __emit 0x8d
        __emit 0x4c
        __emit 0x24
        __emit 0x4c
        __emit 0x51
        __emit 0xe8
        __emit 0x01
        __emit 0x66
        __emit 0xa6
        __emit 0xff
        __emit 0x83
        __emit 0xc4
        __emit 0x10
        __emit 0x8b
        __emit 0x4e
        __emit 0x20
        __emit 0x85
        __emit 0xc9
        __emit 0x8d
        __emit 0x46
        __emit 0x20
        __emit 0x74
        __emit 0x1b
        __emit 0x8b
        __emit 0x94
        __emit 0x24
        __emit 0x24
        __emit 0x01
        __emit 0x00
        __emit 0x00
        __emit 0x50
        __emit 0x68
        __emit 0xd0
        __emit 0xfa
        __emit 0x10
        __emit 0x01
        __emit 0x52
        __emit 0x8d
        __emit 0x44
        __emit 0x24
        __emit 0x4c
        __emit 0x50
        __emit 0xe8
        __emit 0x00
        __emit 0x4d
        __emit 0xa5
        __emit 0xff
        __emit 0x83
        __emit 0xc4
        __emit 0x10
        __emit 0x8b
        __emit 0x4e
        __emit 0x24
        __emit 0x85
        __emit 0xc9
        __emit 0x8d
        __emit 0x46
        __emit 0x24
        __emit 0x74
        __emit 0x1b
        __emit 0x8b
        __emit 0x8c
        __emit 0x24
        __emit 0x24
        __emit 0x01
        __emit 0x00
        __emit 0x00
        __emit 0x50
        __emit 0x68
        __emit 0xc4
        __emit 0xfa
        __emit 0x10
        __emit 0x01
        __emit 0x51
        __emit 0x8d
        __emit 0x54
        __emit 0x24
        __emit 0x4c
        __emit 0x52
        __emit 0xe8
        __emit 0xdb
        __emit 0x4c
        __emit 0xa5
        __emit 0xff
        __emit 0x83
        __emit 0xc4
        __emit 0x10
        __emit 0xd9
        __emit 0x05
        __emit 0x50
        __emit 0x53
        __emit 0x07
        __emit 0x01
        __emit 0x8d
        __emit 0x4e
        __emit 0x28
        __emit 0xd9
        __emit 0x41
        __emit 0x04
        __emit 0xda
        __emit 0xe9
        __emit 0xdf
        __emit 0xe0
        __emit 0xf6
        __emit 0xc4
        __emit 0x44
        __emit 0x7a
        __emit 0x12
        __emit 0xd9
        __emit 0x05
        __emit 0x50
        __emit 0x53
        __emit 0x07
        __emit 0x01
        __emit 0xd9
        __emit 0x41
        __emit 0x08
        __emit 0xda
        __emit 0xe9
        __emit 0xdf
        __emit 0xe0
        __emit 0xf6
        __emit 0xc4
        __emit 0x44
        __emit 0x7b
        __emit 0x1b
        __emit 0x8b
        __emit 0x84
        __emit 0x24
        __emit 0x24
        __emit 0x01
        __emit 0x00
        __emit 0x00
        __emit 0x51
        __emit 0x68
        __emit 0x08
        __emit 0xe3
        __emit 0x0e
        __emit 0x01
        __emit 0x50
        __emit 0x8d
        __emit 0x4c
        __emit 0x24
        __emit 0x4c
        __emit 0x51
        __emit 0xe8
        __emit 0x75
        __emit 0x65
        __emit 0xa6
        __emit 0xff
        __emit 0x83
        __emit 0xc4
        __emit 0x10
        __emit 0xd9
        __emit 0x05
        __emit 0x50
        __emit 0x53
        __emit 0x07
        __emit 0x01
        __emit 0x8d
        __emit 0x4e
        __emit 0x34
        __emit 0xd9
        __emit 0x41
        __emit 0x04
        __emit 0xda
        __emit 0xe9
        __emit 0xdf
        __emit 0xe0
        __emit 0xf6
        __emit 0xc4
        __emit 0x44
        __emit 0x7a
        __emit 0x12
        __emit 0xd9
        __emit 0x05
        __emit 0x50
        __emit 0x53
        __emit 0x07
        __emit 0x01
        __emit 0xd9
        __emit 0x41
        __emit 0x08
        __emit 0xda
        __emit 0xe9
        __emit 0xdf
        __emit 0xe0
        __emit 0xf6
        __emit 0xc4
        __emit 0x44
        __emit 0x7b
        __emit 0x1b
        __emit 0x8b
        __emit 0x94
        __emit 0x24
        __emit 0x24
        __emit 0x01
        __emit 0x00
        __emit 0x00
        __emit 0x51
        __emit 0x68
        __emit 0xb4
        __emit 0xfa
        __emit 0x10
        __emit 0x01
        __emit 0x52
        __emit 0x8d
        __emit 0x44
        __emit 0x24
        __emit 0x4c
        __emit 0x50
        __emit 0xe8
        __emit 0x33
        __emit 0x65
        __emit 0xa6
        __emit 0xff
        __emit 0x83
        __emit 0xc4
        __emit 0x10
        __emit 0xd9
        __emit 0x05
        __emit 0x50
        __emit 0x53
        __emit 0x07
        __emit 0x01
        __emit 0x8d
        __emit 0x4e
        __emit 0x44
        __emit 0xd9
        __emit 0x41
        __emit 0x04
        __emit 0xda
        __emit 0xe9
        __emit 0xdf
        __emit 0xe0
        __emit 0xf6
        __emit 0xc4
        __emit 0x44
        __emit 0x7a
        __emit 0x12
        __emit 0xd9
        __emit 0x05
        __emit 0x50
        __emit 0x53
        __emit 0x07
        __emit 0x01
        __emit 0xd9
        __emit 0x41
        __emit 0x08
        __emit 0xda
        __emit 0xe9
        __emit 0xdf
        __emit 0xe0
        __emit 0xf6
        __emit 0xc4
        __emit 0x44
        __emit 0x7b
        __emit 0x1b
        __emit 0x51
        __emit 0x8b
        __emit 0x8c
        __emit 0x24
        __emit 0x28
        __emit 0x01
        __emit 0x00
        __emit 0x00
        __emit 0x68
        __emit 0xa4
        __emit 0xfa
        __emit 0x10
        __emit 0x01
        __emit 0x51
        __emit 0x8d
        __emit 0x54
        __emit 0x24
        __emit 0x4c
        __emit 0x52
        __emit 0xe8
        __emit 0xf1
        __emit 0x64
        __emit 0xa6
        __emit 0xff
        __emit 0x83
        __emit 0xc4
        __emit 0x10
        __emit 0xd9
        __emit 0x05
        __emit 0x50
        __emit 0x53
        __emit 0x07
        __emit 0x01
        __emit 0x8d
        __emit 0x4e
        __emit 0x50
        __emit 0xd9
        __emit 0x41
        __emit 0x04
        __emit 0xda
        __emit 0xe9
        __emit 0xdf
        __emit 0xe0
        __emit 0xf6
        __emit 0xc4
        __emit 0x44
        __emit 0x7a
        __emit 0x12
        __emit 0xd9
        __emit 0x05
        __emit 0x50
        __emit 0x53
        __emit 0x07
        __emit 0x01
        __emit 0xd9
        __emit 0x41
        __emit 0x08
        __emit 0xda
        __emit 0xe9
        __emit 0xdf
        __emit 0xe0
        __emit 0xf6
        __emit 0xc4
        __emit 0x44
        __emit 0x7b
        __emit 0x1b
        __emit 0x8b
        __emit 0x84
        __emit 0x24
        __emit 0x24
        __emit 0x01
        __emit 0x00
        __emit 0x00
        __emit 0x51
        __emit 0x68
        __emit 0x88
        __emit 0x31
        __emit 0x0f
        __emit 0x01
        __emit 0x50
        __emit 0x8d
        __emit 0x4c
        __emit 0x24
        __emit 0x4c
        __emit 0x51
        __emit 0xe8
        __emit 0xaf
        __emit 0x64
        __emit 0xa6
        __emit 0xff
        __emit 0x83
        __emit 0xc4
        __emit 0x10
        __emit 0xd9
        __emit 0x05
        __emit 0x50
        __emit 0x53
        __emit 0x07
        __emit 0x01
        __emit 0x8d
        __emit 0x4e
        __emit 0x5c
        __emit 0xd9
        __emit 0x41
        __emit 0x04
        __emit 0xda
        __emit 0xe9
        __emit 0xdf
        __emit 0xe0
        __emit 0xf6
        __emit 0xc4
        __emit 0x44
        __emit 0x7a
        __emit 0x12
        __emit 0xd9
        __emit 0x05
        __emit 0x50
        __emit 0x53
        __emit 0x07
        __emit 0x01
        __emit 0xd9
        __emit 0x41
        __emit 0x08
        __emit 0xda
        __emit 0xe9
        __emit 0xdf
        __emit 0xe0
        __emit 0xf6
        __emit 0xc4
        __emit 0x44
        __emit 0x7b
        __emit 0x1b
        __emit 0x8b
        __emit 0x94
        __emit 0x24
        __emit 0x24
        __emit 0x01
        __emit 0x00
        __emit 0x00
        __emit 0x51
        __emit 0x68
        __emit 0xe8
        __emit 0x2d
        __emit 0x08
        __emit 0x01
        __emit 0x52
        __emit 0x8d
        __emit 0x44
        __emit 0x24
        __emit 0x4c
        __emit 0x50
        __emit 0xe8
        __emit 0x6d
        __emit 0x64
        __emit 0xa6
        __emit 0xff
        __emit 0x83
        __emit 0xc4
        __emit 0x10
        __emit 0x8a
        __emit 0x8e
        __emit 0x80
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x84
        __emit 0xc9
        __emit 0x8d
        __emit 0x86
        __emit 0x80
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x74
        __emit 0x1b
        __emit 0x8b
        __emit 0x8c
        __emit 0x24
        __emit 0x24
        __emit 0x01
        __emit 0x00
        __emit 0x00
        __emit 0x50
        __emit 0x68
        __emit 0x90
        __emit 0xfa
        __emit 0x10
        __emit 0x01
        __emit 0x51
        __emit 0x8d
        __emit 0x54
        __emit 0x24
        __emit 0x4c
        __emit 0x52
        __emit 0xe8
        __emit 0x69
        __emit 0x45
        __emit 0xa3
        __emit 0xff
        __emit 0x83
        __emit 0xc4
        __emit 0x10
        __emit 0x8a
        __emit 0x8e
        __emit 0x81
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x84
        __emit 0xc9
        __emit 0x8d
        __emit 0x86
        __emit 0x81
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x74
        __emit 0x1b
        __emit 0x50
        __emit 0x8b
        __emit 0x84
        __emit 0x24
        __emit 0x28
        __emit 0x01
        __emit 0x00
        __emit 0x00
        __emit 0x68
        __emit 0x74
        __emit 0xfa
        __emit 0x10
        __emit 0x01
        __emit 0x50
        __emit 0x8d
        __emit 0x4c
        __emit 0x24
        __emit 0x4c
        __emit 0x51
        __emit 0xe8
        __emit 0x3e
        __emit 0x45
        __emit 0xa3
        __emit 0xff
        __emit 0x83
        __emit 0xc4
        __emit 0x10
        __emit 0x8a
        __emit 0x8e
        __emit 0x82
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x84
        __emit 0xc9
        __emit 0x8d
        __emit 0x86
        __emit 0x82
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x74
        __emit 0x1b
        __emit 0x8b
        __emit 0x94
        __emit 0x24
        __emit 0x24
        __emit 0x01
        __emit 0x00
        __emit 0x00
        __emit 0x50
        __emit 0x68
        __emit 0x54
        __emit 0xfa
        __emit 0x10
        __emit 0x01
        __emit 0x52
        __emit 0x8d
        __emit 0x44
        __emit 0x24
        __emit 0x4c
        __emit 0x50
        __emit 0xe8
        __emit 0x13
        __emit 0x45
        __emit 0xa3
        __emit 0xff
        __emit 0x83
        __emit 0xc4
        __emit 0x10
        __emit 0x8a
        __emit 0x8e
        __emit 0x83
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x84
        __emit 0xc9
        __emit 0x8d
        __emit 0x86
        __emit 0x83
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x74
        __emit 0x1b
        __emit 0x8b
        __emit 0x8c
        __emit 0x24
        __emit 0x24
        __emit 0x01
        __emit 0x00
        __emit 0x00
        __emit 0x50
        __emit 0x68
        __emit 0x40
        __emit 0xfa
        __emit 0x10
        __emit 0x01
        __emit 0x51
        __emit 0x8d
        __emit 0x54
        __emit 0x24
        __emit 0x4c
        __emit 0x52
        __emit 0xe8
        __emit 0xe8
        __emit 0x44
        __emit 0xa3
        __emit 0xff
        __emit 0x83
        __emit 0xc4
        __emit 0x10
        __emit 0x8d
        __emit 0x44
        __emit 0x24
        __emit 0x28
        __emit 0x50
        __emit 0x8d
        __emit 0x4c
        __emit 0x24
        __emit 0x44
        __emit 0xe8
        __emit 0x52
        __emit 0xfa
        __emit 0xa4
        __emit 0xff
        __emit 0x8b
        __emit 0x08
        __emit 0x8b
        __emit 0x40
        __emit 0x04
        __emit 0x8b
        __emit 0x55
        __emit 0x00
        __emit 0x2b
        __emit 0xc1
        __emit 0x50
        __emit 0x51
        __emit 0x8b
        __emit 0xcd
        __emit 0xc6
        __emit 0x84
        __emit 0x24
        __emit 0x20
        __emit 0x01
        __emit 0x00
        __emit 0x00
        __emit 0x04
        __emit 0xff
        __emit 0x52
        __emit 0x10
        __emit 0x8b
        __emit 0x4c
        __emit 0x24
        __emit 0x28
        __emit 0x8b
        __emit 0x44
        __emit 0x24
        __emit 0x30
        __emit 0x2b
        __emit 0xc1
        __emit 0x85
        __emit 0xc9
        __emit 0xc6
        __emit 0x84
        __emit 0x24
        __emit 0x18
        __emit 0x01
        __emit 0x00
        __emit 0x00
        __emit 0x03
        __emit 0x74
        __emit 0x1c
        __emit 0x3d
        __emit 0x80
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x76
        __emit 0x0b
        __emit 0x51
        __emit 0xe8
        __emit 0xa0
        __emit 0x4e
        __emit 0x2b
        __emit 0x00
        __emit 0x83
        __emit 0xc4
        __emit 0x04
        __emit 0xeb
        __emit 0x0a
        __emit 0x50
        __emit 0x51
        __emit 0xe8
        __emit 0xd4
        __emit 0x15
        __emit 0x26
        __emit 0x00
        __emit 0x83
        __emit 0xc4
        __emit 0x08
        __emit 0x8d
        __emit 0x8c
        __emit 0x24
        __emit 0x24
        __emit 0x01
        __emit 0x00
        __emit 0x00
        __emit 0x51
        __emit 0x55
        __emit 0xe8
        __emit 0x5f
        __emit 0x91
        __emit 0xa7
        __emit 0xff
        __emit 0x8b
        __emit 0x8e
        __emit 0xa0
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x8b
        __emit 0xbc
        __emit 0x24
        __emit 0x2c
        __emit 0x01
        __emit 0x00
        __emit 0x00
        __emit 0x83
        __emit 0xc4
        __emit 0x08
        __emit 0x85
        __emit 0xc9
        __emit 0x74
        __emit 0x07
        __emit 0x8b
        __emit 0x11
        __emit 0x57
        __emit 0x55
        __emit 0xff
        __emit 0x52
        __emit 0x0c
        __emit 0x8b
        __emit 0x8e
        __emit 0xa4
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x85
        __emit 0xc9
        __emit 0x74
        __emit 0x07
        __emit 0x8b
        __emit 0x01
        __emit 0x57
        __emit 0x55
        __emit 0xff
        __emit 0x50
        __emit 0x0c
        __emit 0x8b
        __emit 0x8e
        __emit 0xa8
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x85
        __emit 0xc9
        __emit 0x74
        __emit 0x07
        __emit 0x8b
        __emit 0x11
        __emit 0x57
        __emit 0x55
        __emit 0xff
        __emit 0x52
        __emit 0x0c
        __emit 0x57
        __emit 0x55
        __emit 0x8d
        __emit 0x8e
        __emit 0xac
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0xe8
        __emit 0xa5
        __emit 0x30
        __emit 0xa5
        __emit 0xff
        __emit 0x8d
        __emit 0x84
        __emit 0x24
        __emit 0x24
        __emit 0x01
        __emit 0x00
        __emit 0x00
        __emit 0x50
        __emit 0x55
        __emit 0xe8
        __emit 0x07
        __emit 0x91
        __emit 0xa7
        __emit 0xff
        __emit 0x83
        __emit 0xc4
        __emit 0x08
        __emit 0x8d
        __emit 0x8c
        __emit 0x24
        __emit 0xb0
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0xc7
        __emit 0x84
        __emit 0x24
        __emit 0x18
        __emit 0x01
        __emit 0x00
        __emit 0x00
        __emit 0xff
        __emit 0xff
        __emit 0xff
        __emit 0xff
        __emit 0xe8
        __emit 0xdb
        __emit 0xc7
        __emit 0xa5
        __emit 0xff
        __emit 0x8d
        __emit 0x8c
        __emit 0x24
        __emit 0xb0
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0xc7
        __emit 0x84
        __emit 0x24
        __emit 0xb0
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0xc4
        __emit 0xeb
        __emit 0x12
        __emit 0x01
        __emit 0xe8
        __emit 0x7a
        __emit 0x26
        __emit 0x27
        __emit 0x00
        __emit 0x8b
        __emit 0x8c
        __emit 0x24
        __emit 0x10
        __emit 0x01
        __emit 0x00
        __emit 0x00
        __emit 0x5f
        __emit 0x5e
        __emit 0x5d
        __emit 0x64
        __emit 0x89
        __emit 0x0d
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x00
        __emit 0x81
        __emit 0xc4
        __emit 0x10
        __emit 0x01
        __emit 0x00
        __emit 0x00
        __emit 0xc2
        __emit 0x08
        __emit 0x00
    }
}

// ?writeINI@PointEmissionVolumeModuleTemplate@FXParticleSystem@@UBEXAAVFile@@I@Z
void PointEmissionVolumeModuleTemplate::writeINI(File &file, unsigned int flags) const
{
    typedef _STL::basic_string<char, _STL::char_traits<char>, _STL::allocator<char> > StreamText;
    typedef BfmeNarrowStreamText StreamText;
    typedef void (__cdecl *BaseWriteFunction)(const void *self, File *file, unsigned int *flags);
    typedef void (__cdecl *FinishWriteFunction)(File *file, unsigned int *flags);

    reinterpret_cast<BaseWriteFunction>(b_005f8b40)(this, &file, &flags);

    _STL::basic_ostringstream<char, _STL::char_traits<char>, _STL::allocator<char> > stream(0x10);
    U1ByteFlagged *isHollowSetting = (U1ByteFlagged *)((unsigned char *)this + 0x0c);
    if (isHollowSetting->m_flag)
        u1Do_005C7410((void *)&stream, (void *)flags, ( void *)g_01113A7C, isHollowSetting);

    {
        writeStreamText(file,
            ((Rva005CB9F0StreamText *)((unsigned char *)&stream))->getText());
    }
    reinterpret_cast<FinishWriteFunction>(b_005ee1d0)(&file, &flags);
}
// ?writeINI@QuadDrawModuleTemplate@FXParticleSystem@@UBEXAAVFile@@I@Z
void QuadDrawModuleTemplate::writeINI(File &file, unsigned int flags) const
{
    writeDrawTemplateBase(this, file, &flags);
    writeDrawInfo(file, &flags);
}

// ?writeINI@RenderObjectDrawModuleTemplate@FXParticleSystem@@UBEXAAVFile@@I@Z
void RenderObjectDrawModuleTemplate::writeINI(File &file, unsigned int flags) const
{
    typedef _STL::basic_string<char, _STL::char_traits<char>, _STL::allocator<char> > StreamText;
    typedef BfmeNarrowStreamText StreamText;
    typedef void (__cdecl *FinishWriteFunction)(File *file, unsigned int *flags);

    writeDrawTemplateBase(this, file, &flags);

    _STL::basic_ostringstream<char, _STL::char_traits<char>, _STL::allocator<char> > stream(0x10);
    U1ByteFlagged *multiRenderObjects = (U1ByteFlagged *)((unsigned char *)this + 0x14);
    if (multiRenderObjects->m_flag)
        u1Do_005C7410((void *)&stream, (void *)flags, ( void *)g_01113894, multiRenderObjects);

    U1CountedHolder *renderGroup1 = (U1CountedHolder *)((unsigned char *)this + 0x18);
    U1Counted *item1 = renderGroup1->m_item;
    if (item1 != 0 && item1->m_count != 0)
        u1Do_005C71F0((void *)&stream, (void *)flags, ( void *)g_01113884, renderGroup1);

    unsigned int *numObjects1 = (unsigned int *)((unsigned char *)this + 0x1c);
    if (*numObjects1 != 0)
        u4Then005F7A30((INI *)&stream, (void *)flags, ( void *)g_01113874, numObjects1);

    float *percent1 = (float *)((unsigned char *)this + 0x20);
    if (*percent1 != 0.0f)
        u4Next005F5120((INI *)&stream, (void *)flags, ( void *)g_01113868, percent1);

    unsigned int enum0 = *(unsigned int *)((unsigned char *)this + 0x24);
    if (enum0 != 8)
        u1Call_005C7110((void *)&stream, (void *)flags, ( void *)g_0111385C,
            (void **)((unsigned char *)&::g_rva01110180Names + enum0 * 4));

    U1CountedHolder *renderGroup2 = (U1CountedHolder *)((unsigned char *)this + 0x28);
    U1Counted *item4 = renderGroup2->m_item;
    if (item4 != 0 && item4->m_count != 0)
        u1Do_005C71F0((void *)&stream, (void *)flags, ( void *)g_0111384C, renderGroup2);

    unsigned int *numObjects2 = (unsigned int *)((unsigned char *)this + 0x2c);
    if (*numObjects2 != 0)
        u4Then005F7A30((INI *)&stream, (void *)flags, ( void *)g_0111383C, numObjects2);

    float *percent2 = (float *)((unsigned char *)this + 0x30);
    if (*percent2 != 0.0f)
        u4Next005F5120((INI *)&stream, (void *)flags, ( void *)g_01113830, percent2);

    unsigned int enum1 = *(unsigned int *)((unsigned char *)this + 0x34);
    if (enum1 != 8)
        u1Call_005C7110((void *)&stream, (void *)flags, ( void *)g_01113824,
            (void **)((unsigned char *)&::g_rva01110180Names + enum1 * 4));

    U1CountedHolder *renderGroup3 = (U1CountedHolder *)((unsigned char *)this + 0x38);
    U1Counted *item7 = renderGroup3->m_item;
    if (item7 != 0 && item7->m_count != 0)
        u1Do_005C71F0((void *)&stream, (void *)flags, ( void *)g_01113814, renderGroup3);

    unsigned int *numObjects3 = (unsigned int *)((unsigned char *)this + 0x3c);
    if (*numObjects3 != 0)
        u4Then005F7A30((INI *)&stream, (void *)flags, ( void *)g_01113804, numObjects3);

    float *percent3 = (float *)((unsigned char *)this + 0x40);
    if (*percent3 != 0.0f)
        u4Next005F5120((INI *)&stream, (void *)flags, ( void *)g_011137F8, percent3);

    unsigned int enum2 = *(unsigned int *)((unsigned char *)this + 0x44);
    if (enum2 != 8)
        u1Call_005C7110((void *)&stream, (void *)flags, ( void *)g_011137EC,
            (void **)((unsigned char *)&::g_rva01110180Names + enum2 * 4));

    U1ByteFlagged *sinkOnTerrainCollision = (U1ByteFlagged *)((unsigned char *)this + 0x0c);
    if (sinkOnTerrainCollision->m_flag)
        u1Do_005C7410((void *)&stream, (void *)flags, ( void *)g_011137D0, sinkOnTerrainCollision);

    float *sinkRate = (float *)((unsigned char *)this + 0x10);
    if (*sinkRate != 0.0f)
        u4Next005F5120((INI *)&stream, (void *)flags, ( void *)"SinkRate", sinkRate);

    {
        writeStreamText(file,
            ((Rva005CB9F0StreamText *)((unsigned char *)&stream))->getText());
    }
    reinterpret_cast<FinishWriteFunction>(b_005ee1d0)(&file, &flags);
}
// ?writeINI@RenderObjectUpdateModuleTemplate@FXParticleSystem@@UBEXAAVFile@@I@Z
void RenderObjectUpdateModuleTemplate::writeINI(File &file, unsigned int flags) const
{
    typedef _STL::basic_string<char, _STL::char_traits<char>, _STL::allocator<char> > StreamText;
    typedef BfmeNarrowStreamText StreamText;
    typedef void (__cdecl *BaseWriteFunction)(const void *self, File *file, unsigned int *flags);
    typedef void (__cdecl *FinishWriteFunction)(File *file, unsigned int *flags);

    reinterpret_cast<BaseWriteFunction>(b_005fff00)(this, &file, &flags);

    _STL::basic_ostringstream<char, _STL::char_traits<char>, _STL::allocator<char> > stream(0x10);
    U1Pair *startSizeX = (U1Pair *)((unsigned char *)this + 0x0c);
    if (startSizeX->m_x != 0.0f || startSizeX->m_y != 0.0f)
        u1Do_005C9030((void *)&stream, (void *)flags, ( void *)"StartSizeX", startSizeX);

    U1Pair *startSizeY = (U1Pair *)((unsigned char *)this + 0x18);
    if (startSizeY->m_x != 0.0f || startSizeY->m_y != 0.0f)
        u1Do_005C9030((void *)&stream, (void *)flags, ( void *)"StartSizeY", startSizeY);

    U1Pair *startSizeZ = (U1Pair *)((unsigned char *)this + 0x24);
    if (startSizeZ->m_x != 0.0f || startSizeZ->m_y != 0.0f)
        u1Do_005C9030((void *)&stream, (void *)flags, ( void *)"StartSizeZ", startSizeZ);

    U1Pair *sizeRateX = (U1Pair *)((unsigned char *)this + 0x30);
    if (sizeRateX->m_x != 0.0f || sizeRateX->m_y != 0.0f)
        u1Do_005C9030((void *)&stream, (void *)flags, ( void *)"SizeRateX", sizeRateX);

    U1Pair *sizeRateY = (U1Pair *)((unsigned char *)this + 0x3c);
    if (sizeRateY->m_x != 0.0f || sizeRateY->m_y != 0.0f)
        u1Do_005C9030((void *)&stream, (void *)flags, ( void *)"SizeRateY", sizeRateY);

    U1Pair *sizeRateZ = (U1Pair *)((unsigned char *)this + 0x48);
    if (sizeRateZ->m_x != 0.0f || sizeRateZ->m_y != 0.0f)
        u1Do_005C9030((void *)&stream, (void *)flags, ( void *)"SizeRateZ", sizeRateZ);

    U1Pair *sizeDampingX = (U1Pair *)((unsigned char *)this + 0x54);
    if (sizeDampingX->m_x != 0.0f || sizeDampingX->m_y != 0.0f)
        u1Do_005C9030((void *)&stream, (void *)flags, ( void *)"SizeDampingX", sizeDampingX);

    U1Pair *sizeDampingY = (U1Pair *)((unsigned char *)this + 0x60);
    if (sizeDampingY->m_x != 0.0f || sizeDampingY->m_y != 0.0f)
        u1Do_005C9030((void *)&stream, (void *)flags, ( void *)"SizeDampingY", sizeDampingY);

    U1Pair *sizeDampingZ = (U1Pair *)((unsigned char *)this + 0x6c);
    if (sizeDampingZ->m_x != 0.0f || sizeDampingZ->m_y != 0.0f)
        u1Do_005C9030((void *)&stream, (void *)flags, ( void *)"SizeDampingZ", sizeDampingZ);

    U1Pair *angleZ = (U1Pair *)((unsigned char *)this + 0x78);
    if (angleZ->m_x != 0.0f || angleZ->m_y != 0.0f)
        u1Do_005C9030((void *)&stream, (void *)flags, ( void *)"AngleZ", angleZ);

    U1Pair *angularRateZ = (U1Pair *)((unsigned char *)this + 0x84);
    if (angularRateZ->m_x != 0.0f || angularRateZ->m_y != 0.0f)
        u1Do_005C9030((void *)&stream, (void *)flags, ( void *)"AngularRateZ", angularRateZ);

    U1Pair *angularDamping = (U1Pair *)((unsigned char *)this + 0x90);
    if (angularDamping->m_x != 0.0f || angularDamping->m_y != 0.0f)
        u1Do_005C9030((void *)&stream, (void *)flags, ( void *)"AngularDamping", angularDamping);

    unsigned int rotation = *(unsigned int *)((unsigned char *)this + 0x9c);
    if (rotation != 1)
        u1Call_005C7110((void *)&stream, (void *)flags, ( void *)"Rotation",
            (void **)((unsigned char *)&RotationTypeNames + rotation * 4));

    {
        writeStreamText(file,
            ((Rva005CB9F0StreamText *)((unsigned char *)&stream))->getText());
    }
    reinterpret_cast<FinishWriteFunction>(b_005ee1d0)(&file, &flags);
}
// ?writeINI@SphereEmissionVolumeModuleTemplate@FXParticleSystem@@UBEXAAVFile@@I@Z
void SphereEmissionVolumeModuleTemplate::writeINI(File &file, unsigned int flags) const
{
    typedef _STL::basic_string<char, _STL::char_traits<char>, _STL::allocator<char> > StreamText;
    typedef BfmeNarrowStreamText StreamText;
    typedef void (__cdecl *BaseWriteFunction)(const void *self, File *file, unsigned int *flags);
    typedef void (__cdecl *FinishWriteFunction)(File *file, unsigned int *flags);

    reinterpret_cast<BaseWriteFunction>(b_005f8b40)(this, &file, &flags);

    _STL::basic_ostringstream<char, _STL::char_traits<char>, _STL::allocator<char> > stream(0x10);
    U1ByteFlagged *isHollowSetting = (U1ByteFlagged *)((unsigned char *)this + 0x0c);
    if (isHollowSetting->m_flag)
        u1Do_005C7410((void *)&stream, (void *)flags, ( void *)g_01113A7C, isHollowSetting);

    float *radius = (float *)((unsigned char *)this + 0x10);
    if (*radius != 0.0f)
        u4Next005F5120((INI *)&stream, (void *)flags, ( void *)"Radius", radius);

    {
        writeStreamText(file,
            ((Rva005CB9F0StreamText *)((unsigned char *)&stream))->getText());
    }
    reinterpret_cast<FinishWriteFunction>(b_005ee1d0)(&file, &flags);
}
// ?writeINI@SphericalEmissionVelocityModuleTemplate@FXParticleSystem@@UBEXAAVFile@@I@Z
void SphericalEmissionVelocityModuleTemplate::writeINI(File &file, unsigned int flags) const
{
    typedef _STL::basic_string<char, _STL::char_traits<char>, _STL::allocator<char> > StreamText;
    typedef BfmeNarrowStreamText StreamText;
    typedef void (__cdecl *BaseWriteFunction)(const void *self, File *file, unsigned int *flags);
    typedef void (__cdecl *FinishWriteFunction)(File *file, unsigned int *flags);

    FXParticleSystem::Rva005F8FC0WriteVelocityHeader(this, &file, &flags);

    _STL::basic_ostringstream<char, _STL::char_traits<char>, _STL::allocator<char> > stream(0x10);
    U1Pair *speed = (U1Pair *)((unsigned char *)this + 0x0c);
    if (speed->m_x != 0.0f || speed->m_y != 0.0f)
        u1Do_005C9030((void *)&stream, (void *)flags, ( void *)g_0109D84C, speed);

    {
        writeStreamText(file,
            ((Rva005CB9F0StreamText *)((unsigned char *)&stream))->getText());
    }
    reinterpret_cast<FinishWriteFunction>(b_005ee1d0)(&file, &flags);
}
// ?writeINI@StreakDrawModuleTemplate@FXParticleSystem@@UBEXAAVFile@@I@Z
void StreakDrawModuleTemplate::writeINI(File &file, unsigned int flags) const
{
    writeDrawTemplateBase(this, file, &flags);
    writeDrawInfo(file, &flags);
}

// ?writeINI@TerrainCollisionModuleTemplate@FXParticleSystem@@UBEXAAVFile@@I@Z
void TerrainCollisionModuleTemplate::writeINI(File &file, unsigned int flags) const
{
    typedef _STL::basic_string<char, _STL::char_traits<char>, _STL::allocator<char> > StreamText;
    typedef BfmeNarrowStreamText StreamText;
    typedef void (__cdecl *BaseWriteFunction)(const void *self, File *file, unsigned int *flags);
    typedef void (__cdecl *FinishWriteFunction)(File *file, unsigned int *flags);

    reinterpret_cast<BaseWriteFunction>(::Rva005FCB60WriteBase)(this, &file, &flags);

    _STL::basic_ostringstream<char, _STL::char_traits<char>, _STL::allocator<char> > stream(0x10);
    u1Do_005C9030((void *)&stream, (void *)flags, ( void *)g_01114504,
        (U1Pair *)((unsigned char *)this + 0x14));
    u1Do_005C71F0((void *)&stream, (void *)flags, ( void *)g_01114434,
        (U1CountedHolder *)((unsigned char *)this + 0x10));
    u1Do_005C7410((void *)&stream, (void *)flags, ( void *)g_011144EC,
        (U1ByteFlagged *)((unsigned char *)this + 0x20));
    u1Do_005C7410((void *)&stream, (void *)flags, ( void *)"PerParticle",
        (U1ByteFlagged *)((unsigned char *)this + 0x08));
    u1Do_005C7410((void *)&stream, (void *)flags, ( void *)"KillAfterEvent",
        (U1ByteFlagged *)((unsigned char *)this + 0x09));

    {
        writeStreamText(file,
            ((Rva005CB9F0StreamText *)((unsigned char *)&stream))->getText());
    }
    reinterpret_cast<FinishWriteFunction>(b_005ee1d0)(&file, &flags);
}


} // namespace FXParticleSystem

extern void *g_vtbl_01110E60[1];
void j_00005b5f();
extern "C" void *__identifier("?g_vtbl_01110E60@@3PAPAXA")[1] =
{
    (void *)j_00005b5f
};

extern void *g_vtbl_01110E64[4];
void j_00024ce4();
void j_00048d5b();
void j_000347bb();
void j_0004748d();
extern "C" void *__identifier("?g_vtbl_01110E64@@3PAPAXA")[4] =
{
    (void *)j_00024ce4, (void *)j_00048d5b, (void *)j_000347bb, (void *)j_0004748d
};

extern void *g_vtbl_01110E8C[1];
void j_000245c8();
extern "C" void *const __identifier("?g_vtbl_01110E8C@@3PAPAXA")[1] =
{
    (void *)j_000245c8
};

void j_0000f673();
void j_0003aed1();
void j_00035198();
void j_0000e77d();
extern "C" void *__identifier("?g_vtbl_01112404@@3PAPAXA")[4] =
{
    (void *)j_0000f673, (void *)j_0003aed1, (void *)j_00035198, (void *)j_0000e77d
};

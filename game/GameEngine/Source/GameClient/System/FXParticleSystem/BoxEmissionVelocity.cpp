// Box emission-volume callback at retail RVA 0x005F86C0.
// The Box createModule body at 0x005E9060 installs callback vptr
// 0x01112358 at complete-object +0x18.  Its slot 0 is ILT VA
// 0x00414DE9 (ILT RVA 0x00014DE9), which reaches this body.  This is a view
// of that +0x18 callback subobject, not a complete Box object.
// cl: /DNDEBUG /MD /GX- /O2 /Ob2
#include <math.h>

extern const float g_rva01075350;
extern float g_bfmeDefaultBU;

struct Rva005F86C0Coord3DBase {
    float x;
    float y;
    float z;
};

class Rva005F86C0Coord3D : public Rva005F86C0Coord3DBase {
public:
    Rva005F86C0Coord3D(const Rva005F86C0Coord3D &that) {
        x = that.x;
        y = that.y;
        z = that.z;
    }
    ~Rva005F86C0Coord3D() {}

    __forceinline float length() const {
        return (float)sqrt(x * x + y * y + z * z);
    }
    __forceinline void normalize() {
        float len = length();
        if (len != g_rva01075350) {
            float inverse_length = g_bfmeDefaultBU / len;
            x *= inverse_length;
            y *= inverse_length;
            z *= inverse_length;
        }
    }
    __forceinline void scale(float value) {
        x *= value;
        y *= value;
        z *= value;
    }
};

// Address-qualified view of the virtual callback subobject at complete-object
// +0x18.  The final trailing argument is retained as an opaque unsigned word.
class Rva005F86C0BoxCallbackView {
public:
    virtual Rva005F86C0Coord3D Rva005F86C0Velocity(
        const Rva005F86C0Coord3D *position, float speed, unsigned int trailing);
};

Rva005F86C0Coord3D Rva005F86C0BoxCallbackView::Rva005F86C0Velocity(
    const Rva005F86C0Coord3D *position, float speed, unsigned int)
{
    Rva005F86C0Coord3D velocity = *position;
    velocity.normalize();
    velocity.scale(speed);
    return velocity;
}

// Globals this unit owns, read from the retail image.
extern "C" void __identifier("??_E?$ConcreteModuleTemplate@V?$DefaultModuleTag@$01@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?clone@?$ConcreteModuleTemplate@V?$DefaultModuleTag@$01@FXParticleSystem@@@FXParticleSystem@@UBEPAV?$DefaultModuleTemplate@$01@2@XZ")() throw(...);
extern "C" void __identifier("?createModule@?$ConcreteModuleTemplate@V?$DefaultModuleTag@$01@FXParticleSystem@@@FXParticleSystem@@QAEPAV?$DefaultModule@$01@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z")() throw(...);
extern "C" void __identifier("?writeINI@?$DefaultModuleTemplate@$01@FXParticleSystem@@UBEXAAVFile@@I@Z")() throw(...);
extern "C" void __identifier("?getClass@?$ConcreteModuleTemplate@V?$DefaultModuleTag@$01@FXParticleSystem@@@FXParticleSystem@@UBEABV?$ConcreteModuleClass@V?$DefaultModuleTag@$01@FXParticleSystem@@@2@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005DD230@@W7AEXXZ")() throw(...);
extern "C" void __identifier("?LoadPostProcess@DefaultUpdateModuleInfo@FXParticleSystem@@UAEXXZ")() throw(...);
extern "C" void __identifier("?GetSnapshotName@DefaultUpdateModuleInfo@FXParticleSystem@@UAEPBDXZ")() throw(...);
extern "C" void __identifier("?DoXfer@DefaultUpdateModuleInfo@FXParticleSystem@@UAEXAAVXfer@@@Z")() throw(...);
extern "C" void __identifier("?handle@Rva005DD090@@W7AEXXZ")() throw(...);
extern "C" void __identifier("?LoadPostProcess@EmissionVolumeInfo@FXParticleSystem@@UAEXXZ")() throw(...);
extern "C" void __identifier("?GetSnapshotName@EmissionVolumeInfo@FXParticleSystem@@UAEPBDXZ")() throw(...);
extern "C" void __identifier("?DoXfer@EmissionVolumeInfo@FXParticleSystem@@UAEXAAVXfer@@@Z")() throw(...);
extern "C" void __identifier("??_E?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?BOX_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?BOX_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVBoxEmissionVolumeModule@2@VBoxEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?clone@?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?BOX_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?BOX_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVBoxEmissionVolumeModule@2@VBoxEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVBoxEmissionVolumeModuleTemplate@2@XZ")() throw(...);
extern "C" void __identifier("?createModule@?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?BOX_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?BOX_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVBoxEmissionVolumeModule@2@VBoxEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@QAEPAVBoxEmissionVolumeModule@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z")() throw(...);
extern "C" void __identifier("?writeINI@BoxEmissionVolumeModuleTemplate@FXParticleSystem@@UBEXAAVFile@@I@Z")() throw(...);
extern "C" void __identifier("?getClass@?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?BOX_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?BOX_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVBoxEmissionVolumeModule@2@VBoxEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UBEABV?$ConcreteModuleClass@V?$ModuleTag@$04$E?BOX_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?BOX_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVBoxEmissionVolumeModule@2@VBoxEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@2@XZ")() throw(...);
extern "C" void __identifier("??_E?$ConcreteModuleTemplate@V?$DefaultModuleTag@$06@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?clone@?$ConcreteModuleTemplate@V?$DefaultModuleTag@$06@FXParticleSystem@@@FXParticleSystem@@UBEPAV?$DefaultModuleTemplate@$06@2@XZ")() throw(...);
extern "C" void __identifier("?createModule@?$ConcreteModuleTemplate@V?$DefaultModuleTag@$06@FXParticleSystem@@@FXParticleSystem@@QAEPAV?$DefaultModule@$06@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z")() throw(...);
extern "C" void __identifier("?writeINI@?$DefaultModuleTemplate@$06@FXParticleSystem@@UBEXAAVFile@@I@Z")() throw(...);
extern "C" void __identifier("?handle@Rva005DD0D0@@W7AEXXZ")() throw(...);
extern "C" void __identifier("?LoadPostProcess@WindModuleInfo@FXParticleSystem@@UAEXXZ")() throw(...);
extern "C" void __identifier("?GetSnapshotName@WindModuleInfo@FXParticleSystem@@UAEPBDXZ")() throw(...);
extern "C" void __identifier("?DoXfer@WindModuleInfo@FXParticleSystem@@UAEXAAVXfer@@@Z")() throw(...);
extern "C" void __identifier("?getClass@?$ConcreteModuleTemplate@V?$DefaultModuleTag@$06@FXParticleSystem@@@FXParticleSystem@@UBEABV?$ConcreteModuleClass@V?$DefaultModuleTag@$06@FXParticleSystem@@@2@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005DD260@@W7AEXXZ")() throw(...);
extern "C" void __identifier("??_E?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?LINE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?LINE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVLineEmissionVolumeModule@2@VLineEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?clone@?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?LINE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?LINE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVLineEmissionVolumeModule@2@VLineEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVLineEmissionVolumeModuleTemplate@2@XZ")() throw(...);
extern "C" void __identifier("?createModule@?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?LINE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?LINE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVLineEmissionVolumeModule@2@VLineEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@QAEPAVLineEmissionVolumeModule@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z")() throw(...);
extern "C" void __identifier("?writeINI@LineEmissionVolumeModuleTemplate@FXParticleSystem@@UBEXAAVFile@@I@Z")() throw(...);
extern "C" void __identifier("?getClass@?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?LINE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?LINE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVLineEmissionVolumeModule@2@VLineEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UBEABV?$ConcreteModuleClass@V?$ModuleTag@$04$E?LINE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?LINE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVLineEmissionVolumeModule@2@VLineEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@2@XZ")() throw(...);
extern "C" void __identifier("?getClass@?$ConcreteModuleTemplate@V?$DefaultModuleTag@$00@FXParticleSystem@@@FXParticleSystem@@UBEABV?$ConcreteModuleClass@V?$DefaultModuleTag@$00@FXParticleSystem@@@2@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005DD0F0@@W7AEXXZ")() throw(...);
extern "C" void __identifier("?LoadPostProcess@DefaultAlphaModuleInfo@FXParticleSystem@@UAEXXZ")() throw(...);
extern "C" void __identifier("?GetSnapshotName@DefaultAlphaModuleInfo@FXParticleSystem@@UAEPBDXZ")() throw(...);
extern "C" void __identifier("?DoXfer@DefaultAlphaModuleInfo@FXParticleSystem@@UAEXAAVXfer@@@Z")() throw(...);
extern "C" void __identifier("?bfmeGoDLH@BfmeThingDLH@@QAEPAXE@Z")() throw(...);
extern "C" void __identifier("?clone@?$ConcreteModuleTemplate@V?$DefaultModuleTag@$00@FXParticleSystem@@@FXParticleSystem@@UBEPAV?$DefaultModuleTemplate@$00@2@XZ")() throw(...);
extern "C" void __identifier("?createModule@?$ConcreteModuleTemplate@V?$DefaultModuleTag@$00@FXParticleSystem@@@FXParticleSystem@@QAEPAV?$DefaultModule@$00@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z")() throw(...);
extern "C" void __identifier("?writeINI@?$DefaultModuleTemplate@$00@FXParticleSystem@@UBEXAAVFile@@I@Z")() throw(...);
extern "C" void __identifier("?handle@Rva005DD180@@W7AEXXZ")() throw(...);
extern "C" void __identifier("?LoadPostProcess@DefaultColorModuleInfo@FXParticleSystem@@UAEXXZ")() throw(...);
extern "C" void __identifier("?GetSnapshotName@DefaultColorModuleInfo@FXParticleSystem@@UAEPBDXZ")() throw(...);
extern "C" void __identifier("?DoXfer@DefaultColorModuleInfo@FXParticleSystem@@UAEXAAVXfer@@@Z")() throw(...);
extern "C" void __identifier("??_EPartitionCell@@QAEPAXI@Z")() throw(...);
extern "C" void __identifier("?clone@?$ConcreteModuleTemplate@V?$DefaultModuleTag@$0A@@FXParticleSystem@@@FXParticleSystem@@UBEPAV?$DefaultModuleTemplate@$0A@@2@XZ")() throw(...);
extern "C" void __identifier("?createModule@?$ConcreteModuleTemplate@V?$DefaultModuleTag@$0A@@FXParticleSystem@@@FXParticleSystem@@QAEPAV?$DefaultModule@$0A@@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z")() throw(...);
extern "C" void __identifier("?writeINI@?$DefaultModuleTemplate@$0A@@FXParticleSystem@@UBEXAAVFile@@I@Z")() throw(...);
extern "C" void __identifier("?getClass@?$ConcreteModuleTemplate@V?$DefaultModuleTag@$0A@@FXParticleSystem@@@FXParticleSystem@@UBEABV?$ConcreteModuleClass@V?$DefaultModuleTag@$0A@@FXParticleSystem@@@2@XZ")() throw(...);
extern "C" void __identifier("?getClass@?$ConcreteModuleTemplate@V?$DefaultModuleTag@$02@FXParticleSystem@@@FXParticleSystem@@UBEABV?$ConcreteModuleClass@V?$DefaultModuleTag@$02@FXParticleSystem@@@2@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005DD010@@W7AEXXZ")() throw(...);
extern "C" void __identifier("?LoadPostProcess@DefaultPhysicsModuleInfo@FXParticleSystem@@UAEXXZ")() throw(...);
extern "C" void __identifier("?GetSnapshotName@DefaultPhysicsModuleInfo@FXParticleSystem@@UAEPBDXZ")() throw(...);
extern "C" void __identifier("?DoXfer@DefaultPhysicsModuleInfo@FXParticleSystem@@UAEXAAVXfer@@@Z")() throw(...);
extern "C" void __identifier("??_E?$ConcreteModuleTemplate@V?$DefaultModuleTag@$02@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?clone@?$ConcreteModuleTemplate@V?$DefaultModuleTag@$02@FXParticleSystem@@@FXParticleSystem@@UBEPAV?$DefaultModuleTemplate@$02@2@XZ")() throw(...);
extern "C" void __identifier("?createModule@?$ConcreteModuleTemplate@V?$DefaultModuleTag@$02@FXParticleSystem@@@FXParticleSystem@@QAEPAV?$DefaultModule@$02@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z")() throw(...);
extern "C" void __identifier("?writeINI@?$DefaultModuleTemplate@$02@FXParticleSystem@@UBEXAAVFile@@I@Z")() throw(...);
extern "C" void __identifier("?handle@Rva005DD1E0@@W7AEXXZ")() throw(...);
extern "C" void __identifier("?getClass@?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?CYLINDER_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?CYLINDER_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVCylinderEmissionVolumeModule@2@VCylinderEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UBEABV?$ConcreteModuleClass@V?$ModuleTag@$04$E?CYLINDER_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?CYLINDER_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVCylinderEmissionVolumeModule@2@VCylinderEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@2@XZ")() throw(...);
extern "C" void __identifier("??_E?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?CYLINDER_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?CYLINDER_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVCylinderEmissionVolumeModule@2@VCylinderEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?clone@?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?CYLINDER_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?CYLINDER_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVCylinderEmissionVolumeModule@2@VCylinderEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVCylinderEmissionVolumeModuleTemplate@2@XZ")() throw(...);
extern "C" void __identifier("?createModule@?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?CYLINDER_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?CYLINDER_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVCylinderEmissionVolumeModule@2@VCylinderEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@QAEPAVCylinderEmissionVolumeModule@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z")() throw(...);
extern "C" void __identifier("?writeINI@CylinderEmissionVolumeModuleTemplate@FXParticleSystem@@UBEXAAVFile@@I@Z")() throw(...);
extern "C" int __cdecl _purecall( void );
extern "C" void __identifier("??_E?$CategoryModuleTemplate@$07@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?handle@Rva005DD250@@W7AEXXZ")() throw(...);
extern "C" void __identifier("?LoadPostProcess@DefaultDrawModuleInfo@FXParticleSystem@@UAEXXZ")() throw(...);
extern "C" void __identifier("?GetSnapshotName@DefaultDrawModuleInfo@FXParticleSystem@@UAEPBDXZ")() throw(...);
extern "C" void __identifier("?DoXfer@DefaultDrawModuleInfo@FXParticleSystem@@UAEXAAVXfer@@@Z")() throw(...);
extern "C" void __identifier("??_E?$ConcreteModuleTemplate@V?$DefaultModuleTag@$05@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?clone@?$ConcreteModuleTemplate@V?$DefaultModuleTag@$05@FXParticleSystem@@@FXParticleSystem@@UBEPAV?$DefaultModuleTemplate@$05@2@XZ")() throw(...);
extern "C" void __identifier("?createModule@?$ConcreteModuleTemplate@V?$DefaultModuleTag@$05@FXParticleSystem@@@FXParticleSystem@@QAEPAV?$DefaultModule@$05@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z")() throw(...);
extern "C" void __identifier("?writeINI@?$DefaultModuleTemplate@$05@FXParticleSystem@@UBEXAAVFile@@I@Z")() throw(...);
extern "C" void __identifier("?getClass@?$ConcreteModuleTemplate@V?$DefaultModuleTag@$05@FXParticleSystem@@@FXParticleSystem@@UBEABV?$ConcreteModuleClass@V?$DefaultModuleTag@$05@FXParticleSystem@@@2@XZ")() throw(...);
extern "C" void __identifier("?getClass@?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?RENDEROBJECT_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?RENDEROBJECT_DRAW_MODULE_NAME@2@3QBDBVRenderObjectDrawModule@2@VRenderObjectDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@UBEABV?$ConcreteModuleClass@V?$ModuleTag@$05$E?RENDEROBJECT_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?RENDEROBJECT_DRAW_MODULE_NAME@2@3QBDBVRenderObjectDrawModule@2@VRenderObjectDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@2@XZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E32E0@@W7AEXXZ")() throw(...);
extern "C" void __identifier("?LoadPostProcess@RenderObjectDrawModuleInfo@FXParticleSystem@@UAEXXZ")() throw(...);
extern "C" void __identifier("?GetSnapshotName@RenderObjectDrawModuleInfo@FXParticleSystem@@UAEPBDXZ")() throw(...);
extern "C" void __identifier("?DoXfer@RenderObjectDrawModuleInfo@FXParticleSystem@@UAEXAAVXfer@@@Z")() throw(...);
extern "C" void __identifier("??_E?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?RENDEROBJECT_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?RENDEROBJECT_DRAW_MODULE_NAME@2@3QBDBVRenderObjectDrawModule@2@VRenderObjectDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?clone@?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?RENDEROBJECT_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?RENDEROBJECT_DRAW_MODULE_NAME@2@3QBDBVRenderObjectDrawModule@2@VRenderObjectDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVRenderObjectDrawModuleTemplate@2@XZ")() throw(...);
extern "C" void __identifier("?createModule@?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?RENDEROBJECT_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?RENDEROBJECT_DRAW_MODULE_NAME@2@3QBDBVRenderObjectDrawModule@2@VRenderObjectDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@QAEPAVRenderObjectDrawModule@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z")() throw(...);
extern "C" void __identifier("?writeINI@RenderObjectDrawModuleTemplate@FXParticleSystem@@UBEXAAVFile@@I@Z")() throw(...);
// retail 0x01110FF0: 4-slot table the module template constructors store at +0; every slot holds a matched function and the next dword ends it
extern "C" void * DefaultModuleTemplate2Concrete_vtbl0[4] =
{
	(void *)__identifier("??_E?$ConcreteModuleTemplate@V?$DefaultModuleTag@$01@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z"),
	(void *)__identifier("?clone@?$ConcreteModuleTemplate@V?$DefaultModuleTag@$01@FXParticleSystem@@@FXParticleSystem@@UBEPAV?$DefaultModuleTemplate@$01@2@XZ"),
	(void *)__identifier("?createModule@?$ConcreteModuleTemplate@V?$DefaultModuleTag@$01@FXParticleSystem@@@FXParticleSystem@@QAEPAV?$DefaultModule@$01@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z"),
	(void *)__identifier("?writeINI@?$DefaultModuleTemplate@$01@FXParticleSystem@@UBEXAAVFile@@I@Z")
};
// retail 0x01110FEC: 1-slot table the module template constructors store at +4; every slot holds a matched function and the next dword ends it
extern "C" void * DefaultModuleTemplate2Concrete_vtbl4 = (void *)__identifier("?getClass@?$ConcreteModuleTemplate@V?$DefaultModuleTag@$01@FXParticleSystem@@@FXParticleSystem@@UBEABV?$ConcreteModuleClass@V?$DefaultModuleTag@$01@FXParticleSystem@@@2@XZ");
// retail 0x01110FD8: 4-slot table the module template constructors store at +8; every slot holds a matched function and the next dword ends it
extern "C" void * DefaultModuleTemplate2Concrete_vtbl8[4] =
{
	(void *)__identifier("?handle@Rva005DD230@@W7AEXXZ"),
	(void *)__identifier("?LoadPostProcess@DefaultUpdateModuleInfo@FXParticleSystem@@UAEXXZ"),
	(void *)__identifier("?GetSnapshotName@DefaultUpdateModuleInfo@FXParticleSystem@@UAEPBDXZ"),
	(void *)__identifier("?DoXfer@DefaultUpdateModuleInfo@FXParticleSystem@@UAEXAAVXfer@@@Z")
};
// retail 0x011111BC: 4-slot table the module template constructors store at +8; every slot holds a matched function and the next dword ends it
extern "C" void * BoxEmissionVolumeConcrete_vtbl8[4] =
{
	(void *)__identifier("?handle@Rva005DD090@@W7AEXXZ"),
	(void *)__identifier("?LoadPostProcess@EmissionVolumeInfo@FXParticleSystem@@UAEXXZ"),
	(void *)__identifier("?GetSnapshotName@EmissionVolumeInfo@FXParticleSystem@@UAEPBDXZ"),
	(void *)__identifier("?DoXfer@EmissionVolumeInfo@FXParticleSystem@@UAEXAAVXfer@@@Z")
};
// retail 0x011111D4: 4-slot table the module template constructors store at +0; every slot holds a matched function and the next dword ends it
extern "C" void * BoxEmissionVolumeConcrete_vtbl0[4] =
{
	(void *)__identifier("??_E?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?BOX_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?BOX_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVBoxEmissionVolumeModule@2@VBoxEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z"),
	(void *)__identifier("?clone@?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?BOX_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?BOX_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVBoxEmissionVolumeModule@2@VBoxEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVBoxEmissionVolumeModuleTemplate@2@XZ"),
	(void *)__identifier("?createModule@?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?BOX_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?BOX_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVBoxEmissionVolumeModule@2@VBoxEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@QAEPAVBoxEmissionVolumeModule@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z"),
	(void *)__identifier("?writeINI@BoxEmissionVolumeModuleTemplate@FXParticleSystem@@UBEXAAVFile@@I@Z")
};
// retail 0x011111D0: 1-slot table the module template constructors store at +4; every slot holds a matched function and the next dword ends it
extern "C" void * BoxEmissionVolumeConcrete_vtbl4 = (void *)__identifier("?getClass@?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?BOX_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?BOX_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVBoxEmissionVolumeModule@2@VBoxEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UBEABV?$ConcreteModuleClass@V?$ModuleTag@$04$E?BOX_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?BOX_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVBoxEmissionVolumeModule@2@VBoxEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@2@XZ");
// retail 0x01111048: 4-slot table the module template constructors store at +0; every slot holds a matched function and the next dword ends it
extern "C" void * DefaultModuleTemplate7Concrete_vtbl0[4] =
{
	(void *)__identifier("??_E?$ConcreteModuleTemplate@V?$DefaultModuleTag@$06@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z"),
	(void *)__identifier("?clone@?$ConcreteModuleTemplate@V?$DefaultModuleTag@$06@FXParticleSystem@@@FXParticleSystem@@UBEPAV?$DefaultModuleTemplate@$06@2@XZ"),
	(void *)__identifier("?createModule@?$ConcreteModuleTemplate@V?$DefaultModuleTag@$06@FXParticleSystem@@@FXParticleSystem@@QAEPAV?$DefaultModule@$06@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z"),
	(void *)__identifier("?writeINI@?$DefaultModuleTemplate@$06@FXParticleSystem@@UBEXAAVFile@@I@Z")
};
// retail 0x01111030: 4-slot table the module template constructors store at +8; every slot holds a matched function and the next dword ends it
extern "C" void * DefaultModuleTemplate7Concrete_vtbl8[4] =
{
	(void *)__identifier("?handle@Rva005DD0D0@@W7AEXXZ"),
	(void *)__identifier("?LoadPostProcess@WindModuleInfo@FXParticleSystem@@UAEXXZ"),
	(void *)__identifier("?GetSnapshotName@WindModuleInfo@FXParticleSystem@@UAEPBDXZ"),
	(void *)__identifier("?DoXfer@WindModuleInfo@FXParticleSystem@@UAEXAAVXfer@@@Z")
};
// retail 0x01111044: 1-slot table the module template constructors store at +4; every slot holds a matched function and the next dword ends it
extern "C" void * DefaultModuleTemplate7Concrete_vtbl4 = (void *)__identifier("?getClass@?$ConcreteModuleTemplate@V?$DefaultModuleTag@$06@FXParticleSystem@@@FXParticleSystem@@UBEABV?$ConcreteModuleClass@V?$DefaultModuleTag@$06@FXParticleSystem@@@2@XZ");
// retail 0x01111190: 4-slot table the module template constructors store at +8; every slot holds a matched function and the next dword ends it
extern "C" void * LineEmissionVolumeConcrete_vtbl8[4] =
{
	(void *)__identifier("?handle@Rva005DD260@@W7AEXXZ"),
	(void *)__identifier("?LoadPostProcess@EmissionVolumeInfo@FXParticleSystem@@UAEXXZ"),
	(void *)__identifier("?GetSnapshotName@EmissionVolumeInfo@FXParticleSystem@@UAEPBDXZ"),
	(void *)__identifier("?DoXfer@EmissionVolumeInfo@FXParticleSystem@@UAEXAAVXfer@@@Z")
};
// retail 0x011111A8: 4-slot table the module template constructors store at +0; every slot holds a matched function and the next dword ends it
extern "C" void * LineEmissionVolumeConcrete_vtbl0[4] =
{
	(void *)__identifier("??_E?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?LINE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?LINE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVLineEmissionVolumeModule@2@VLineEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z"),
	(void *)__identifier("?clone@?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?LINE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?LINE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVLineEmissionVolumeModule@2@VLineEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVLineEmissionVolumeModuleTemplate@2@XZ"),
	(void *)__identifier("?createModule@?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?LINE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?LINE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVLineEmissionVolumeModule@2@VLineEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@QAEPAVLineEmissionVolumeModule@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z"),
	(void *)__identifier("?writeINI@LineEmissionVolumeModuleTemplate@FXParticleSystem@@UBEXAAVFile@@I@Z")
};
// retail 0x011111A4: 1-slot table the module template constructors store at +4; every slot holds a matched function and the next dword ends it
extern "C" void * LineEmissionVolumeConcrete_vtbl4 = (void *)__identifier("?getClass@?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?LINE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?LINE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVLineEmissionVolumeModule@2@VLineEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UBEABV?$ConcreteModuleClass@V?$ModuleTag@$04$E?LINE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?LINE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVLineEmissionVolumeModule@2@VLineEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@2@XZ");
// retail 0x01110F68: 1-slot table the module template constructors store at +4; every slot holds a matched function and the next dword ends it
extern "C" void * DefaultModuleTemplate1Concrete_vtbl4 = (void *)__identifier("?getClass@?$ConcreteModuleTemplate@V?$DefaultModuleTag@$00@FXParticleSystem@@@FXParticleSystem@@UBEABV?$ConcreteModuleClass@V?$DefaultModuleTag@$00@FXParticleSystem@@@2@XZ");
// retail 0x01110F54: 4-slot table the module template constructors store at +8; every slot holds a matched function and the next dword ends it
extern "C" void * DefaultModuleTemplate1Concrete_vtbl8[4] =
{
	(void *)__identifier("?handle@Rva005DD0F0@@W7AEXXZ"),
	(void *)__identifier("?LoadPostProcess@DefaultAlphaModuleInfo@FXParticleSystem@@UAEXXZ"),
	(void *)__identifier("?GetSnapshotName@DefaultAlphaModuleInfo@FXParticleSystem@@UAEPBDXZ"),
	(void *)__identifier("?DoXfer@DefaultAlphaModuleInfo@FXParticleSystem@@UAEXAAVXfer@@@Z")
};
// retail 0x01110F6C: 4-slot table the module template constructors store at +0; every slot holds a matched function and the next dword ends it
extern "C" void * DefaultModuleTemplate1Concrete_vtbl0[4] =
{
	(void *)__identifier("?bfmeGoDLH@BfmeThingDLH@@QAEPAXE@Z"),
	(void *)__identifier("?clone@?$ConcreteModuleTemplate@V?$DefaultModuleTag@$00@FXParticleSystem@@@FXParticleSystem@@UBEPAV?$DefaultModuleTemplate@$00@2@XZ"),
	(void *)__identifier("?createModule@?$ConcreteModuleTemplate@V?$DefaultModuleTag@$00@FXParticleSystem@@@FXParticleSystem@@QAEPAV?$DefaultModule@$00@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z"),
	(void *)__identifier("?writeINI@?$DefaultModuleTemplate@$00@FXParticleSystem@@UBEXAAVFile@@I@Z")
};
// retail 0x01110F80: 4-slot table the module template constructors store at +8; every slot holds a matched function and the next dword ends it
extern "C" void * DefaultModuleTemplate0Concrete_vtbl8[4] =
{
	(void *)__identifier("?handle@Rva005DD180@@W7AEXXZ"),
	(void *)__identifier("?LoadPostProcess@DefaultColorModuleInfo@FXParticleSystem@@UAEXXZ"),
	(void *)__identifier("?GetSnapshotName@DefaultColorModuleInfo@FXParticleSystem@@UAEPBDXZ"),
	(void *)__identifier("?DoXfer@DefaultColorModuleInfo@FXParticleSystem@@UAEXAAVXfer@@@Z")
};
// retail 0x01110F98: 4-slot table the module template constructors store at +0; every slot holds a matched function and the next dword ends it
extern "C" void * DefaultModuleTemplate0Concrete_vtbl0[4] =
{
	(void *)__identifier("??_EPartitionCell@@QAEPAXI@Z"),
	(void *)__identifier("?clone@?$ConcreteModuleTemplate@V?$DefaultModuleTag@$0A@@FXParticleSystem@@@FXParticleSystem@@UBEPAV?$DefaultModuleTemplate@$0A@@2@XZ"),
	(void *)__identifier("?createModule@?$ConcreteModuleTemplate@V?$DefaultModuleTag@$0A@@FXParticleSystem@@@FXParticleSystem@@QAEPAV?$DefaultModule@$0A@@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z"),
	(void *)__identifier("?writeINI@?$DefaultModuleTemplate@$0A@@FXParticleSystem@@UBEXAAVFile@@I@Z")
};
// retail 0x01110F94: 1-slot table the module template constructors store at +4; every slot holds a matched function and the next dword ends it
extern "C" void * DefaultModuleTemplate0Concrete_vtbl4 = (void *)__identifier("?getClass@?$ConcreteModuleTemplate@V?$DefaultModuleTag@$0A@@FXParticleSystem@@@FXParticleSystem@@UBEABV?$ConcreteModuleClass@V?$DefaultModuleTag@$0A@@FXParticleSystem@@@2@XZ");
// retail 0x01110FC0: 1-slot table the module template constructors store at +4; every slot holds a matched function and the next dword ends it
extern "C" void * DefaultModuleTemplate3Concrete_vtbl4 = (void *)__identifier("?getClass@?$ConcreteModuleTemplate@V?$DefaultModuleTag@$02@FXParticleSystem@@@FXParticleSystem@@UBEABV?$ConcreteModuleClass@V?$DefaultModuleTag@$02@FXParticleSystem@@@2@XZ");
// retail 0x01110FAC: 4-slot table the module template constructors store at +8; every slot holds a matched function and the next dword ends it
extern "C" void * DefaultModuleTemplate3Concrete_vtbl8[4] =
{
	(void *)__identifier("?handle@Rva005DD010@@W7AEXXZ"),
	(void *)__identifier("?LoadPostProcess@DefaultPhysicsModuleInfo@FXParticleSystem@@UAEXXZ"),
	(void *)__identifier("?GetSnapshotName@DefaultPhysicsModuleInfo@FXParticleSystem@@UAEPBDXZ"),
	(void *)__identifier("?DoXfer@DefaultPhysicsModuleInfo@FXParticleSystem@@UAEXAAVXfer@@@Z")
};
// retail 0x01110FC4: 4-slot table the module template constructors store at +0; every slot holds a matched function and the next dword ends it
extern "C" void * DefaultModuleTemplate3Concrete_vtbl0[4] =
{
	(void *)__identifier("??_E?$ConcreteModuleTemplate@V?$DefaultModuleTag@$02@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z"),
	(void *)__identifier("?clone@?$ConcreteModuleTemplate@V?$DefaultModuleTag@$02@FXParticleSystem@@@FXParticleSystem@@UBEPAV?$DefaultModuleTemplate@$02@2@XZ"),
	(void *)__identifier("?createModule@?$ConcreteModuleTemplate@V?$DefaultModuleTag@$02@FXParticleSystem@@@FXParticleSystem@@QAEPAV?$DefaultModule@$02@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z"),
	(void *)__identifier("?writeINI@?$DefaultModuleTemplate@$02@FXParticleSystem@@UBEXAAVFile@@I@Z")
};
// retail 0x01111214: 4-slot table the module template constructors store at +8; every slot holds a matched function and the next dword ends it
extern "C" void * CylinderEmissionVolumeConcrete_vtbl8[4] =
{
	(void *)__identifier("?handle@Rva005DD1E0@@W7AEXXZ"),
	(void *)__identifier("?LoadPostProcess@EmissionVolumeInfo@FXParticleSystem@@UAEXXZ"),
	(void *)__identifier("?GetSnapshotName@EmissionVolumeInfo@FXParticleSystem@@UAEPBDXZ"),
	(void *)__identifier("?DoXfer@EmissionVolumeInfo@FXParticleSystem@@UAEXAAVXfer@@@Z")
};
// retail 0x01111228: 1-slot table the module template constructors store at +4; every slot holds a matched function and the next dword ends it
extern "C" void * CylinderEmissionVolumeConcrete_vtbl4 = (void *)__identifier("?getClass@?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?CYLINDER_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?CYLINDER_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVCylinderEmissionVolumeModule@2@VCylinderEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UBEABV?$ConcreteModuleClass@V?$ModuleTag@$04$E?CYLINDER_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?CYLINDER_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVCylinderEmissionVolumeModule@2@VCylinderEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@2@XZ");
// retail 0x0111122C: 4-slot table the module template constructors store at +0; every slot holds a matched function and the next dword ends it
extern "C" void * CylinderEmissionVolumeConcrete_vtbl0[4] =
{
	(void *)__identifier("??_E?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?CYLINDER_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?CYLINDER_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVCylinderEmissionVolumeModule@2@VCylinderEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z"),
	(void *)__identifier("?clone@?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?CYLINDER_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?CYLINDER_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVCylinderEmissionVolumeModule@2@VCylinderEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVCylinderEmissionVolumeModuleTemplate@2@XZ"),
	(void *)__identifier("?createModule@?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?CYLINDER_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?CYLINDER_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVCylinderEmissionVolumeModule@2@VCylinderEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@QAEPAVCylinderEmissionVolumeModule@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z"),
	(void *)__identifier("?writeINI@CylinderEmissionVolumeModuleTemplate@FXParticleSystem@@UBEXAAVFile@@I@Z")
};
// retail 0x01073844: 1-slot table the module template constructors store at +4; every slot holds a matched function and the next dword ends it
extern "C" void * CategoryModuleTemplate8_vtbl4 = (void *)_purecall;
// retail 0x01073848: 4-slot table the module template constructors store at +0; every slot holds a matched function and the next dword ends it
extern "C" void * CategoryModuleTemplate8_vtbl0[4] =
{
	(void *)__identifier("??_E?$CategoryModuleTemplate@$07@FXParticleSystem@@UAEPAXI@Z"),
	(void *)_purecall,
	(void *)_purecall,
	(void *)_purecall
};
// retail 0x01110DF4: 4-slot table the module template constructors store at +8; every slot holds a matched function and the next dword ends it
extern "C" void * DefaultModuleTemplate6Concrete_vtbl8[4] =
{
	(void *)__identifier("?handle@Rva005DD250@@W7AEXXZ"),
	(void *)__identifier("?LoadPostProcess@DefaultDrawModuleInfo@FXParticleSystem@@UAEXXZ"),
	(void *)__identifier("?GetSnapshotName@DefaultDrawModuleInfo@FXParticleSystem@@UAEPBDXZ"),
	(void *)__identifier("?DoXfer@DefaultDrawModuleInfo@FXParticleSystem@@UAEXAAVXfer@@@Z")
};
// retail 0x01110E0C: 4-slot table the module template constructors store at +0; every slot holds a matched function and the next dword ends it
extern "C" void * DefaultModuleTemplate6Concrete_vtbl0[4] =
{
	(void *)__identifier("??_E?$ConcreteModuleTemplate@V?$DefaultModuleTag@$05@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z"),
	(void *)__identifier("?clone@?$ConcreteModuleTemplate@V?$DefaultModuleTag@$05@FXParticleSystem@@@FXParticleSystem@@UBEPAV?$DefaultModuleTemplate@$05@2@XZ"),
	(void *)__identifier("?createModule@?$ConcreteModuleTemplate@V?$DefaultModuleTag@$05@FXParticleSystem@@@FXParticleSystem@@QAEPAV?$DefaultModule@$05@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z"),
	(void *)__identifier("?writeINI@?$DefaultModuleTemplate@$05@FXParticleSystem@@UBEXAAVFile@@I@Z")
};
// retail 0x01110E08: 1-slot table the module template constructors store at +4; every slot holds a matched function and the next dword ends it
extern "C" void * DefaultModuleTemplate6Concrete_vtbl4 = (void *)__identifier("?getClass@?$ConcreteModuleTemplate@V?$DefaultModuleTag@$05@FXParticleSystem@@@FXParticleSystem@@UBEABV?$ConcreteModuleClass@V?$DefaultModuleTag@$05@FXParticleSystem@@@2@XZ");
// retail 0x01111394: 1-slot table the module template constructors store at +4; every slot holds a matched function and the next dword ends it
extern "C" void * RenderObjectDrawConcrete_vtbl4 = (void *)__identifier("?getClass@?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?RENDEROBJECT_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?RENDEROBJECT_DRAW_MODULE_NAME@2@3QBDBVRenderObjectDrawModule@2@VRenderObjectDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@UBEABV?$ConcreteModuleClass@V?$ModuleTag@$05$E?RENDEROBJECT_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?RENDEROBJECT_DRAW_MODULE_NAME@2@3QBDBVRenderObjectDrawModule@2@VRenderObjectDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@2@XZ");
// retail 0x01111380: 4-slot table the module template constructors store at +8; every slot holds a matched function and the next dword ends it
extern "C" void * RenderObjectDrawConcrete_vtbl8[4] =
{
	(void *)__identifier("?handle@Rva005E32E0@@W7AEXXZ"),
	(void *)__identifier("?LoadPostProcess@RenderObjectDrawModuleInfo@FXParticleSystem@@UAEXXZ"),
	(void *)__identifier("?GetSnapshotName@RenderObjectDrawModuleInfo@FXParticleSystem@@UAEPBDXZ"),
	(void *)__identifier("?DoXfer@RenderObjectDrawModuleInfo@FXParticleSystem@@UAEXAAVXfer@@@Z")
};
// retail 0x01111398: 4-slot table the module template constructors store at +0; every slot holds a matched function and the next dword ends it
extern "C" void * RenderObjectDrawConcrete_vtbl0[4] =
{
	(void *)__identifier("??_E?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?RENDEROBJECT_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?RENDEROBJECT_DRAW_MODULE_NAME@2@3QBDBVRenderObjectDrawModule@2@VRenderObjectDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z"),
	(void *)__identifier("?clone@?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?RENDEROBJECT_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?RENDEROBJECT_DRAW_MODULE_NAME@2@3QBDBVRenderObjectDrawModule@2@VRenderObjectDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVRenderObjectDrawModuleTemplate@2@XZ"),
	(void *)__identifier("?createModule@?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?RENDEROBJECT_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?RENDEROBJECT_DRAW_MODULE_NAME@2@3QBDBVRenderObjectDrawModule@2@VRenderObjectDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@QAEPAVRenderObjectDrawModule@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z"),
	(void *)__identifier("?writeINI@RenderObjectDrawModuleTemplate@FXParticleSystem@@UBEXAAVFile@@I@Z")
};

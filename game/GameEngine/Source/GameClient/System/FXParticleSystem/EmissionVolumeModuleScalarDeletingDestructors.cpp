// cl: /O2
// Authentic scalar-deleting destructors for the five emission-volume modules.
// Each retail wrapper calls the corresponding already-identified destructor ILT.
// The matched destructor bodies, still named by address.  Each module inherits
// its body, so the implicit module destructor is the one jump retail has there.  The int
// constructor only keeps these views from emitting the real default constructor.
class __declspec(novtable) Rva005DD6E0 { public: explicit Rva005DD6E0( int ) {} virtual ~Rva005DD6E0(); };
class __declspec(novtable) Rva005DD740 { public: explicit Rva005DD740( int ) {} virtual ~Rva005DD740(); };
class __declspec(novtable) Rva005DD7A0 { public: explicit Rva005DD7A0( int ) {} virtual ~Rva005DD7A0(); };
class __declspec(novtable) Rva005DD800 { public: explicit Rva005DD800( int ) {} virtual ~Rva005DD800(); };
class __declspec(novtable) Rva005DD860 { public: explicit Rva005DD860( int ) {} virtual ~Rva005DD860(); };

namespace FXParticleSystem
{
#define DECLARE_MODULE_DELETING_DESTRUCTOR(ModuleName, Body) \
    class ModuleName : public Body { public: ModuleName() : Body( 0 ) {} }; \
    ModuleName *Make##ModuleName() { return new ModuleName; } \
    void Delete##ModuleName(ModuleName *object) { delete object; }

DECLARE_MODULE_DELETING_DESTRUCTOR(PointEmissionVolumeModule, Rva005DD6E0)
DECLARE_MODULE_DELETING_DESTRUCTOR(LineEmissionVolumeModule, Rva005DD740)
DECLARE_MODULE_DELETING_DESTRUCTOR(BoxEmissionVolumeModule, Rva005DD7A0)
DECLARE_MODULE_DELETING_DESTRUCTOR(SphereEmissionVolumeModule, Rva005DD800)
DECLARE_MODULE_DELETING_DESTRUCTOR(CylinderEmissionVolumeModule, Rva005DD860)
}

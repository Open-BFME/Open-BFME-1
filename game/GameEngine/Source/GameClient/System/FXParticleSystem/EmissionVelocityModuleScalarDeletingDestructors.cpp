// cl: /O2
// Authentic scalar-deleting destructors for identified emission-velocity modules.
// Each retail wrapper calls the corresponding already-identified destructor ILT.
// The matched destructor bodies, still named by address.  Each module inherits
// its body, so the implicit module destructor is the one jump retail has there.  The int
// constructor only keeps these views from emitting the real default constructor.
class __declspec(novtable) Rva005DD940 { public: explicit Rva005DD940( int ) {} virtual ~Rva005DD940(); };
class __declspec(novtable) Rva005DD9A0 { public: explicit Rva005DD9A0( int ) {} virtual ~Rva005DD9A0(); };
class __declspec(novtable) Rva005DDA00 { public: explicit Rva005DDA00( int ) {} virtual ~Rva005DDA00(); };
class __declspec(novtable) Rva005DDA60 { public: explicit Rva005DDA60( int ) {} virtual ~Rva005DDA60(); };
class __declspec(novtable) Rva005DDAC0 { public: explicit Rva005DDAC0( int ) {} virtual ~Rva005DDAC0(); };

namespace FXParticleSystem
{
#define DECLARE_MODULE_DELETING_DESTRUCTOR(ModuleName, Body) \
    class ModuleName : public Body { public: ModuleName() : Body( 0 ) {} }; \
    ModuleName *Make##ModuleName() { return new ModuleName; } \
    void Delete##ModuleName(ModuleName *object) { delete object; }

DECLARE_MODULE_DELETING_DESTRUCTOR(OrthoEmissionVelocityModule, Rva005DD940)
DECLARE_MODULE_DELETING_DESTRUCTOR(SphericalEmissionVelocityModule, Rva005DD9A0)
DECLARE_MODULE_DELETING_DESTRUCTOR(HemisphericalEmissionVelocityModule, Rva005DDA00)
DECLARE_MODULE_DELETING_DESTRUCTOR(CylindricalEmissionVelocityModule, Rva005DDA60)
DECLARE_MODULE_DELETING_DESTRUCTOR(OutwardEmissionVelocityModule, Rva005DDAC0)
}

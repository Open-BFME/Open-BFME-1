// Native constructor at RVA 0x005F3750, 227 bytes.
// The matched T1Derived_005E24B0 constructor forwards to this existing
// address-derived identity. It is not DefaultModule<6> (whose constructor
// is at 0x005E5840). The matched copy constructor at 0x005EB730 installs
// the same vtables: 0x01112E78 at +0, 0x01112E74 at +0x14,
// and 0x01112E60 at +0x18. The inlined info base installs 0x01110920.
// Native base and local AssetList lifetimes generate the retail unwind states.
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport

#define _BFME_RETAIL_TREE_INSERT_LAYOUT
#include <set>

#include "ascii_string.h"
#include "../../../../Include/Common/bfme_table_slot.h"

extern "C" void __identifier("??_GRva005E2250@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E24F0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva005F30F0Caller@@QAEXPAVRva005F30F0Target@@@Z")() throw(...);
extern "C" void __identifier("?method@Rva005F31A0@@QAEHAAVRenderInfoClass@@PBVAABoxClass@@PAH@Z")() throw(...);
extern "C" void __identifier("?bfmeGoEIBb@BfmeThingEIB@@QAEPAVBfmeOtherEIB@@PAV2@@Z")() throw(...);
extern "C" void __identifier("?get@Rva005F30D0@@QAEHXZ")() throw(...);


class Xfer;

class T1A1_005DD290BodyView {};
extern "C" void __identifier( "?bfmeGoCUA@@YIXPAUBfmeThingCUA@@@Z" )() throw( ... );

namespace FXParticleSystem {
class DefaultDrawModuleInfo {
public:
    DefaultDrawModuleInfo() {}
    virtual ~DefaultDrawModuleInfo();
    virtual const char *GetSnapshotName();
    virtual void LoadPostProcess();
    virtual void DoXfer(Xfer &xfer);
};

}

class __declspec( novtable ) T1A1_005DD290 {
public:
    T1A1_005DD290(void *first, void *second);
    BFME_TABLE_BASE
    virtual void module0() = 0;
    virtual void module1() = 0;
    virtual void module2() = 0;
    virtual void module3() = 0;
    virtual void module4() = 0;
    virtual void module5() = 0;
    virtual void module6() = 0;
    // The matched body this destructor reaches, still filed under another name.
    virtual __forceinline ~T1A1_005DD290()
    {
        union { void ( *symbol )(); void ( T1A1_005DD290BodyView::*member )(); } call;
        call.symbol = &__identifier( "?bfmeGoCUA@@YIXPAUBfmeThingCUA@@@Z" );
        ( ( ( T1A1_005DD290BodyView * )( void * )this )->*call.member )();
    }

    unsigned int m_storage[4];
};

class ParticleModuleInterface005F2CA0 {
public:
    BFME_TABLE_BASE
    virtual void category0() = 0;
};

class ParticleModule005F2CA0
    : public T1A1_005DD290,
      public ParticleModuleInterface005F2CA0 {
public:
    ParticleModule005F2CA0(void *first, void *second);
};

struct Rva001408C0Target;
typedef Rva001408C0Target *Rva001408C0Key;
typedef _STL::set<
    Rva001408C0Key,
    _STL::less<Rva001408C0Key>,
    _STL::allocator<Rva001408C0Key> > Rva001408C0Set;

class AssetList {
public:
    // Inlined copy of the constructor; the tag keeps the retail name for 0x00143B20.
    // ??0AssetList@@QAE@H@Z absent-from-retail
    explicit AssetList(int)
        : m_treeLayoutPad(0),
          m_changed(true) {
    }

    AssetList &operator<<(const AsciiString &name);

private:
    Rva001408C0Set m_prototypes;
    unsigned int m_treeLayoutPad;
    bool m_changed;
};

class ParticleSystemZA;
extern ParticleSystemZA *bfmeNullSystemZA();
extern void Rva009EBAC0(int value);
class Rva009EB960;
extern Rva009EB960 *Rva0134FAA0;
#define Rva0134FAA0 ((void *)::Rva0134FAA0)

class T1Base_005F3750
    : public ::ParticleModule005F2CA0,
      public FXParticleSystem::DefaultDrawModuleInfo {
public:
    BFME_TABLE_SLOT( module0, T1A1_005DD290, "??_GRva005E2250@@UAEPAXI@Z" )
    BFME_TABLE_SLOT( module1, T1A1_005DD290, "?Rva005E24F0Noop@@YAXXZ" )
    virtual void module2() = 0;
    BFME_TABLE_SLOT( module3, T1A1_005DD290, "?invoke@Rva005F30F0Caller@@QAEXPAVRva005F30F0Target@@@Z" )
    BFME_TABLE_SLOT( module4, T1A1_005DD290, "?method@Rva005F31A0@@QAEHAAVRenderInfoClass@@PBVAABoxClass@@PAH@Z" )
    BFME_TABLE_SLOT( module5, T1A1_005DD290, "?bfmeGoEIBb@BfmeThingEIB@@QAEPAVBfmeOtherEIB@@PAV2@@Z" )
    BFME_TABLE_SLOT( module6, T1A1_005DD290, "?get@Rva005F30D0@@QAEHXZ" )
    T1Base_005F3750(void *first, void *second);
    virtual ~T1Base_005F3750();
};

T1Base_005F3750::T1Base_005F3750(
    void *first,
    void *second)
    : ::ParticleModule005F2CA0(first, second)
    , FXParticleSystem::DefaultDrawModuleInfo() {
    if (Rva0134FAA0 != 0) {
        AssetList assets(0);
        ParticleSystemZA *systemObject =
            *(ParticleSystemZA **)((unsigned char *)this + 4);
        if (systemObject == 0)
            systemObject = bfmeNullSystemZA();
        assets << *(const AsciiString *)((unsigned char *)systemObject + 0x10);
        Rva009EBAC0((int)&assets);
    }
}

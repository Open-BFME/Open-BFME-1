// Native constructor at RVA 0x005FDE80, 196 bytes.
// The matched T1Derived_005E2FA0 constructor names this address-derived base.
// The independently matched copy constructor at 0x005EC640 installs the same
// intermediate tables (0x01113120/1C/18) and final tables (0x011130FC/F8/F4/E0).
// The three-interface head is 0x1C bytes; DefaultPhysicsModuleInfo is the
// fourth base. Native base destructors supply retail's constructor cleanup.
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Igame/GameEngine/Source/GameClient/System /Igame/GameEngine/Source/GameClient/System/FXParticleSystem /Igame/GameEngine/Source/Common/System /Igame/GameEngine/Source/Common /Igame/GameEngine/Include /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWMath

#include "FXParticleSystem/fx_particle_system.h"
#include "../../../../Include/Common/bfme_table_slot.h"

extern "C" void __identifier("??_GRva005DDB80@@UAEPAXI@Z")() throw(...);
#include "../../../../Include/Common/bfme_deleting_body.h"
BFME_DELETING_BODY( Rva005EC700Deleting, "?bfmeGoDJC@@YIXPAUBfmeThingDJC@@@Z" )
extern "C" void __identifier("?destroy@?$Rva005EC700Deleting@$0A@@@QAEPAXI@Z")() throw(...);
extern "C" void __identifier("?d_005E2FF0@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005FDAC0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?get@Rva005E3000FloatField@@QBEMXZ")() throw(...);
extern "C" void __identifier("?get@Rva005E3010Offset20@@QBEPAXXZ")() throw(...);


// Same assignment body as game_client_random_variable.cpp, visible inline
// here because retail inlines its three-dword aggregate copy.
inline GameClientRandomVariable &GameClientRandomVariable::operator=(
    const GameClientRandomVariable &that)
{
    struct Raw {
        unsigned int distribution;
        float minimum;
        float maximum;
    };
    *(Raw *)this = *(const Raw *)&that;
    return *this;
}

class BfmeListCU;

// The matched constructor is ??0BfmeHolderCU; the empty layer keeps the name the
// derived tables are recorded under, as in BoxEmissionVolumeModuleCtor.cpp.
class BfmeHolderCU {
public:
    BfmeHolderCU(BfmeListCU **list, void *second);
    BFME_TABLE_BASE
    virtual void module0() = 0;
    virtual void module1() = 0;
    virtual void module2() = 0;
    virtual void module3() = 0;
    virtual void module4() = 0;
    virtual void module5() = 0;
private:
    unsigned int m_storage[4];
};

class T1A1_005DD290 : public BfmeHolderCU {
public:
    T1A1_005DD290(BfmeListCU **list, void *second) : BfmeHolderCU(list, second) {}
    virtual ~T1A1_005DD290();
};

class T1Vt0111082C {
public:
    BFME_TABLE_BASE
    virtual void category0() = 0;
};
class T1Vt0110F9E4 {
public:
    BFME_TABLE_BASE
    virtual void physics0() = 0;
};

class T1Intermediate_005FDE80
    : public T1A1_005DD290,
      public T1Vt0111082C,
      public T1Vt0110F9E4 {
public:
    BFME_TABLE_SLOT( module0, T1A1_005DD290, "??_GRva005DDB80@@UAEPAXI@Z" )
    virtual void module1() = 0;
    virtual void module2() = 0;
    virtual void module3() = 0;
    virtual void module4() = 0;
    virtual void module5() = 0;
    T1Intermediate_005FDE80(void *first, void *second)
        : T1A1_005DD290(reinterpret_cast<BfmeListCU **>(first), second) {}
    virtual ~T1Intermediate_005FDE80();
};

struct T1Float3_005FDE80 {
    float x, y, z;
};
struct T1SourceImage_005FDE80 {
    unsigned char prefix[0x0C];
    T1Float3_005FDE80 values;
    int field3;
    GameClientRandomVariable variable;
};

class T1Base_005FDE80
    : public T1Intermediate_005FDE80,
      public FXParticleSystem::DefaultPhysicsModuleInfo {
public:
    BFME_TABLE_SLOT( module0, T1A1_005DD290, "?destroy@?$Rva005EC700Deleting@$0A@@@QAEPAXI@Z" )
    BFME_TABLE_SLOT( module1, T1A1_005DD290, "?d_005E2FF0@@YAXXZ" )
    virtual void module2() = 0;
    BFME_TABLE_SLOT( module3, T1A1_005DD290, "?bfmeSeed@Gen_005FDAC0@@QAEXPAVBfmeSeedTarget@@@Z" )
    BFME_TABLE_SLOT( module4, T1A1_005DD290, "?get@Rva005E3000FloatField@@QBEMXZ" )
    BFME_TABLE_SLOT( module5, T1A1_005DD290, "?get@Rva005E3010Offset20@@QBEPAXXZ" )
    T1Base_005FDE80(void *first, void *source);
    virtual ~T1Base_005FDE80();
};

T1Base_005FDE80::T1Base_005FDE80(void *first, void *source)
    : T1Intermediate_005FDE80(first, source)
    , FXParticleSystem::DefaultPhysicsModuleInfo()
{
    const T1SourceImage_005FDE80 *image =
        (const T1SourceImage_005FDE80 *)source;
    m_field3 = image->field3;
    *(T1Float3_005FDE80 *)&m_coord.m_field0 = image->values;
    m_var1 = image->variable;
}

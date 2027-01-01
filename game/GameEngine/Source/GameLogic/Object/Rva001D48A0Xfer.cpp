// ?DoXfer@Object@@MAEXAAVXfer@@@Z
// EA identity: Object::DoXfer (see identity_evidence/ea-worldbuilder-labels.md).
// Size ends before the int3 run at +0x0F94 (3988 bytes).
// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB  /Igame/Libraries/Source/WWVegas/WWLib
// stlport
// BFME Object snapshot receiver. Offsets are relative to Object+0x60.
#define _STLP_NO_EXCEPTIONS 1
#include "ascii_string.h"
#include <list>
#include <vector>
#include <utility>
#define _OPERATOR_NEW_DEFINED_
#include "../../../../Libraries/Source/WWVegas/WWMath/matrix3d.h"
#include "../../../../Libraries/Source/xfer/xfer.h"

struct __declspec(align(4)) Rva001D48A0Version
{
    unsigned char format, version;
};

class Rva001D48A0XferView
{
public:
    virtual void slot00();
    virtual bool IsLoading() const;
    virtual bool IsStoring() const;
    virtual bool IsCRC() const;
    virtual bool IsLightCRC() const;
    virtual void beginBlock(const char *);
    virtual void endBlock();
    virtual void skipBlock(const char *);
    virtual void slot20();
    virtual void slot24();
    virtual Rva001D48A0XferView &version(Rva001D48A0Version *);
    virtual void slot2c();
    virtual Rva001D48A0XferView &snapshot(void *);
    virtual void slot34();
    virtual void slot38();
    virtual void slot3c();
    virtual void slot40();
    virtual void slot44();
    virtual void slot48();
    virtual Rva001D48A0XferView &integerCoord2(void *);
    virtual Rva001D48A0XferView &realCoord2(void *);
    virtual void slot54();
    virtual void slot58();
    virtual Rva001D48A0XferView &integerCoord3(void *);
    virtual Rva001D48A0XferView &realCoord3(void *);
    virtual void slot64();
    virtual Rva001D48A0XferView &text(AsciiString *);
    virtual Rva001D48A0XferView &real(float *);
    virtual void slot70();
    virtual Rva001D48A0XferView &unsignedInteger(unsigned int *);
    virtual Rva001D48A0XferView &integer(int *);
    virtual Rva001D48A0XferView &unsignedShort(unsigned short *);
    virtual void slot80();
    virtual Rva001D48A0XferView &unsignedByte(unsigned char *);
    virtual Rva001D48A0XferView &operator==(signed char &);
    virtual Rva001D48A0XferView &boolean(bool *);
};

template<class T> __forceinline T &rva001D48A0Field(void *base, int offset)
{
    return *reinterpret_cast<T *>(reinterpret_cast<char *>(base) + offset);
}
template<class R, class A> struct Rva001D48A0Member
{
    R method(A);
};
template<class R, class A> __forceinline R rva001D48A0Call(void (*fn)(), void *self, A arg)
{
    typedef Rva001D48A0Member<R, A> Receiver;
    typedef R (Receiver::*Member)(A);
    union { void (*fn)(); Member member; } call = { fn };
    return (reinterpret_cast<Receiver *>(self)->*call.member)(arg);
}
template<class R> struct Rva001D48A0Member0 { R method(); };
template<class R> __forceinline R rva001D48A0Call0(void (*fn)(), void *self)
{
    typedef Rva001D48A0Member0<R> Receiver;
    typedef R (Receiver::*Member)();
    union { void (*fn)(); Member member; } call = { fn };
    return (reinterpret_cast<Receiver *>(self)->*call.member)();
}

extern "C" void __identifier("?removeObjectFromLookupTable@GameLogic@@QAEXPAVObject@@@Z")() throw(...);
extern "C" void __identifier("?addObjectToLookupTable@GameLogic@@QAEXPAVObject@@@Z")() throw(...);
extern "C" void __identifier("?rva00132200@Thing@@QAEXPBVMatrix3D@@@Z")() throw(...);
extern "C" void __identifier("?xfer@?$BitFlags@$0MA@@@QAEXPAVXfer@@@Z")() throw(...);

extern "C" void __identifier("?getWeaponInWeaponSlot@WeaponSet@@QBEPAVWeapon@@W4WeaponSlotType@@@Z")() throw(...);
extern "C" void __identifier("?getID@Drawable@@QBE?AW4DrawableID@@XZ")() throw(...);
extern "C" void __identifier("?getGoalObject@StateMachine@@QAEPAVObject@@XZ")() throw(...);
extern "C" void __identifier("?setID@Drawable@@QAEXW4DrawableID@@@Z")() throw(...);
extern "C" void __identifier("?bfmeSaveBH@BfmeSubTwoBH@@QAEXPAVBfmeAgentBH@@@Z")() throw(...);
extern "C" void __identifier("?xfer@Rva001CB270BitFlags@@QAEXPAVXfer@@@Z")() throw(...);
extern "C" void __identifier("?findTeamByID@TeamFactory@@QAEPAVTeam@@I@Z")() throw(...);
extern "C" void __identifier("?setOrRestoreTeam@Object@@IAEXPAVTeam@@_N@Z")() throw(...);
extern "C" void __identifier("?xfer@Rva001C4CC0@@QAEXPAVRva001C4CC0XferView@@@Z")() throw(...);
extern "C" void __identifier("?removeObject@Radar@@QAEXPAVObject@@@Z")() throw(...);
extern "C" void __identifier("?clear@?$_List_base@UGen_t_001c6230_p8cd@@V?$allocator@UGen_t_001c6230_p8cd@@@_STL@@@_STL@@QAEXXZ")() throw(...);
extern "C" void __identifier("?xfer@BfmeWeaponSetFlags@@QAEXPAVBfmeWeaponSetXferView@@@Z")() throw(...);
extern "C" void __identifier("?transfer@NamedBits1CB730@@QAEXPAVXfer@@@Z")() throw(...);
extern "C" void __identifier("?xfer@Rva001C2E50@@QAEXPAVXfer@@@Z")() throw(...);
extern "C" void __identifier("?addObjectToPathfindMap@Pathfinder@@QAEXPAVObject@@@Z")() throw(...);
extern "C" void __identifier("?bfmeTakeHP@BfmeThingHP@@QAEXPAVBfmeItemHP@@@Z")() throw(...);
extern "C" void __identifier("??$__copy@PAVDamageInfo@@PAV1@H@_STL@@YAPAVDamageInfo@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z")() throw(...);

class MidVirtualSlot90Receiver;
Xfer &Rva0010C3C0(MidVirtualSlot90Receiver *, void *);
void Rva0010C3E0(MidVirtualSlot90Receiver *, void *);
void Rva0010BF60(MidVirtualSlot90Receiver *, void *);
void Rva0010BE60(MidVirtualSlot90Receiver *, void *);
void BfmeParticleSystemXferMatrix(Xfer &, void *);
void xferBlob_0010CC40(Xfer *, void *);

class Overridable
{
public:
    const Overridable *getFinalOverride() const;
};
struct Rva001D48A0Override
{
    void *vtable;
    const Overridable *next;
};
__forceinline const Rva001D48A0Override *rva001D48A0Final(const Rva001D48A0Override *value)
{
    if (value && value->next)
        return reinterpret_cast<const Rva001D48A0Override *>(value->next->getFinalOverride());
    return value;
}

class Rva001D48A0VirtualView
{
public:
#define R48_SLOT(n) virtual void slot##n();
    R48_SLOT(00) R48_SLOT(04) R48_SLOT(08) R48_SLOT(0c)
    virtual float real10();
    R48_SLOT(14) R48_SLOT(18) R48_SLOT(1c)
    virtual int boolean20();
    R48_SLOT(24)
    virtual Rva001D48A0VirtualView *pointer28();
    R48_SLOT(2c) R48_SLOT(30)
    virtual void invoke34();
    R48_SLOT(38) R48_SLOT(3c) R48_SLOT(40) R48_SLOT(44) R48_SLOT(48) R48_SLOT(4c)
    R48_SLOT(50) R48_SLOT(54) R48_SLOT(58) R48_SLOT(5c) R48_SLOT(60) R48_SLOT(64) R48_SLOT(68)
    virtual float real6c();
#undef R48_SLOT
};
class Rva001D48A0Terrain
{
public:
#define R48_TERRAIN(n) virtual void slot##n();
    R48_TERRAIN(00) R48_TERRAIN(01) R48_TERRAIN(02) R48_TERRAIN(03) R48_TERRAIN(04)
    R48_TERRAIN(05) R48_TERRAIN(06) R48_TERRAIN(07) R48_TERRAIN(08) R48_TERRAIN(09)
    R48_TERRAIN(10) R48_TERRAIN(11) R48_TERRAIN(12) R48_TERRAIN(13) R48_TERRAIN(14)
    R48_TERRAIN(15) R48_TERRAIN(16) R48_TERRAIN(17) R48_TERRAIN(18) R48_TERRAIN(19)
    R48_TERRAIN(20) R48_TERRAIN(21) R48_TERRAIN(22) R48_TERRAIN(23) R48_TERRAIN(24)
    R48_TERRAIN(25) R48_TERRAIN(26) R48_TERRAIN(27) R48_TERRAIN(28) R48_TERRAIN(29)
    R48_TERRAIN(30) R48_TERRAIN(31) R48_TERRAIN(32) R48_TERRAIN(33) R48_TERRAIN(34) R48_TERRAIN(35)
#undef R48_TERRAIN
    virtual void *findTrigger(AsciiString name);
};
#include "../../../Include/Common/NameKeyType.h"
class NameKeyGenerator
{
public:
    AsciiString keyToName(NameKeyType);
    NameKeyType nameToKey(const char *);
};
class Weapon
{
public:
    AsciiString getName() const;
};

// Retail 0x012F0898: use the existing data owner; retain the local pointee view.
extern class GameLogic *TheGameLogic;
class TeamFactory;
class Radar;
extern TeamFactory *TheTeamFactory;
extern Radar *TheRadar;
extern "C" void *__identifier("?TheAI@@3PAVAI@@A");
#define TheAI __identifier("?TheAI@@3PAVAI@@A")
// Retail 0x012EF4CC: use the existing data owner; retain the local pointee view.
extern class TerrainLogic *TheTerrainLogic;
extern "C" NameKeyGenerator *__identifier("?TheNameKeyGenerator@@3PAVNameKeyGenerator@@A");
#define g_theNameKeyGenerator __identifier("?TheNameKeyGenerator@@3PAVNameKeyGenerator@@A")

__forceinline void rva001D48A0SetID(void *owner, unsigned int id)
{
    if (rva001D48A0Field<unsigned int>(owner, 0x74) == id)
        return;
    if (rva001D48A0Field<unsigned int>(owner, 0x74))
        rva001D48A0Call<void, void *>(__identifier("?removeObjectFromLookupTable@GameLogic@@QAEXPAVObject@@@Z"), reinterpret_cast<void *>(TheGameLogic), owner);
    rva001D48A0Field<unsigned int>(owner, 0x74) = id;
    if (id)
        rva001D48A0Call<void, void *>(__identifier("?addObjectToLookupTable@GameLogic@@QAEXPAVObject@@@Z"), reinterpret_cast<void *>(TheGameLogic), owner);
}
__forceinline unsigned int rva001D48A0StateID(void *ai)
{
    void *machine = rva001D48A0Field<void *>(ai, 0x30);
    void *state = rva001D48A0Field<void *>(machine, 0x1c);
    if (state) return rva001D48A0Field<unsigned int>(state, 4);
    return 999999;
}
__forceinline void *rva001D48A0Goal(void *ai)
{
    return rva001D48A0Call0<void *>(__identifier("?getGoalObject@StateMachine@@QAEPAVObject@@XZ"), rva001D48A0Field<void *>(ai, 0x30));
}
__forceinline unsigned int rva001D48A0GoalID(void *ai)
{
    if (rva001D48A0Goal(ai))
        return rva001D48A0Field<unsigned int>(rva001D48A0Goal(ai), 0x74);
    return 0;
}
__forceinline unsigned int rva001D48A0TeamID(void *team)
{
    if (team) return rva001D48A0Field<unsigned int>(team, 8);
    return 0;
}

struct Rva001D48A0Exception { char *text; int tag; };
extern "C" Rva001D48A0Exception *__cdecl __identifier("??0XferException@@QAA@HPBDZZ")(Rva001D48A0Exception *, int, const char *, ...);
#define bfmeFormatText __identifier("??0XferException@@QAA@HPBDZZ")
int g_guardTargetTypeThrowInfo = 0;
extern "C" void __stdcall _CxxThrowException(void *, _ThrowInfo *);
__declspec(noreturn) __forceinline void rva001D48A0Throw(Rva001D48A0Exception &error, int tag)
{
    bfmeFormatText(&error, tag, 0);
    _CxxThrowException(&error, reinterpret_cast<_ThrowInfo *>(&g_guardTargetTypeThrowInfo));
}

extern "C" const void *__identifier("??_7DamageInfo@@6B@")[];

class DamageInfoInput
{
public:
    virtual void rva001D48A0Transfer(Xfer *);
    unsigned int m_04;
    unsigned short m_08;
    int m_0c, m_10, m_14;
    float m_18;
    bool m_1c, m_1d;
    float m_20;
    unsigned int m_24;
    unsigned int m_28;
    float m_2c, m_30, m_34, m_38, m_3c, m_40, m_44;
    __declspec(dllimport) __forceinline DamageInfoInput()
    {
        m_04 = 0; m_08 = 0; m_0c = 0x16; m_10 = 0xf; m_14 = 0;
        m_18 = 0.0f; m_1c = false; m_1d = true; m_20 = 0.0f; m_24 = 0; m_28 = 0;
        m_2c = 0.0f; m_30 = 0.0f; m_34 = 0.0f; m_38 = 0.0f;
        m_3c = 0.0f; m_40 = 0.0f; m_44 = 1.0f;
    }
};
class DamageInfoOutput
{
public:
    virtual void rva001D48A0Transfer(Xfer *);
    float actual, clipped;
    bool noEffect;
    DamageInfoOutput() : actual(0.0f), clipped(0.0f), noEffect(false) {}
};
struct Rva001D28F0Element
{
    void *vtable;
    DamageInfoInput input;
    DamageInfoOutput output;
    Rva001D28F0Element() : vtable((void *)__identifier("??_7DamageInfo@@6B@")) {}
    Rva001D28F0Element(const Rva001D28F0Element &other) : vtable((void *)__identifier("??_7DamageInfo@@6B@")), input(other.input), output(other.output) {}
};
struct Rva001D48A0DamageVirtual { virtual void transfer(Xfer *); };
namespace _STL
{
// ??$__copy@PAURva001D28F0Element@@PAU1@H@_STL@@YAPAURva001D28F0Element@@PAU1@00ABUrandom_access_iterator_tag@0@PAH@Z absent-from-retail
template<> __forceinline Rva001D28F0Element *__copy<Rva001D28F0Element *, Rva001D28F0Element *, int>(
    Rva001D28F0Element *first, Rva001D28F0Element *last, Rva001D28F0Element *result,
    const random_access_iterator_tag &tag, int *distance)
{
    typedef Rva001D28F0Element *(__cdecl *Copy)(Rva001D28F0Element *, Rva001D28F0Element *,
                                            Rva001D28F0Element *, const random_access_iterator_tag &, int *);
    union { void (*fn)(); Copy copy; } call = { __identifier("??$__copy@PAVDamageInfo@@PAV1@H@_STL@@YAPAVDamageInfo@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z") };
    return call.copy(first, last, result, tag, distance);
}
}
struct Rva001D48A0TriggerInfo
{
    void *trigger;
    signed char entered, exited, inside;
};
class Rva001D48A0ModuleData
{
public:
    NameKeyType getModuleTagNameKey() const { return m_moduleTagNameKey; }

private:
    void *m_vtable;
    NameKeyType m_moduleTagNameKey;
};
class Rva001D48A0BehaviorModule
{
public:
    const Rva001D48A0ModuleData *getModuleData() const { return m_moduleData; }
    NameKeyType getModuleTagNameKey() const;

private:
    void *m_vtbl;
    const Rva001D48A0ModuleData *m_moduleData;
};
static __forceinline NameKeyType rva001D48A0ModuleTag(const Rva001D48A0BehaviorModule *module)
{
    return module->getModuleData()->getModuleTagNameKey();
}
class Rva001D48A0ByteSlots
{
public:
    signed char m_bytes[4];
};
struct Rva001D48A0Coord3 { float x, y, z; };
struct Rva001D48A0StatePosition
{
    unsigned char m_beforePosition[0x24];
    Rva001D48A0Coord3 m_position;
    const Rva001D48A0Coord3 *getPosition() const { return &m_position; }
};
typedef Matrix3D Rva001D48A0Matrix;

// DoXfer's this is the Snapshot-subobject view (owner = this-0x60): the vptr
// is not at +0 of this view, so no data member may be declared here (any
// member would sit past a vptr retail does not have at +0). All storage is
// reached by absolute offset through field(); 0x244 below is this-relative
// (= TRUE Object+0x2A4, the weapon-slot bytes).
class Object
{
protected:
    virtual void DoXfer(Xfer &xfer);
public:
    template<class T> __forceinline T &field(int offset) { return rva001D48A0Field<T>(this, offset); }
};

// ?DoXfer@Object@@MAEXAAVXfer@@@Z
void Object::DoXfer(Xfer &xfer)
{
    Rva001D48A0XferView *receiver = reinterpret_cast<Rva001D48A0XferView *>(&xfer);
    MidVirtualSlot90Receiver *typed = reinterpret_cast<MidVirtualSlot90Receiver *>(&xfer);
    Rva001D48A0Version version = { 1, 11 };
    receiver->version(&version);
    receiver->text(&field<AsciiString>(0x1e8));
    bool nonLightCRC = !receiver->IsLightCRC();
    const Rva001D48A0Override *objectTemplate = rva001D48A0Final(field<Rva001D48A0Override *>(-0x5c));
    AsciiString templateName(rva001D48A0Field<AsciiString>(const_cast<Rva001D48A0Override *>(objectTemplate), 0x20));
    receiver->text(&templateName);
    unsigned int id = field<unsigned int>(0x14);
    Rva0010C3C0(typed, &id);
    rva001D48A0SetID(reinterpret_cast<char *>(this) - 0x60, id);
    void *owner = reinterpret_cast<char *>(this) - 0x60;
    if (!receiver->IsLightCRC())
    {
        Rva001D48A0Matrix matrix = field<Rva001D48A0Matrix>(-0x58);
        BfmeParticleSystemXferMatrix(xfer, &matrix);
        if (receiver->IsLoading())
            rva001D48A0Call<void, const Rva001D48A0Matrix *>(__identifier("?rva00132200@Thing@@QAEXPBVMatrix3D@@@Z"), owner, &matrix);
    }
    receiver->unsignedByte(&field<unsigned char>(0x2e4));
    if (nonLightCRC)
        xferBlob_0010CC40(&xfer, &field<unsigned int>(0x1c4));
    else
        rva001D48A0Call<void, Xfer *>(__identifier("?xfer@?$BitFlags@$0MA@@@QAEXPAVXfer@@@Z"), &field<unsigned int>(0x1c4), &xfer);
    receiver->snapshot(field<void *>(0x1b0));
    receiver->unsignedInteger(&field<unsigned int>(0x240));
    if (receiver->IsLightCRC())
    {
        Rva001D48A0VirtualView *body = field<Rva001D48A0VirtualView *>(0x1a0);
        float health = body->real10();
        receiver->real(&health);
        float maxHealth = field<Rva001D48A0VirtualView *>(0x1a0)->real6c();
        receiver->real(&maxHealth);
        Rva0010C3C0(typed, &field<unsigned int>(0x18));
        Rva0010C3C0(typed, &field<unsigned int>(0x1c));
        receiver->integerCoord3(&field<int>(0x2a4));
        receiver->integerCoord2(&field<int>(0x3c));
        receiver->integerCoord2(&field<int>(0x44));
        receiver->text(&field<AsciiString>(0x1e0));
        void *ai = field<void *>(0x1a4);
        if (ai)
        {
            AsciiString name = reinterpret_cast<Weapon *>(ai)->getName();
            receiver->text(&name);
            unsigned int stateId = rva001D48A0StateID(ai);
            receiver->unsignedInteger(&stateId);
            unsigned int target = rva001D48A0GoalID(ai);
            Rva0010C3C0(typed, &target);
            Rva001D48A0StatePosition *machine = rva001D48A0Field<Rva001D48A0StatePosition *>(ai, 0x30);
            Rva001D48A0Coord3 coord;
            if (machine->getPosition())
            {
                Rva001D48A0StatePosition *fresh = rva001D48A0Field<Rva001D48A0StatePosition *>(ai, 0x30);
                coord.x = fresh->m_position.x;
                coord.y = fresh->m_position.y;
                coord.z = fresh->m_position.z;
            }
            else { coord.x = 0.0f; coord.y = 0.0f; coord.z = 0.0f; }
            receiver->realCoord3(&coord);
        }
        for (int i = 0; i < 4; ++i)
        {
            void *weapon = rva001D48A0Call<void *, int>(__identifier("?getWeaponInWeaponSlot@WeaponSet@@QBEPAVWeapon@@W4WeaponSlotType@@@Z"), &field<unsigned int>(0x204), i);
            if (weapon) receiver->snapshot(weapon);
        }
        return;
    }
    void *team = field<void *>(0x1dc);
    unsigned int teamId = rva001D48A0TeamID(team);
    receiver->unsignedInteger(&teamId);
    Rva0010C3C0(typed, &field<unsigned int>(0x18));
    Rva0010C3C0(typed, &field<unsigned int>(0x1c));
    Rva001D48A0VirtualView *draw = reinterpret_cast<Rva001D48A0VirtualView *>(owner)->pointer28();
    unsigned int drawableId = draw ? rva001D48A0Call0<unsigned int>(__identifier("?getID@Drawable@@QBE?AW4DrawableID@@XZ"), draw) : 0;
    if (!receiver->IsCRC()) Rva0010C3E0(typed, &drawableId);
    if (receiver->IsLoading())
    {
        if (!draw)
        {
            Rva001D48A0Exception error;
            rva001D48A0Throw(error, 0);
        }
        rva001D48A0Call<void, unsigned int>(__identifier("?setID@Drawable@@QAEXW4DrawableID@@@Z"), draw, drawableId);
    }
    receiver->text(&field<AsciiString>(0x24));
    rva001D48A0Call<void, Xfer *>(__identifier("?bfmeSaveBH@BfmeSubTwoBH@@QAEXPAVBfmeAgentBH@@@Z"), &field<unsigned int>(0x30), &xfer);
    receiver->integerCoord2(&field<int>(0x3c));
    receiver->integerCoord2(&field<int>(0x44));
    rva001D48A0Call<void, Xfer *>(__identifier("?xfer@Rva001CB270BitFlags@@QAEXPAVXfer@@@Z"), &field<unsigned int>(0xb0), &xfer);
    receiver->unsignedByte(&field<unsigned char>(0x2e3));
    receiver->unsignedInteger(&field<unsigned int>(0x30c));
    if (receiver->IsLoading())
    {
        team = rva001D48A0Call<void *, unsigned int>(__identifier("?findTeamByID@TeamFactory@@QAEPAVTeam@@I@Z"), TheTeamFactory, teamId);
        if (!team)
        {
            Rva001D48A0Exception error;
            rva001D48A0Throw(error, 5);
        }
        struct Restore { void method(void *, bool); };
        typedef void (Restore::*Fn)(void *, bool);
        union { void (*fn)(); Fn member; } call = { __identifier("?setOrRestoreTeam@Object@@IAEXPAVTeam@@_N@Z") };
        (reinterpret_cast<Restore *>(owner)->*call.member)(team, true);
    }
    receiver->snapshot(&field<unsigned int>(0x4c));
    receiver->real(&field<float>(0x134));
    receiver->real(&field<float>(0x138));
    receiver->real(&field<float>(0x13c));
    rva001D48A0Call<void, Xfer *>(__identifier("?xfer@Rva001C4CC0@@QAEXPAVRva001C4CC0XferView@@@Z"), &field<unsigned int>(0x144), &xfer);
    receiver->boolean(&field<bool>(0x2e7));
    for (int i = 0; i < 11; ++i)
        receiver->unsignedInteger(&field<unsigned int>(0x148 + i * 4));
    if (receiver->IsLoading() && field<void *>(0x1ac))
        rva001D48A0Call<void, void *>(__identifier("?removeObject@Radar@@QAEXPAVObject@@@Z"), TheRadar, owner);
    if (receiver->IsStoring())
    {
        void *container = field<void *>(0x1b4);
        if (container)
            field<unsigned int>(0x1b8) = rva001D48A0Field<unsigned int>(container, 0x74);
        else
            field<unsigned int>(0x1b8) = 0;
    }
    unsigned int *serializedId = &field<unsigned int>(0x1b8);
    Rva0010C3C0(typed, serializedId);
    receiver->unsignedInteger(&field<unsigned int>(0x1bc));
    receiver->real(&field<float>(0x1c0));
    receiver->text(&field<AsciiString>(0x1e0));
    receiver->integer(&field<int>(0x1e4));
    receiver->realCoord3(&field<float>(0x1ec));
    receiver->realCoord3(&field<float>(0x248));
    Rva0010C3C0(typed, &field<unsigned int>(0x254));
    typedef _STL::pair<int, AsciiString> MissingTrigger;
    _STL::list<MissingTrigger> &missingTriggers = field<_STL::list<MissingTrigger> >(0x2b0);
    rva001D48A0Call0<void>(__identifier("?clear@?$_List_base@UGen_t_001c6230_p8cd@@V?$allocator@UGen_t_001c6230_p8cd@@@_STL@@@_STL@@QAEXXZ"), &missingTriggers);
    *receiver == field<signed char>(0x2e6);
    receiver->unsignedInteger(&field<unsigned int>(0x2a0));
    receiver->integerCoord3(&field<int>(0x2a4));
    if (field<signed char>(0x2e6) < 0 || field<signed char>(0x2e6) > 5)
    {
        Rva001D48A0Exception error;
        rva001D48A0Throw(error, 5);
    }
    for (int i = 0; i < field<signed char>(0x2e6); ++i)
    {
        AsciiString triggerName;
        Rva001D48A0TriggerInfo &trigger = field<Rva001D48A0TriggerInfo>(0x278 + i * 8);
        if (trigger.trigger) triggerName = rva001D48A0Field<AsciiString>(trigger.trigger, 8);
        receiver->text(&triggerName);
        if (receiver->IsLoading())
            trigger.trigger = reinterpret_cast<Rva001D48A0Terrain *>( TheTerrainLogic )->findTrigger(triggerName);
        *receiver == trigger.entered;
        *receiver == trigger.exited;
        *receiver == trigger.inside;
        if (!trigger.trigger)
            missingTriggers.push_back(_STL::make_pair(i, triggerName));
    }
    Rva0010BF60(typed, &field<unsigned int>(0x2b4));
    Rva0010BF60(typed, &field<unsigned int>(0x2b8));
    receiver->boolean(&field<bool>(0x2e0));
    receiver->unsignedInteger(&field<unsigned int>(0x2d0));
    Rva0010BE60(typed, &field<unsigned int>(0x2bc));
    if (field<unsigned int>(0x2bc)) receiver->realCoord2(&field<float>(0x2c0));
    unsigned short moduleCount = 0;
    for (Rva001D48A0BehaviorModule **behaviorModule = field<Rva001D48A0BehaviorModule **>(0x190); *behaviorModule; ++behaviorModule) ++moduleCount;
    receiver->unsignedShort(&moduleCount);
    AsciiString moduleIdentifier;
    Rva001D48A0BehaviorModule *module;
    if (receiver->IsStoring())
    {
        for (Rva001D48A0BehaviorModule **behaviorModule = field<Rva001D48A0BehaviorModule **>(0x190); *behaviorModule; ++behaviorModule)
        {
            module = *behaviorModule;
            moduleIdentifier = g_theNameKeyGenerator->keyToName(rva001D48A0ModuleTag(module));
            receiver->text(&moduleIdentifier);
            receiver->beginBlock("BehaviorModule");
            receiver->snapshot(module);
            receiver->endBlock();
        }
    }
    else
    {
        AsciiString otherModuleIdentifier;
        for (unsigned short i = 0; i < moduleCount; ++i)
        {
            receiver->text(&moduleIdentifier);
            NameKeyType key = g_theNameKeyGenerator->nameToKey(moduleIdentifier.str());
            module = 0;
            for (Rva001D48A0BehaviorModule **behaviorModule = field<Rva001D48A0BehaviorModule **>(0x190); behaviorModule && *behaviorModule; ++behaviorModule)
            {
                if (key == rva001D48A0ModuleTag(*behaviorModule)) { module = *behaviorModule; break; }
            }
            if (!module) receiver->skipBlock("BehaviorModule");
            else
            {
                receiver->beginBlock("BehaviorModule");
                receiver->snapshot(module);
                receiver->endBlock();
            }
        }
    }
    Rva0010C3C0(typed, &field<unsigned int>(0x270));
    receiver->unsignedInteger(&field<unsigned int>(0x274));
    receiver->snapshot(field<void *>(0x188));
    rva001D48A0Call<void, Xfer *>(__identifier("?xfer@BfmeWeaponSetFlags@@QAEXPAVBfmeWeaponSetXferView@@@Z"), &field<unsigned int>(0x23c), &xfer);
    signed char *weaponSlot = &field<signed char>(0x244);
    for (int i = 0; i < 4; ++i) *receiver == weaponSlot[i];
    receiver->snapshot(&field<unsigned int>(0x204));
    rva001D48A0Call<void, Xfer *>(__identifier("?transfer@NamedBits1CB730@@QAEXPAVXfer@@@Z"), &field<unsigned int>(0x260), &xfer);
    receiver->text(&field<AsciiString>(0x2c8));
    if (version.version >= 11) receiver->text(&field<AsciiString>(0x2cc));
    receiver->boolean(&field<bool>(0x2e1));
    receiver->boolean(&field<bool>(0x2e2));
    receiver->boolean(&field<bool>(0x2e8));
    if (!receiver->IsCRC()) receiver->unsignedInteger(&field<unsigned int>(0x2d4));
    if (receiver->IsStoring())
    {
        unsigned int count = field<_STL::vector<Rva001D28F0Element> >(0x2ec).size();
        receiver->unsignedInteger(&count);
        for (_STL::vector<Rva001D28F0Element>::iterator i = field<_STL::vector<Rva001D28F0Element> >(0x2ec).begin(); i != field<_STL::vector<Rva001D28F0Element> >(0x2ec).end(); ++i)
            reinterpret_cast<Rva001D48A0DamageVirtual *>(&*i)->transfer(&xfer);
    }
    else
    {
        field<_STL::vector<Rva001D28F0Element> >(0x2ec).clear();
        unsigned int count;
        receiver->unsignedInteger(&count);
        for (unsigned int i = 0; i < count; ++i)
        {
            Rva001D28F0Element item;
            rva001D48A0Call<void, Xfer *>(__identifier("?bfmeTakeHP@BfmeThingHP@@QAEXPAVBfmeItemHP@@@Z"), &item, &xfer);
            field<_STL::vector<Rva001D28F0Element> >(0x2ec).push_back(item);
        }
    }
    receiver->unsignedInteger(&field<unsigned int>(0x2fc));
    receiver->real(&field<float>(0x2f8));
    Rva0010C3C0(typed, &field<unsigned int>(0x300));
    receiver->boolean(&field<bool>(0x30a));
    receiver->unsignedByte(&field<unsigned char>(0x2e5));
    if (!receiver->IsCRC())
    {
        receiver->integer(&field<int>(0x310));
        if (version.version < 10)
        {
            int oldValue;
            receiver->integer(&oldValue);
            AsciiString oldName;
            receiver->text(&oldName);
        }
        if (version.version >= 7)
            rva001D48A0Call<void, Xfer *>(__identifier("?xfer@Rva001C2E50@@QAEXPAVXfer@@@Z"), &field<unsigned int>(0x314), &xfer);
        else if (version.version >= 6)
        {
            receiver->integer(&field<int>(0x318));
            receiver->integer(&field<int>(0x31c));
            receiver->integer(&field<int>(0x320));
        }
    }
    receiver->boolean(&field<bool>(0x33c));
    receiver->boolean(&field<bool>(0x130));
    receiver->boolean(&field<bool>(0x308));
    receiver->integer(&field<int>(0x338));
    receiver->real(&field<float>(0x140));
    receiver->real(&field<float>(0x12c));
    if (receiver->IsLoading())
    {
        Rva001D48A0VirtualView *drawable = reinterpret_cast<Rva001D48A0VirtualView *>(owner)->pointer28();
        if (drawable) drawable->invoke34();
    }
    if (version.version >= 2) receiver->unsignedInteger(&field<unsigned int>(0x2d8));
    if (version.version >= 3) receiver->unsignedInteger(&field<unsigned int>(0x2dc));
    if (version.version >= 4) receiver->boolean(&field<bool>(0x348));
    receiver->unsignedInteger(&field<unsigned int>(0x34c));
    if (version.version >= 5) Rva0010C3C0(typed, &field<unsigned int>(0x340));
    if (version.version >= 8) Rva0010C3C0(typed, &field<unsigned int>(0x344));
    if (version.version >= 9) receiver->real(&field<float>(0x1f8));
    if (receiver->IsLoading())
    {
        objectTemplate = rva001D48A0Final(field<Rva001D48A0Override *>(-0x5c));
        if (rva001D48A0Field<unsigned int>(const_cast<Rva001D48A0Override *>(objectTemplate), 0xcc) & 0x08000000)
        {
            if (!(field<unsigned char>(0x2e4) & 1) || (field<Rva001D48A0VirtualView *>(0x1a0) && !field<Rva001D48A0VirtualView *>(0x1a0)->boolean20()))
                rva001D48A0Call<void, void *>(__identifier("?addObjectToPathfindMap@Pathfinder@@QAEXPAVObject@@@Z"), rva001D48A0Field<void *>(TheAI, 0xc), owner);
        }
    }
}

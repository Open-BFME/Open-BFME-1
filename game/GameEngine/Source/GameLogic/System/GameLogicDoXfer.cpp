// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Iinputs/reference/shims/stringbaseunicode /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWMath /Igame/GameEngine/Source/Common/System /Igame/GameEngine/Include
// stlport
//
// GameLogic::DoXfer(Xfer &), retail RVA 0x00391C40, 2323 bytes: the RET 4 at
// +0x910 ends the body and INT3 padding follows.
//
// Identity: the GameLogic secondary Snapshot table at VA 0x010EB560 reaches this
// body from slot 3 through ILT 0x000464BB, and the derived Win32GameLogic table
// at 0x0111CA48 agrees; tools/ilt_oracle.py CONFIRMS
// ?DoXfer@GameLogic@@MAEXAAVXfer@@@Z.  See
// targets/game/reverse/identity_evidence/00391c40-doxfer-native-begin.md.
//
// Body: version 1/4, the skirmish user name when the game version is 4 and the
// game is a skirmish, the light-CRC early out that transfers only each object
// position, the FP-mode enter/leave bracket, the object TOC, the save/load
// object loop (TOC entry by template name on save, by id on load, ThingFactory
// template lookup and newObject creation), the CampaignManager / CaveSystem /
// LargeGroupAudio snapshots, and the two AsciiString hash maps (buildable
// status at +0x0C, control-bar override at +0x20) whose load paths refuse a
// non-empty table with XferException(5, 0).
//
// The two hash maps use the same native functors as GameLogicConstructor.cpp.
// The save loops obtain a mutable iterator from begin() and convert it to
// const_iterator.
//
// The four XferException(5, 0) sites push ThrowInfo VA 0x011DFE5C before the
// _CxxThrowException import thunk at 0x009F6D00.  A `throw XferException(5, 0)`
// makes MSVC 7.1 reference a fresh __TI1?AVXferException@@ COMDAT, which the
// DIR32 gate refuses because data_rows.csv already owns the head of that VA as
// ?g_guardTargetTypeThrowInfo@@3HA.  The sites therefore construct the
// exception in place into POD storage (no destructor registration, so the frame
// stays retail-shaped) and call the recorded throw helper, exactly as the landed
// SequentialScript_xfer.cpp, TeamInQueueXfer.cpp, PlayerListXfer.cpp,
// BoneFXUpdateXfer.cpp and Rva001D48A0Xfer.cpp do.
#define _STLP_NO_EXCEPTIONS 1
#include <stddef.h>
#include <hash_map>
#include <list>
#include <vector>
#include <bitset>
typedef _STL::bitset<86> Rva00391C40StatusBits;
#include "../../../../Libraries/Source/string/StringBase.h"
template <> inline const char *StringBase<char>::str() const
{
    static const char TheNullChr = 0;
    if (m_data)
        return peek();
    return &TheNullChr;
}
template <> inline bool StringBase<char>::isEmpty() const
{
    return !m_data || m_data->length == 0;
}
#include "ascii_string.h"
template <> __declspec(nothrow) int StringBase<wchar_t>::compare(const StringBase<wchar_t> &) const;
#include "Common/UnicodeString.h"
#include "../../../../Libraries/Source/math/MathCoord3D.h"
#include "../../../../Libraries/Source/xfer/xfer.h"
#include "snapshot.h"
typedef bool Bool;
#include "../../../../Libraries/Source/subsystem/SubsystemInterface.h"
inline UnicodeString::~UnicodeString()
{
    ((StringBase<wchar_t> *)this)->releaseBuffer();
}
inline Coord3D::Coord3D() {}
inline Coord3D::~Coord3D() {}
inline Coord3D::Coord3D(int a, int b, int c)
{
    x = (float)a;
    y = (float)b;
    z = (float)c;
}
inline Coord3D::Coord3D(const Coord3D &p)
{
    x = p.x;
    y = p.y;
    z = p.z;
}
inline Coord3DBase &Coord3DBase::operator=(const Coord3DBase &p)
{
    struct Words
    {
        unsigned x, y, z;
    };
    *(Words *)this = *(const Words *)&p;
    return *this;
}
class XferException
{
  public:
    XferException(int tag, const char *format, ...);
    XferException(const XferException &);
    ~XferException();
    char *text;
    int tagValue;
};
// Retail pushes ThrowInfo VA 0x011DFE5C before the _CxxThrowException import
// thunk (0x009F6D00).  `throw XferException(5, 0)` makes MSVC 7.1 reference a
// fresh __TI1?AVXferException@@ COMDAT that the DIR32 gate cannot own (the data
// ledger owns the head of that VA as ?g_guardTargetTypeThrowInfo@@3HA), so the
// four sites spell the throw the way the landed SequentialScript_xfer.cpp,
// TeamInQueueXfer.cpp and PlayerListXfer.cpp do: construct in place into POD
// storage (no destructor registration, so the frame stays retail-shaped) and
// call the recorded throw helper.
extern int g_guardTargetTypeThrowInfo;
extern void __declspec(noreturn) __stdcall _CxxThrowException(void *, void *);
struct Rva00391C40ErrorStorage
{
    char *text;
    int tagValue;
};
extern "C" void __identifier("?getFinalOverride@Overridable@@QBEPBV1@XZ")() throw(...);
extern "C" void __identifier("??A?$hash_map@VAsciiString@@W4Rva0038EE10Mapped@@U?$hash@VAsciiString@@@rts@@U?$equal_to@VAsciiString@@@_STL@@V?$allocator@U?$pair@$$CBVAsciiString@@W4Rva0038EE10Mapped@@@_STL@@@6@@_STL@@QAEAAW4Rva0038EE10Mapped@@ABVAsciiString@@@Z")() throw(...);
extern "C" void __identifier("?Rva0010C3C0@@YAAAVXfer@@PAVMidVirtualSlot90Receiver@@PAX@Z")() throw(...);
extern void j_00010898();
extern "C" void __identifier("??1?$_Rb_tree@PAURva001408C0Target@@PAU1@U?$_Identity@PAURva001408C0Target@@@_STL@@U?$less@PAURva001408C0Target@@@3@V?$allocator@PAURva001408C0Target@@@3@@_STL@@QAE@XZ")() throw(...);
extern "C" void __identifier("?rva00144DC0@ThingTemplate@@QAEXAAVAssetList@@PAX@Z")() throw(...);
extern "C" void __identifier("?Rva0010BFC0@@YAXPAVMidVirtualSlot90Receiver@@PAX@Z")() throw(...);
extern "C" void __identifier("?xferObjectTOC@GameLogic@@AAEXAAVXfer@@@Z")() throw(...);
extern void j_000226ec();
extern "C" void __identifier("?findTemplate@BfmeThingFactory@@QAEPBVThingTemplate@@ABVAsciiString@@@Z")() throw(...);
extern "C" void __identifier("?bfmeGoBRA@BfmeThingBRA@@QAE_NXZ")() throw(...);
extern "C" void __identifier("??0BfmeList950B@@QAE@XZ")() throw(...);
extern "C" void __identifier("?findTOCEntryByName@GameLogic@@AAEPAUObjectTOCEntry@1@VAsciiString@@@Z")() throw(...);
extern "C" void __identifier("??A?$hash_map@VAsciiString@@W4BuildableStatus@@U?$hash@VAsciiString@@@rts@@U?$equal_to@VAsciiString@@@4@V?$allocator@U?$pair@$$CBVAsciiString@@W4BuildableStatus@@@_STL@@@_STL@@@_STL@@QAEAAW4BuildableStatus@@ABVAsciiString@@@Z")() throw(...);
extern "C" void __identifier("?findCommandButton@ControlBar@@QAEPBVCommandButton@@ABVAsciiString@@@Z")() throw(...);
extern "C" void __identifier("?Rva0010BDE0@@YAXPAVMidVirtualSlot90Receiver@@PAX@Z")() throw(...);
extern "C" void __identifier("?prepareLogicForObjectLoad@GameLogic@@AAEXXZ")() throw(...);
extern "C" void __identifier("?newObject@ThingFactory@@QAEPAVObject@@PBVThingTemplate@@PAVTeam@@ABV?$BitFlags@$0FG@@@I@Z")() throw(...);
extern "C" void __identifier("?Rva0009FBB0@Gen0009FBB0Owner@@QAEXVUnicodeString@@@Z")() throw(...);
extern void j_00046b82();
extern void j_00047767();
extern void Rva009EBAC0(int);
extern void setFPMode();
class SkirmishPreferences
{
  public:
    SkirmishPreferences();
    virtual ~SkirmishPreferences();
    char data[20];
    UnicodeString getUserName();
    void writeRoute()
    {
        typedef void (SkirmishPreferences::*P)();
        union
        {
            void (*raw)();
            P member;
        } r = {__identifier("?bfmeGoBRA@BfmeThingBRA@@QAE_NXZ")};
        (this->*r.member)();
    }
};
class Rva00391C40BlockView
{
  public:
    virtual void slot000();
    virtual void slot004();
    virtual void slot008();
    virtual void slot00c();
    virtual void slot010();
    virtual int begin(const char *);
    virtual void end();
    virtual void skip(const char *);
};
inline void transferId(Xfer *xfer, unsigned *p)
{
    typedef void(__cdecl * P)(Xfer *, unsigned *);
    ((P)__identifier("?Rva0010C3C0@@YAAAVXfer@@PAVMidVirtualSlot90Receiver@@PAX@Z"))(xfer, p);
}
#include "Common/Enums/BuildableStatus.h"
inline void transferBuildable(Xfer *xfer, BuildableStatus *p)
{
    typedef void(__cdecl * P)(Xfer *, BuildableStatus *);
    ((P)__identifier("?Rva0010BFC0@@YAXPAVMidVirtualSlot90Receiver@@PAX@Z"))(xfer, p);
}
inline void transferDifficulty(Xfer *xfer, int *p)
{
    typedef void(__cdecl * P)(Xfer *, int *);
    ((P)__identifier("?Rva0010BDE0@@YAXPAVMidVirtualSlot90Receiver@@PAX@Z"))(xfer, p);
}
namespace rts
{
template <class T> struct hash;
template <class T> struct equal_to;
template <> struct hash<AsciiString>
{
    unsigned operator()(AsciiString value) const
    {
        return (unsigned)_STL::__stl_hash_string(value.str());
    }
};
template <> struct equal_to<AsciiString>
{
    int operator()(const AsciiString &, const AsciiString &) const;
};
} // namespace rts
class CommandButton
{
  public:
    char pad000[12];
    AsciiString at00c;
};
template <class T, class H = rts::hash<AsciiString>, class E = rts::equal_to<AsciiString> >
struct Rva00391C40Map
{
    typedef _STL::hash_map<AsciiString, T, H, E> Native;
    typedef typename Native::const_iterator const_iterator;
    Native table;
    T &index(const AsciiString &key, void (*target)())
    {
        typedef T &(Rva00391C40Map::*P)(const AsciiString &);
        union
        {
            void (*raw)();
            P member;
        } r = {target};
        return (this->*r.member)(key);
    }
};
struct Rva00391C40Entry
{
    AsciiString at000;
    unsigned short at004;
};
struct Rva00391C40UnsignedShortArgument
{
    unsigned short *value;
};
typedef Xfer *(__fastcall *Rva00391C40UnsignedShortSlot)(Xfer *, Rva00391C40UnsignedShortArgument);
struct Rva00391C40XferVtable
{
    void *slots[31];
    Rva00391C40UnsignedShortSlot transferUnsignedShort;
};
__forceinline void Rva00391C40TransferUnsignedShort(Xfer *xfer, unsigned short *value)
{
    Rva00391C40XferVtable *vtable = *(Rva00391C40XferVtable **)xfer;
    Rva00391C40UnsignedShortArgument argument;
    argument.value = value;
    vtable->transferUnsignedShort(xfer, argument);
}

class Rva00391C40Thing;
struct Rva00391C40Redirect
{
    Rva00391C40Thing *get()
    {
        typedef Rva00391C40Thing *(Rva00391C40Redirect::*P)();
        union
        {
            void (*raw)();
            P member;
        } r = {__identifier("?getFinalOverride@Overridable@@QBEPBV1@XZ")};
        return (this->*r.member)();
    }
};
struct Rva00391C40Extra
{
    char data[20];
    Rva00391C40Extra()
    {
        typedef void (Rva00391C40Extra::*P)();
        union
        {
            void (*raw)();
            P member;
        } r = {__identifier("??0BfmeList950B@@QAE@XZ")};
        (this->*r.member)();
    }
    ~Rva00391C40Extra()
    {
        typedef void (Rva00391C40Extra::*P)();
        union
        {
            void (*raw)();
            P member;
        } r = {__identifier("??1?$_Rb_tree@PAURva001408C0Target@@PAU1@U?$_Identity@PAURva001408C0Target@@@_STL@@U?$less@PAURva001408C0Target@@@3@V?$allocator@PAURva001408C0Target@@@3@@_STL@@QAE@XZ")};
        (this->*r.member)();
    }
};
class Rva00391C40Thing
{
  public:
    char pad000[4];
    Rva00391C40Redirect *at004;
    char pad008[24];
    AsciiString at020;
    void read(Rva00391C40Extra *extra, bool *flag)
    {
        typedef void (Rva00391C40Thing::*P)(Rva00391C40Extra *, bool *);
        union
        {
            void (*raw)();
            P member;
        } r = {__identifier("?rva00144DC0@ThingTemplate@@QAEXAAVAssetList@@PAX@Z")};
        (this->*r.member)(extra, flag);
    }
};
struct Rva00391C40ObjectPrefix
{
    virtual ~Rva00391C40ObjectPrefix();
    Rva00391C40Thing *at004;
    char pad008[0x30];
    Coord3D at038;
    char pad044[0x1c];
};
struct Rva00391C40Object : Rva00391C40ObjectPrefix, Snapshot
{
    char pad064[0x10];
    unsigned at074;
    char pad078[0x10];
    Rva00391C40Object *at088;
    const Rva00391C40Thing *get() const
    {
        Rva00391C40Thing *p = at004;
        if (p && p->at004)
            p = p->at004->get();
        return p;
    }
};
struct Rva00391C40Team
{
};
struct Rva00391C40Player
{
    char pad000[0x230];
    Rva00391C40Team *at230;
};
struct Rva00391C40PlayerList
{
    char pad000[20];
    Rva00391C40Player *at014;
};
struct Rva00391C40Factory
{
    Rva00391C40Thing *find(const AsciiString &name)
    {
        typedef Rva00391C40Thing *(Rva00391C40Factory::*P)(const AsciiString &);
        union
        {
            void (*raw)();
            P member;
        } r = {__identifier("?findTemplate@BfmeThingFactory@@QAEPBVThingTemplate@@ABVAsciiString@@@Z")};
        return (this->*r.member)(name);
    }
    Rva00391C40Object *create(Rva00391C40Thing *t, Rva00391C40Team *team, const Rva00391C40StatusBits &status,
                              unsigned id)
    {
        typedef Rva00391C40Object *(Rva00391C40Factory::*P)(Rva00391C40Thing *, Rva00391C40Team *,
                                                            const Rva00391C40StatusBits &, unsigned);
        union
        {
            void (*raw)();
            P member;
        } r = {__identifier("?newObject@ThingFactory@@QAEPAVObject@@PBVThingTemplate@@PAVTeam@@ABV?$BitFlags@$0FG@@@I@Z")};
        return (this->*r.member)(t, team, status, id);
    }
};
struct Rva00391C40Control
{
    CommandButton *find(const AsciiString &name)
    {
        typedef CommandButton *(Rva00391C40Control::*P)(const AsciiString &);
        union
        {
            void (*raw)();
            P member;
        } r = {__identifier("?findCommandButton@ControlBar@@QAEPBVCommandButton@@ABVAsciiString@@@Z")};
        return (this->*r.member)(name);
    }
};
struct Rva00391C40Secondary : SubsystemInterface, Snapshot
{
};
class PlayerList;
class ThingFactory;
class ControlBar;
class CampaignManager;
class CaveSystem;
class LargeGroupAudio;
extern PlayerList *ThePlayerList;           // 0x012ED748 (data_rows)
extern ThingFactory *TheThingFactory;       // 0x012EF1D8 (data_rows)
extern ControlBar *TheControlBar;           // 0x012F33F8 (data_rows)
extern CampaignManager *TheCampaignManager; // 0x012F4CB0 (data_rows)
extern CaveSystem *TheCaveSystem;           // 0x012F086C (dir32)
extern LargeGroupAudio *TheLargeGroupAudio; // 0x012F1044 (data_rows)
struct Rva00391C40Complete
{
    void enter()
    {
        if (at1a0 == 0)
            setFPMode();
        ++at1a0;
    }
    void leave()
    {
        --at1a0;
    }
    char pad000[0x1a0];
    int at1a0;
    char pad1a4[8];
    _STL::list<Rva00391C40Entry> at1ac;
    Rva00391C40Entry *findId(unsigned short number)
    {
        const _STL::list<Rva00391C40Entry>::iterator last = at1ac.end();
        for (_STL::list<Rva00391C40Entry>::iterator it = at1ac.begin(); it != last; ++it)
            if (it->at004 == number)
                return &*it;
        return 0;
    }
    void toc(Xfer *xfer)
    {
        typedef void (Rva00391C40Complete::*P)(Xfer *);
        union
        {
            void (*raw)();
            P member;
        } r = {__identifier("?xferObjectTOC@GameLogic@@AAEXAAVXfer@@@Z")};
        (this->*r.member)(xfer);
    }
    void prepare()
    {
        typedef void (Rva00391C40Complete::*P)();
        union
        {
            void (*raw)();
            P member;
        } r = {__identifier("?prepareLogicForObjectLoad@GameLogic@@AAEXXZ")};
        (this->*r.member)();
    }
};
class GameLogic : public SubsystemInterface, public Snapshot
{
  public:
    Rva00391C40Map<BuildableStatus> at00c;
    Rva00391C40Map<const CommandButton *> at020;
    char pad034[8];
    unsigned at03c;
    char pad040[0x4c];
    int at08c;
    bool at090, at091, at092, at093, at094, at095, at096;
    char pad097;
    int at098, at09c;
    char pad0a0[8];
    Rva00391C40Object *at0a8;
    char pad0ac[0x60];
    int at10c, at110;
    bool at114;
    char pad115[0x47];
    _STL::vector<unsigned> at15c;
    int at168;
    unsigned at16c;
    char pad170[0x30];
    int at1a0;
    char pad1a4[8];
    _STL::list<Rva00391C40Entry> at1ac;
    unsigned getCount() const
    {
        unsigned n = 0;
        for (Rva00391C40Object *obj = at0a8; obj; obj = obj->at088)
            ++n;
        return n;
    }

  protected:
    virtual void DoXfer(Xfer &xfer);
};
void GameLogic::DoXfer(Xfer &xfer)
{
    unsigned id;
    union
    {
        Xfer::Version version;
        unsigned versionWord;
    };
    version.data[0] = 1;
    version.data[1] = 4;
    xfer == version;
    if (version.data[1] >= 4 && at10c == 2)
    {
        SkirmishPreferences prefs;
        UnicodeString name = prefs.getUserName();
        xfer == name;
        if (xfer.IsLoading() && ((const StringBase<wchar_t> *)&prefs.getUserName())->compare(*(const StringBase<wchar_t> *)&name) != 0)
        {
            typedef void (SkirmishPreferences::*P)(UnicodeString);
            union
            {
                void (*raw)();
                P member;
            } r = {__identifier("?Rva0009FBB0@Gen0009FBB0Owner@@QAEXVUnicodeString@@@Z")};
            (prefs.*r.member)(name);
            prefs.writeRoute();
        }
    }
    xfer == at03c;
    xfer == at168;
    xfer == at114;
    if (xfer.IsLightCRC())
    {
        for (Rva00391C40Object *obj = at0a8; obj; obj = obj->at088)
        {
            Coord3D pos = obj->at038;
            xfer == (Coord3DBase &)pos;
        }
        return;
    }
    Rva00391C40Complete *owner = (Rva00391C40Complete *)this;
    owner->enter();
    owner->toc(&xfer);
    if (xfer.IsLoading())
        owner->prepare();
    unsigned count = getCount();
    xfer == count;
    if (xfer.IsStoring())
    {
        for (Rva00391C40Object *obj = at0a8; obj; obj = obj->at088)
        {
            typedef Rva00391C40Entry *(Rva00391C40Complete::*P)(AsciiString);
            union
            {
                void (*raw)();
                P member;
            } r = {__identifier("?findTOCEntryByName@GameLogic@@AAEPAUObjectTOCEntry@1@VAsciiString@@@Z")};
            Rva00391C40Entry *entry = (owner->*r.member)(obj->get()->at020);
            if (!entry)
                {
                    Rva00391C40ErrorStorage error;
                    ((XferException *)&error)->XferException::XferException(5, 0);
                    _CxxThrowException(&error, &g_guardTargetTypeThrowInfo);
                }
            xfer == entry->at004;
            id = obj->at074;
            transferId(&xfer, &id);
            ((Rva00391C40BlockView *)&xfer)->begin("Object");
            xfer == *(Snapshot *)obj;
            ((Rva00391C40BlockView *)&xfer)->end();
        }
    }
    else
    {
        Rva00391C40Team *team = ((Rva00391C40PlayerList *)ThePlayerList)->at014->at230;
        unsigned short number;
        for (unsigned i = 0; i < count; ++i)
        {
            Rva00391C40TransferUnsignedShort(&xfer, &number);
            Rva00391C40Entry *entry = owner->findId(number);
            if (!entry)
                {
                    Rva00391C40ErrorStorage error;
                    ((XferException *)&error)->XferException::XferException(5, 0);
                    _CxxThrowException(&error, &g_guardTargetTypeThrowInfo);
                }
            transferId(&xfer, &id);
            Rva00391C40Thing *thing = ((Rva00391C40Factory *)TheThingFactory)->find(entry->at000);
            if (!thing)
            {
                ((Rva00391C40BlockView *)&xfer)->skip("Object");
                continue;
            }
            union
            {
                bool flag;
                unsigned flagWord;
            };
            flag = false;
            Rva00391C40Extra extra;
            thing->read(&extra, &flag);
            Rva009EBAC0((int)&extra);
            // The callee's third argument is the 86-bit ObjectStatus mask,
            // not a position: canonical ThingFactory::newObject pin + forwarder.
            Rva00391C40Object *obj =
                ((Rva00391C40Factory *)TheThingFactory)->create(thing, team, Rva00391C40StatusBits(), id);
            ((Rva00391C40BlockView *)&xfer)->begin("Object");
            xfer == *(Snapshot *)obj;
            ((Rva00391C40BlockView *)&xfer)->end();
        }
    }
    xfer == *(Snapshot *)TheCampaignManager;
    xfer == *(Snapshot *)(Rva00391C40Secondary *)TheCaveSystem;
    xfer == *(Snapshot *)(Rva00391C40Secondary *)TheLargeGroupAudio;
    xfer == at090;
    xfer == at110;
    if (xfer.IsStoring())
    {
        for (Rva00391C40Map<BuildableStatus>::const_iterator it = at00c.table.begin();
             it != at00c.table.end(); ++it)
        {
            AsciiString name = it->first;
            BuildableStatus value = it->second;
            xfer == name;
            transferBuildable(&xfer, &value);
        }
        AsciiString empty;
        xfer == empty;
    }
    else
    {
        if (!at00c.table.empty())
            {
                Rva00391C40ErrorStorage error;
                ((XferException *)&error)->XferException::XferException(5, 0);
                _CxxThrowException(&error, &g_guardTargetTypeThrowInfo);
            }
        for (;;)
        {
            AsciiString name;
            xfer == name;
            if (name.isEmpty())
                break;
            BuildableStatus value;
            transferBuildable(&xfer, &value);
            at00c.index(name, __identifier("??A?$hash_map@VAsciiString@@W4BuildableStatus@@U?$hash@VAsciiString@@@rts@@U?$equal_to@VAsciiString@@@4@V?$allocator@U?$pair@$$CBVAsciiString@@W4BuildableStatus@@@_STL@@@_STL@@@_STL@@QAEAAW4BuildableStatus@@ABVAsciiString@@@Z")) = value;
        }
    }
    xfer == at091;
    xfer == at092;
    xfer == at093;
    xfer == at098;
    if (version.data[1] >= 3)
        transferDifficulty(&xfer, &at09c);
    xfer == at16c;
    if (xfer.IsStoring())
    {
        for (Rva00391C40Map<const CommandButton *>::const_iterator it = at020.table.begin();
             it != at020.table.end(); ++it)
        {
            AsciiString name = it->first;
            AsciiString value = it->second ? it->second->at00c : AsciiString::TheEmptyString;
            xfer == name;
            xfer == value;
        }
        AsciiString empty;
        xfer == empty;
    }
    else
    {
        if (!at020.table.empty())
            {
                Rva00391C40ErrorStorage error;
                ((XferException *)&error)->XferException::XferException(5, 0);
                _CxxThrowException(&error, &g_guardTargetTypeThrowInfo);
            }
        for (;;)
        {
            AsciiString name;
            xfer == name;
            if (name.isEmpty())
                break;
            AsciiString value;
            xfer == value;
            CommandButton *button = 0;
            if (!value.isEmpty())
                button = ((Rva00391C40Control *)TheControlBar)->find(value);
            at020.index(name, __identifier("??A?$hash_map@VAsciiString@@W4Rva0038EE10Mapped@@U?$hash@VAsciiString@@@rts@@U?$equal_to@VAsciiString@@@_STL@@V?$allocator@U?$pair@$$CBVAsciiString@@W4Rva0038EE10Mapped@@@_STL@@@6@@_STL@@QAEAAW4Rva0038EE10Mapped@@ABVAsciiString@@@Z")) = button;
        }
    }
    xfer == at08c;
    if (version.data[1] >= 2)
        xfer == at096;
    at15c.clear();
    owner->leave();
}

// ??0TerrainCollisionModule@FXParticleSystem@@QAE@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@1@PBVTerrainCollisionModuleTemplate@1@@Z
// cl: /DNDEBUG /MD /GX /O2 /Ob2

#include "../../../../Include/Common/bfme_table_slot.h"

extern "C" void __identifier("??_GGen_dtor_005eceb0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GGen_dtor_005ed200@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?slot1@Rva005FCF70TerrainCollisionFamily@@UAEXXZ")() throw(...);
extern "C" void __identifier("?DoXfer@TerrainCollisionModule@FXParticleSystem@@UAEXAAVXfer@@@Z")() throw(...);
extern "C" void __identifier("?Rva005E31D0NoOp@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva005E31E0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E31F0@@WCA@AEXXZ")() throw(...);

class BfmeListCU
{
};

class BfmeLinkCU
{
public:
    BfmeListCU *m_list;
    BfmeLinkCU *m_next;
    BfmeLinkCU *m_prev;
};

class BfmeHolderCU
{
public:
    BfmeHolderCU(BfmeListCU **list, void *user);
    BFME_TABLE_BASE
    virtual void module0() = 0;

private:
    unsigned int m_storage[4];
};

class FXList;

// The store global: ?TheFXListStore@@3PAVFXListStore@@A @ 0x012F144C, defined in
// game/GameEngine/Source/GameClient/FXList.cpp. Forward declaration only; the
// lookup itself goes through the pinned thunk below.
class FXListStore;
extern FXListStore *TheFXListStore;

class GameClientRandomVariable
{
public:
    float getValue() const;
    unsigned int m_storage[3];
};

namespace FXParticleSystem
{

class ParticleSystem;

template <class T>
class TrackingPtr
{
};

class TerrainCollisionModuleTemplate;

// The retail base template FXParticleSystem::CategoryModuleInfo<N> is declared
// in fx_particle_system.h, which cannot be included here (this TU carries its
// own stand-ins for names that header also declares). Mirroring the retail
// shape - inline default ctor, key function left out-of-line - makes this TU
// reference the retail vftable ??_7?$CategoryModuleInfo@$07@FXParticleSystem@@6B@
// directly, with no linker alias directive. MSVC 7.1 mangles the non-type
// argument N as $0(N+1), so the retail $07 vftable is CategoryModuleInfo<8>'s.
template <int Category>
class CategoryModuleInfo
{
public:
    CategoryModuleInfo() {}
    BFME_TABLE_BASE
    virtual void flags0() = 0;

protected:
    ~CategoryModuleInfo() {}
};

// retired debt: ??_7TerrainCollisionParticleBase@FXParticleSystem@@6B?$CategoryModuleInfo@$07@1@@ ->
// ??_7TerrainCollisionParticleBase@FXParticleSystem@@6BTerrainCollisionFlagsSlice@1@@ (0x0111323C)
// retired debt: ??_7TerrainCollisionModule@FXParticleSystem@@6B?$CategoryModuleInfo@$07@1@@ ->
// ??_7TerrainCollisionModule@FXParticleSystem@@6BTerrainCollisionFlagsSlice@1@@ (0x011132B8)

class TerrainCollisionEventFXLookupShim
{
public:
    const FXList *lookup(const char *name) const;
};



class TerrainCollisionCategorySlice
{
public:
    BFME_TABLE_BASE
    virtual void category0() = 0;
    __declspec(nothrow) ~TerrainCollisionCategorySlice() {}
};

// The third subobject's vtable is the CategoryModuleInfo<8> table retail
// stores at 0x0107375C, but dir32_addresses.csv owns the subobject tables
// ??_7TerrainCollisionParticleBase@FXParticleSystem@@6BTerrainCollisionFlagsSlice@1@@
// (0x0111323C) and ??_7TerrainCollisionModule@FXParticleSystem@@6BTerrainCollisionFlagsSlice@1@@
// (0x011132B8) under that base class's name.  An empty novtable level carries
// the name without adding a member, a vtable or a vptr store, so the third
// subobject is still exactly the CategoryModuleInfo<8> table and the emitted
// subobject table name is the recorded one.
class __declspec(novtable) TerrainCollisionFlagsSlice : public CategoryModuleInfo<8>
{
public:
    TerrainCollisionFlagsSlice() {}
};

// The two flag bytes follow the vtable pointer in the retail subobject, so the
// vtable pointer sits in its own base and this one carries only the flags.
class TerrainCollisionFlagBytes
{
public:
    TerrainCollisionFlagBytes()
    {
        bool one = true;
        m_flag0 = one;
        m_flag1 = one;
    }

protected:
    ~TerrainCollisionFlagBytes() {}

private:
    bool m_flag0;
    bool m_flag1;
};

class Snapshot
{
public:
    virtual ~Snapshot();
};

class TerrainCollisionModuleInfo : public Snapshot
{
public:
    TerrainCollisionModuleInfo();
    virtual ~TerrainCollisionModuleInfo();
    BFME_TABLE_BASE
    virtual void info1() = 0;
    virtual void info2() = 0;
    virtual void info3() = 0;

protected:
    unsigned int m_eventName;
    GameClientRandomVariable m_eventTime;
    unsigned char m_flag;
    const FXList *m_cached;
};

struct TerrainCollisionModuleTemplateImage
{
    unsigned char m_prefix[0x10];
    const char *m_eventName;
    GameClientRandomVariable m_eventTime;
    unsigned char m_flag;
    unsigned char m_padding[3];
    const FXList *m_cached;
};

class TerrainCollisionParticleBase
    : public BfmeHolderCU,
      public TerrainCollisionCategorySlice,
      public TerrainCollisionFlagsSlice,
      public TerrainCollisionFlagBytes
{
public:
    BFME_TABLE_SLOT( module0, BfmeHolderCU, "??_GGen_dtor_005eceb0@@UAEPAXI@Z" )
    virtual void module1() = 0;
    virtual void module2() = 0;
    virtual void module3() = 0;
    __forceinline TerrainCollisionParticleBase(
        TrackingPtr<ParticleSystem> &system, const void *source)
        : BfmeHolderCU(reinterpret_cast<BfmeListCU **>(&system),
            const_cast<void *>(source))
    {
    }
};

class TerrainCollisionModule
    : public TerrainCollisionParticleBase,
      public TerrainCollisionModuleInfo
{
public:
    BFME_TABLE_SLOT( module0, BfmeHolderCU, "??_GGen_dtor_005ed200@@UAEPAXI@Z" )
    BFME_TABLE_SLOT( module1, BfmeHolderCU, "?slot1@Rva005FCF70TerrainCollisionFamily@@UAEXXZ" )
    virtual void module2() = 0;
    BFME_TABLE_SLOT( module3, BfmeHolderCU, "?DoXfer@TerrainCollisionModule@FXParticleSystem@@UAEXAAVXfer@@@Z" )
    BFME_TABLE_SLOT( info1, TerrainCollisionModuleInfo, "?Rva005E31D0NoOp@@YAXXZ" )
    BFME_TABLE_SLOT( info2, TerrainCollisionModuleInfo, "?name@Rva005E31E0Named@@QBEPBDXZ" )
    BFME_TABLE_SLOT( info3, TerrainCollisionModuleInfo, "?handle@Rva005E31F0@@WCA@AEXXZ" )
    TerrainCollisionModule(TrackingPtr<ParticleSystem> &system,
        const TerrainCollisionModuleTemplate *source);

private:
    int m_eventFrame;
    bool m_pending;
};

// ??0TerrainCollisionModule@FXParticleSystem@@QAE@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@1@PBVTerrainCollisionModuleTemplate@1@@Z
TerrainCollisionModule::TerrainCollisionModule(
    TrackingPtr<ParticleSystem> &system,
    const TerrainCollisionModuleTemplate *source)
    : TerrainCollisionParticleBase(system, source),
      TerrainCollisionModuleInfo()
{
    const TerrainCollisionModuleTemplateImage *sourceImage =
        reinterpret_cast<const TerrainCollisionModuleTemplateImage *>(source);
    TerrainCollisionModuleTemplateImage *mutableSourceImage =
        const_cast<TerrainCollisionModuleTemplateImage *>(sourceImage);

    m_eventTime = sourceImage->m_eventTime;

    if (!sourceImage->m_cached)
    {
        const char *text = sourceImage->m_eventName;
        // The lookup body is the pinned thunk ?lookup@TerrainCollisionEventFXLookupShim
        // @FXParticleSystem@@QBEPBVFXList@@PBD@Z (0x0001669E); only the store global
        // itself carries the defining name.
        mutableSourceImage->m_cached =
            reinterpret_cast<TerrainCollisionEventFXLookupShim *>(TheFXListStore)->lookup(
            text ? text + 8 : "");
    }
    m_cached = sourceImage->m_cached;

    m_flag = sourceImage->m_flag;
    reinterpret_cast<unsigned char *>(this)[0x1c] =
        sourceImage->m_prefix[8];
    reinterpret_cast<unsigned char *>(this)[0x1d] =
        sourceImage->m_prefix[9];

    m_eventFrame = static_cast<int>(m_eventTime.getValue());
    m_pending = true;
}

}

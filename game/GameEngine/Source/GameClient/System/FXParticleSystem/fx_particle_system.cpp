// cl: /Igame/GameEngine/Source/Common/System /Igame/GameEngine/Include/Common /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWLib
#define FX_PARTICLE_SYSTEM_CPP
#define FXPS_V virtual
#include "fx_particle_system.h"

#include "../../../../../Libraries/Source/string/StringBase.h"

#include "region.h"

void bfmeEnsure005E83F0(void);
void bfmeEnsure005E8420(void);
void bfmeEnsure_005D9AE0(void);
void bfmeEnsure005E8450(void);
void bfmeEnsure005E8480(void);
void bfmeEnsure005E84B0(void);
void bfmeEnsure005E84E0(void);
void bfmeEnsure_005D9B50(void);
void bfmeEnsure_005D9BC0(void);
void bfmeEnsure_005D9C30(void);
void bfmeEnsure_005D9CA0(void);
void bfmeEnsure_005D9D10(void);
void bfmeEnsure005E8510(void);
void bfmeEnsure005E8540(void);
void bfmeEnsure005E8570(void);
void bfmeEnsure005E85A0(void);
void bfmeEnsure005E85D0(void);
void bfmeEnsure005E8600(void);
void bfmeEnsure005E8630(void);
void bfmeEnsure005E8660(void);
void bfmeEnsure005E8690(void);
void bfmeEnsure005E86C0(void);
void bfmeEnsure005E86F0(void);
void bfmeEnsure005E8720(void);
void bfmeEnsure005E8750(void);

namespace FXParticleSystem {

struct ModuleCategoryEntry {
    const char *name;
    const char *key;
};

// dir32,0x01110500: the category table GetKey/GetName index sits at retail
// 0x01110500 -- the operand dwords of both bodies witness it. It keeps the
// address as its name, the spelling the dir32 rule reads.
extern const ModuleCategoryEntry g_Va01110500[];
const ModuleCategoryEntry g_Va01110500[] = {
    { "Color", "Color" },
    { "Alpha", "Alpha" },
    { "Update", "Update" },
    { "Physics", "Physics" },
    { "Emission Velocity", "EmissionVelocity" },
    { "Emission Volume", "EmissionVolume" },
    { "Draw", "Draw" },
    { "Wind", "Wind" },
    { "Event", "Event" }
};

const char *GetKey(ModuleCategory category)
{
    return g_Va01110500[category].key;
}

const char *GetName(ModuleCategory category)
{
    return g_Va01110500[category].name;
}

// The retail body is this exact initialization order. The final call is
// deliberately returned so MSVC emits the same tail jump as retail.
void staticInitModules()
{
    ::bfmeEnsure005E83F0();
    ::bfmeEnsure005E8420();
    ::bfmeEnsure_005D9AE0();
    ::bfmeEnsure005E8450();
    ::bfmeEnsure005E8480();
    ::bfmeEnsure005E84B0();
    ::bfmeEnsure005E84E0();
    ::bfmeEnsure_005D9B50();
    ::bfmeEnsure_005D9BC0();
    ::bfmeEnsure_005D9C30();
    ::bfmeEnsure_005D9CA0();
    ::bfmeEnsure_005D9D10();
    ::bfmeEnsure005E8510();
    ::bfmeEnsure005E8540();
    ::bfmeEnsure005E8570();
    ::bfmeEnsure005E85A0();
    ::bfmeEnsure005E85D0();
    ::bfmeEnsure005E8600();
    ::bfmeEnsure005E8630();
    ::bfmeEnsure005E8660();
    ::bfmeEnsure005E8690();
    ::bfmeEnsure005E86C0();
    ::bfmeEnsure005E86F0();
    ::bfmeEnsure005E8720();
    return ::bfmeEnsure005E8750();
}

ButterflyDrawModuleInfo::ButterflyDrawModuleInfo()
{
}

ButterflyDrawModuleInfo::ButterflyDrawModuleInfo(const ButterflyDrawModuleInfo &that)
{
}

DefaultDrawModuleInfo::DefaultDrawModuleInfo()
{
}

DefaultDrawModuleInfo::DefaultDrawModuleInfo(const DefaultDrawModuleInfo &that)
{
}

QuadDrawModuleInfo::QuadDrawModuleInfo(const QuadDrawModuleInfo &that)
{
}

StreakDrawModuleInfo::StreakDrawModuleInfo()
{
}

Keyframe::Keyframe()
{
    ((unsigned int *)this)[0] = 0;
    ((unsigned int *)this)[1] = 0;
}


template <int Category, int SubCategory = 1>
class CategoryModuleClassBase {
public:
    virtual ~CategoryModuleClassBase() {}
    CategoryModuleClassBase &operator=(const CategoryModuleClassBase &that) { return *this; }
};

template <int Category>
class CategoryModuleClass : public CategoryModuleClassBase<Category> {
public:
    const char *getKey() const { return m_key; }
    const char *getName() const { return m_name; }

private:
    const char *m_key;
    const char *m_name;
};

ModuleTemplate &ModuleTemplate::operator=(const ModuleTemplate &that)
{
    return *this;
}

template <int Category>
void CategoryModuleInfo<Category>::unusedVirtual()
{
}

template <int Category>
CategoryModuleInfo<Category>::CategoryModuleInfo(const CategoryModuleInfo<Category> &that)
{
}

template <int Category>
CategoryModuleTemplateBase<Category>::CategoryModuleTemplateBase(const CategoryModuleTemplateBase<Category> &that)
    : ModuleTemplate(that), CategoryModuleInfo<Category>(that)
{
}

template <int Category>
CategoryModuleTemplate<Category>::CategoryModuleTemplate(const CategoryModuleTemplate<Category> &that)
    : CategoryModuleTemplateBase<Category>(that)
{
}

template CategoryModuleClassBase<0, 1> &CategoryModuleClassBase<0, 1>::operator=(const CategoryModuleClassBase<0, 1> &);
template CategoryModuleClassBase<1, 1> &CategoryModuleClassBase<1, 1>::operator=(const CategoryModuleClassBase<1, 1> &);
template CategoryModuleClassBase<2, 1> &CategoryModuleClassBase<2, 1>::operator=(const CategoryModuleClassBase<2, 1> &);
template CategoryModuleClassBase<3, 1> &CategoryModuleClassBase<3, 1>::operator=(const CategoryModuleClassBase<3, 1> &);
template CategoryModuleClassBase<4, 1> &CategoryModuleClassBase<4, 1>::operator=(const CategoryModuleClassBase<4, 1> &);
template CategoryModuleClassBase<5, 1> &CategoryModuleClassBase<5, 1>::operator=(const CategoryModuleClassBase<5, 1> &);
template CategoryModuleClassBase<6, 1> &CategoryModuleClassBase<6, 1>::operator=(const CategoryModuleClassBase<6, 1> &);
template CategoryModuleClassBase<7, 1> &CategoryModuleClassBase<7, 1>::operator=(const CategoryModuleClassBase<7, 1> &);
template CategoryModuleClassBase<8, 0> &CategoryModuleClassBase<8, 0>::operator=(const CategoryModuleClassBase<8, 0> &);

// Categories 7 and 8 own real assignments (WindModuleInfo / the category-8
// info copy) in CategoryModuleTemplate06AssignThunk.cpp and
// CategoryModuleTemplate07AssignThunk.cpp; keep the explicit instantiations
// below from emitting the header's empty body under the same names.
template<> CategoryModuleTemplate<7> &CategoryModuleTemplate<7>::operator=(const CategoryModuleTemplate<7> &that);
template<> CategoryModuleTemplate<8> &CategoryModuleTemplate<8>::operator=(const CategoryModuleTemplate<8> &that);
// CategoryModuleTemplate<1>'s destructor (0x005BF220) is defined in
// CategoryModuleTemplate00DestructorThunk.cpp.
template<> CategoryModuleTemplate<1>::~CategoryModuleTemplate();
// Category 5's destructor (retail 0x005BFB80) is owned by
// CategoryModuleTemplate04DestructorThunk.cpp.
template<> CategoryModuleTemplate<5>::~CategoryModuleTemplate();
// CategoryModuleTemplateBase<2>::~CategoryModuleTemplateBase (0x005BF350) is defined in
// CategoryModuleTemplateBase01DestructorThunk.cpp.
template<> CategoryModuleTemplateBase<2>::~CategoryModuleTemplateBase();

// The retail destructors of these categories are matched in their own
// CategoryModuleTemplateNNDestructorThunk.cpp TUs; declare them here so the
// explicit instantiations below do not emit the header's empty body.
template<> CategoryModuleTemplate<2>::~CategoryModuleTemplate();
template<> CategoryModuleTemplate<6>::~CategoryModuleTemplate();
template<> CategoryModuleTemplate<0>::~CategoryModuleTemplate();
template<> CategoryModuleTemplate<4>::~CategoryModuleTemplate();
// Likewise for these base-class destructors (CategoryModuleTemplateBaseNNDestructorThunk.cpp).
template<> CategoryModuleTemplateBase<3>::~CategoryModuleTemplateBase();
template<> CategoryModuleTemplateBase<4>::~CategoryModuleTemplateBase();
template<> CategoryModuleTemplateBase<5>::~CategoryModuleTemplateBase();
template<> CategoryModuleTemplateBase<6>::~CategoryModuleTemplateBase();

// The verified CategoryModuleTemplate<8> destructor is owned by CategoryModuleTemplate07DestructorThunk.cpp.
template<> CategoryModuleTemplate<8>::~CategoryModuleTemplate();
// The verified CategoryModuleTemplate<8> constructor is owned by CategoryModuleTemplate8CtorThunk.cpp.
template<> CategoryModuleTemplate<8>::CategoryModuleTemplate();
// The verified CategoryModuleTemplate<7> constructor is owned by CategoryModuleTemplate06CtorThunk.cpp.
template<> CategoryModuleTemplate<7>::CategoryModuleTemplate();
// The verified CategoryModuleTemplate<7> destructor is owned by ModuleTemplateDestructors.cpp.
template<> CategoryModuleTemplate<7>::~CategoryModuleTemplate();

// The verified CategoryModuleTemplateBase<6> destructor (retail 0x005BFCB0) is owned by
// CategoryModuleTemplateBase05DestructorThunk.cpp.
template<> CategoryModuleTemplateBase<6>::~CategoryModuleTemplateBase();

// The verified CategoryModuleTemplateBase<7> destructor is owned by CategoryModuleTemplateBase06DestructorThunk.cpp.
template<> CategoryModuleTemplateBase<7>::~CategoryModuleTemplateBase();

// The verified CategoryModuleTemplateBase<0> destructor is owned by CategoryModuleTemplateBase0ADestructorThunk.cpp.
template<> CategoryModuleTemplateBase<0>::~CategoryModuleTemplateBase();

// The verified CategoryModuleTemplateBase<1> destructor (retail 0x005BF100) is owned by
// CategoryModuleTemplateBase00DestructorThunk.cpp.
template<> CategoryModuleTemplateBase<1>::~CategoryModuleTemplateBase();

// The verified CategoryModuleTemplateBase<8> destructor (retail 0x0005E250) is owned by
// LifeEventModuleTemplateDestructorThunk.cpp.
template<> CategoryModuleTemplateBase<8>::~CategoryModuleTemplateBase();

// The verified CategoryModuleTemplateBase<5> destructor is owned by
// CategoryModuleTemplateBase04DestructorThunk.cpp.
template<> CategoryModuleTemplateBase<5>::~CategoryModuleTemplateBase();

template class CategoryModuleInfo<0>;
template class CategoryModuleInfo<1>;
template class CategoryModuleInfo<2>;
template class CategoryModuleInfo<3>;
template class CategoryModuleInfo<4>;
template class CategoryModuleInfo<5>;
template class CategoryModuleInfo<6>;
template class CategoryModuleInfo<7>;
template class CategoryModuleInfo<8>;
template class CategoryModuleTemplateBase<0>;
template class CategoryModuleTemplateBase<1>;
template class CategoryModuleTemplateBase<2>;
template class CategoryModuleTemplateBase<3>;
template class CategoryModuleTemplateBase<4>;
template class CategoryModuleTemplateBase<5>;
template class CategoryModuleTemplateBase<6>;
template class CategoryModuleTemplateBase<7>;
template class CategoryModuleTemplateBase<8>;
// Category 3's destructor is defined in CategoryModuleTemplate02DestructorThunk.cpp
// (retail 0x005BF6C0); keep the instantiation below from emitting the header's body.
template<> CategoryModuleTemplate<3>::~CategoryModuleTemplate();
template class CategoryModuleTemplate<0>;
template class CategoryModuleTemplate<1>;
template class CategoryModuleTemplate<2>;
template class CategoryModuleTemplate<3>;
template class CategoryModuleTemplate<4>;
template class CategoryModuleTemplate<5>;
template class CategoryModuleTemplate<6>;
template class CategoryModuleTemplate<7>;
template class CategoryModuleTemplate<8>;
template DefaultModuleKey<0> &DefaultModuleKey<0>::operator=(const DefaultModuleKey<0> &);
template DefaultModuleKey<1> &DefaultModuleKey<1>::operator=(const DefaultModuleKey<1> &);
template DefaultModuleKey<2> &DefaultModuleKey<2>::operator=(const DefaultModuleKey<2> &);
template DefaultModuleKey<3> &DefaultModuleKey<3>::operator=(const DefaultModuleKey<3> &);
template DefaultModuleKey<6> &DefaultModuleKey<6>::operator=(const DefaultModuleKey<6> &);
template DefaultModuleKey<7> &DefaultModuleKey<7>::operator=(const DefaultModuleKey<7> &);
template DefaultModuleName<0> &DefaultModuleName<0>::operator=(const DefaultModuleName<0> &);
template DefaultModuleName<1> &DefaultModuleName<1>::operator=(const DefaultModuleName<1> &);
template DefaultModuleName<2> &DefaultModuleName<2>::operator=(const DefaultModuleName<2> &);
template DefaultModuleName<3> &DefaultModuleName<3>::operator=(const DefaultModuleName<3> &);
template DefaultModuleName<6> &DefaultModuleName<6>::operator=(const DefaultModuleName<6> &);
template DefaultModuleName<7> &DefaultModuleName<7>::operator=(const DefaultModuleName<7> &);
template DefaultModuleTemplate<6> &DefaultModuleTemplate<6>::operator=(const DefaultModuleTemplate<6> &);

ButterflyDrawModuleInfo &ButterflyDrawModuleInfo::operator=(const ButterflyDrawModuleInfo &that)
{
    return *this;
}

ButterflyDrawModuleTemplate &ButterflyDrawModuleTemplate::operator=(const ButterflyDrawModuleTemplate &that)
{
    return *this;
}

DefaultDrawModuleInfo &DefaultDrawModuleInfo::operator=(const DefaultDrawModuleInfo &that)
{
    return *this;
}

EmissionVelocityInfo &EmissionVelocityInfo::operator=(const EmissionVelocityInfo &that)
{
    return *this;
}

QuadDrawModuleInfo &QuadDrawModuleInfo::operator=(const QuadDrawModuleInfo &that)
{
    return *this;
}

QuadDrawModuleTemplate &QuadDrawModuleTemplate::operator=(const QuadDrawModuleTemplate &that)
{
    return *this;
}

StreakDrawModuleInfo &StreakDrawModuleInfo::operator=(const StreakDrawModuleInfo &that)
{
    return *this;
}

StreakDrawModuleInfo::StreakDrawModuleInfo(const StreakDrawModuleInfo &that)
{
}

StreakDrawModuleTemplate &StreakDrawModuleTemplate::operator=(const StreakDrawModuleTemplate &that)
{
    return *this;
}

OrthoEmissionVelocityModuleTag &OrthoEmissionVelocityModuleTag::operator=(const OrthoEmissionVelocityModuleTag &that)
{
    return *this;
}

PointEmissionVolumeModuleTag &PointEmissionVolumeModuleTag::operator=(const PointEmissionVolumeModuleTag &that)
{
    return *this;
}

// Retail copies each random variable as one 12-byte record, the way
// GameClientRandomVariable::operator= does, rather than member by member.
static inline void copyRandomVariable(GameClientRandomVariable &to, const GameClientRandomVariable &from)
{
    struct Raw {
        unsigned int distribution;
        float minimum;
        float maximum;
    };

    *(Raw *)&to = *(const Raw *)&from;
}

LightningEmissionInfo &LightningEmissionInfo::operator=(const LightningEmissionInfo &that)
{
    m_flag = that.m_flag;
    m_coord08 = that.m_coord08;
    m_coord14 = that.m_coord14;
    copyRandomVariable(m_var20, that.m_var20);
    copyRandomVariable(m_var2C, that.m_var2C);
    copyRandomVariable(m_var38, that.m_var38);
    copyRandomVariable(m_var44, that.m_var44);
    copyRandomVariable(m_var50, that.m_var50);
    copyRandomVariable(m_var5C, that.m_var5C);
    copyRandomVariable(m_var68, that.m_var68);
    copyRandomVariable(m_var74, that.m_var74);
    copyRandomVariable(m_var80, that.m_var80);
    return *this;
}

// These five destructors are empty on purpose: MSVC restores the base subobject
// vptr itself, so each compiles to the retail 7-byte "mov dword ptr [ecx],
// ??_7Snapshot@@6B@; ret". Snapshot is EA's BfmeBaseVUQ, the single-destructor
// base table at VA 0x01073744, so the store needs no source-level spelling: an
// explicit store of a vftable was dead-code-eliminated by the compiler.
LightningEmissionInfo::~LightningEmissionInfo()
{
}

EventModuleInfo::EventModuleInfo()
{
    m_unk0 = true;
    m_unk1 = true;
}

EventModuleInfo::~EventModuleInfo()
{
}

EventModuleInfo &EventModuleInfo::operator=(const EventModuleInfo &that)
{
    *(unsigned short *)this = *(const unsigned short *)&that;
    return *this;
}

BoxEmissionVolumeInfo::~BoxEmissionVolumeInfo()
{
}

SphereEmissionVolumeInfo::~SphereEmissionVolumeInfo()
{
}

CylinderEmissionVolumeInfo::~CylinderEmissionVolumeInfo()
{
}

LineEmissionVolumeInfo::~LineEmissionVolumeInfo()
{
}

LineEmissionVolumeInfo &LineEmissionVolumeInfo::operator=(const LineEmissionVolumeInfo &that)
{
    struct Float3 {
        float x;
        float y;
        float z;
    };

    m_flag = that.m_flag;
    ((Float3 *)m_unk)[0] = ((const Float3 *)that.m_unk)[0];
    ((Float3 *)m_unk)[1] = ((const Float3 *)that.m_unk)[1];
    return *this;
}


const char *ButterflyDrawModuleInfo::GetSnapshotName()
{
    return "ButterflyDrawModuleInfo";
}

DefaultAlphaModuleInfo::~DefaultAlphaModuleInfo()
{
}

DefaultAlphaModuleInfo &DefaultAlphaModuleInfo::operator=(const DefaultAlphaModuleInfo &that)
{
    struct KeyBlock {
        unsigned int value0;
        unsigned int value1;
        unsigned int value2;
        unsigned int value3;
    };

    ((KeyBlock *)m_alphaKey)[0] = ((const KeyBlock *)that.m_alphaKey)[0];
    ((KeyBlock *)m_alphaKey)[1] = ((const KeyBlock *)that.m_alphaKey)[1];
    ((KeyBlock *)m_alphaKey)[2] = ((const KeyBlock *)that.m_alphaKey)[2];
    ((KeyBlock *)m_alphaKey)[3] = ((const KeyBlock *)that.m_alphaKey)[3];
    ((KeyBlock *)m_alphaKey)[4] = ((const KeyBlock *)that.m_alphaKey)[4];
    ((KeyBlock *)m_alphaKey)[5] = ((const KeyBlock *)that.m_alphaKey)[5];
    ((KeyBlock *)m_alphaKey)[6] = ((const KeyBlock *)that.m_alphaKey)[6];
    ((KeyBlock *)m_alphaKey)[7] = ((const KeyBlock *)that.m_alphaKey)[7];
    return *this;
}

const char *DefaultAlphaModuleInfo::GetSnapshotName()
{
    return "DefaultAlphaModuleInfo";
}

DefaultColorModuleInfo::~DefaultColorModuleInfo()
{
}

const char *DefaultColorModuleInfo::GetSnapshotName()
{
    return "DefaultColorModuleInfo";
}

DefaultDrawModuleInfo::~DefaultDrawModuleInfo()
{
}

const char *DefaultDrawModuleInfo::GetSnapshotName()
{
    return "DefaultDrawModuleInfo";
}

DefaultPhysicsModuleInfo::~DefaultPhysicsModuleInfo()
{
}

const char *DefaultPhysicsModuleInfo::GetSnapshotName()
{
    return "DefaultPhysicsModuleInfo";
}

DefaultUpdateModuleInfo::~DefaultUpdateModuleInfo()
{
}

const char *DefaultUpdateModuleInfo::GetSnapshotName()
{
    return "DefaultUpdateModuleInfo";
}

EmissionVelocityInfo::~EmissionVelocityInfo()
{
}

// ??0OrthoEmissionVelocityInfo@FXParticleSystem@@QAE@ABV01@@Z
OrthoEmissionVelocityInfo::OrthoEmissionVelocityInfo(const OrthoEmissionVelocityInfo &that)
    : EmissionVelocityInfo(that)
    , m_var0(that.m_var0)
    , m_var1(that.m_var1)
    , m_var2(that.m_var2)
{
}

// ??0CylindricalEmissionVelocityInfo@FXParticleSystem@@QAE@ABV01@@Z
CylindricalEmissionVelocityInfo::CylindricalEmissionVelocityInfo(const CylindricalEmissionVelocityInfo &that)
    : EmissionVelocityInfo(that)
    , m_var0(that.m_var0)
    , m_var1(that.m_var1)
{
}

CylindricalEmissionVelocityInfo::~CylindricalEmissionVelocityInfo()
{
}

// ??0OutwardEmissionVelocityInfo@FXParticleSystem@@QAE@ABV01@@Z
OutwardEmissionVelocityInfo::OutwardEmissionVelocityInfo(const OutwardEmissionVelocityInfo &that)
    : EmissionVelocityInfo(that)
    , m_var0(that.m_var0)
    , m_var1(that.m_var1)
{
}

OrthoEmissionVelocityInfo::~OrthoEmissionVelocityInfo()
{
}

OutwardEmissionVelocityInfo::~OutwardEmissionVelocityInfo()
{
}

// ??0SphericalEmissionVelocityInfo@FXParticleSystem@@QAE@ABV01@@Z
SphericalEmissionVelocityInfo::SphericalEmissionVelocityInfo(const SphericalEmissionVelocityInfo &that)
    : EmissionVelocityInfo(that)
    , m_var0(that.m_var0)
{
}

SphericalEmissionVelocityInfo::~SphericalEmissionVelocityInfo()
{
}

// ??0HemisphericalEmissionVelocityModuleTemplate@FXParticleSystem@@QAE@ABV01@@Z
HemisphericalEmissionVelocityModuleTemplate::HemisphericalEmissionVelocityModuleTemplate(const HemisphericalEmissionVelocityModuleTemplate &that)
    : SphericalEmissionVelocityModuleTemplate(that)
{}

// ??0HemisphericalEmissionVelocityModuleTemplate@FXParticleSystem@@QAE@XZ
HemisphericalEmissionVelocityModuleTemplate::HemisphericalEmissionVelocityModuleTemplate()
    : SphericalEmissionVelocityModuleTemplate()
{}

const char *EmissionVelocityInfo::GetSnapshotName()
{
    return "EmissionVelocityInfo";
}

// The five volume-info default constructors are emitted from the shared
// header by fx_particle_system_bulk.cpp, which owns their matched rows.
EmissionVolumeInfo::EmissionVolumeInfo(const EmissionVolumeInfo &that)
    : m_flag(that.m_flag)
{
}

LightningEmissionInfo::LightningEmissionInfo(const LightningEmissionInfo &that)
    : EmissionVolumeInfo(that),
      m_coord08(that.m_coord08),
      m_coord14(that.m_coord14),
      m_var20(that.m_var20),
      m_var2C(that.m_var2C),
      m_var38(that.m_var38),
      m_var44(that.m_var44),
      m_var50(that.m_var50),
      m_var5C(that.m_var5C),
      m_var68(that.m_var68),
      m_var74(that.m_var74),
      m_var80(that.m_var80)
{
}

BoxEmissionVolumeInfo::BoxEmissionVolumeInfo(const BoxEmissionVolumeInfo &that)
    : EmissionVolumeInfo(that)
{
    m_unk[0] = that.m_unk[0];
    m_unk[1] = that.m_unk[1];
    m_unk[2] = that.m_unk[2];
}

CylinderEmissionVolumeInfo::CylinderEmissionVolumeInfo(const CylinderEmissionVolumeInfo &that)
    : EmissionVolumeInfo(that)
{
    m_unk[0] = that.m_unk[0];
    m_unk[1] = that.m_unk[1];
    m_unk[2] = that.m_unk[2];
    m_unk[3] = that.m_unk[3];
    m_unk[4] = that.m_unk[4];
}

LineEmissionVolumeInfo::LineEmissionVolumeInfo(const LineEmissionVolumeInfo &that)
    : EmissionVolumeInfo(that)
{
    m_unk[0] = that.m_unk[0];
    m_unk[1] = that.m_unk[1];
    m_unk[2] = that.m_unk[2];
    m_unk[3] = that.m_unk[3];
    m_unk[4] = that.m_unk[4];
    m_unk[5] = that.m_unk[5];
}

SphereEmissionVolumeInfo::SphereEmissionVolumeInfo(const SphereEmissionVolumeInfo &that)
    : EmissionVolumeInfo(that)
    , m_radius(that.m_radius)
{}

BoxEmissionVolumeModuleTemplate::BoxEmissionVolumeModuleTemplate(const BoxEmissionVolumeModuleTemplate &that)
    : CategoryModuleTemplate<5>(that), BoxEmissionVolumeInfo(that)
{}

CylinderEmissionVolumeModuleTemplate::CylinderEmissionVolumeModuleTemplate(const CylinderEmissionVolumeModuleTemplate &that)
    : CategoryModuleTemplate<5>(that), CylinderEmissionVolumeInfo(that)
{}

LineEmissionVolumeModuleTemplate::LineEmissionVolumeModuleTemplate(const LineEmissionVolumeModuleTemplate &that)
    : CategoryModuleTemplate<5>(that), LineEmissionVolumeInfo(that)
{}

EmissionVolumeInfo::~EmissionVolumeInfo()
{
}

const char *EmissionVolumeInfo::GetSnapshotName()
{
    return "EmissionVolumeInfo";
}

const char *LifeEventModuleInfo::GetSnapshotName()
{
    return "LifeEventModuleInfo";
}

LightningDrawModuleInfo::~LightningDrawModuleInfo()
{
}

const char *LightningDrawModuleInfo::GetSnapshotName()
{
    return "LightningDrawModuleInfo";
}

const char *ParticleSystemInfo::GetSnapshotName()
{
    return "FXParticleSystemInfo";
}

QuadDrawModuleInfo::QuadDrawModuleInfo()
{
}

const char *QuadDrawModuleInfo::GetSnapshotName()
{
    return "QuadDrawModuleInfo";
}

const char *RenderObjectDrawModuleInfo::GetSnapshotName()
{
    return "RenderObjectDrawModuleInfo";
}

// Retail scalar-delete calls this destructor out of line through ILT000095F7.
__declspec(noinline) RenderObjectUpdateModuleInfo::~RenderObjectUpdateModuleInfo()
{
}

const char *RenderObjectUpdateModuleInfo::GetSnapshotName()
{
    return "RenderObjectUpdateModuleInfo";
}

StreakDrawModuleInfo::~StreakDrawModuleInfo()
{
}

const char *StreakDrawModuleInfo::GetSnapshotName()
{
    return "StreakDrawModuleInfo";
}

const char *TerrainCollisionModuleInfo::GetSnapshotName()
{
    return "TerrainCollisionModuleInfo";
}

WindModuleInfo::~WindModuleInfo()
{
}

const char *WindModuleInfo::GetSnapshotName()
{
    return "WindModuleInfo";
}

void ButterflyDrawModuleInfo::LoadPostProcess()
{
}

void DefaultAlphaModuleInfo::LoadPostProcess()
{
}

void DefaultColorModuleInfo::LoadPostProcess()
{
}

void DefaultDrawModuleInfo::LoadPostProcess()
{
}

void DefaultPhysicsModuleInfo::LoadPostProcess()
{
}

void DefaultUpdateModuleInfo::LoadPostProcess()
{
}

void EmissionVelocityInfo::LoadPostProcess()
{
}

void EmissionVolumeInfo::LoadPostProcess()
{
}

void LifeEventModuleInfo::LoadPostProcess()
{
}

void LightningDrawModuleInfo::LoadPostProcess()
{
}

void ParticleSystemInfo::LoadPostProcess()
{
}

void QuadDrawModuleInfo::LoadPostProcess()
{
}

void RenderObjectDrawModuleInfo::LoadPostProcess()
{
}

void RenderObjectUpdateModuleInfo::LoadPostProcess()
{
}

void StreakDrawModuleInfo::LoadPostProcess()
{
}

void TerrainCollisionModuleInfo::LoadPostProcess()
{
}

void WindModuleInfo::LoadPostProcess()
{
}

void EmissionVelocityInfo::DoXfer(Xfer &xfer)
{
}

void EmissionVolumeInfo::DoXfer(Xfer &xfer)
{
}

AsciiString ParticleSystemTemplate::getName() const
{
	return *reinterpret_cast<const AsciiString *>(reinterpret_cast<const char *>(this) + 0x98);
}

AsciiString ParticleSystemTemplate::getTextureFilename() const
{
	return *reinterpret_cast<const AsciiString *>(reinterpret_cast<const char *>(this) + 0x10);
}

void ParticleSystemTemplate::setTextureFilename(AsciiString &filename)
{
    reinterpret_cast<StringBase<char> *>(reinterpret_cast<char *>(this) + 0x10)->set(
        *reinterpret_cast<const StringBase<char> *>(&filename));
}

void ParticleSystemTemplate::setSlaveSystemName(const AsciiString &name)
{
    reinterpret_cast<StringBase<char> *>(reinterpret_cast<char *>(this) + 0x68)->set(
        *reinterpret_cast<const StringBase<char> *>(&name));
    *reinterpret_cast<unsigned int *>(reinterpret_cast<char *>(this) + 0x9c) = 0;
}

ParticleType ParticleSystemTemplate::getParticleType() const
{
    return *reinterpret_cast<const ParticleType *>(reinterpret_cast<const char *>(this) + 0xc);
}

const Region2D *ParticleSystemTemplate::getUV() const
{
    return reinterpret_cast<const Region2D *>(reinterpret_cast<const char *>(this) + 0x84);
}

void ParticleSystemTemplate::setUV(const Region2D *uv)
{
    struct RegionBlock {
        unsigned int value0;
        unsigned int value1;
        unsigned int value2;
        unsigned int value3;
    };

    if (uv) {
        *(RegionBlock *)(reinterpret_cast<char *>(this) + 0x84) = *(const RegionBlock *)uv;
    }
}

void ParticleSystemTemplate::GetAssetList(AssetList &list) const
{
}

Keyframe &Keyframe::operator=(const Keyframe &that)
{
    struct Raw {
        unsigned int frame;
        unsigned int value;
    };

    *(Raw *)this = *(const Raw *)&that;
    return *this;
}

RGBColorKeyframe &RGBColorKeyframe::operator=(const RGBColorKeyframe &that)
{
    struct Raw {
        unsigned int red;
        unsigned int green;
        unsigned int blue;
        unsigned int frame;
    };

    *(Raw *)this = *(const Raw *)&that;
    return *this;
}

template <int Category>
class DefaultModule {
public:
    DefaultModule &operator=(const DefaultModule &that) { return *this; }
};

template <int Category>
class DefaultParticleModule {
public:
    DefaultParticleModule &operator=(const DefaultParticleModule &that) { return *this; }
};

template <int Category>
class DefaultParticleModuleTemplate {
public:
    DefaultParticleModuleTemplate &operator=(const DefaultParticleModuleTemplate &that) { return *this; }
};

// Key/name strings for specific ModuleTag instantiations
const char BOX_EMISSION_VOLUME_MODULE_KEY[1] = "";
const char BUTTERFLY_DRAW_MODULE_KEY[1] = "";
const char CYLINDER_EMISSION_VOLUME_MODULE_KEY[1] = "";
const char CYLINDRICAL_EMISSION_VELOCITY_MODULE_KEY[1] = "";
const char HEMISPHERICAL_EMISSION_VELOCITY_MODULE_KEY[1] = "";
const char LIFE_EVENT_MODULE_KEY[1] = "";
const char LIGHTNING_DRAW_MODULE_KEY[1] = "";
const char LIGHTNING_EMISSION_MODULE_KEY[1] = "";
const char LINE_EMISSION_VOLUME_MODULE_KEY[1] = "";
const char ORTHO_EMISSION_VELOCITY_MODULE_KEY[1] = "";
const char OUTWARD_EMISSION_VELOCITY_MODULE_KEY[1] = "";
const char POINT_EMISSION_VOLUME_MODULE_KEY[1] = "";
const char QUAD_DRAW_MODULE_KEY[1] = "";
const char RENDEROBJECT_DRAW_MODULE_KEY[1] = "";
const char RENDEROBJECT_UPDATE_MODULE_KEY[1] = "";
const char SPHERE_EMISSION_VOLUME_MODULE_KEY[1] = "";
const char SPHERICAL_EMISSION_VELOCITY_MODULE_KEY[1] = "";
const char STREAK_DRAW_MODULE_KEY[1] = "";
const char TERRAIN_COLLISION_MODULE_KEY[1] = "";
const char BOX_EMISSION_VOLUME_MODULE_NAME[1] = "";
const char BUTTERFLY_DRAW_MODULE_NAME[1] = "";
const char CYLINDER_EMISSION_VOLUME_MODULE_NAME[1] = "";
const char CYLINDRICAL_EMISSION_VELOCITY_MODULE_NAME[1] = "";
const char HEMISPHERICAL_EMISSION_VELOCITY_MODULE_NAME[1] = "";
const char LIFE_EVENT_MODULE_NAME[1] = "";
const char LIGHTNING_DRAW_MODULE_NAME[1] = "";
const char LIGHTNING_EMISSION_MODULE_NAME[1] = "";
const char LINE_EMISSION_VOLUME_MODULE_NAME[1] = "";
const char ORTHO_EMISSION_VELOCITY_MODULE_NAME[1] = "";
const char OUTWARD_EMISSION_VELOCITY_MODULE_NAME[1] = "";
const char POINT_EMISSION_VOLUME_MODULE_NAME[1] = "";
const char QUAD_DRAW_MODULE_NAME[1] = "";
const char RENDEROBJECT_DRAW_MODULE_NAME[1] = "";
const char RENDEROBJECT_UPDATE_MODULE_NAME[1] = "";
const char SPHERE_EMISSION_VOLUME_MODULE_NAME[1] = "";
const char SPHERICAL_EMISSION_VELOCITY_MODULE_NAME[1] = "";
const char STREAK_DRAW_MODULE_NAME[1] = "";
const char TERRAIN_COLLISION_MODULE_NAME[1] = "";

// Typedefs to avoid nested angle brackets in explicit instantiations for MSVC 7.1
typedef DefaultModule<0> DefaultModule_0;
typedef DefaultModuleTemplate<0> DefaultModuleTemplate_0;
typedef DefaultModuleKey<0> DefaultModuleKey_0;
typedef DefaultModuleName<0> DefaultModuleName_0;
typedef DefaultModule<1> DefaultModule_1;
typedef DefaultModuleTemplate<1> DefaultModuleTemplate_1;
typedef DefaultModuleKey<1> DefaultModuleKey_1;
typedef DefaultModuleName<1> DefaultModuleName_1;
typedef DefaultModule<2> DefaultModule_2;
typedef DefaultModuleTemplate<2> DefaultModuleTemplate_2;
typedef DefaultModuleKey<2> DefaultModuleKey_2;
typedef DefaultModuleName<2> DefaultModuleName_2;
typedef DefaultModule<3> DefaultModule_3;
typedef DefaultModuleTemplate<3> DefaultModuleTemplate_3;
typedef DefaultModuleKey<3> DefaultModuleKey_3;
typedef DefaultModuleName<3> DefaultModuleName_3;
typedef DefaultModule<6> DefaultModule_6;
typedef DefaultModuleTemplate<6> DefaultModuleTemplate_6;
typedef DefaultModuleKey<6> DefaultModuleKey_6;
typedef DefaultModuleName<6> DefaultModuleName_6;
typedef DefaultModule<7> DefaultModule_7;
typedef DefaultModuleTemplate<7> DefaultModuleTemplate_7;
typedef DefaultModuleKey<7> DefaultModuleKey_7;
typedef DefaultModuleName<7> DefaultModuleName_7;
typedef DefaultParticleModule<0> DefaultParticleModule_0;
typedef DefaultParticleModuleTemplate<0> DefaultParticleModuleTemplate_0;
typedef DefaultParticleModule<1> DefaultParticleModule_1;
typedef DefaultParticleModuleTemplate<1> DefaultParticleModuleTemplate_1;
typedef DefaultParticleModule<2> DefaultParticleModule_2;
typedef DefaultParticleModuleTemplate<2> DefaultParticleModuleTemplate_2;
typedef DefaultParticleModule<3> DefaultParticleModule_3;
typedef DefaultParticleModuleTemplate<3> DefaultParticleModuleTemplate_3;
typedef DefaultParticleModule<4> DefaultParticleModule_4;
typedef DefaultParticleModuleTemplate<4> DefaultParticleModuleTemplate_4;
typedef DefaultParticleModule<5> DefaultParticleModule_5;
typedef DefaultParticleModuleTemplate<5> DefaultParticleModuleTemplate_5;
typedef DefaultParticleModule<6> DefaultParticleModule_6;
typedef DefaultParticleModuleTemplate<6> DefaultParticleModuleTemplate_6;
typedef DefaultParticleModule<7> DefaultParticleModule_7;
typedef DefaultParticleModuleTemplate<7> DefaultParticleModuleTemplate_7;
typedef DefaultParticleModule<8> DefaultParticleModule_8;
typedef DefaultParticleModuleTemplate<8> DefaultParticleModuleTemplate_8;

// Default key/name values for ModuleTag instantiations
template<> const char DefaultModuleKey<0>::VALUE[1] = "";
template<> const char DefaultModuleKey<1>::VALUE[1] = "";
template<> const char DefaultModuleKey<2>::VALUE[1] = "";
template<> const char DefaultModuleKey<3>::VALUE[1] = "";
template<> const char DefaultModuleKey<6>::VALUE[1] = "";
template<> const char DefaultModuleKey<7>::VALUE[1] = "";
template<> const char DefaultModuleName<0>::VALUE[1] = "";
template<> const char DefaultModuleName<1>::VALUE[1] = "";
template<> const char DefaultModuleName<2>::VALUE[1] = "";
template<> const char DefaultModuleName<3>::VALUE[1] = "";
template<> const char DefaultModuleName<6>::VALUE[1] = "";
template<> const char DefaultModuleName<7>::VALUE[1] = "";

// Explicit ModuleTag instantiations
template class ModuleTag<1, DefaultModuleKey_1::VALUE, DefaultModuleName_1::VALUE, DefaultModule_1, DefaultModuleTemplate_1, DefaultParticleModule_1, DefaultParticleModuleTemplate_1>;
template class ModuleTag<2, RENDEROBJECT_UPDATE_MODULE_KEY, RENDEROBJECT_UPDATE_MODULE_NAME, RenderObjectUpdateModule, RenderObjectUpdateModuleTemplate, RenderObjectParticleUpdateModule, RenderObjectParticleUpdateModuleTemplate>;
template class ModuleTag<2, DefaultModuleKey_2::VALUE, DefaultModuleName_2::VALUE, DefaultModule_2, DefaultModuleTemplate_2, DefaultParticleModule_2, DefaultParticleModuleTemplate_2>;
template class ModuleTag<3, DefaultModuleKey_3::VALUE, DefaultModuleName_3::VALUE, DefaultModule_3, DefaultModuleTemplate_3, DefaultParticleModule_3, DefaultParticleModuleTemplate_3>;
template class ModuleTag<4, CYLINDRICAL_EMISSION_VELOCITY_MODULE_KEY, CYLINDRICAL_EMISSION_VELOCITY_MODULE_NAME, CylindricalEmissionVelocityModule, CylindricalEmissionVelocityModuleTemplate, DefaultParticleModule_4, DefaultParticleModuleTemplate_4>;
template class ModuleTag<4, HEMISPHERICAL_EMISSION_VELOCITY_MODULE_KEY, HEMISPHERICAL_EMISSION_VELOCITY_MODULE_NAME, HemisphericalEmissionVelocityModule, HemisphericalEmissionVelocityModuleTemplate, DefaultParticleModule_4, DefaultParticleModuleTemplate_4>;
template class ModuleTag<4, ORTHO_EMISSION_VELOCITY_MODULE_KEY, ORTHO_EMISSION_VELOCITY_MODULE_NAME, OrthoEmissionVelocityModule, OrthoEmissionVelocityModuleTemplate, DefaultParticleModule_4, DefaultParticleModuleTemplate_4>;
template class ModuleTag<4, OUTWARD_EMISSION_VELOCITY_MODULE_KEY, OUTWARD_EMISSION_VELOCITY_MODULE_NAME, OutwardEmissionVelocityModule, OutwardEmissionVelocityModuleTemplate, DefaultParticleModule_4, DefaultParticleModuleTemplate_4>;
template class ModuleTag<4, SPHERICAL_EMISSION_VELOCITY_MODULE_KEY, SPHERICAL_EMISSION_VELOCITY_MODULE_NAME, SphericalEmissionVelocityModule, SphericalEmissionVelocityModuleTemplate, DefaultParticleModule_4, DefaultParticleModuleTemplate_4>;
template class ModuleTag<5, BOX_EMISSION_VOLUME_MODULE_KEY, BOX_EMISSION_VOLUME_MODULE_NAME, BoxEmissionVolumeModule, BoxEmissionVolumeModuleTemplate, DefaultParticleModule_5, DefaultParticleModuleTemplate_5>;
template class ModuleTag<5, CYLINDER_EMISSION_VOLUME_MODULE_KEY, CYLINDER_EMISSION_VOLUME_MODULE_NAME, CylinderEmissionVolumeModule, CylinderEmissionVolumeModuleTemplate, DefaultParticleModule_5, DefaultParticleModuleTemplate_5>;
template class ModuleTag<5, LIGHTNING_EMISSION_MODULE_KEY, LIGHTNING_EMISSION_MODULE_NAME, LightningEmissionModule, LightningEmissionModuleTemplate, DefaultParticleModule_5, DefaultParticleModuleTemplate_5>;
template class ModuleTag<5, LINE_EMISSION_VOLUME_MODULE_KEY, LINE_EMISSION_VOLUME_MODULE_NAME, LineEmissionVolumeModule, LineEmissionVolumeModuleTemplate, DefaultParticleModule_5, DefaultParticleModuleTemplate_5>;
template class ModuleTag<5, POINT_EMISSION_VOLUME_MODULE_KEY, POINT_EMISSION_VOLUME_MODULE_NAME, PointEmissionVolumeModule, PointEmissionVolumeModuleTemplate, DefaultParticleModule_5, DefaultParticleModuleTemplate_5>;
template class ModuleTag<5, SPHERE_EMISSION_VOLUME_MODULE_KEY, SPHERE_EMISSION_VOLUME_MODULE_NAME, SphereEmissionVolumeModule, SphereEmissionVolumeModuleTemplate, DefaultParticleModule_5, DefaultParticleModuleTemplate_5>;
template class ModuleTag<6, BUTTERFLY_DRAW_MODULE_KEY, BUTTERFLY_DRAW_MODULE_NAME, ButterflyDrawModule, ButterflyDrawModuleTemplate, DefaultParticleModule_6, DefaultParticleModuleTemplate_6>;
template class ModuleTag<6, LIGHTNING_DRAW_MODULE_KEY, LIGHTNING_DRAW_MODULE_NAME, LightningDrawModule, LightningDrawModuleTemplate, DefaultParticleModule_6, DefaultParticleModuleTemplate_6>;
template class ModuleTag<6, QUAD_DRAW_MODULE_KEY, QUAD_DRAW_MODULE_NAME, QuadDrawModule, QuadDrawModuleTemplate, DefaultParticleModule_6, DefaultParticleModuleTemplate_6>;
template class ModuleTag<6, RENDEROBJECT_DRAW_MODULE_KEY, RENDEROBJECT_DRAW_MODULE_NAME, RenderObjectDrawModule, RenderObjectDrawModuleTemplate, DefaultParticleModule_6, DefaultParticleModuleTemplate_6>;
template class ModuleTag<6, STREAK_DRAW_MODULE_KEY, STREAK_DRAW_MODULE_NAME, StreakDrawModule, StreakDrawModuleTemplate, DefaultParticleModule_6, DefaultParticleModuleTemplate_6>;
template class ModuleTag<6, DefaultModuleKey_6::VALUE, DefaultModuleName_6::VALUE, DefaultModule_6, DefaultModuleTemplate_6, DefaultParticleModule_6, DefaultParticleModuleTemplate_6>;
template class ModuleTag<7, DefaultModuleKey_7::VALUE, DefaultModuleName_7::VALUE, DefaultModule_7, DefaultModuleTemplate_7, DefaultParticleModule_7, DefaultParticleModuleTemplate_7>;
template class ModuleTag<8, LIFE_EVENT_MODULE_KEY, LIFE_EVENT_MODULE_NAME, LifeEventModule, LifeEventModuleTemplate, ParticleLifeEventModule, ParticleLifeEventModuleTemplate>;
template class ModuleTag<8, TERRAIN_COLLISION_MODULE_KEY, TERRAIN_COLLISION_MODULE_NAME, TerrainCollisionModule, TerrainCollisionModuleTemplate, ParticleTerrainCollisionModule, ParticleTerrainCollisionModuleTemplate>;
template class ModuleTag<0, DefaultModuleKey_0::VALUE, DefaultModuleName_0::VALUE, DefaultModule_0, DefaultModuleTemplate_0, DefaultParticleModule_0, DefaultParticleModuleTemplate_0>;

#define FXPS_GET_CLASS(TAG) \
	const ConcreteModuleClass< TAG > &ConcreteModuleTemplate< TAG >::getClass() const \
	{ return ConcreteModuleClass< TAG >::getInstance(); }

FXPS_GET_CLASS(DefaultModuleTag<0>)
FXPS_GET_CLASS(DefaultModuleTag<1>)
FXPS_GET_CLASS(DefaultModuleTag<2>)
FXPS_GET_CLASS(DefaultModuleTag<3>)
FXPS_GET_CLASS(DefaultModuleTag<6>)
FXPS_GET_CLASS(DefaultModuleTag<7>)
FXPS_GET_CLASS(OrthoEmissionVelocityModuleTag)
FXPS_GET_CLASS(PointEmissionVolumeModuleTag)

typedef ModuleTag<5, BOX_EMISSION_VOLUME_MODULE_KEY, BOX_EMISSION_VOLUME_MODULE_NAME,
	BoxEmissionVolumeModule, BoxEmissionVolumeModuleTemplate,
	DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > BoxEmissionVolumeTag;
typedef ModuleTag<6, BUTTERFLY_DRAW_MODULE_KEY, BUTTERFLY_DRAW_MODULE_NAME,
	ButterflyDrawModule, ButterflyDrawModuleTemplate,
	DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > ButterflyDrawTag;
typedef ModuleTag<5, CYLINDER_EMISSION_VOLUME_MODULE_KEY, CYLINDER_EMISSION_VOLUME_MODULE_NAME,
	CylinderEmissionVolumeModule, CylinderEmissionVolumeModuleTemplate,
	DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > CylinderEmissionVolumeTag;
typedef ModuleTag<4, CYLINDRICAL_EMISSION_VELOCITY_MODULE_KEY, CYLINDRICAL_EMISSION_VELOCITY_MODULE_NAME,
	CylindricalEmissionVelocityModule, CylindricalEmissionVelocityModuleTemplate,
	DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > CylindricalEmissionVelocityTag;
typedef ModuleTag<4, HEMISPHERICAL_EMISSION_VELOCITY_MODULE_KEY, HEMISPHERICAL_EMISSION_VELOCITY_MODULE_NAME,
	HemisphericalEmissionVelocityModule, HemisphericalEmissionVelocityModuleTemplate,
	DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > HemisphericalEmissionVelocityTag;
typedef ModuleTag<8, LIFE_EVENT_MODULE_KEY, LIFE_EVENT_MODULE_NAME,
	LifeEventModule, LifeEventModuleTemplate,
	ParticleLifeEventModule, ParticleLifeEventModuleTemplate> LifeEventTag;
typedef ModuleTag<6, LIGHTNING_DRAW_MODULE_KEY, LIGHTNING_DRAW_MODULE_NAME,
	LightningDrawModule, LightningDrawModuleTemplate,
	DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > LightningDrawTag;
typedef ModuleTag<5, LIGHTNING_EMISSION_MODULE_KEY, LIGHTNING_EMISSION_MODULE_NAME,
	LightningEmissionModule, LightningEmissionModuleTemplate,
	DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > LightningEmissionTag;
typedef ModuleTag<5, LINE_EMISSION_VOLUME_MODULE_KEY, LINE_EMISSION_VOLUME_MODULE_NAME,
	LineEmissionVolumeModule, LineEmissionVolumeModuleTemplate,
	DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > LineEmissionVolumeTag;
typedef ModuleTag<4, OUTWARD_EMISSION_VELOCITY_MODULE_KEY, OUTWARD_EMISSION_VELOCITY_MODULE_NAME,
	OutwardEmissionVelocityModule, OutwardEmissionVelocityModuleTemplate,
	DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > OutwardEmissionVelocityTag;
typedef ModuleTag<6, QUAD_DRAW_MODULE_KEY, QUAD_DRAW_MODULE_NAME,
	QuadDrawModule, QuadDrawModuleTemplate,
	DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > QuadDrawTag;
typedef ModuleTag<6, RENDEROBJECT_DRAW_MODULE_KEY, RENDEROBJECT_DRAW_MODULE_NAME,
	RenderObjectDrawModule, RenderObjectDrawModuleTemplate,
	DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > RenderObjectDrawTag;
typedef ModuleTag<2, RENDEROBJECT_UPDATE_MODULE_KEY, RENDEROBJECT_UPDATE_MODULE_NAME,
	RenderObjectUpdateModule, RenderObjectUpdateModuleTemplate,
	RenderObjectParticleUpdateModule, RenderObjectParticleUpdateModuleTemplate> RenderObjectUpdateTag;
typedef ModuleTag<5, SPHERE_EMISSION_VOLUME_MODULE_KEY, SPHERE_EMISSION_VOLUME_MODULE_NAME,
	SphereEmissionVolumeModule, SphereEmissionVolumeModuleTemplate,
	DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> > SphereEmissionVolumeTag;
typedef ModuleTag<4, SPHERICAL_EMISSION_VELOCITY_MODULE_KEY, SPHERICAL_EMISSION_VELOCITY_MODULE_NAME,
	SphericalEmissionVelocityModule, SphericalEmissionVelocityModuleTemplate,
	DefaultParticleModule<4>, DefaultParticleModuleTemplate<4> > SphericalEmissionVelocityTag;
typedef ModuleTag<6, STREAK_DRAW_MODULE_KEY, STREAK_DRAW_MODULE_NAME,
	StreakDrawModule, StreakDrawModuleTemplate,
	DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > StreakDrawTag;
typedef ModuleTag<8, TERRAIN_COLLISION_MODULE_KEY, TERRAIN_COLLISION_MODULE_NAME,
	TerrainCollisionModule, TerrainCollisionModuleTemplate,
	ParticleTerrainCollisionModule, ParticleTerrainCollisionModuleTemplate> TerrainCollisionTag;

FXPS_GET_CLASS(BoxEmissionVolumeTag)
FXPS_GET_CLASS(ButterflyDrawTag)
FXPS_GET_CLASS(CylinderEmissionVolumeTag)
FXPS_GET_CLASS(CylindricalEmissionVelocityTag)
FXPS_GET_CLASS(HemisphericalEmissionVelocityTag)
FXPS_GET_CLASS(LifeEventTag)
FXPS_GET_CLASS(LightningDrawTag)
FXPS_GET_CLASS(LightningEmissionTag)
FXPS_GET_CLASS(LineEmissionVolumeTag)
FXPS_GET_CLASS(OutwardEmissionVelocityTag)
FXPS_GET_CLASS(QuadDrawTag)
FXPS_GET_CLASS(RenderObjectDrawTag)
FXPS_GET_CLASS(RenderObjectUpdateTag)
FXPS_GET_CLASS(SphereEmissionVolumeTag)
FXPS_GET_CLASS(SphericalEmissionVelocityTag)
FXPS_GET_CLASS(StreakDrawTag)
FXPS_GET_CLASS(TerrainCollisionTag)
#undef FXPS_GET_CLASS

}

// Read-only tables the module constructors and parsers in
// fx_particle_system_bulk.cpp install or read. Every cell was read from retail
// and names the matched body or string behind it.
struct ModuleFieldParse
{
    const char *token;
    void (__cdecl *parse)();
    const void *userData;
    int offset;
};
extern "C" const char *const __identifier("?RotationTypeNames@FXParticleSystem@@3QBQBDB")[];
extern "C" const char *const __identifier("?g_rva01110180Names@@3QBQBDB")[];
extern "C" void __cdecl __identifier("?handle@Rva005DD1D0@@W7AEXXZ")();
extern "C" void __cdecl __identifier("?LoadPostProcess@ButterflyDrawModuleInfo@FXParticleSystem@@UAEXXZ")();
extern "C" void __cdecl __identifier("?GetSnapshotName@ButterflyDrawModuleInfo@FXParticleSystem@@UAEPBDXZ")();
extern "C" void __cdecl __identifier("?DoXfer@ButterflyDrawModuleInfo@FXParticleSystem@@UAEXAAVXfer@@@Z")();
extern "C" void __cdecl __identifier("??_E?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?BUTTERFLY_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?BUTTERFLY_DRAW_MODULE_NAME@2@3QBDBVButterflyDrawModule@2@VButterflyDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z")();
extern "C" void __cdecl __identifier("?clone@?$ConcreteModuleTemplate@UButterflyDrawModuleTag@FXParticleSystem@@@FXParticleSystem@@UBEPAVButterflyDrawModuleTemplate@2@XZ")();
extern "C" void __cdecl __identifier("?createModule@?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?BUTTERFLY_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?BUTTERFLY_DRAW_MODULE_NAME@2@3QBDBVButterflyDrawModule@2@VButterflyDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@QAEPAVButterflyDrawModule@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z")();
extern "C" void __cdecl __identifier("?writeINI@ButterflyDrawModuleTemplate@FXParticleSystem@@UBEXAAVFile@@I@Z")();
extern "C" void __cdecl __identifier("?handle@Rva005DD070@@W7AEXXZ")();
extern "C" void __cdecl __identifier("?LoadPostProcess@RenderObjectUpdateModuleInfo@FXParticleSystem@@UAEXXZ")();
extern "C" void __cdecl __identifier("?GetSnapshotName@RenderObjectUpdateModuleInfo@FXParticleSystem@@UAEPBDXZ")();
extern "C" void __cdecl __identifier("?DoXfer@RenderObjectUpdateModuleInfo@FXParticleSystem@@UAEXAAVXfer@@@Z")();
extern "C" void __cdecl __identifier("?getClass@?$ConcreteModuleTemplate@V?$ModuleTag@$01$E?RENDEROBJECT_UPDATE_MODULE_KEY@FXParticleSystem@@3QBDB$E?RENDEROBJECT_UPDATE_MODULE_NAME@2@3QBDBVRenderObjectUpdateModule@2@VRenderObjectUpdateModuleTemplate@2@VRenderObjectParticleUpdateModule@2@VRenderObjectParticleUpdateModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@QBEABV?$ConcreteModuleClass@V?$ModuleTag@$01$E?RENDEROBJECT_UPDATE_MODULE_KEY@FXParticleSystem@@3QBDB$E?RENDEROBJECT_UPDATE_MODULE_NAME@2@3QBDBVRenderObjectUpdateModule@2@VRenderObjectUpdateModuleTemplate@2@VRenderObjectParticleUpdateModule@2@VRenderObjectParticleUpdateModuleTemplate@2@@FXParticleSystem@@@2@XZ")();
extern "C" void __cdecl __identifier("?bfmeGoDLI@BfmeThingDLI@@QAEPAXE@Z")();
extern "C" void __cdecl __identifier("?clone@?$ConcreteModuleTemplate@URenderObjectUpdateModuleTag@FXParticleSystem@@@FXParticleSystem@@UBEPAVRenderObjectUpdateModuleTemplate@2@XZ")();
extern "C" void __cdecl __identifier("?createModule@?$ConcreteModuleTemplate@V?$ModuleTag@$01$E?RENDEROBJECT_UPDATE_MODULE_KEY@FXParticleSystem@@3QBDB$E?RENDEROBJECT_UPDATE_MODULE_NAME@2@3QBDBVRenderObjectUpdateModule@2@VRenderObjectUpdateModuleTemplate@2@VRenderObjectParticleUpdateModule@2@VRenderObjectParticleUpdateModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@QAEPAVRenderObjectUpdateModule@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z")();
extern "C" void __cdecl __identifier("?writeINI@RenderObjectUpdateModuleTemplate@FXParticleSystem@@UBEXAAVFile@@I@Z")();
extern "C" void __cdecl __identifier("?handle@Rva005DD1A0@@W7AEXXZ")();
extern "C" void __cdecl __identifier("?LoadPostProcess@EmissionVelocityInfo@FXParticleSystem@@UAEXXZ")();
extern "C" void __cdecl __identifier("?GetSnapshotName@EmissionVelocityInfo@FXParticleSystem@@UAEPBDXZ")();
extern "C" void __cdecl __identifier("?DoXfer@EmissionVelocityInfo@FXParticleSystem@@UAEXAAVXfer@@@Z")();
extern "C" void __cdecl __identifier("?getClass@?$ConcreteModuleTemplate@UOrthoEmissionVelocityModuleTag@FXParticleSystem@@@FXParticleSystem@@QBEABV?$ConcreteModuleClass@UOrthoEmissionVelocityModuleTag@FXParticleSystem@@@2@XZ")();
extern "C" void __cdecl __identifier("??_E?$ConcreteModuleTemplate@UOrthoEmissionVelocityModuleTag@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z")();
extern "C" void __cdecl __identifier("?clone@?$ConcreteModuleTemplate@UOrthoEmissionVelocityModuleTag@FXParticleSystem@@@FXParticleSystem@@UBEPAVOrthoEmissionVelocityModuleTemplate@2@XZ")();
extern "C" void __cdecl __identifier("?createModule@?$ConcreteModuleTemplate@UOrthoEmissionVelocityModuleTag@FXParticleSystem@@@FXParticleSystem@@QAEPAVOrthoEmissionVelocityModule@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z")();
extern "C" void __cdecl __identifier("?writeINI@OrthoEmissionVelocityModuleTemplate@FXParticleSystem@@UBEXAAVFile@@I@Z")();
extern "C" void __cdecl __identifier("?handle@Rva005DD160@@W7AEXXZ")();
extern "C" void __cdecl __identifier("?getClass@?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?SPHERICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVSphericalEmissionVelocityModule@2@VSphericalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@QBEABV?$ConcreteModuleClass@V?$ModuleTag@$03$E?SPHERICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVSphericalEmissionVelocityModule@2@VSphericalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@2@XZ")();
extern "C" void __cdecl __identifier("??_E?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?SPHERICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVSphericalEmissionVelocityModule@2@VSphericalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z")();
extern "C" void __cdecl __identifier("?clone@?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?SPHERICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVSphericalEmissionVelocityModule@2@VSphericalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVSphericalEmissionVelocityModuleTemplate@2@XZ")();
extern "C" void __cdecl __identifier("?createModule@?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?SPHERICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVSphericalEmissionVelocityModule@2@VSphericalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@QAEPAVSphericalEmissionVelocityModule@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z")();
extern "C" void __cdecl __identifier("?writeINI@SphericalEmissionVelocityModuleTemplate@FXParticleSystem@@UBEXAAVFile@@I@Z")();
extern "C" void __cdecl __identifier("?handle@Rva005DCFD0@@W7AEXXZ")();
extern "C" void __cdecl __identifier("?getClass@?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?HEMISPHERICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?HEMISPHERICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVHemisphericalEmissionVelocityModule@2@VHemisphericalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@QBEABV?$ConcreteModuleClass@V?$ModuleTag@$03$E?HEMISPHERICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?HEMISPHERICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVHemisphericalEmissionVelocityModule@2@VHemisphericalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@2@XZ")();
extern "C" void __cdecl __identifier("??_E?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?HEMISPHERICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?HEMISPHERICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVHemisphericalEmissionVelocityModule@2@VHemisphericalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z")();
extern "C" void __cdecl __identifier("?clone@?$ConcreteModuleTemplate@UHemisphericalEmissionVelocityModuleTag@FXParticleSystem@@@FXParticleSystem@@UBEPAVHemisphericalEmissionVelocityModuleTemplate@2@XZ")();
extern "C" void __cdecl __identifier("?createModule@?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?HEMISPHERICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?HEMISPHERICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVHemisphericalEmissionVelocityModule@2@VHemisphericalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@QAEPAVHemisphericalEmissionVelocityModule@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z")();
extern "C" void __cdecl __identifier("?handle@Rva005DD050@@W7AEXXZ")();
extern "C" void __cdecl __identifier("?getClass@?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?CYLINDRICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?CYLINDRICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVCylindricalEmissionVelocityModule@2@VCylindricalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@QBEABV?$ConcreteModuleClass@V?$ModuleTag@$03$E?CYLINDRICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?CYLINDRICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVCylindricalEmissionVelocityModule@2@VCylindricalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@2@XZ")();
extern "C" void __cdecl __identifier("??_E?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?CYLINDRICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?CYLINDRICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVCylindricalEmissionVelocityModule@2@VCylindricalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z")();
extern "C" void __cdecl __identifier("?clone@?$ConcreteModuleTemplate@UCylindricalEmissionVelocityModuleTag@FXParticleSystem@@@FXParticleSystem@@UBEPAVCylindricalEmissionVelocityModuleTemplate@2@XZ")();
extern "C" void __cdecl __identifier("?createModule@?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?CYLINDRICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?CYLINDRICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVCylindricalEmissionVelocityModule@2@VCylindricalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@QAEPAVCylindricalEmissionVelocityModule@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z")();
extern "C" void __cdecl __identifier("?writeINI@CylindricalEmissionVelocityModuleTemplate@FXParticleSystem@@UBEXAAVFile@@I@Z")();
extern "C" void __cdecl __identifier("?handle@Rva005DD130@@W7AEXXZ")();
extern "C" void __cdecl __identifier("?getClass@?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?OUTWARD_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?OUTWARD_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVOutwardEmissionVelocityModule@2@VOutwardEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@QBEABV?$ConcreteModuleClass@V?$ModuleTag@$03$E?OUTWARD_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?OUTWARD_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVOutwardEmissionVelocityModule@2@VOutwardEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@2@XZ")();
extern "C" void __cdecl __identifier("??_E?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?OUTWARD_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?OUTWARD_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVOutwardEmissionVelocityModule@2@VOutwardEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z")();
extern "C" void __cdecl __identifier("?clone@?$ConcreteModuleTemplate@UOutwardEmissionVelocityModuleTag@FXParticleSystem@@@FXParticleSystem@@UBEPAVOutwardEmissionVelocityModuleTemplate@2@XZ")();
extern "C" void __cdecl __identifier("?createModule@?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?OUTWARD_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?OUTWARD_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVOutwardEmissionVelocityModule@2@VOutwardEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@QAEPAVOutwardEmissionVelocityModule@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z")();
extern "C" void __cdecl __identifier("?writeINI@OutwardEmissionVelocityModuleTemplate@FXParticleSystem@@UBEXAAVFile@@I@Z")();
extern "C" void __cdecl __identifier("?handle@Rva005DD100@@W7AEXXZ")();
extern "C" void __cdecl __identifier("?LoadPostProcess@EmissionVolumeInfo@FXParticleSystem@@UAEXXZ")();
extern "C" void __cdecl __identifier("?GetSnapshotName@EmissionVolumeInfo@FXParticleSystem@@UAEPBDXZ")();
extern "C" void __cdecl __identifier("?DoXfer@EmissionVolumeInfo@FXParticleSystem@@UAEXAAVXfer@@@Z")();
extern "C" void __cdecl __identifier("?getClass@?$ConcreteModuleTemplate@UPointEmissionVolumeModuleTag@FXParticleSystem@@@FXParticleSystem@@QBEABV?$ConcreteModuleClass@UPointEmissionVolumeModuleTag@FXParticleSystem@@@2@XZ")();
extern "C" void __cdecl __identifier("??_E?$ConcreteModuleTemplate@UPointEmissionVolumeModuleTag@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z")();
extern "C" void __cdecl __identifier("?clone@?$ConcreteModuleTemplate@UPointEmissionVolumeModuleTag@FXParticleSystem@@@FXParticleSystem@@UBEPAVPointEmissionVolumeModuleTemplate@2@XZ")();
extern "C" void __cdecl __identifier("?createModule@?$ConcreteModuleTemplate@UPointEmissionVolumeModuleTag@FXParticleSystem@@@FXParticleSystem@@QAEPAVPointEmissionVolumeModule@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z")();
extern "C" void __cdecl __identifier("?writeINI@PointEmissionVolumeModuleTemplate@FXParticleSystem@@UBEXAAVFile@@I@Z")();
extern "C" void __cdecl __identifier("?handle@Rva005DD170@@W7AEXXZ")();
extern "C" void __cdecl __identifier("?getClass@?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?SPHERE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVSphereEmissionVolumeModule@2@VSphereEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@QBEABV?$ConcreteModuleClass@V?$ModuleTag@$04$E?SPHERE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVSphereEmissionVolumeModule@2@VSphereEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@2@XZ")();
extern "C" void __cdecl __identifier("??_E?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?SPHERE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVSphereEmissionVolumeModule@2@VSphereEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z")();
extern "C" void __cdecl __identifier("?clone@?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?SPHERE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVSphereEmissionVolumeModule@2@VSphereEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVSphereEmissionVolumeModuleTemplate@2@XZ")();
extern "C" void __cdecl __identifier("?createModule@?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?SPHERE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVSphereEmissionVolumeModule@2@VSphereEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@QAEPAVSphereEmissionVolumeModule@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z")();
extern "C" void __cdecl __identifier("?writeINI@SphereEmissionVolumeModuleTemplate@FXParticleSystem@@UBEXAAVFile@@I@Z")();
extern "C" void __cdecl __identifier("?parseGameClientRandomVariable@INI@@SAXPAV1@PAX1PBX@Z")();
extern "C" void __cdecl __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z")();
extern "C" void __cdecl __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z")();
extern "C" void __cdecl __identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z")();
extern "C" void __cdecl __identifier("?parseInt@INI@@SAXPAV1@PAX1PBX@Z")();
extern "C" void __cdecl __identifier("?parseIndexList@INI@@SAXPAV1@PAX1PBX@Z")();
extern "C" void __cdecl __identifier("?parseCoord3D@INI@@SAXPAV1@PAX1PBX@Z")();
extern "C" void __cdecl __identifier("?parseEventFXListName@LifeEventModuleTemplate@FXParticleSystem@@SAXPAVINI@@PAX1PBX@Z")();
extern "C" void __cdecl __identifier("?parseEventFXListName@TerrainCollisionModuleTemplate@FXParticleSystem@@SAXPAVINI@@PAX1PBX@Z")();

// ConcreteModuleTemplate dispatch tables. Each address-named cell run ends at a
// null boundary or at the next table its constructor installs.

void *g_Va01110E78[4] =
{
    (void *)__identifier("?handle@Rva005DD1D0@@W7AEXXZ"),
    (void *)__identifier("?LoadPostProcess@ButterflyDrawModuleInfo@FXParticleSystem@@UAEXXZ"),
    (void *)__identifier("?GetSnapshotName@ButterflyDrawModuleInfo@FXParticleSystem@@UAEPBDXZ"),
    (void *)__identifier("?DoXfer@ButterflyDrawModuleInfo@FXParticleSystem@@UAEXAAVXfer@@@Z")
};

void *g_Va01110E90[4] =
{
    (void *)__identifier("??_E?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?BUTTERFLY_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?BUTTERFLY_DRAW_MODULE_NAME@2@3QBDBVButterflyDrawModule@2@VButterflyDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z"),
    (void *)__identifier("?clone@?$ConcreteModuleTemplate@UButterflyDrawModuleTag@FXParticleSystem@@@FXParticleSystem@@UBEPAVButterflyDrawModuleTemplate@2@XZ"),
    (void *)__identifier("?createModule@?$ConcreteModuleTemplate@V?$ModuleTag@$05$E?BUTTERFLY_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?BUTTERFLY_DRAW_MODULE_NAME@2@3QBDBVButterflyDrawModule@2@VButterflyDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@QAEPAVButterflyDrawModule@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z"),
    (void *)__identifier("?writeINI@ButterflyDrawModuleTemplate@FXParticleSystem@@UBEXAAVFile@@I@Z")
};

void *g_Va0111105C[4] =
{
    (void *)__identifier("?handle@Rva005DD070@@W7AEXXZ"),
    (void *)__identifier("?LoadPostProcess@RenderObjectUpdateModuleInfo@FXParticleSystem@@UAEXXZ"),
    (void *)__identifier("?GetSnapshotName@RenderObjectUpdateModuleInfo@FXParticleSystem@@UAEPBDXZ"),
    (void *)__identifier("?DoXfer@RenderObjectUpdateModuleInfo@FXParticleSystem@@UAEXAAVXfer@@@Z")
};

void *g_Va01111070[1] =
{
    (void *)__identifier("?getClass@?$ConcreteModuleTemplate@V?$ModuleTag@$01$E?RENDEROBJECT_UPDATE_MODULE_KEY@FXParticleSystem@@3QBDB$E?RENDEROBJECT_UPDATE_MODULE_NAME@2@3QBDBVRenderObjectUpdateModule@2@VRenderObjectUpdateModuleTemplate@2@VRenderObjectParticleUpdateModule@2@VRenderObjectParticleUpdateModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@QBEABV?$ConcreteModuleClass@V?$ModuleTag@$01$E?RENDEROBJECT_UPDATE_MODULE_KEY@FXParticleSystem@@3QBDB$E?RENDEROBJECT_UPDATE_MODULE_NAME@2@3QBDBVRenderObjectUpdateModule@2@VRenderObjectUpdateModuleTemplate@2@VRenderObjectParticleUpdateModule@2@VRenderObjectParticleUpdateModuleTemplate@2@@FXParticleSystem@@@2@XZ")
};

void *g_Va01111074[4] =
{
    (void *)__identifier("?bfmeGoDLI@BfmeThingDLI@@QAEPAXE@Z"),
    (void *)__identifier("?clone@?$ConcreteModuleTemplate@URenderObjectUpdateModuleTag@FXParticleSystem@@@FXParticleSystem@@UBEPAVRenderObjectUpdateModuleTemplate@2@XZ"),
    (void *)__identifier("?createModule@?$ConcreteModuleTemplate@V?$ModuleTag@$01$E?RENDEROBJECT_UPDATE_MODULE_KEY@FXParticleSystem@@3QBDB$E?RENDEROBJECT_UPDATE_MODULE_NAME@2@3QBDBVRenderObjectUpdateModule@2@VRenderObjectUpdateModuleTemplate@2@VRenderObjectParticleUpdateModule@2@VRenderObjectParticleUpdateModuleTemplate@2@@FXParticleSystem@@@FXParticleSystem@@QAEPAVRenderObjectUpdateModule@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z"),
    (void *)__identifier("?writeINI@RenderObjectUpdateModuleTemplate@FXParticleSystem@@UBEXAAVFile@@I@Z")
};

void *g_Va01111088[4] =
{
    (void *)__identifier("?handle@Rva005DD1A0@@W7AEXXZ"),
    (void *)__identifier("?LoadPostProcess@EmissionVelocityInfo@FXParticleSystem@@UAEXXZ"),
    (void *)__identifier("?GetSnapshotName@EmissionVelocityInfo@FXParticleSystem@@UAEPBDXZ"),
    (void *)__identifier("?DoXfer@EmissionVelocityInfo@FXParticleSystem@@UAEXAAVXfer@@@Z")
};

void *g_Va0111109C[1] =
{
    (void *)__identifier("?getClass@?$ConcreteModuleTemplate@UOrthoEmissionVelocityModuleTag@FXParticleSystem@@@FXParticleSystem@@QBEABV?$ConcreteModuleClass@UOrthoEmissionVelocityModuleTag@FXParticleSystem@@@2@XZ")
};

void *g_Va011110A0[4] =
{
    (void *)__identifier("??_E?$ConcreteModuleTemplate@UOrthoEmissionVelocityModuleTag@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z"),
    (void *)__identifier("?clone@?$ConcreteModuleTemplate@UOrthoEmissionVelocityModuleTag@FXParticleSystem@@@FXParticleSystem@@UBEPAVOrthoEmissionVelocityModuleTemplate@2@XZ"),
    (void *)__identifier("?createModule@?$ConcreteModuleTemplate@UOrthoEmissionVelocityModuleTag@FXParticleSystem@@@FXParticleSystem@@QAEPAVOrthoEmissionVelocityModule@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z"),
    (void *)__identifier("?writeINI@OrthoEmissionVelocityModuleTemplate@FXParticleSystem@@UBEXAAVFile@@I@Z")
};

void *g_Va011110B4[4] =
{
    (void *)__identifier("?handle@Rva005DD160@@W7AEXXZ"),
    (void *)__identifier("?LoadPostProcess@EmissionVelocityInfo@FXParticleSystem@@UAEXXZ"),
    (void *)__identifier("?GetSnapshotName@EmissionVelocityInfo@FXParticleSystem@@UAEPBDXZ"),
    (void *)__identifier("?DoXfer@EmissionVelocityInfo@FXParticleSystem@@UAEXAAVXfer@@@Z")
};

void *g_Va011110C8[1] =
{
    (void *)__identifier("?getClass@?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?SPHERICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVSphericalEmissionVelocityModule@2@VSphericalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@QBEABV?$ConcreteModuleClass@V?$ModuleTag@$03$E?SPHERICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVSphericalEmissionVelocityModule@2@VSphericalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@2@XZ")
};

void *g_Va011110CC[4] =
{
    (void *)__identifier("??_E?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?SPHERICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVSphericalEmissionVelocityModule@2@VSphericalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z"),
    (void *)__identifier("?clone@?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?SPHERICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVSphericalEmissionVelocityModule@2@VSphericalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVSphericalEmissionVelocityModuleTemplate@2@XZ"),
    (void *)__identifier("?createModule@?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?SPHERICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVSphericalEmissionVelocityModule@2@VSphericalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@QAEPAVSphericalEmissionVelocityModule@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z"),
    (void *)__identifier("?writeINI@SphericalEmissionVelocityModuleTemplate@FXParticleSystem@@UBEXAAVFile@@I@Z")
};

void *g_Va011110E0[4] =
{
    (void *)__identifier("?handle@Rva005DCFD0@@W7AEXXZ"),
    (void *)__identifier("?LoadPostProcess@EmissionVelocityInfo@FXParticleSystem@@UAEXXZ"),
    (void *)__identifier("?GetSnapshotName@EmissionVelocityInfo@FXParticleSystem@@UAEPBDXZ"),
    (void *)__identifier("?DoXfer@EmissionVelocityInfo@FXParticleSystem@@UAEXAAVXfer@@@Z")
};

void *g_Va011110F4[1] =
{
    (void *)__identifier("?getClass@?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?HEMISPHERICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?HEMISPHERICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVHemisphericalEmissionVelocityModule@2@VHemisphericalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@QBEABV?$ConcreteModuleClass@V?$ModuleTag@$03$E?HEMISPHERICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?HEMISPHERICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVHemisphericalEmissionVelocityModule@2@VHemisphericalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@2@XZ")
};

void *g_Va011110F8[4] =
{
    (void *)__identifier("??_E?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?HEMISPHERICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?HEMISPHERICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVHemisphericalEmissionVelocityModule@2@VHemisphericalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z"),
    (void *)__identifier("?clone@?$ConcreteModuleTemplate@UHemisphericalEmissionVelocityModuleTag@FXParticleSystem@@@FXParticleSystem@@UBEPAVHemisphericalEmissionVelocityModuleTemplate@2@XZ"),
    (void *)__identifier("?createModule@?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?HEMISPHERICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?HEMISPHERICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVHemisphericalEmissionVelocityModule@2@VHemisphericalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@QAEPAVHemisphericalEmissionVelocityModule@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z"),
    (void *)__identifier("?writeINI@SphericalEmissionVelocityModuleTemplate@FXParticleSystem@@UBEXAAVFile@@I@Z")
};

void *g_Va0111110C[4] =
{
    (void *)__identifier("?handle@Rva005DD050@@W7AEXXZ"),
    (void *)__identifier("?LoadPostProcess@EmissionVelocityInfo@FXParticleSystem@@UAEXXZ"),
    (void *)__identifier("?GetSnapshotName@EmissionVelocityInfo@FXParticleSystem@@UAEPBDXZ"),
    (void *)__identifier("?DoXfer@EmissionVelocityInfo@FXParticleSystem@@UAEXAAVXfer@@@Z")
};

void *g_Va01111120[1] =
{
    (void *)__identifier("?getClass@?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?CYLINDRICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?CYLINDRICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVCylindricalEmissionVelocityModule@2@VCylindricalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@QBEABV?$ConcreteModuleClass@V?$ModuleTag@$03$E?CYLINDRICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?CYLINDRICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVCylindricalEmissionVelocityModule@2@VCylindricalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@2@XZ")
};

void *g_Va01111124[4] =
{
    (void *)__identifier("??_E?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?CYLINDRICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?CYLINDRICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVCylindricalEmissionVelocityModule@2@VCylindricalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z"),
    (void *)__identifier("?clone@?$ConcreteModuleTemplate@UCylindricalEmissionVelocityModuleTag@FXParticleSystem@@@FXParticleSystem@@UBEPAVCylindricalEmissionVelocityModuleTemplate@2@XZ"),
    (void *)__identifier("?createModule@?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?CYLINDRICAL_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?CYLINDRICAL_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVCylindricalEmissionVelocityModule@2@VCylindricalEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@QAEPAVCylindricalEmissionVelocityModule@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z"),
    (void *)__identifier("?writeINI@CylindricalEmissionVelocityModuleTemplate@FXParticleSystem@@UBEXAAVFile@@I@Z")
};

void *g_Va01111138[4] =
{
    (void *)__identifier("?handle@Rva005DD130@@W7AEXXZ"),
    (void *)__identifier("?LoadPostProcess@EmissionVelocityInfo@FXParticleSystem@@UAEXXZ"),
    (void *)__identifier("?GetSnapshotName@EmissionVelocityInfo@FXParticleSystem@@UAEPBDXZ"),
    (void *)__identifier("?DoXfer@EmissionVelocityInfo@FXParticleSystem@@UAEXAAVXfer@@@Z")
};

void *g_Va0111114C[1] =
{
    (void *)__identifier("?getClass@?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?OUTWARD_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?OUTWARD_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVOutwardEmissionVelocityModule@2@VOutwardEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@QBEABV?$ConcreteModuleClass@V?$ModuleTag@$03$E?OUTWARD_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?OUTWARD_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVOutwardEmissionVelocityModule@2@VOutwardEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@2@XZ")
};

void *g_Va01111150[4] =
{
    (void *)__identifier("??_E?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?OUTWARD_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?OUTWARD_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVOutwardEmissionVelocityModule@2@VOutwardEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z"),
    (void *)__identifier("?clone@?$ConcreteModuleTemplate@UOutwardEmissionVelocityModuleTag@FXParticleSystem@@@FXParticleSystem@@UBEPAVOutwardEmissionVelocityModuleTemplate@2@XZ"),
    (void *)__identifier("?createModule@?$ConcreteModuleTemplate@V?$ModuleTag@$03$E?OUTWARD_EMISSION_VELOCITY_MODULE_KEY@FXParticleSystem@@3QBDB$E?OUTWARD_EMISSION_VELOCITY_MODULE_NAME@2@3QBDBVOutwardEmissionVelocityModule@2@VOutwardEmissionVelocityModuleTemplate@2@V?$DefaultParticleModule@$03@2@V?$DefaultParticleModuleTemplate@$03@2@@FXParticleSystem@@@FXParticleSystem@@QAEPAVOutwardEmissionVelocityModule@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z"),
    (void *)__identifier("?writeINI@OutwardEmissionVelocityModuleTemplate@FXParticleSystem@@UBEXAAVFile@@I@Z")
};

void *g_Va01111164[4] =
{
    (void *)__identifier("?handle@Rva005DD100@@W7AEXXZ"),
    (void *)__identifier("?LoadPostProcess@EmissionVolumeInfo@FXParticleSystem@@UAEXXZ"),
    (void *)__identifier("?GetSnapshotName@EmissionVolumeInfo@FXParticleSystem@@UAEPBDXZ"),
    (void *)__identifier("?DoXfer@EmissionVolumeInfo@FXParticleSystem@@UAEXAAVXfer@@@Z")
};

void *g_Va01111178[1] =
{
    (void *)__identifier("?getClass@?$ConcreteModuleTemplate@UPointEmissionVolumeModuleTag@FXParticleSystem@@@FXParticleSystem@@QBEABV?$ConcreteModuleClass@UPointEmissionVolumeModuleTag@FXParticleSystem@@@2@XZ")
};

void *g_Va0111117C[4] =
{
    (void *)__identifier("??_E?$ConcreteModuleTemplate@UPointEmissionVolumeModuleTag@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z"),
    (void *)__identifier("?clone@?$ConcreteModuleTemplate@UPointEmissionVolumeModuleTag@FXParticleSystem@@@FXParticleSystem@@UBEPAVPointEmissionVolumeModuleTemplate@2@XZ"),
    (void *)__identifier("?createModule@?$ConcreteModuleTemplate@UPointEmissionVolumeModuleTag@FXParticleSystem@@@FXParticleSystem@@QAEPAVPointEmissionVolumeModule@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z"),
    (void *)__identifier("?writeINI@PointEmissionVolumeModuleTemplate@FXParticleSystem@@UBEXAAVFile@@I@Z")
};

void *g_Va011111E8[4] =
{
    (void *)__identifier("?handle@Rva005DD170@@W7AEXXZ"),
    (void *)__identifier("?LoadPostProcess@EmissionVolumeInfo@FXParticleSystem@@UAEXXZ"),
    (void *)__identifier("?GetSnapshotName@EmissionVolumeInfo@FXParticleSystem@@UAEPBDXZ"),
    (void *)__identifier("?DoXfer@EmissionVolumeInfo@FXParticleSystem@@UAEXAAVXfer@@@Z")
};

void *g_Va011111FC[1] =
{
    (void *)__identifier("?getClass@?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?SPHERE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVSphereEmissionVolumeModule@2@VSphereEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@QBEABV?$ConcreteModuleClass@V?$ModuleTag@$04$E?SPHERE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVSphereEmissionVolumeModule@2@VSphereEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@2@XZ")
};

void *g_Va01111200[4] =
{
    (void *)__identifier("??_E?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?SPHERE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVSphereEmissionVolumeModule@2@VSphereEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UAEPAXI@Z"),
    (void *)__identifier("?clone@?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?SPHERE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVSphereEmissionVolumeModule@2@VSphereEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@UBEPAVSphereEmissionVolumeModuleTemplate@2@XZ"),
    (void *)__identifier("?createModule@?$ConcreteModuleTemplate@V?$ModuleTag@$04$E?SPHERE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?SPHERE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVSphereEmissionVolumeModule@2@VSphereEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@QAEPAVSphereEmissionVolumeModule@2@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@@@Z"),
    (void *)__identifier("?writeINI@SphereEmissionVolumeModuleTemplate@FXParticleSystem@@UBEXAAVFile@@I@Z")
};

// INI field tables passed to INI::initFromINI by the module template parsers.

namespace FXParticleSystem { extern const char BUTTERFLY_DRAW_MODULE_TEMPLATE_PARSE_TABLE[16]; }
extern "C" extern const ModuleFieldParse __identifier("?BUTTERFLY_DRAW_MODULE_TEMPLATE_PARSE_TABLE@FXParticleSystem@@3QBDB")[] =
{
    { 0, 0, 0, 0 }
};

namespace FXParticleSystem { extern const char LIGHTNING_DRAW_MODULE_TEMPLATE_PARSE_TABLE[96]; }
extern "C" extern const ModuleFieldParse __identifier("?LIGHTNING_DRAW_MODULE_TEMPLATE_PARSE_TABLE@FXParticleSystem@@3QBDB")[] =
{
    { "OffsetX", __identifier("?parseGameClientRandomVariable@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0xC },
    { "OffsetY", __identifier("?parseGameClientRandomVariable@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x18 },
    { "OffsetZ", __identifier("?parseGameClientRandomVariable@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x24 },
    { "MultiChance", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x30 },
    { "TileTexture", __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x34 },
    { 0, 0, 0, 0 }
};

namespace FXParticleSystem { extern const char QUAD_DRAW_MODULE_TEMPLATE_PARSE_TABLE[16]; }
extern "C" extern const ModuleFieldParse __identifier("?QUAD_DRAW_MODULE_TEMPLATE_PARSE_TABLE@FXParticleSystem@@3QBDB")[] =
{
    { 0, 0, 0, 0 }
};

namespace FXParticleSystem { extern const char RENDER_OBJECT_DRAW_MODULE_TEMPLATE_PARSE_TABLE[256]; }
extern "C" extern const ModuleFieldParse __identifier("?RENDER_OBJECT_DRAW_MODULE_TEMPLATE_PARSE_TABLE@FXParticleSystem@@3QBDB")[] =
{
    { "MultiRenderObjects", __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x14 },
    { "RenderGroup1", __identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x18 },
    { "NumObjects1", __identifier("?parseInt@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x1C },
    { "Percent1", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x20 },
    { "Shader1", __identifier("?parseIndexList@INI@@SAXPAV1@PAX1PBX@Z"), __identifier("?g_rva01110180Names@@3QBQBDB"), 0x24 },
    { "RenderGroup2", __identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x28 },
    { "NumObjects2", __identifier("?parseInt@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x2C },
    { "Percent2", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x30 },
    { "Shader2", __identifier("?parseIndexList@INI@@SAXPAV1@PAX1PBX@Z"), __identifier("?g_rva01110180Names@@3QBQBDB"), 0x34 },
    { "RenderGroup3", __identifier("?parseAsciiString@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x38 },
    { "NumObjects3", __identifier("?parseInt@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x3C },
    { "Percent3", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x40 },
    { "Shader3", __identifier("?parseIndexList@INI@@SAXPAV1@PAX1PBX@Z"), __identifier("?g_rva01110180Names@@3QBQBDB"), 0x44 },
    { "SinkOnTerrainCollision", __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0xC },
    { "SinkRate", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x10 },
    { 0, 0, 0, 0 }
};

namespace FXParticleSystem { extern const char STREAK_DRAW_MODULE_TEMPLATE_PARSE_TABLE[16]; }
extern "C" extern const ModuleFieldParse __identifier("?STREAK_DRAW_MODULE_TEMPLATE_PARSE_TABLE@FXParticleSystem@@3QBDB")[] =
{
    { 0, 0, 0, 0 }
};

namespace FXParticleSystem { extern const char BOX_EMISSION_VOLUME_MODULE_TEMPLATE_PARSE_TABLE[48]; }
extern "C" extern const ModuleFieldParse __identifier("?BOX_EMISSION_VOLUME_MODULE_TEMPLATE_PARSE_TABLE@FXParticleSystem@@3QBDB")[] =
{
    { "IsHollow", __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0xC },
    { "HalfSize", __identifier("?parseCoord3D@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x10 },
    { 0, 0, 0, 0 }
};

namespace FXParticleSystem { extern const char CYLINDRICAL_EMISSION_VELOCITY_MODULE_TEMPLATE_PARSE_TABLE[48]; }
extern "C" extern const ModuleFieldParse __identifier("?CYLINDRICAL_EMISSION_VELOCITY_MODULE_TEMPLATE_PARSE_TABLE@FXParticleSystem@@3QBDB")[] =
{
    { "Radial", __identifier("?parseGameClientRandomVariable@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0xC },
    { "Normal", __identifier("?parseGameClientRandomVariable@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x18 },
    { 0, 0, 0, 0 }
};

namespace FXParticleSystem { extern const char CYLINDER_EMISSION_VOLUME_MODULE_TEMPLATE_PARSE_TABLE[80]; }
extern "C" extern const ModuleFieldParse __identifier("?CYLINDER_EMISSION_VOLUME_MODULE_TEMPLATE_PARSE_TABLE@FXParticleSystem@@3QBDB")[] =
{
    { "IsHollow", __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0xC },
    { "Radius", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x10 },
    { "Length", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x14 },
    { "Offset", __identifier("?parseCoord3D@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x18 },
    { 0, 0, 0, 0 }
};

namespace FXParticleSystem { extern const char LINE_EMISSION_VOLUME_MODULE_TEMPLATE_PARSE_TABLE[64]; }
extern "C" extern const ModuleFieldParse __identifier("?LINE_EMISSION_VOLUME_MODULE_TEMPLATE_PARSE_TABLE@FXParticleSystem@@3QBDB")[] =
{
    { "IsHollow", __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0xC },
    { "StartPoint", __identifier("?parseCoord3D@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x10 },
    { "EndPoint", __identifier("?parseCoord3D@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x1C },
    { 0, 0, 0, 0 }
};

namespace FXParticleSystem { extern const char ORTHO_EMISSION_VELOCITY_MODULE_TEMPLATE_PARSE_TABLE[64]; }
extern "C" extern const ModuleFieldParse __identifier("?ORTHO_EMISSION_VELOCITY_MODULE_TEMPLATE_PARSE_TABLE@FXParticleSystem@@3QBDB")[] =
{
    { "X", __identifier("?parseGameClientRandomVariable@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0xC },
    { "Y", __identifier("?parseGameClientRandomVariable@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x18 },
    { "Z", __identifier("?parseGameClientRandomVariable@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x24 },
    { 0, 0, 0, 0 }
};

namespace FXParticleSystem { extern const char OUTWARD_EMISSION_VELOCITY_MODULE_TEMPLATE_PARSE_TABLE[48]; }
extern "C" extern const ModuleFieldParse __identifier("?OUTWARD_EMISSION_VELOCITY_MODULE_TEMPLATE_PARSE_TABLE@FXParticleSystem@@3QBDB")[] =
{
    { "Speed", __identifier("?parseGameClientRandomVariable@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0xC },
    { "OtherSpeed", __identifier("?parseGameClientRandomVariable@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x18 },
    { 0, 0, 0, 0 }
};

namespace FXParticleSystem { extern const char POINT_EMISSION_VOLUME_MODULE_TEMPLATE_PARSE_TABLE[32]; }
extern "C" extern const ModuleFieldParse __identifier("?POINT_EMISSION_VOLUME_MODULE_TEMPLATE_PARSE_TABLE@FXParticleSystem@@3QBDB")[] =
{
    { "IsHollow", __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0xC },
    { 0, 0, 0, 0 }
};

namespace FXParticleSystem { extern const char SPHERICAL_EMISSION_VELOCITY_MODULE_TEMPLATE_PARSE_TABLE[32]; }
extern "C" extern const ModuleFieldParse __identifier("?SPHERICAL_EMISSION_VELOCITY_MODULE_TEMPLATE_PARSE_TABLE@FXParticleSystem@@3QBDB")[] =
{
    { "Speed", __identifier("?parseGameClientRandomVariable@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0xC },
    { 0, 0, 0, 0 }
};

namespace FXParticleSystem { extern const char SPHERE_EMISSION_VOLUME_MODULE_TEMPLATE_PARSE_TABLE[48]; }
extern "C" extern const ModuleFieldParse __identifier("?SPHERE_EMISSION_VOLUME_MODULE_TEMPLATE_PARSE_TABLE@FXParticleSystem@@3QBDB")[] =
{
    { "IsHollow", __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0xC },
    { "Radius", __identifier("?parseReal@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x10 },
    { 0, 0, 0, 0 }
};

namespace FXParticleSystem { extern const char LIGHTNING_EMISSION_MODULE_TEMPLATE_PARSE_TABLE[192]; }
extern "C" extern const ModuleFieldParse __identifier("?LIGHTNING_EMISSION_MODULE_TEMPLATE_PARSE_TABLE@FXParticleSystem@@3QBDB")[] =
{
    { "StartPoint", __identifier("?parseCoord3D@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x10 },
    { "EndPoint", __identifier("?parseCoord3D@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x1C },
    { "Amplitude1", __identifier("?parseGameClientRandomVariable@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x28 },
    { "Frequency1", __identifier("?parseGameClientRandomVariable@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x34 },
    { "Phase1", __identifier("?parseGameClientRandomVariable@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x40 },
    { "Amplitude2", __identifier("?parseGameClientRandomVariable@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x4C },
    { "Frequency2", __identifier("?parseGameClientRandomVariable@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x58 },
    { "Phase2", __identifier("?parseGameClientRandomVariable@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x64 },
    { "Amplitude3", __identifier("?parseGameClientRandomVariable@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x70 },
    { "Frequency3", __identifier("?parseGameClientRandomVariable@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x7C },
    { "Phase3", __identifier("?parseGameClientRandomVariable@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x88 },
    { 0, 0, 0, 0 }
};

namespace FXParticleSystem { extern const char LIFE_EVENT_MODULE_TEMPLATE_PARSE_TABLE[80]; }
extern "C" extern const ModuleFieldParse __identifier("?LIFE_EVENT_MODULE_TEMPLATE_PARSE_TABLE@FXParticleSystem@@3QBDB")[] =
{
    { "EventTime", __identifier("?parseGameClientRandomVariable@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x14 },
    { "EventFX", __identifier("?parseEventFXListName@LifeEventModuleTemplate@FXParticleSystem@@SAXPAVINI@@PAX1PBX@Z"), 0, 0x10 },
    { "PerParticle", __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x8 },
    { "KillAfterEvent", __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x9 },
    { 0, 0, 0, 0 }
};

namespace FXParticleSystem { extern const char TERRAIN_COLLISION_MODULE_TEMPLATE_PARSE_TABLE[96]; }
extern "C" extern const ModuleFieldParse __identifier("?TERRAIN_COLLISION_MODULE_TEMPLATE_PARSE_TABLE@FXParticleSystem@@3QBDB")[] =
{
    { "HeightOffset", __identifier("?parseGameClientRandomVariable@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x14 },
    { "EventFX", __identifier("?parseEventFXListName@TerrainCollisionModuleTemplate@FXParticleSystem@@SAXPAVINI@@PAX1PBX@Z"), 0, 0x10 },
    { "OrientFXToTerrain", __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x20 },
    { "PerParticle", __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x8 },
    { "KillAfterEvent", __identifier("?parseBool@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x9 },
    { 0, 0, 0, 0 }
};

namespace FXParticleSystem { extern const char RENDER_OBJECT_UPDATE_MODULE_TEMPLATE_PARSE_TABLE[224]; }
extern "C" extern const ModuleFieldParse __identifier("?RENDER_OBJECT_UPDATE_MODULE_TEMPLATE_PARSE_TABLE@FXParticleSystem@@3QBDB")[] =
{
    { "StartSizeX", __identifier("?parseGameClientRandomVariable@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0xC },
    { "StartSizeY", __identifier("?parseGameClientRandomVariable@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x18 },
    { "StartSizeZ", __identifier("?parseGameClientRandomVariable@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x24 },
    { "SizeRateX", __identifier("?parseGameClientRandomVariable@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x30 },
    { "SizeRateY", __identifier("?parseGameClientRandomVariable@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x3C },
    { "SizeRateZ", __identifier("?parseGameClientRandomVariable@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x48 },
    { "SizeDampingX", __identifier("?parseGameClientRandomVariable@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x54 },
    { "SizeDampingY", __identifier("?parseGameClientRandomVariable@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x60 },
    { "SizeDampingZ", __identifier("?parseGameClientRandomVariable@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x6C },
    { "AngleZ", __identifier("?parseGameClientRandomVariable@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x78 },
    { "AngularRateZ", __identifier("?parseGameClientRandomVariable@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x84 },
    { "AngularDamping", __identifier("?parseGameClientRandomVariable@INI@@SAXPAV1@PAX1PBX@Z"), 0, 0x90 },
    { "Rotation", __identifier("?parseIndexList@INI@@SAXPAV1@PAX1PBX@Z"), __identifier("?RotationTypeNames@FXParticleSystem@@3QBQBDB"), 0x9C },
    { 0, 0, 0, 0 }
};

// cl: /DNDEBUG /MD /EHs-
// Open-BFME5: lift RenderObjectUpdateModuleTemplate copy-ctor __emit thunk to
// clean C++. Retail shape: the primary base subobject spans +0..+7 and itself
// has two polymorphic bases (vtables at +0 and +4); a second direct base sits
// at +8 and is copy constructed through the null-preserving src+8 adjustment
// idiom. The nested +4 vtable store sinks to the end of the ctor, after the
// direct subobject vtable stores. /EHs- because retail has no unwind frame.

class ROUMT_VtblBaseA
{
public:
    virtual ~ROUMT_VtblBaseA();
};

class ROUMT_VtblBaseB
{
public:
    virtual ~ROUMT_VtblBaseB();
};

namespace FXParticleSystem
{

template <int Category> class CategoryModuleTemplate : public ROUMT_VtblBaseA, public ROUMT_VtblBaseB
{
public:
    CategoryModuleTemplate(const CategoryModuleTemplate &);
    virtual ~CategoryModuleTemplate();
};

class RenderObjectUpdateModuleInfo
{
public:
    RenderObjectUpdateModuleInfo(const RenderObjectUpdateModuleInfo &);
    virtual ~RenderObjectUpdateModuleInfo();
};

class RenderObjectUpdateModuleTemplate : public CategoryModuleTemplate<2>, public RenderObjectUpdateModuleInfo
{
public:
    RenderObjectUpdateModuleTemplate(const RenderObjectUpdateModuleTemplate &);
    virtual ~RenderObjectUpdateModuleTemplate();
};

// ??0RenderObjectUpdateModuleTemplate@FXParticleSystem@@QAE@ABV01@@Z
RenderObjectUpdateModuleTemplate::RenderObjectUpdateModuleTemplate(const RenderObjectUpdateModuleTemplate &that)
    : CategoryModuleTemplate<2>(that), RenderObjectUpdateModuleInfo(that)
{
}

}

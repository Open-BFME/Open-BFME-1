// Retail 0x00527050: MpGameSetup::GadgetInit.
// The callback is the single-inheritance 16-byte functor wrapper family.

#include "../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"
#include "../../../Include/Common/bfme_table_slot.h"

extern "C" void __identifier("??_GGen_dtor_00525a70@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?invoke@Rva00525A60FunctorInvoke@@QAEXXZ")() throw(...);



class __single_inheritance FunctorTargetSingle
{
};
typedef void (FunctorTargetSingle::*FunctorMethodSingle)(void);

struct FunctorBindingSingle
{
    FunctorBindingSingle(FunctorMethodSingle method,
        FunctorTargetSingle *target)
        : m_target(target), m_method(method) {}

    FunctorTargetSingle *m_target;
    FunctorMethodSingle m_method;
};

class FunctorSingleWrapperHead
{
public:
    FunctorSingleWrapperHead() : m_refCount(0) {}
    BFME_TABLE_BASE
    virtual void functor0() = 0;
    virtual void functor1() = 0;

    unsigned int m_refCount;
};

class Rva00525A30FunctorSingleWrapper : public FunctorSingleWrapperHead
{
public:
    BFME_TABLE_SLOT( functor0, FunctorSingleWrapperHead, "??_GGen_dtor_00525a70@@UAEPAXI@Z" )
    BFME_TABLE_SLOT( functor1, FunctorSingleWrapperHead, "?invoke@Rva00525A60FunctorInvoke@@QAEXXZ" )
    Rva00525A30FunctorSingleWrapper(const FunctorBindingSingle &binding)
        : m_binding(binding) {}

    FunctorBindingSingle m_binding;
};

class Rva0050F840FunctorHolder
{
public:
    Rva0050F840FunctorHolder(FunctorBindingSingle binding)
    {
        m_ptr = new Rva00525A30FunctorSingleWrapper(binding);
        if (m_ptr != 0)
            m_ptr->m_refCount++;
    }

    Rva0050F840FunctorHolder(
        const Rva0050F840FunctorHolder &other)
        : m_ptr(other.m_ptr) {}

    ~Rva0050F840FunctorHolder() {}

private:
    Rva00525A30FunctorSingleWrapper *m_ptr;
};

void EnableSlotListUpdates(bool enabled);
void _bfme_setAptScreenRef(const AsciiString &name,
    Rva0050F840FunctorHolder callback);
extern "C" void __identifier("?_bfme_onInitGadget@MpGameSetup@@QAEXPBDPAXPAVGameWindow@@@Z")() throw(...);

class AptMapPreview
{
public:
    // Retail ILT 0x00021CFB reaches the body in AptMapPreviewInitGadgets.cpp.
    void initGadgets();
};

class MpGameSetup : public FunctorTargetSingle
{
public:
    void GadgetInit();

private:
    unsigned char m_unmodelled[0x28];
    AptMapPreview m_mapPreview;
};

// ?GadgetInit@MpGameSetup@@QAEXXZ
void MpGameSetup::GadgetInit()
{
    union
    {
        void (*raw)(void);
        FunctorMethodSingle member;
    } callback;
    callback.raw = __identifier("?_bfme_onInitGadget@MpGameSetup@@QAEXPBDPAXPAVGameWindow@@@Z");
    MpGameSetup *self = this;
    EnableSlotListUpdates(false);
    {
        AsciiString name("MpGameSetup::GadgetInit");
        _bfme_setAptScreenRef(name,
            Rva0050F840FunctorHolder(
                FunctorBindingSingle(callback.member, self)));
    }
    self->m_mapPreview.initGadgets();
}

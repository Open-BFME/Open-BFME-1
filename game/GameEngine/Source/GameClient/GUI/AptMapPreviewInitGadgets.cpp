// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib

#include "ascii_string.h"
#include "../../../Include/Common/bfme_table_slot.h"

extern "C" void __identifier("??_GGen_dtor_00520b30@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?invoke@Rva00520AE0FunctorInvoke@@QAEXXZ")() throw(...);
extern "C" void __identifier("??_GGen_dtor_00520b70@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?invoke@Rva00520B20FunctorInvoke@@QAEXXZ")() throw(...);


// Canonical ascii_string.cpp destructor body, visible for retail inlining.

class __single_inheritance FunctorTargetSingle
{
};
typedef void (FunctorTargetSingle::*FunctorMethodSingle)( void );

struct FunctorBindingSingle
{
    FunctorBindingSingle( FunctorMethodSingle method,
        FunctorTargetSingle *target )
        : m_target( target ), m_method( method ) {}

    FunctorTargetSingle *m_target;
    FunctorMethodSingle m_method;
};

class FunctorSingleWrapperHead
{
public:
    FunctorSingleWrapperHead() : m_refCount( 0 ) {}
    BFME_TABLE_BASE
    virtual void functor0() = 0;
    virtual void functor1() = 0;

    unsigned int m_refCount;
};

class Rva00520AB0FunctorSingleWrapper : public FunctorSingleWrapperHead
{
public:
    BFME_TABLE_SLOT( functor0, FunctorSingleWrapperHead, "??_GGen_dtor_00520b30@@UAEPAXI@Z" )
    BFME_TABLE_SLOT( functor1, FunctorSingleWrapperHead, "?invoke@Rva00520AE0FunctorInvoke@@QAEXXZ" )
    Rva00520AB0FunctorSingleWrapper( const FunctorBindingSingle &binding )
        : m_binding( binding ) {}

    FunctorBindingSingle m_binding;
};

class Rva0050F840FunctorHolder
{
public:
    Rva0050F840FunctorHolder( FunctorBindingSingle binding )
    {
        m_ptr = new Rva00520AB0FunctorSingleWrapper( binding );
        if( m_ptr != 0 )
            m_ptr->m_refCount++;
    }

    Rva0050F840FunctorHolder( const Rva0050F840FunctorHolder &other )
        : m_ptr( other.m_ptr ) {}

    ~Rva0050F840FunctorHolder() {}

private:
    Rva00520AB0FunctorSingleWrapper *m_ptr;
};

class AptMapPreviewFunctorWrapper : public FunctorSingleWrapperHead
{
public:
    BFME_TABLE_SLOT( functor0, FunctorSingleWrapperHead, "??_GGen_dtor_00520b70@@UAEPAXI@Z" )
    BFME_TABLE_SLOT( functor1, FunctorSingleWrapperHead, "?invoke@Rva00520B20FunctorInvoke@@QAEXXZ" )
    AptMapPreviewFunctorWrapper( const FunctorBindingSingle &binding )
        : m_binding( binding ) {}

    FunctorBindingSingle m_binding;
};

class AptMapPreviewFunctorHolder
{
public:
    AptMapPreviewFunctorHolder( FunctorBindingSingle binding )
    {
        m_ptr = new AptMapPreviewFunctorWrapper( binding );
        if( m_ptr != 0 )
            m_ptr->m_refCount++;
    }

    AptMapPreviewFunctorHolder( const AptMapPreviewFunctorHolder &other )
        : m_ptr( other.m_ptr ) {}

    ~AptMapPreviewFunctorHolder() {}

private:
    AptMapPreviewFunctorWrapper *m_ptr;
};

class WindowManager
{
public:
    void registerAptCallback( const AsciiString &name,
        AptMapPreviewFunctorHolder callback );
};


extern WindowManager *g_rva012F19E8WindowManager;
extern "C" void __identifier("?mapGadgetInit@AptMapPreview@@QAEXPBDPAXPAVGameWindow@@@Z")() throw(...);
extern "C" void __identifier("?picture@AptMapPreview@@QAEXPBUCoord2D@@0PAX1@Z")() throw(...);

void _bfme_setAptScreenRef( const AsciiString &name,
    Rva0050F840FunctorHolder callback );

class AptMapPreview : public FunctorTargetSingle
{
public:
    void initGadgets();
};

// ?initGadgets@AptMapPreview@@QAEXXZ
void AptMapPreview::initGadgets()
{
    union
    {
        void (*raw)( void );
        FunctorMethodSingle member;
    } callback;
    callback.raw = __identifier("?mapGadgetInit@AptMapPreview@@QAEXPBDPAXPAVGameWindow@@@Z");
    AptMapPreview *self = this;
    {
        AsciiString name( "AptMapPreview::MapGadgetInit" );
        _bfme_setAptScreenRef( name,
            Rva0050F840FunctorHolder(
                FunctorBindingSingle( callback.member, self ) ) );
    }

    callback.raw = __identifier("?picture@AptMapPreview@@QAEXPBUCoord2D@@0PAX1@Z");
    {
        AsciiString name( "AptMapPreview::Picture" );
        g_rva012F19E8WindowManager->registerAptCallback( name,
            AptMapPreviewFunctorHolder(
                FunctorBindingSingle( callback.member, self ) ) );
    }
}

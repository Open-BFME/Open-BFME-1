// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
//
// RVA 00566EC0 constructs the distinct 28-byte object embedded at +390 in
// the main Skirmish screen; the legacy full-screen class name was incorrect.
// identity_evidence/00566ec0-profile-family.md records the independent proof.
// The small object
// whose primary vftable is 0x0110A314.  Its four bindings use the proven
// single-inheritance wrapper family at 0x0110A318 and the same WindowManager
// registration surface as the landed neighbours.

#include "../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

extern "C" void __identifier("?method@Rva00566B10@@QAEXPAX@Z")() throw(...);

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "??_GGen_dtor_00566aa0@@UAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva00566A90FunctorInvoke@@QAEXXZ" )() throw( ... );

class __declspec(novtable) SkirmishPreferences
{
public:
	SkirmishPreferences( void );

	virtual ~SkirmishPreferences();
	char m_unknown04[0x14];

};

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
	virtual void functorSingleWrapperAnchor() = 0;

	unsigned int m_refCount;
public:
	BFME_TABLE_BASE
	virtual void functorSingleWrapperHeadSlot01() = 0;
};

class Rva00566A60FunctorSingleWrapper : public FunctorSingleWrapperHead
{
public:
	Rva00566A60FunctorSingleWrapper(
		const FunctorBindingSingle &binding )
		: m_binding( binding ) {}

	FunctorBindingSingle m_binding;
public:
	BFME_TABLE_SLOT( functorSingleWrapperAnchor, FunctorSingleWrapperHead, "??_GGen_dtor_00566aa0@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( functorSingleWrapperHeadSlot01, FunctorSingleWrapperHead, "?invoke@Rva00566A90FunctorInvoke@@QAEXXZ" )
};

class Rva0050F8B0FunctorHolder
{
public:
	__forceinline Rva0050F8B0FunctorHolder(
		FunctorBindingSingle binding )
	{
		m_ptr = new Rva00566A60FunctorSingleWrapper( binding );
		if( m_ptr != 0 )
			m_ptr->m_refCount++;
	}

	__forceinline Rva0050F8B0FunctorHolder(
		const Rva0050F8B0FunctorHolder &other )
		: m_ptr( other.m_ptr )
	{
		if( m_ptr )
			++m_ptr->m_refCount;
	}

	~Rva0050F8B0FunctorHolder();

	FunctorSingleWrapperHead *m_ptr;
};

// The retail global at 0x012F19E8, named by its one linked-build definition
// (WindowManager *g_rva012F19E8WindowManager).  The class below is this TU's
// view of the pointee; keeping the tag name WindowManager keeps the pointee
// mangling PAVWindowManager@@A and needs no cast at the use.
class WindowManager
{
public:
	void bfmeBindRva004650F0( const AsciiString &name,
		Rva0050F8B0FunctorHolder callback );
};

extern WindowManager *g_rva012F19E8WindowManager;

class Rva00566EC0Profile
{
public:
	Rva00566EC0Profile( void );
	virtual ~Rva00566EC0Profile();

private:
	SkirmishPreferences m_prefs;
};

Rva00566EC0Profile *Rva012F4B3CProfile = 0;

static FunctorMethodSingle rawFunctorMethod( unsigned int address )
{
	union
	{
		unsigned int raw;
		FunctorMethodSingle member;
	} method;
	method.raw = address;
	return method.member;
}

// ??0Rva00566EC0Profile@@QAE@XZ
Rva00566EC0Profile::Rva00566EC0Profile( void )
	: m_prefs()
{
	if( Rva012F4B3CProfile != 0 )
		return;

	Rva012F4B3CProfile = this;

	{
		// "Skirmish/tooltipPlayerLevelIconGondor" (also used by the destructor).
		AsciiString name( "Skirmish/tooltipPlayerLevelIconGondor" );
		FunctorBindingSingle binding(
			rawFunctorMethod( (unsigned int)__identifier("?method@Rva00566B10@@QAEXPAX@Z") ),
			(FunctorTargetSingle *)this );
		g_rva012F19E8WindowManager->bfmeBindRva004650F0( name,
			Rva0050F8B0FunctorHolder( binding ) );
	}
	{
		// "Skirmish/tooltipPlayerLevelIconRohan".
		AsciiString name( "Skirmish/tooltipPlayerLevelIconRohan" );
		FunctorBindingSingle binding(
			rawFunctorMethod( (unsigned int)__identifier("?method@Rva00566B10@@QAEXPAX@Z") ),
			(FunctorTargetSingle *)this );
		g_rva012F19E8WindowManager->bfmeBindRva004650F0( name,
			Rva0050F8B0FunctorHolder( binding ) );
	}
	{
		// "Skirmish/tooltipPlayerLevelIconIsengard".
		AsciiString name( "Skirmish/tooltipPlayerLevelIconIsengard" );
		FunctorBindingSingle binding(
			rawFunctorMethod( (unsigned int)__identifier("?method@Rva00566B10@@QAEXPAX@Z") ),
			(FunctorTargetSingle *)this );
		g_rva012F19E8WindowManager->bfmeBindRva004650F0( name,
			Rva0050F8B0FunctorHolder( binding ) );
	}
	{
		// "Skirmish/tooltipPlayerLevelIconMordor".
		AsciiString name( "Skirmish/tooltipPlayerLevelIconMordor" );
		FunctorBindingSingle binding(
			rawFunctorMethod( (unsigned int)__identifier("?method@Rva00566B10@@QAEXPAX@Z") ),
			(FunctorTargetSingle *)this );
		g_rva012F19E8WindowManager->bfmeBindRva004650F0( name,
			Rva0050F8B0FunctorHolder( binding ) );
	}
}

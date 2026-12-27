// cl: /DNDEBUG /MD /GX /O2 /Ob2

#include "../../../../Include/Common/bfme_table_slot.h"

extern "C" void __identifier("??_GGen_dtor_005eceb0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GGen_dtor_005ecdf0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?slot01@Rva005FC450LifeEventFamily@@UAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005FC540@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?Rva005E3140Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva005E3150Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E3160@@WCA@AEXXZ")() throw(...);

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
	BfmeHolderCU( BfmeListCU **list, void *user );
	BFME_TABLE_BASE
	virtual void module0() = 0;

private:
	unsigned int m_storage[ 4 ];
};

class FXList;

// The vftable of FXParticleSystem::CategoryModuleInfo<7>
// (??_7?$CategoryModuleInfo@$07@FXParticleSystem@@6B@), defined by the
// template's TU in fx_particle_system.h's class. The declaration carries no
// C++ name: __identifier spells the retail symbol exactly, so the store in
// LifeEventFlagsSlice below references the defining name.
extern "C" int __identifier("??_7?$CategoryModuleInfo@$07@FXParticleSystem@@6B@")[];

class GameClientRandomVariable
{
public:
	float getValue() const;
	unsigned int m_storage[ 3 ];
};

class FXListStore
{
public:
	const FXList *findFXList( const char *name ) const;
};

// The store global itself: ?TheFXListStore@@3PAVFXListStore@@A @ 0x012F144C
// (FXList.cpp defines it). Not in a namespace, so it is declared here.
extern FXListStore *TheFXListStore;

namespace FXParticleSystem
{

class ParticleSystem;

template <class T>
class TrackingPtr
{
};

class LifeEventModuleTemplate;

class LifeEventCategorySlice
{
public:
	BFME_TABLE_BASE
	virtual void category0() = 0;
	__declspec( nothrow ) ~LifeEventCategorySlice() {}
};

class LifeEventFlagsSlice
{
public:
	LifeEventFlagsSlice()
	{
		*(volatile unsigned int *)this =
			(unsigned int)__identifier("??_7?$CategoryModuleInfo@$07@FXParticleSystem@@6B@");
		bool one = true;
		*(volatile unsigned char *)( (unsigned char *)this + 4 ) = one;
		*(volatile unsigned char *)( (unsigned char *)this + 5 ) = one;
	}
	BFME_TABLE_BASE
	virtual void flags0() = 0;
	__declspec( nothrow ) ~LifeEventFlagsSlice() {}

private:
	bool m_flag0;
	bool m_flag1;
};

class Snapshot
{
public:
	virtual ~Snapshot();
};

class LifeEventModuleInfo : public Snapshot
{
public:
	LifeEventModuleInfo();
	virtual ~LifeEventModuleInfo();
	BFME_TABLE_BASE
	virtual void info1() = 0;
	virtual void info2() = 0;
	virtual void info3() = 0;

protected:
	unsigned int m_eventName;
	GameClientRandomVariable m_eventTime;
	const FXList *m_cached;
};

struct LifeEventModuleTemplateImage
{
	unsigned char m_prefix[ 0x10 ];
	const char *m_eventName;
	GameClientRandomVariable m_eventTime;
	const FXList *m_cached;
};

class ParticleLifeEventModule
	: public BfmeHolderCU,
	  public LifeEventCategorySlice,
	  public LifeEventFlagsSlice
{
public:
	BFME_TABLE_SLOT( module0, BfmeHolderCU, "??_GGen_dtor_005eceb0@@UAEPAXI@Z" )
	virtual void module1() = 0;
	virtual void module2() = 0;
	virtual void module3() = 0;
	__forceinline ParticleLifeEventModule(
		TrackingPtr<ParticleSystem> &system, const void *source )
		: BfmeHolderCU( reinterpret_cast<BfmeListCU **>( &system ),
			const_cast<void *>( source ) )
	{
	}
};

class Rva005FC920LifeEventModule
	: public ParticleLifeEventModule,
	  public LifeEventModuleInfo
{
public:
	BFME_TABLE_SLOT( module0, BfmeHolderCU, "??_GGen_dtor_005ecdf0@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( module1, BfmeHolderCU, "?slot01@Rva005FC450LifeEventFamily@@UAEXXZ" )
	virtual void module2() = 0;
	BFME_TABLE_SLOT( module3, BfmeHolderCU, "?bfmeSeed@Gen_005FC540@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( info1, LifeEventModuleInfo, "?Rva005E3140Noop@@YAXXZ" )
	BFME_TABLE_SLOT( info2, LifeEventModuleInfo, "?name@Rva005E3150Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( info3, LifeEventModuleInfo, "?handle@Rva005E3160@@WCA@AEXXZ" )
	Rva005FC920LifeEventModule( TrackingPtr<ParticleSystem> &system,
		const LifeEventModuleTemplate *source );

private:
	int m_eventFrame;
	bool m_pending;
};

// ??0LifeEventModule@FXParticleSystem@@QAE@AAV?$TrackingPtr@VParticleSystem@FXParticleSystem@@@1@PBVLifeEventModuleTemplate@1@@Z
Rva005FC920LifeEventModule::Rva005FC920LifeEventModule(
	TrackingPtr<ParticleSystem> &system,
	const LifeEventModuleTemplate *source )
	: ParticleLifeEventModule( system, source ),
	  LifeEventModuleInfo()
{
	const LifeEventModuleTemplateImage *sourceImage =
		reinterpret_cast<const LifeEventModuleTemplateImage *>( source );
	LifeEventModuleTemplateImage *mutableSourceImage =
		const_cast<LifeEventModuleTemplateImage *>( sourceImage );

	m_eventTime = sourceImage->m_eventTime;

	if ( !sourceImage->m_cached )
	{
		const char *text = sourceImage->m_eventName;
		mutableSourceImage->m_cached =
			TheFXListStore->findFXList(
				text ? text + 8 : "" );
	}
	m_cached = sourceImage->m_cached;

	reinterpret_cast<unsigned char *>( this )[ 0x1c ] =
		sourceImage->m_prefix[ 8 ];
	reinterpret_cast<unsigned char *>( this )[ 0x1d ] =
		sourceImage->m_prefix[ 9 ];

	m_eventFrame = static_cast<int>( m_eventTime.getValue() );
	m_pending = true;
}

}

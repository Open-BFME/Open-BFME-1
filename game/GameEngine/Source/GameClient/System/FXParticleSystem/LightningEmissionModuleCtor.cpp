// cl: /DNDEBUG /MD /GX- /O2 /Ob2

// Constructor-only slices preserve the retail multiple-inheritance layout
// without exposing it through the shared particle-system header.

#include "../../../../Include/Common/bfme_table_slot.h"

extern "C" void __identifier("??_EEmissionVolumeInfo@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?LoadPostProcess@EmissionVolumeInfo@FXParticleSystem@@UAEXXZ")() throw(...);
extern "C" void __identifier("?GetSnapshotName@EmissionVolumeInfo@FXParticleSystem@@UAEPBDXZ")() throw(...);
extern "C" void __identifier("?DoXfer@EmissionVolumeInfo@FXParticleSystem@@UAEXAAVXfer@@@Z")() throw(...);
extern "C" void __identifier("??_G?$DefaultParticleModule@$04@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?get@Rva005E3350Bool@@QBE_NXZ")() throw(...);
extern "C" void __identifier("??_GGen_dtor_005ee040@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E3260Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005FB150@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?bfmePlotBounds1283@BfmeA1283@@QAEXUBfmeVec1283@@@Z")() throw(...);
extern "C" void __identifier("?get@Rva005E3270Bool@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?rva005FB530@LightningEmissionModule@FXParticleSystem@@UAE?AVCoord3D@@MMHH@Z")() throw(...);
extern "C" void __identifier("?getVelocity@LightningEmissionModule@FXParticleSystem@@UAE?AVCoord3D@@PBV3@MM@Z")() throw(...);
extern "C" void __identifier("?handle@Rva005EE030@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E3280@@WBM@AEXXZ")() throw(...);

// The 0x005DD290 constructor under its matched name. T1A1_005DD290 only forwards
// to it and keeps the name the primary vftable is recorded under.
class BfmeListCU;
class BfmeHolderCU
{
public:
	BfmeHolderCU( BfmeListCU **list, void *b );
	BFME_TABLE_BASE
	virtual void module0() = 0;

private:
	unsigned int m_storage[ 4 ];
};

class T1A1_005DD290 : public BfmeHolderCU
{
public:
	T1A1_005DD290( BfmeListCU **list, void *b ) : BfmeHolderCU( list, b ) {}
};

namespace FXParticleSystem
{

class ParticleSystem;

template <class T>
class TrackingPtr
{
};

class ParticleModuleCategorySlice
{
public:
	BFME_TABLE_BASE
	virtual void category0() = 0;
};

class ParticleModuleSnapshotSlice
{
public:
	BFME_TABLE_BASE
	virtual void snapshot0() = 0;
};

template <int Category>
class DefaultParticleModule
	: public T1A1_005DD290,
	  public ParticleModuleCategorySlice,
	  public ParticleModuleSnapshotSlice
{
public:
	BFME_TABLE_SLOT( module0, T1A1_005DD290, "??_G?$DefaultParticleModule@$04@FXParticleSystem@@UAEPAXI@Z" )
	virtual void module1() = 0;
	virtual void module2() = 0;
	virtual void module3() = 0;
	virtual void module4() = 0;
	BFME_TABLE_SLOT( module5, T1A1_005DD290, "?get@Rva005E3350Bool@@QBE_NXZ" )
	virtual void module6() = 0;
	virtual void category0() = 0;
	virtual void snapshot0() = 0;
	DefaultParticleModule( void *system, void *module_template )
		: T1A1_005DD290( (BfmeListCU **)system, module_template )
	{
	}
};

class EmissionVolumeInfo
{
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( volume0, EmissionVolumeInfo, "??_EEmissionVolumeInfo@FXParticleSystem@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( volume1, EmissionVolumeInfo, "?LoadPostProcess@EmissionVolumeInfo@FXParticleSystem@@UAEXXZ" )
	BFME_TABLE_SLOT( volume2, EmissionVolumeInfo, "?GetSnapshotName@EmissionVolumeInfo@FXParticleSystem@@UAEPBDXZ" )
	BFME_TABLE_SLOT( volume3, EmissionVolumeInfo, "?DoXfer@EmissionVolumeInfo@FXParticleSystem@@UAEXAAVXfer@@@Z" )

private:
	unsigned int m_storage;
};

class LightningEmissionInfo : public EmissionVolumeInfo
{
public:
	LightningEmissionInfo( const LightningEmissionInfo &that );
	virtual ~LightningEmissionInfo();
};

struct LightningEmissionRecord
{
	unsigned int m_words[ 3 ];
};

class ModuleTemplateSlice
{
public:
	virtual void unusedVirtual();
};

class CategoryModuleTemplateInfoSlice
{
public:
	virtual void unusedVirtual();
};

class CategoryModuleTemplateSlice
	: public ModuleTemplateSlice, public CategoryModuleTemplateInfoSlice
{
};

class LightningEmissionModuleTemplate
	: public CategoryModuleTemplateSlice,
 	  public LightningEmissionInfo
{
public:
	LightningEmissionRecord m_records[ 11 ];
};

class LightningEmissionModule
	: public DefaultParticleModule<5>,
 	  public LightningEmissionInfo
{
public:
	BFME_TABLE_SLOT( module0, T1A1_005DD290, "??_GGen_dtor_005ee040@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( module1, T1A1_005DD290, "?Rva005E3260Noop@@YAXXZ" )
	virtual void module2() = 0;
	BFME_TABLE_SLOT( module3, T1A1_005DD290, "?bfmeSeed@Gen_005FB150@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( module4, T1A1_005DD290, "?bfmePlotBounds1283@BfmeA1283@@QAEXUBfmeVec1283@@@Z" )
	BFME_TABLE_SLOT( module5, T1A1_005DD290, "?get@Rva005E3270Bool@@QBE_NXZ" )
	BFME_TABLE_SLOT( module6, T1A1_005DD290, "?rva005FB530@LightningEmissionModule@FXParticleSystem@@UAE?AVCoord3D@@MMHH@Z" )
	virtual void category0() = 0;
	BFME_TABLE_SLOT( snapshot0, ParticleModuleSnapshotSlice, "?getVelocity@LightningEmissionModule@FXParticleSystem@@UAE?AVCoord3D@@PBV3@MM@Z" )
	BFME_TABLE_SLOT( volume0, EmissionVolumeInfo, "?handle@Rva005EE030@@WBM@AEXXZ" )
	BFME_TABLE_SLOT( volume1, EmissionVolumeInfo, "?LoadPostProcess@EmissionVolumeInfo@FXParticleSystem@@UAEXXZ" )
	BFME_TABLE_SLOT( volume2, EmissionVolumeInfo, "?GetSnapshotName@EmissionVolumeInfo@FXParticleSystem@@UAEPBDXZ" )
	BFME_TABLE_SLOT( volume3, EmissionVolumeInfo, "?handle@Rva005E3280@@WBM@AEXXZ" )
	LightningEmissionModule( TrackingPtr<ParticleSystem> &system,
		const LightningEmissionModuleTemplate *module_template );

private:
	LightningEmissionRecord m_records[ 11 ];
};

LightningEmissionModule::LightningEmissionModule(
	TrackingPtr<ParticleSystem> &system,
	const LightningEmissionModuleTemplate *module_template )
	: DefaultParticleModule<5>( &system,
		const_cast<LightningEmissionModuleTemplate *>( module_template ) ),
 	  LightningEmissionInfo( *module_template )
{
	m_records[ 0 ] = module_template->m_records[ 0 ];
	m_records[ 1 ] = module_template->m_records[ 1 ];
	m_records[ 2 ] = module_template->m_records[ 2 ];
	m_records[ 3 ] = module_template->m_records[ 3 ];
	m_records[ 4 ] = module_template->m_records[ 4 ];
	m_records[ 5 ] = module_template->m_records[ 5 ];
	m_records[ 6 ] = module_template->m_records[ 6 ];
	m_records[ 7 ] = module_template->m_records[ 7 ];
	m_records[ 8 ] = module_template->m_records[ 8 ];
	m_records[ 9 ] = module_template->m_records[ 9 ];
	m_records[ 10 ] = module_template->m_records[ 10 ];
}

}

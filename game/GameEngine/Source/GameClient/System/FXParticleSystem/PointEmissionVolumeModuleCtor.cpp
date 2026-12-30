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
extern "C" void __identifier("??_GPointEmissionVolumeModule@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E3420Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005FA3C0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?Rva005FA450Draw@PointEmissionVolumeModule@FXParticleSystem@@UAEXMMM@Z")() throw(...);
extern "C" void __identifier("?t4Zero005FA4C0@@YGXPAUT4Triple3@@HHHH@Z")() throw(...);
extern "C" void __identifier("?Rva005FA400Velocity@PointEmissionVolumeModule@FXParticleSystem@@QAE?AUCoord3D@2@IMI@Z")() throw(...);
extern "C" void __identifier("?handle@Rva005E3430@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E3440@@WBM@AEXXZ")() throw(...);

class BfmeListCU;

// The matched constructor is ??0BfmeHolderCU; the empty layer keeps the name the
// derived tables are recorded under, as in BoxEmissionVolumeModuleCtor.cpp.
class BfmeHolderCU
{
public:
	BfmeHolderCU( BfmeListCU **list, void *module_template );
	BFME_TABLE_BASE
	virtual void module0() = 0;

private:
	unsigned int m_storage[ 4 ];
};

class T1A1_005DD290 : public BfmeHolderCU
{
public:
	T1A1_005DD290( BfmeListCU **list, void *module_template )
		: BfmeHolderCU( list, module_template )
	{
	}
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
		: T1A1_005DD290( reinterpret_cast<BfmeListCU **>( system ), module_template )
	{
	}
};

class EmissionVolumeInfo
{
public:
	EmissionVolumeInfo( const EmissionVolumeInfo &that )
		: m_flag( that.m_flag )
	{
	}
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( volume0, EmissionVolumeInfo, "??_EEmissionVolumeInfo@FXParticleSystem@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( volume1, EmissionVolumeInfo, "?LoadPostProcess@EmissionVolumeInfo@FXParticleSystem@@UAEXXZ" )
	BFME_TABLE_SLOT( volume2, EmissionVolumeInfo, "?GetSnapshotName@EmissionVolumeInfo@FXParticleSystem@@UAEPBDXZ" )
	BFME_TABLE_SLOT( volume3, EmissionVolumeInfo, "?DoXfer@EmissionVolumeInfo@FXParticleSystem@@UAEXAAVXfer@@@Z" )

private:
	bool m_flag;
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

class PointEmissionVolumeModuleTemplate
	: public CategoryModuleTemplateSlice, public EmissionVolumeInfo
{
};

class PointEmissionVolumeModule
	: public DefaultParticleModule<5>, public EmissionVolumeInfo
{
public:
	BFME_TABLE_SLOT( module0, T1A1_005DD290, "??_GPointEmissionVolumeModule@FXParticleSystem@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( module1, T1A1_005DD290, "?Rva005E3420Noop@@YAXXZ" )
	virtual void module2() = 0;
	BFME_TABLE_SLOT( module3, T1A1_005DD290, "?bfmeSeed@Gen_005FA3C0@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( module4, T1A1_005DD290, "?Rva005FA450Draw@PointEmissionVolumeModule@FXParticleSystem@@UAEXMMM@Z" )
	BFME_TABLE_SLOT( module5, T1A1_005DD290, "?get@Rva005E3350Bool@@QBE_NXZ" )
	BFME_TABLE_SLOT( module6, T1A1_005DD290, "?t4Zero005FA4C0@@YGXPAUT4Triple3@@HHHH@Z" )
	virtual void category0() = 0;
	BFME_TABLE_SLOT( snapshot0, ParticleModuleSnapshotSlice, "?Rva005FA400Velocity@PointEmissionVolumeModule@FXParticleSystem@@QAE?AUCoord3D@2@IMI@Z" )
	BFME_TABLE_SLOT( volume0, EmissionVolumeInfo, "?handle@Rva005E3430@@WBM@AEXXZ" )
	BFME_TABLE_SLOT( volume1, EmissionVolumeInfo, "?LoadPostProcess@EmissionVolumeInfo@FXParticleSystem@@UAEXXZ" )
	BFME_TABLE_SLOT( volume2, EmissionVolumeInfo, "?GetSnapshotName@EmissionVolumeInfo@FXParticleSystem@@UAEPBDXZ" )
	BFME_TABLE_SLOT( volume3, EmissionVolumeInfo, "?handle@Rva005E3440@@WBM@AEXXZ" )
	PointEmissionVolumeModule( TrackingPtr<ParticleSystem> &system,
		const PointEmissionVolumeModuleTemplate *module_template );
};

PointEmissionVolumeModule::PointEmissionVolumeModule(
	TrackingPtr<ParticleSystem> &system,
	const PointEmissionVolumeModuleTemplate *module_template )
	: DefaultParticleModule<5>( &system,
		const_cast<PointEmissionVolumeModuleTemplate *>( module_template ) ),
	  EmissionVolumeInfo( *module_template )
{
}

}

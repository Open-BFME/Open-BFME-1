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
extern "C" void __identifier("??_ESphereEmissionVolumeInfo@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GSphereEmissionVolumeModule@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E3760Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005FA8D0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?bfmeDraw1257@BfmeA1257@@QAEXUBfmeVec1257@@@Z")() throw(...);
extern "C" void __identifier("?getPosition@SphereEmissionVolumeModule@FXParticleSystem@@UAE?AVCoord3D@@MMMM@Z")() throw(...);
extern "C" void __identifier("?getVelocity@SphereEmissionVolumeModule@FXParticleSystem@@UAE?AVCoord3D@@PBV3@MM@Z")() throw(...);
extern "C" void __identifier("?handle@Rva005E3770@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E3780@@WBM@AEXXZ")() throw(...);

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

class SphereEmissionVolumeInfo : public EmissionVolumeInfo
{
public:
	BFME_TABLE_SLOT( volume0, EmissionVolumeInfo, "??_ESphereEmissionVolumeInfo@FXParticleSystem@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( volume1, EmissionVolumeInfo, "?LoadPostProcess@EmissionVolumeInfo@FXParticleSystem@@UAEXXZ" )
	BFME_TABLE_SLOT( volume2, EmissionVolumeInfo, "?GetSnapshotName@EmissionVolumeInfo@FXParticleSystem@@UAEPBDXZ" )
	BFME_TABLE_SLOT( volume3, EmissionVolumeInfo, "?DoXfer@EmissionVolumeInfo@FXParticleSystem@@UAEXAAVXfer@@@Z" )
	SphereEmissionVolumeInfo( const SphereEmissionVolumeInfo &that )
		: EmissionVolumeInfo( that ), m_radius( that.m_radius )
	{
	}

private:
	float m_radius;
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

class SphereEmissionVolumeModuleTemplate
	: public CategoryModuleTemplateSlice, public SphereEmissionVolumeInfo
{
};

class SphereEmissionVolumeModule
	: public DefaultParticleModule<5>, public SphereEmissionVolumeInfo
{
public:
	BFME_TABLE_SLOT( module0, T1A1_005DD290, "??_GSphereEmissionVolumeModule@FXParticleSystem@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( module1, T1A1_005DD290, "?Rva005E3760Noop@@YAXXZ" )
	virtual void module2() = 0;
	BFME_TABLE_SLOT( module3, T1A1_005DD290, "?bfmeSeed@Gen_005FA8D0@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( module4, T1A1_005DD290, "?bfmeDraw1257@BfmeA1257@@QAEXUBfmeVec1257@@@Z" )
	BFME_TABLE_SLOT( module5, T1A1_005DD290, "?get@Rva005E3350Bool@@QBE_NXZ" )
	BFME_TABLE_SLOT( module6, T1A1_005DD290, "?getPosition@SphereEmissionVolumeModule@FXParticleSystem@@UAE?AVCoord3D@@MMMM@Z" )
	virtual void category0() = 0;
	BFME_TABLE_SLOT( snapshot0, ParticleModuleSnapshotSlice, "?getVelocity@SphereEmissionVolumeModule@FXParticleSystem@@UAE?AVCoord3D@@PBV3@MM@Z" )
	BFME_TABLE_SLOT( volume0, EmissionVolumeInfo, "?handle@Rva005E3770@@WBM@AEXXZ" )
	BFME_TABLE_SLOT( volume1, EmissionVolumeInfo, "?LoadPostProcess@EmissionVolumeInfo@FXParticleSystem@@UAEXXZ" )
	BFME_TABLE_SLOT( volume2, EmissionVolumeInfo, "?GetSnapshotName@EmissionVolumeInfo@FXParticleSystem@@UAEPBDXZ" )
	BFME_TABLE_SLOT( volume3, EmissionVolumeInfo, "?handle@Rva005E3780@@WBM@AEXXZ" )
	SphereEmissionVolumeModule( TrackingPtr<ParticleSystem> &system,
		const SphereEmissionVolumeModuleTemplate *module_template );
};

SphereEmissionVolumeModule::SphereEmissionVolumeModule(
	TrackingPtr<ParticleSystem> &system,
	const SphereEmissionVolumeModuleTemplate *module_template )
	: DefaultParticleModule<5>( &system,
		const_cast<SphereEmissionVolumeModuleTemplate *>( module_template ) ),
	  SphereEmissionVolumeInfo( *module_template )
{
}

}

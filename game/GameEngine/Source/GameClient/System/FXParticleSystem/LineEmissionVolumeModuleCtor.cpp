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
extern "C" void __identifier("??_ELineEmissionVolumeInfo@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GLineEmissionVolumeModule@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E3540Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005F9890@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?bfmePlotBounds1283@BfmeA1283@@QAEXUBfmeVec1283@@@Z")() throw(...);
extern "C" void __identifier("?get@Rva005E3550Bool@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?getPosition@LineEmissionVolumeModule@FXParticleSystem@@UAE?AVCoord3D@@MMMM@Z")() throw(...);
extern "C" void __identifier("?getVelocity@LineEmissionVolumeModule@FXParticleSystem@@UAE?AVCoord3D@@PBV3@MM@Z")() throw(...);
extern "C" void __identifier("?handle@Rva005E3560@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E3570@@WBM@AEXXZ")() throw(...);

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

class LineEmissionVolumeInfo : public EmissionVolumeInfo
{
public:
	BFME_TABLE_SLOT( volume0, EmissionVolumeInfo, "??_ELineEmissionVolumeInfo@FXParticleSystem@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( volume1, EmissionVolumeInfo, "?LoadPostProcess@EmissionVolumeInfo@FXParticleSystem@@UAEXXZ" )
	BFME_TABLE_SLOT( volume2, EmissionVolumeInfo, "?GetSnapshotName@EmissionVolumeInfo@FXParticleSystem@@UAEPBDXZ" )
	BFME_TABLE_SLOT( volume3, EmissionVolumeInfo, "?DoXfer@EmissionVolumeInfo@FXParticleSystem@@UAEXAAVXfer@@@Z" )
	LineEmissionVolumeInfo( const LineEmissionVolumeInfo &that )
		: EmissionVolumeInfo( that )
	{
		m_endpoints[ 0 ] = that.m_endpoints[ 0 ];
		m_endpoints[ 1 ] = that.m_endpoints[ 1 ];
		m_endpoints[ 2 ] = that.m_endpoints[ 2 ];
		m_endpoints[ 3 ] = that.m_endpoints[ 3 ];
		m_endpoints[ 4 ] = that.m_endpoints[ 4 ];
		m_endpoints[ 5 ] = that.m_endpoints[ 5 ];
	}

private:
	float m_endpoints[ 6 ];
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

class LineEmissionVolumeModuleTemplate
	: public CategoryModuleTemplateSlice, public LineEmissionVolumeInfo
{
};

class LineEmissionVolumeModule
	: public DefaultParticleModule<5>, public LineEmissionVolumeInfo
{
public:
	BFME_TABLE_SLOT( module0, T1A1_005DD290, "??_GLineEmissionVolumeModule@FXParticleSystem@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( module1, T1A1_005DD290, "?Rva005E3540Noop@@YAXXZ" )
	virtual void module2() = 0;
	BFME_TABLE_SLOT( module3, T1A1_005DD290, "?bfmeSeed@Gen_005F9890@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( module4, T1A1_005DD290, "?bfmePlotBounds1283@BfmeA1283@@QAEXUBfmeVec1283@@@Z" )
	BFME_TABLE_SLOT( module5, T1A1_005DD290, "?get@Rva005E3550Bool@@QBE_NXZ" )
	BFME_TABLE_SLOT( module6, T1A1_005DD290, "?getPosition@LineEmissionVolumeModule@FXParticleSystem@@UAE?AVCoord3D@@MMMM@Z" )
	virtual void category0() = 0;
	BFME_TABLE_SLOT( snapshot0, ParticleModuleSnapshotSlice, "?getVelocity@LineEmissionVolumeModule@FXParticleSystem@@UAE?AVCoord3D@@PBV3@MM@Z" )
	BFME_TABLE_SLOT( volume0, EmissionVolumeInfo, "?handle@Rva005E3560@@WBM@AEXXZ" )
	BFME_TABLE_SLOT( volume1, EmissionVolumeInfo, "?LoadPostProcess@EmissionVolumeInfo@FXParticleSystem@@UAEXXZ" )
	BFME_TABLE_SLOT( volume2, EmissionVolumeInfo, "?GetSnapshotName@EmissionVolumeInfo@FXParticleSystem@@UAEPBDXZ" )
	BFME_TABLE_SLOT( volume3, EmissionVolumeInfo, "?handle@Rva005E3570@@WBM@AEXXZ" )
	LineEmissionVolumeModule( TrackingPtr<ParticleSystem> &system,
		const LineEmissionVolumeModuleTemplate *module_template );
};

LineEmissionVolumeModule::LineEmissionVolumeModule(
	TrackingPtr<ParticleSystem> &system,
	const LineEmissionVolumeModuleTemplate *module_template )
	: DefaultParticleModule<5>( &system,
		const_cast<LineEmissionVolumeModuleTemplate *>( module_template ) ),
	  LineEmissionVolumeInfo( *module_template )
{
}

}

// cl: /DNDEBUG /MD /GX- /O2 /Ob2

// Constructor-only slices preserve the retail multiple-inheritance layout
// without exposing it through the shared particle-system header.

// The 0x005DD290 base constructor, spelled as its matched defining name
// (targets/game/reverse/functions.csv: ??0BfmeHolderCU@@QAE@PAPAVBfmeListCU@@PAX@Z,
// 109 bytes, vtable 0x00D1126C).  Declaration only: retail's `call` proves it is
// defined in another translation unit.
#include "../../../../Include/Common/bfme_table_slot.h"

extern "C" void __identifier("??_EEmissionVolumeInfo@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?LoadPostProcess@EmissionVolumeInfo@FXParticleSystem@@UAEXXZ")() throw(...);
extern "C" void __identifier("?GetSnapshotName@EmissionVolumeInfo@FXParticleSystem@@UAEPBDXZ")() throw(...);
extern "C" void __identifier("?DoXfer@EmissionVolumeInfo@FXParticleSystem@@UAEXAAVXfer@@@Z")() throw(...);
extern "C" void __identifier("??_G?$DefaultParticleModule@$04@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?get@Rva005E3350Bool@@QBE_NXZ")() throw(...);
extern "C" void __identifier("??_GBoxEmissionVolumeInfo@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GBoxEmissionVolumeModule@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E3660Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005F8670@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?Rva005F8770Draw@Rva005F8770BoxCallbackView@@UAEXMMM@Z")() throw(...);
extern "C" void __identifier("?Rva005F8890Sample@Rva005F8890BoxEmissionVolumeModule@FXParticleSystem@@UAE?AURva005F8890Coord3D@2@IIII@Z")() throw(...);
extern "C" void __identifier("?Rva005F86C0Velocity@Rva005F86C0BoxCallbackView@@UAE?AVRva005F86C0Coord3D@@PBV2@MI@Z")() throw(...);
extern "C" void __identifier("?handle@Rva005E3670@@WBM@AEXXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E3680@@WBM@AEXXZ")() throw(...);

class BfmeListCU;

class BfmeHolderCU
{
public:
	BfmeHolderCU( BfmeListCU **list, void *module_template );
	BFME_TABLE_BASE
	virtual void module0() = 0;

private:
	unsigned int m_storage[ 4 ];
};

// The dir32 record holds this module's secondary table base under the name
// T1A1_005DD290 (??_7<module>@@6BT1A1_005DD290@@@). An empty derived layer
// carries that name while the emitted base call stays the matched
// ??0BfmeHolderCU 0x005DD290 - renaming BfmeHolderCU would need a second
// identity on that address.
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
	BFME_TABLE_SLOT( module0, BfmeHolderCU, "??_G?$DefaultParticleModule@$04@FXParticleSystem@@UAEPAXI@Z" )
	virtual void module1() = 0;
	virtual void module2() = 0;
	virtual void module3() = 0;
	virtual void module4() = 0;
	BFME_TABLE_SLOT( module5, BfmeHolderCU, "?get@Rva005E3350Bool@@QBE_NXZ" )
	virtual void module6() = 0;
	virtual void category0() = 0;
	virtual void snapshot0() = 0;
	DefaultParticleModule( void *system, void *module_template )
		: T1A1_005DD290( reinterpret_cast<BfmeListCU **>( system ),
			module_template )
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

class BoxEmissionVolumeInfo : public EmissionVolumeInfo
{
public:
	BFME_TABLE_SLOT( volume0, EmissionVolumeInfo, "??_GBoxEmissionVolumeInfo@FXParticleSystem@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( volume1, EmissionVolumeInfo, "?LoadPostProcess@EmissionVolumeInfo@FXParticleSystem@@UAEXXZ" )
	BFME_TABLE_SLOT( volume2, EmissionVolumeInfo, "?GetSnapshotName@EmissionVolumeInfo@FXParticleSystem@@UAEPBDXZ" )
	BFME_TABLE_SLOT( volume3, EmissionVolumeInfo, "?DoXfer@EmissionVolumeInfo@FXParticleSystem@@UAEXAAVXfer@@@Z" )
	BoxEmissionVolumeInfo( const BoxEmissionVolumeInfo &that )
		: EmissionVolumeInfo( that )
	{
		m_extents[ 0 ] = that.m_extents[ 0 ];
		m_extents[ 1 ] = that.m_extents[ 1 ];
		m_extents[ 2 ] = that.m_extents[ 2 ];
	}

private:
	float m_extents[ 3 ];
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

class BoxEmissionVolumeModuleTemplate
	: public CategoryModuleTemplateSlice, public BoxEmissionVolumeInfo
{
};

class BoxEmissionVolumeModule
	: public DefaultParticleModule<5>, public BoxEmissionVolumeInfo
{
public:
	BFME_TABLE_SLOT( module0, BfmeHolderCU, "??_GBoxEmissionVolumeModule@FXParticleSystem@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( module1, BfmeHolderCU, "?Rva005E3660Noop@@YAXXZ" )
	virtual void module2() = 0;
	BFME_TABLE_SLOT( module3, BfmeHolderCU, "?bfmeSeed@Gen_005F8670@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( module4, BfmeHolderCU, "?Rva005F8770Draw@Rva005F8770BoxCallbackView@@UAEXMMM@Z" )
	BFME_TABLE_SLOT( module5, BfmeHolderCU, "?get@Rva005E3350Bool@@QBE_NXZ" )
	BFME_TABLE_SLOT( module6, BfmeHolderCU, "?Rva005F8890Sample@Rva005F8890BoxEmissionVolumeModule@FXParticleSystem@@UAE?AURva005F8890Coord3D@2@IIII@Z" )
	virtual void category0() = 0;
	BFME_TABLE_SLOT( snapshot0, ParticleModuleSnapshotSlice, "?Rva005F86C0Velocity@Rva005F86C0BoxCallbackView@@UAE?AVRva005F86C0Coord3D@@PBV2@MI@Z" )
	BFME_TABLE_SLOT( volume0, EmissionVolumeInfo, "?handle@Rva005E3670@@WBM@AEXXZ" )
	BFME_TABLE_SLOT( volume1, EmissionVolumeInfo, "?LoadPostProcess@EmissionVolumeInfo@FXParticleSystem@@UAEXXZ" )
	BFME_TABLE_SLOT( volume2, EmissionVolumeInfo, "?GetSnapshotName@EmissionVolumeInfo@FXParticleSystem@@UAEPBDXZ" )
	BFME_TABLE_SLOT( volume3, EmissionVolumeInfo, "?handle@Rva005E3680@@WBM@AEXXZ" )
	BoxEmissionVolumeModule( TrackingPtr<ParticleSystem> &system,
		const BoxEmissionVolumeModuleTemplate *module_template );
};

BoxEmissionVolumeModule::BoxEmissionVolumeModule(
	TrackingPtr<ParticleSystem> &system,
	const BoxEmissionVolumeModuleTemplate *module_template )
	: DefaultParticleModule<5>( &system,
		const_cast<BoxEmissionVolumeModuleTemplate *>( module_template ) ),
	  BoxEmissionVolumeInfo( *module_template )
{
}

}

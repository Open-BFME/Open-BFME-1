// cl: /DNDEBUG /MD /GX- /O2 /Ob2

// Constructor-only slices keep the proven multiple-inheritance layout local;
// the lower 0x005DD290 base still has no recovered retail identity.

// The 0x005DD290 base constructor, spelled as its matched defining name
// (targets/game/reverse/functions.csv: ??0BfmeHolderCU@@QAE@PAPAVBfmeListCU@@PAX@Z,
// 109 bytes, vtable 0x00D1126C).  Declaration only: retail's `call` proves it is
// defined in another translation unit.
#include "../../../../Include/Common/bfme_table_slot.h"

extern "C" void __identifier("??_EEmissionVelocityInfo@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?LoadPostProcess@EmissionVelocityInfo@FXParticleSystem@@UAEXXZ")() throw(...);
extern "C" void __identifier("?GetSnapshotName@EmissionVelocityInfo@FXParticleSystem@@UAEPBDXZ")() throw(...);
extern "C" void __identifier("?DoXfer@EmissionVelocityInfo@FXParticleSystem@@UAEXAAVXfer@@@Z")() throw(...);
extern "C" void __identifier("??_G?$DefaultParticleModule@$03@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_ESphericalEmissionVelocityInfo@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_ECylindricalEmissionVelocityInfo@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_EOutwardEmissionVelocityInfo@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GSphericalEmissionVelocityModule@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E3AB0@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005FA6D0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?Rva005FA670Velocity@SphericalEmissionVelocityModule@FXParticleSystem@@UAE?AUCoord3D@2@II@Z")() throw(...);
extern "C" void __identifier("?handle@Rva005E3AD0@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E3AC0@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("??_GCylindricalEmissionVelocityModule@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E3C30Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005F8F70@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?getVelocity@CylindricalEmissionVelocityModule@FXParticleSystem@@QAE?AUCoord3D@2@HH@Z")() throw(...);
extern "C" void __identifier("?handle@Rva005E3C50@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E3C40@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("??_GOutwardEmissionVelocityModule@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E3D30Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005FA160@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?bfmeMake1285@BfmeA1285@@QAEPAXPAXHPAVBfmeSink1285@@@Z")() throw(...);
extern "C" void __identifier("?handle@Rva005E3D50@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E3D40@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("??_GOrthoEmissionVelocityModule@FXParticleSystem@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva005E39C0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_005F9E40@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?getVelocity@OrthoEmissionVelocityModule@FXParticleSystem@@QAE?AUCoord3D@2@HH@Z")() throw(...);
extern "C" void __identifier("?handle@Rva005E39E0@@WBI@AEXXZ")() throw(...);
extern "C" void __identifier("?handle@Rva005E39D0@@WBI@AEXXZ")() throw(...);

#define SphericalEmissionVelocityInfo_SLOTS \
	BFME_TABLE_SLOT( velocity0, EmissionVelocityInfo, "??_ESphericalEmissionVelocityInfo@FXParticleSystem@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( velocity1, EmissionVelocityInfo, "?LoadPostProcess@EmissionVelocityInfo@FXParticleSystem@@UAEXXZ" ) \
	BFME_TABLE_SLOT( velocity2, EmissionVelocityInfo, "?GetSnapshotName@EmissionVelocityInfo@FXParticleSystem@@UAEPBDXZ" ) \
	BFME_TABLE_SLOT( velocity3, EmissionVelocityInfo, "?DoXfer@EmissionVelocityInfo@FXParticleSystem@@UAEXAAVXfer@@@Z" )

#define CylindricalEmissionVelocityInfo_SLOTS \
	BFME_TABLE_SLOT( velocity0, EmissionVelocityInfo, "??_ECylindricalEmissionVelocityInfo@FXParticleSystem@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( velocity1, EmissionVelocityInfo, "?LoadPostProcess@EmissionVelocityInfo@FXParticleSystem@@UAEXXZ" ) \
	BFME_TABLE_SLOT( velocity2, EmissionVelocityInfo, "?GetSnapshotName@EmissionVelocityInfo@FXParticleSystem@@UAEPBDXZ" ) \
	BFME_TABLE_SLOT( velocity3, EmissionVelocityInfo, "?DoXfer@EmissionVelocityInfo@FXParticleSystem@@UAEXAAVXfer@@@Z" )

#define OutwardEmissionVelocityInfo_SLOTS \
	BFME_TABLE_SLOT( velocity0, EmissionVelocityInfo, "??_EOutwardEmissionVelocityInfo@FXParticleSystem@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( velocity1, EmissionVelocityInfo, "?LoadPostProcess@EmissionVelocityInfo@FXParticleSystem@@UAEXXZ" ) \
	BFME_TABLE_SLOT( velocity2, EmissionVelocityInfo, "?GetSnapshotName@EmissionVelocityInfo@FXParticleSystem@@UAEPBDXZ" ) \
	BFME_TABLE_SLOT( velocity3, EmissionVelocityInfo, "?DoXfer@EmissionVelocityInfo@FXParticleSystem@@UAEXAAVXfer@@@Z" )

#define SphericalEmissionVelocityModule_SLOTS \
	BFME_TABLE_SLOT( module0, BfmeHolderCU, "??_GSphericalEmissionVelocityModule@FXParticleSystem@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( module1, BfmeHolderCU, "?Rva005E3AB0@@YAXXZ" ) \
	virtual void module2() = 0; \
	BFME_TABLE_SLOT( module3, BfmeHolderCU, "?bfmeSeed@Gen_005FA6D0@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( module4, BfmeHolderCU, "?Rva005FA670Velocity@SphericalEmissionVelocityModule@FXParticleSystem@@UAE?AUCoord3D@2@II@Z" ) \
	BFME_TABLE_SLOT( velocity0, EmissionVelocityInfo, "?handle@Rva005E3AD0@@WBI@AEXXZ" ) \
	BFME_TABLE_SLOT( velocity1, EmissionVelocityInfo, "?LoadPostProcess@EmissionVelocityInfo@FXParticleSystem@@UAEXXZ" ) \
	BFME_TABLE_SLOT( velocity2, EmissionVelocityInfo, "?GetSnapshotName@EmissionVelocityInfo@FXParticleSystem@@UAEPBDXZ" ) \
	BFME_TABLE_SLOT( velocity3, EmissionVelocityInfo, "?handle@Rva005E3AC0@@WBI@AEXXZ" )

#define CylindricalEmissionVelocityModule_SLOTS \
	BFME_TABLE_SLOT( module0, BfmeHolderCU, "??_GCylindricalEmissionVelocityModule@FXParticleSystem@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( module1, BfmeHolderCU, "?Rva005E3C30Noop@@YAXXZ" ) \
	virtual void module2() = 0; \
	BFME_TABLE_SLOT( module3, BfmeHolderCU, "?bfmeSeed@Gen_005F8F70@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( module4, BfmeHolderCU, "?getVelocity@CylindricalEmissionVelocityModule@FXParticleSystem@@QAE?AUCoord3D@2@HH@Z" ) \
	BFME_TABLE_SLOT( velocity0, EmissionVelocityInfo, "?handle@Rva005E3C50@@WBI@AEXXZ" ) \
	BFME_TABLE_SLOT( velocity1, EmissionVelocityInfo, "?LoadPostProcess@EmissionVelocityInfo@FXParticleSystem@@UAEXXZ" ) \
	BFME_TABLE_SLOT( velocity2, EmissionVelocityInfo, "?GetSnapshotName@EmissionVelocityInfo@FXParticleSystem@@UAEPBDXZ" ) \
	BFME_TABLE_SLOT( velocity3, EmissionVelocityInfo, "?handle@Rva005E3C40@@WBI@AEXXZ" )

#define OutwardEmissionVelocityModule_SLOTS \
	BFME_TABLE_SLOT( module0, BfmeHolderCU, "??_GOutwardEmissionVelocityModule@FXParticleSystem@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( module1, BfmeHolderCU, "?Rva005E3D30Noop@@YAXXZ" ) \
	virtual void module2() = 0; \
	BFME_TABLE_SLOT( module3, BfmeHolderCU, "?bfmeSeed@Gen_005FA160@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( module4, BfmeHolderCU, "?bfmeMake1285@BfmeA1285@@QAEPAXPAXHPAVBfmeSink1285@@@Z" ) \
	BFME_TABLE_SLOT( velocity0, EmissionVelocityInfo, "?handle@Rva005E3D50@@WBI@AEXXZ" ) \
	BFME_TABLE_SLOT( velocity1, EmissionVelocityInfo, "?LoadPostProcess@EmissionVelocityInfo@FXParticleSystem@@UAEXXZ" ) \
	BFME_TABLE_SLOT( velocity2, EmissionVelocityInfo, "?GetSnapshotName@EmissionVelocityInfo@FXParticleSystem@@UAEPBDXZ" ) \
	BFME_TABLE_SLOT( velocity3, EmissionVelocityInfo, "?handle@Rva005E3D40@@WBI@AEXXZ" )

#define OrthoEmissionVelocityModule_SLOTS \
	BFME_TABLE_SLOT( module0, BfmeHolderCU, "??_GOrthoEmissionVelocityModule@FXParticleSystem@@UAEPAXI@Z" ) \
	BFME_TABLE_SLOT( module1, BfmeHolderCU, "?Rva005E39C0Noop@@YAXXZ" ) \
	virtual void module2() = 0; \
	BFME_TABLE_SLOT( module3, BfmeHolderCU, "?bfmeSeed@Gen_005F9E40@@QAEXPAVBfmeSeedTarget@@@Z" ) \
	BFME_TABLE_SLOT( module4, BfmeHolderCU, "?getVelocity@OrthoEmissionVelocityModule@FXParticleSystem@@QAE?AUCoord3D@2@HH@Z" ) \
	BFME_TABLE_SLOT( velocity0, EmissionVelocityInfo, "?handle@Rva005E39E0@@WBI@AEXXZ" ) \
	BFME_TABLE_SLOT( velocity1, EmissionVelocityInfo, "?LoadPostProcess@EmissionVelocityInfo@FXParticleSystem@@UAEXXZ" ) \
	BFME_TABLE_SLOT( velocity2, EmissionVelocityInfo, "?GetSnapshotName@EmissionVelocityInfo@FXParticleSystem@@UAEPBDXZ" ) \
	BFME_TABLE_SLOT( velocity3, EmissionVelocityInfo, "?handle@Rva005E39D0@@WBI@AEXXZ" )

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

template <int Category>
class CategoryModuleInfo
{
public:
	BFME_TABLE_BASE
	virtual void category0() = 0;
};

template <int Category>
class DefaultParticleModule : public T1A1_005DD290, public CategoryModuleInfo<Category>
{
public:
	BFME_TABLE_SLOT( module0, BfmeHolderCU, "??_G?$DefaultParticleModule@$03@FXParticleSystem@@UAEPAXI@Z" )
	virtual void module1() = 0;
	virtual void module2() = 0;
	virtual void module3() = 0;
	virtual void module4() = 0;
	DefaultParticleModule( void *system, void *module_template )
		: T1A1_005DD290( reinterpret_cast<BfmeListCU **>( system ),
			module_template )
	{
	}
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/ClientRandomValue.h
struct GameClientRandomVariable
{
	unsigned int m_storage[ 3 ];
};

class EmissionVelocityInfo
{
public:
	EmissionVelocityInfo( const EmissionVelocityInfo & ) {}
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( velocity0, EmissionVelocityInfo, "??_EEmissionVelocityInfo@FXParticleSystem@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( velocity1, EmissionVelocityInfo, "?LoadPostProcess@EmissionVelocityInfo@FXParticleSystem@@UAEXXZ" )
	BFME_TABLE_SLOT( velocity2, EmissionVelocityInfo, "?GetSnapshotName@EmissionVelocityInfo@FXParticleSystem@@UAEPBDXZ" )
	BFME_TABLE_SLOT( velocity3, EmissionVelocityInfo, "?DoXfer@EmissionVelocityInfo@FXParticleSystem@@UAEXAAVXfer@@@Z" )
};

#define EMISSION_VELOCITY_INFO( NAME, COUNT )                              \
	class NAME##Info : public EmissionVelocityInfo                          \
	{                                                                       \
	public:                                                                 \
		NAME##Info##_SLOTS                                                \
		NAME##Info( const NAME##Info &that )                                 \
			: EmissionVelocityInfo( that )                                    \
		{                                                                    \
			for ( int i = 0; i < COUNT; ++i )                                \
				m_variables[ i ] = that.m_variables[ i ];                       \
		}                                                                    \
	private:                                                                \
		GameClientRandomVariable m_variables[ COUNT ];                       \
	};

EMISSION_VELOCITY_INFO( SphericalEmissionVelocity, 1 )
EMISSION_VELOCITY_INFO( CylindricalEmissionVelocity, 2 )
EMISSION_VELOCITY_INFO( OutwardEmissionVelocity, 2 )

class OrthoEmissionVelocityInfo : public EmissionVelocityInfo
{
public:
	OrthoEmissionVelocityInfo( const OrthoEmissionVelocityInfo &that );

private:
	GameClientRandomVariable m_variables[ 3 ];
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

// retired debt: ??_7SphericalEmissionVelocityModule@FXParticleSystem@@6BBfmeHolderCU@@@ ->
// ??_7SphericalEmissionVelocityModule@FXParticleSystem@@6BT1A1_005DD290@@@ (0x011119F4)
#define EMISSION_VELOCITY_MODULE( NAME )                                  \
	class NAME##ModuleTemplate                                              \
		: public CategoryModuleTemplateSlice, public NAME##Info              \
	{                                                                       \
	};                                                                      \
	class NAME##Module                                                      \
		: public DefaultParticleModule<4>, public NAME##Info                  \
	{                                                                       \
	public:                                                                 \
		NAME##Module##_SLOTS                                              \
		NAME##Module( TrackingPtr<ParticleSystem> &system,                    \
			const NAME##ModuleTemplate *module_template );                     \
	};                                                                      \
	NAME##Module::NAME##Module( TrackingPtr<ParticleSystem> &system,         \
		const NAME##ModuleTemplate *module_template )                         \
		: DefaultParticleModule<4>( &system,                                  \
			const_cast<NAME##ModuleTemplate *>( module_template ) ),            \
		  NAME##Info( *module_template )                                     \
	{                                                                       \
	}

EMISSION_VELOCITY_MODULE( SphericalEmissionVelocity )
EMISSION_VELOCITY_MODULE( CylindricalEmissionVelocity )
EMISSION_VELOCITY_MODULE( OutwardEmissionVelocity )
EMISSION_VELOCITY_MODULE( OrthoEmissionVelocity )

}

// cl: /EHs-c-

#include "fx_particle_system_category.h"

// The category accessor TU already owns the four-byte head at 0x012F64FC.
extern template FXParticleSystem::CategoryModuleClass<5> *
	FXParticleSystem::CategoryModuleClass<5>::s_firstList;

// The public FX particle header intentionally keeps ConcreteModuleClass
// specializations empty: fx_particle_system.cpp builds a second FXPS_V mode
// with a virtual view.  This TU owns the actual LightningEmission singleton
// ABI only.  Its four data words are the retail object at 0x012F6C2C: table,
// the two source-pointer values, and the category-5 registry link.  The
// constructor and destructor symbols remain the independently matched
// definitions in fx_particle_system_bulk.cpp; this inline semantic view is
// needed only so MSVC7.1 materializes their body inside the guarded
// function-local static.

namespace FXParticleSystem
{

template <int N>
class DefaultParticleModule;

template <int N>
class DefaultParticleModuleTemplate;

class LightningEmissionModule;
class LightningEmissionModuleTemplate;

extern const char LIGHTNING_EMISSION_MODULE_KEY[1];
extern const char LIGHTNING_EMISSION_MODULE_NAME[1];

template <int Category, const char (&Key)[1], const char (&Name)[1],
	class Module, class ModuleTemplate, class ParticleModule,
	class ParticleModuleTemplate>
class ModuleTag;

template <class Tag>
class ConcreteModuleClass;

typedef ModuleTag<5, LIGHTNING_EMISSION_MODULE_KEY,
	LIGHTNING_EMISSION_MODULE_NAME,
	LightningEmissionModule, LightningEmissionModuleTemplate,
	DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> >
	LightningEmissionTag;

// Retail globals: +4 reads [0x012F6D80], +8 reads [0x012F6D84], and the
// category-5 chain head is [0x012F64FC].  These names are TU-local ABI
// declarations; their DIR32 relocations are checked against those operands.
extern void **lightningEmissionSourceAt4;
extern void **lightningEmissionSourceAt8;
extern "C" void __identifier("?createTemplate@?$ConcreteModuleClass@V?$ModuleTag@$04$E?LIGHTNING_EMISSION_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIGHTNING_EMISSION_MODULE_NAME@2@3QBDBVLightningEmissionModule@2@VLightningEmissionModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@QBEPAVLightningEmissionModuleTemplate@2@PAVINI@@@Z")() throw(...);
extern "C" void __identifier("?createTemplate@?$ConcreteModuleClass@V?$ModuleTag@$04$E?LIGHTNING_EMISSION_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIGHTNING_EMISSION_MODULE_NAME@2@3QBDBVLightningEmissionModule@2@VLightningEmissionModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@QBEPAVLightningEmissionModuleTemplate@2@XZ")() throw(...);
// Retail .rdata 0x01110F48, 8 bytes: the two createTemplate overloads, reached
// through ILT 0x0002F063 and 0x00039BB7; the next word is zero.
void *lightningEmissionVtable[] =
{
	(void *)&__identifier("?createTemplate@?$ConcreteModuleClass@V?$ModuleTag@$04$E?LIGHTNING_EMISSION_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIGHTNING_EMISSION_MODULE_NAME@2@3QBDBVLightningEmissionModule@2@VLightningEmissionModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@QBEPAVLightningEmissionModuleTemplate@2@PAVINI@@@Z"),
	(void *)&__identifier("?createTemplate@?$ConcreteModuleClass@V?$ModuleTag@$04$E?LIGHTNING_EMISSION_MODULE_KEY@FXParticleSystem@@3QBDB$E?LIGHTNING_EMISSION_MODULE_NAME@2@3QBDBVLightningEmissionModule@2@VLightningEmissionModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@QBEPAVLightningEmissionModuleTemplate@2@XZ"),
};

template <>
class ConcreteModuleClass<LightningEmissionTag>
{
public:
	ConcreteModuleClass()
	{
		void *sourceAt8 = *lightningEmissionSourceAt8;
		void *sourceAt4 = *lightningEmissionSourceAt4;
		m_sourceAt8 = sourceAt8;
		m_sourceAt4 = sourceAt4;
		m_next = reinterpret_cast<ConcreteModuleClass *>(CategoryModuleClass<5>::s_firstList);
		CategoryModuleClass<5>::s_firstList = reinterpret_cast<CategoryModuleClass<5> *>(this);
		m_table = lightningEmissionVtable;
	}

	~ConcreteModuleClass();
	static const ConcreteModuleClass<LightningEmissionTag> &getInstance();

private:
	void *m_table;
	void *m_sourceAt4;
	void *m_sourceAt8;
	ConcreteModuleClass *m_next;
};

const ConcreteModuleClass<LightningEmissionTag> &
ConcreteModuleClass<LightningEmissionTag>::getInstance()
{
	static ConcreteModuleClass<LightningEmissionTag> instance;
	return instance;
}

}

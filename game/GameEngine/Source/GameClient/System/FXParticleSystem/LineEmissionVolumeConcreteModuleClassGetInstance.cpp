// cl: /EHs-c-

#include "fx_particle_system_category.h"

// The category accessor TU already owns the four-byte head at 0x012F64FC.
extern template FXParticleSystem::CategoryModuleClass<5> *
	FXParticleSystem::CategoryModuleClass<5>::s_firstList;

// The public FX particle header intentionally keeps ConcreteModuleClass
// specializations empty: fx_particle_system.cpp builds a second FXPS_V mode
// with a virtual view.  This TU owns the actual LineEmissionVolume singleton
// ABI only.  Its four data words are the retail object at 0x012F6BCC: table,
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

class LineEmissionVolumeModule;
class LineEmissionVolumeModuleTemplate;

extern const char LINE_EMISSION_VOLUME_MODULE_KEY[1];
extern const char LINE_EMISSION_VOLUME_MODULE_NAME[1];

template <int Category, const char (&Key)[1], const char (&Name)[1],
	class Module, class ModuleTemplate, class ParticleModule,
	class ParticleModuleTemplate>
class ModuleTag;

template <class Tag>
class ConcreteModuleClass;

typedef ModuleTag<5, LINE_EMISSION_VOLUME_MODULE_KEY,
	LINE_EMISSION_VOLUME_MODULE_NAME,
	LineEmissionVolumeModule, LineEmissionVolumeModuleTemplate,
	DefaultParticleModule<5>, DefaultParticleModuleTemplate<5> >
	LineEmissionVolumeTag;

// Retail globals: +4 reads [0x012F6D60], +8 reads [0x012F6D64], and the
// category-5 chain head is [0x012F64FC].  These names are TU-local ABI
// declarations; their DIR32 relocations are checked against those operands.
extern void **lineEmissionVolumeSourceAt4;
extern void **lineEmissionVolumeSourceAt8;
extern "C" void __identifier("?createTemplate@?$ConcreteModuleClass@V?$ModuleTag@$04$E?LINE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?LINE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVLineEmissionVolumeModule@2@VLineEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@QBEPAVLineEmissionVolumeModuleTemplate@2@PAVINI@@@Z")() throw(...);
extern "C" void __identifier("?createTemplate@?$ConcreteModuleClass@V?$ModuleTag@$04$E?LINE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?LINE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVLineEmissionVolumeModule@2@VLineEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@QBEPAVLineEmissionVolumeModuleTemplate@2@XZ")() throw(...);
// Retail .rdata 0x01110F18, 8 bytes: the two createTemplate overloads, reached
// through ILT 0x00012922 and 0x0001F343; the next word is zero.
void *lineEmissionVolumeVtable[] =
{
	(void *)&__identifier("?createTemplate@?$ConcreteModuleClass@V?$ModuleTag@$04$E?LINE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?LINE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVLineEmissionVolumeModule@2@VLineEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@QBEPAVLineEmissionVolumeModuleTemplate@2@PAVINI@@@Z"),
	(void *)&__identifier("?createTemplate@?$ConcreteModuleClass@V?$ModuleTag@$04$E?LINE_EMISSION_VOLUME_MODULE_KEY@FXParticleSystem@@3QBDB$E?LINE_EMISSION_VOLUME_MODULE_NAME@2@3QBDBVLineEmissionVolumeModule@2@VLineEmissionVolumeModuleTemplate@2@V?$DefaultParticleModule@$04@2@V?$DefaultParticleModuleTemplate@$04@2@@FXParticleSystem@@@FXParticleSystem@@QBEPAVLineEmissionVolumeModuleTemplate@2@XZ"),
};

template <>
class ConcreteModuleClass<LineEmissionVolumeTag>
{
public:
	ConcreteModuleClass()
	{
		void *sourceAt8 = *lineEmissionVolumeSourceAt8;
		void *sourceAt4 = *lineEmissionVolumeSourceAt4;
		m_sourceAt8 = sourceAt8;
		m_sourceAt4 = sourceAt4;
		m_next = reinterpret_cast<ConcreteModuleClass *>(CategoryModuleClass<5>::s_firstList);
		CategoryModuleClass<5>::s_firstList = reinterpret_cast<CategoryModuleClass<5> *>(this);
		m_table = lineEmissionVolumeVtable;
	}

	~ConcreteModuleClass();
	static const ConcreteModuleClass<LineEmissionVolumeTag> &getInstance();

private:
	void *m_table;
	void *m_sourceAt4;
	void *m_sourceAt8;
	ConcreteModuleClass *m_next;
};

const ConcreteModuleClass<LineEmissionVolumeTag> &
ConcreteModuleClass<LineEmissionVolumeTag>::getInstance()
{
	static ConcreteModuleClass<LineEmissionVolumeTag> instance;
	return instance;
}

}

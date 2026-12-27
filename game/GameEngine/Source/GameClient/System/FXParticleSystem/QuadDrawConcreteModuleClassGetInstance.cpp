// cl: /EHs-c-

// The public FX particle header intentionally keeps ConcreteModuleClass
// specializations empty: fx_particle_system.cpp builds a second FXPS_V mode
// with a virtual view.  This TU owns the actual QuadDraw singleton ABI only.
// Its four data words are the retail object at 0x012F69A4: table, the two
// source-pointer values, and the category-6 registry link.  The constructor
// and destructor symbols remain the independently matched definitions in
// fx_particle_system_bulk.cpp; this inline semantic view is needed only so
// MSVC7.1 materializes their body inside the guarded function-local static.

#include "fx_particle_system_category.h"

// VA 0x012F6500 is owned by fx_particle_system_category_accessors.cpp.
extern template FXParticleSystem::CategoryModuleClass<6> *
    FXParticleSystem::CategoryModuleClass<6>::s_firstList;

namespace FXParticleSystem
{

template <int N>
class DefaultParticleModule;

template <int N>
class DefaultParticleModuleTemplate;

class QuadDrawModule;
class QuadDrawModuleTemplate;

extern const char QUAD_DRAW_MODULE_KEY[1];
extern const char QUAD_DRAW_MODULE_NAME[1];

template <int Category, const char (&Key)[1], const char (&Name)[1],
	class Module, class ModuleTemplate, class ParticleModule,
	class ParticleModuleTemplate>
class ModuleTag;

template <class Tag>
class ConcreteModuleClass;

typedef ModuleTag<6, QUAD_DRAW_MODULE_KEY, QUAD_DRAW_MODULE_NAME,
	QuadDrawModule, QuadDrawModuleTemplate,
	DefaultParticleModule<6>, DefaultParticleModuleTemplate<6> > QuadDrawTag;

// Retail globals: +4 reads [0x012F6CA8], +8 reads [0x012F6CAC], and the
// category-6 chain head is [0x012F6500].  These names are TU-local ABI
// declarations; their DIR32 relocations are checked against those operands.
extern void **quadDrawSourceAt4;
extern void **quadDrawSourceAt8;
extern "C" void __identifier("?createTemplate@?$ConcreteModuleClass@V?$ModuleTag@$05$E?QUAD_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?QUAD_DRAW_MODULE_NAME@2@3QBDBVQuadDrawModule@2@VQuadDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@QBEPAVQuadDrawModuleTemplate@2@PAVINI@@@Z")() throw(...);
extern "C" void __identifier("?createTemplate@?$ConcreteModuleClass@V?$ModuleTag@$05$E?QUAD_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?QUAD_DRAW_MODULE_NAME@2@3QBDBVQuadDrawModule@2@VQuadDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@QBEPAVQuadDrawModuleTemplate@2@XZ")() throw(...);
// Retail .rdata 0x01110DC4, 8 bytes: the two createTemplate overloads, reached
// through ILT 0x0000A2EA and 0x0001EF83; the next word is zero.
void *quadDrawVtable[] =
{
	(void *)&__identifier("?createTemplate@?$ConcreteModuleClass@V?$ModuleTag@$05$E?QUAD_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?QUAD_DRAW_MODULE_NAME@2@3QBDBVQuadDrawModule@2@VQuadDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@QBEPAVQuadDrawModuleTemplate@2@PAVINI@@@Z"),
	(void *)&__identifier("?createTemplate@?$ConcreteModuleClass@V?$ModuleTag@$05$E?QUAD_DRAW_MODULE_KEY@FXParticleSystem@@3QBDB$E?QUAD_DRAW_MODULE_NAME@2@3QBDBVQuadDrawModule@2@VQuadDrawModuleTemplate@2@V?$DefaultParticleModule@$05@2@V?$DefaultParticleModuleTemplate@$05@2@@FXParticleSystem@@@FXParticleSystem@@QBEPAVQuadDrawModuleTemplate@2@XZ"),
};

template <>
class ConcreteModuleClass<QuadDrawTag>
{
public:
	ConcreteModuleClass()
	{
		void *sourceAt8 = *quadDrawSourceAt8;
		void *sourceAt4 = *quadDrawSourceAt4;
		m_sourceAt8 = sourceAt8;
		m_sourceAt4 = sourceAt4;
		m_next = reinterpret_cast<ConcreteModuleClass *>(CategoryModuleClass<6>::s_firstList);
		CategoryModuleClass<6>::s_firstList = reinterpret_cast<CategoryModuleClass<6> *>(this);
		m_table = quadDrawVtable;
	}

	~ConcreteModuleClass();
	static const ConcreteModuleClass<QuadDrawTag> &getInstance();

private:
	void *m_table;
	void *m_sourceAt4;
	void *m_sourceAt8;
	ConcreteModuleClass *m_next;
};

const ConcreteModuleClass<QuadDrawTag> &
ConcreteModuleClass<QuadDrawTag>::getInstance()
{
	static ConcreteModuleClass<QuadDrawTag> instance;
	return instance;
}

}

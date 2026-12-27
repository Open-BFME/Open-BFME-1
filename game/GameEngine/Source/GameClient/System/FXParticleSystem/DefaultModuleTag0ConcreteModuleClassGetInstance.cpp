// cl: /EHs-c-

#include "fx_particle_system_category.h"

extern template FXParticleSystem::CategoryModuleClass<0> *
	FXParticleSystem::CategoryModuleClassBase<0>::s_defaultModule;

// The category accessor TU already owns the four-byte head at 0x012F64E8.
extern template FXParticleSystem::CategoryModuleClass<0> *
	FXParticleSystem::CategoryModuleClass<0>::s_firstList;

// The public FX particle header intentionally keeps ConcreteModuleClass
// specializations empty: fx_particle_system.cpp builds a second FXPS_V mode
// with a virtual view.  This TU owns the actual DefaultModuleTag0 singleton ABI only.
// Its four data words are the retail object at 0x012F6A4C: table, the two
// source-pointer values, and the registry link.  The constructor and
// destructor symbols remain the independently matched definitions in
// fx_particle_system_bulk.cpp; this inline semantic view is needed only so
// MSVC7.1 materializes their body inside the guarded function-local static.
// Retail also publishes the object as the current instance of its category
// (the store lands between the source loads and the member stores).

namespace FXParticleSystem
{

template <int N> class DefaultModuleTag
{
};

template <class Tag>
class ConcreteModuleClass;

typedef DefaultModuleTag<0> DefaultModuleTag0Tag;

// Retail globals: +4 reads [0x012F6CE0], +8 reads [0x012F6CE4], and the
// chain head is [0x012F64E8].  The current-instance slot is
// [0x012F64C4].  These names are TU-local ABI
// declarations; their DIR32 relocations are checked against those operands.
extern void **defaultModuleTag0SourceAt4;
extern void **defaultModuleTag0SourceAt8;
extern "C" void __identifier("?createTemplate@?$ConcreteModuleClass@V?$DefaultModuleTag@$0A@@FXParticleSystem@@@FXParticleSystem@@UBEPAV?$DefaultModuleTemplate@$0A@@2@PAVINI@@@Z")() throw(...);
extern "C" void __identifier("?createTemplate@?$ConcreteModuleClass@V?$DefaultModuleTag@$0A@@FXParticleSystem@@@FXParticleSystem@@UBEPAV?$DefaultModuleTemplate@$0A@@2@XZ")() throw(...);
// Retail .rdata 0x011113B8, 8 bytes: the two createTemplate overloads, reached
// through ILT 0x00047168 and 0x00010564; the next word is zero.
void *defaultModuleTag0Vtable[] =
{
	(void *)&__identifier("?createTemplate@?$ConcreteModuleClass@V?$DefaultModuleTag@$0A@@FXParticleSystem@@@FXParticleSystem@@UBEPAV?$DefaultModuleTemplate@$0A@@2@PAVINI@@@Z"),
	(void *)&__identifier("?createTemplate@?$ConcreteModuleClass@V?$DefaultModuleTag@$0A@@FXParticleSystem@@@FXParticleSystem@@UBEPAV?$DefaultModuleTemplate@$0A@@2@XZ"),
};

template <>
class ConcreteModuleClass<DefaultModuleTag0Tag>
{
public:
	ConcreteModuleClass()
	{
		void *sourceAt8 = *defaultModuleTag0SourceAt8;
		void *sourceAt4 = *defaultModuleTag0SourceAt4;
		CategoryModuleClass<0>::s_defaultModule = reinterpret_cast<CategoryModuleClass<0> *>(this);
		m_sourceAt8 = sourceAt8;
		m_sourceAt4 = sourceAt4;
		m_next = reinterpret_cast<ConcreteModuleClass *>(CategoryModuleClass<0>::s_firstList);
		CategoryModuleClass<0>::s_firstList = reinterpret_cast<CategoryModuleClass<0> *>(this);
		m_table = defaultModuleTag0Vtable;
	}

	~ConcreteModuleClass();
	static const ConcreteModuleClass<DefaultModuleTag0Tag> &getInstance();

private:
	void *m_table;
	void *m_sourceAt4;
	void *m_sourceAt8;
	ConcreteModuleClass *m_next;
};

const ConcreteModuleClass<DefaultModuleTag0Tag> &
ConcreteModuleClass<DefaultModuleTag0Tag>::getInstance()
{
	static ConcreteModuleClass<DefaultModuleTag0Tag> instance;
	return instance;
}

}

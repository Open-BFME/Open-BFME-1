// cl: /DNDEBUG /MD /EHsc /O2 /Ob2

namespace FXParticleSystem
{

template<int Category> class DefaultModuleTag {};
template<int Category> class DefaultModuleTemplate {};

extern "C" void __identifier("??0?$CategoryModuleTemplate@$06@FXParticleSystem@@QAE@XZ")() throw(...);
class DefaultModuleTemplate7CtorShim
{
public:
	__forceinline void construct()
	{
		union { void (*symbol)(); void (DefaultModuleTemplate7CtorShim::*member)(); } call;
		call.symbol = &__identifier("??0?$CategoryModuleTemplate@$06@FXParticleSystem@@QAE@XZ");
		(this->*call.member)();
	}
};

extern "C" char DefaultModuleTemplate7Concrete_vtbl0;
extern "C" char DefaultModuleTemplate7Concrete_vtbl4;
extern "C" char DefaultModuleTemplate7Concrete_vtbl8;

class DefaultModuleTemplate7Allocation
{
public:
	DefaultModuleTemplate7Allocation()
	{
		((DefaultModuleTemplate7CtorShim *)this)->construct();
		*(void **)((char *)this + 0) = &DefaultModuleTemplate7Concrete_vtbl0;
		*(void **)((char *)this + 4) = &DefaultModuleTemplate7Concrete_vtbl4;
		*(void **)((char *)this + 8) = &DefaultModuleTemplate7Concrete_vtbl8;
	}

private:
	unsigned char bytes_[0x50];
};

template<class Tag>
class ConcreteModuleClass
{
public:
	virtual DefaultModuleTemplate<7> *createTemplate() const;
};

template<class Tag>
DefaultModuleTemplate<7> *ConcreteModuleClass<Tag>::createTemplate() const
{
	return (DefaultModuleTemplate<7> *)new DefaultModuleTemplate7Allocation;
}

template class ConcreteModuleClass<DefaultModuleTag<7> >;

}

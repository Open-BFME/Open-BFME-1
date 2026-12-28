extern "C" void __identifier("??1RenderObjectDrawModuleInfo@FXParticleSystem@@UAE@XZ")() throw(...);
// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: RenderObjectDrawModuleTemplate destructor.

namespace FXParticleSystem
{

class RenderObjectDrawModuleInfoDtorShim
{
public:
	__forceinline void destroy() { union { void (*raw)(); void (RenderObjectDrawModuleInfoDtorShim::*call)(); } u; u.raw = __identifier("??1RenderObjectDrawModuleInfo@FXParticleSystem@@UAE@XZ"); (this->*u.call)(); }
};

extern "C" char __identifier("??_7?$CategoryModuleInfo@$05@FXParticleSystem@@6B@");
#define RenderObjectDrawCategory_vtbl4 __identifier("??_7?$CategoryModuleInfo@$05@FXParticleSystem@@6B@")
extern "C" char __identifier("??_7ModuleTemplate@FXParticleSystem@@6B@");
#define ModuleTemplate_vtbl0 __identifier("??_7ModuleTemplate@FXParticleSystem@@6B@")

class __declspec(novtable) RenderObjectDrawTemplateBase
{
public:
	__forceinline virtual ~RenderObjectDrawTemplateBase()
	{
		void *category = this ? (unsigned char *)this + 4 : 0;
		*(void **)category = &RenderObjectDrawCategory_vtbl4;
		*(void **)this = &ModuleTemplate_vtbl0;
	}
};

class __declspec(novtable) RenderObjectDrawModuleTemplate : public RenderObjectDrawTemplateBase
{
public:
	virtual ~RenderObjectDrawModuleTemplate();
};

// ??1RenderObjectDrawModuleTemplate@FXParticleSystem@@UAE@XZ
RenderObjectDrawModuleTemplate::~RenderObjectDrawModuleTemplate()
{
	void *info = this ? (unsigned char *)this + 8 : 0;
	((RenderObjectDrawModuleInfoDtorShim *)info)->destroy();
}

}

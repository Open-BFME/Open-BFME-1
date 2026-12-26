// cl: /DNDEBUG /MD /EHsc
// LightningDrawModuleTemplate destructor, retail 0x005D9130 (50 bytes), reached through ILT 0x00011A3B.
// The body stores only the base classes' vftables, at +0x08, +0x04 and +0x00.

// Retail vftables the dual-vtbl dtor stores. Referenced by their real
// decorated names so no linker alias is needed.
extern "C" void *__identifier("??_7BfmeBaseVUQ@@6B@")[];
extern "C" void *__identifier("??_7?$CategoryModuleInfo@$05@FXParticleSystem@@6B@")[];
extern "C" void *__identifier("??_7ModuleTemplate@FXParticleSystem@@6B@")[];

namespace FXParticleSystem
{

class __declspec(novtable) LightningDrawModuleTemplate
{
public:
	virtual ~LightningDrawModuleTemplate();
};

// ??1LightningDrawModuleTemplate@FXParticleSystem@@UAE@XZ
LightningDrawModuleTemplate::~LightningDrawModuleTemplate()
{
	unsigned char *info = this ? (unsigned char *)this + 8 : 0;
	*(volatile unsigned int *)info = (unsigned int)__identifier("??_7BfmeBaseVUQ@@6B@");

	unsigned char *base = this ? (unsigned char *)this + 4 : 0;
	*(volatile unsigned int *)base = (unsigned int)__identifier("??_7?$CategoryModuleInfo@$05@FXParticleSystem@@6B@");
	*(volatile unsigned int *)this = (unsigned int)__identifier("??_7ModuleTemplate@FXParticleSystem@@6B@");
}

}

// Retail 0x006BAEE0. The Win32 game-engine factory allocates the 0x24-byte
// W3DModuleFactory, runs ModuleFactory's constructor, and installs both
// derived vtable pointers for its multiple-inheritance layout.

class ModuleFactory
{
public:
    ModuleFactory();

private:
    unsigned char m_storage[0x20];
};

extern const void *g_0111CAAC[];
extern "C" void __cdecl __identifier("?handle@Rva006BAF50@@W7AEXXZ")();
extern "C" void __cdecl __identifier("?Rva00128F70@@YAXXZ")();
extern "C" void __cdecl __identifier("?name@Rva00128F80Named@@QBEPBDXZ")();
extern "C" void __cdecl __identifier("?visitAll@Rva00124C70Owner@@QAEXPAURva00124C70Visitor@@@Z")();
const void *g_0111CA98[4] =
{
	(const void *)&__identifier("?handle@Rva006BAF50@@W7AEXXZ"),
	(const void *)&__identifier("?Rva00128F70@@YAXXZ"),
	(const void *)&__identifier("?name@Rva00128F80Named@@QBEPBDXZ"),
	(const void *)&__identifier("?visitAll@Rva00124C70Owner@@QAEXPAURva00124C70Visitor@@@Z")
};

class W3DModuleFactory : public ModuleFactory
{
public:
    W3DModuleFactory() : ModuleFactory()
    {
        *(volatile unsigned int *)this = (unsigned int)g_0111CAAC;
        *(volatile unsigned int *)((unsigned char *)this + 0x08) = (unsigned int)g_0111CA98;
    }

private:
    unsigned char m_padding[4];
};

class Win32GameEngine
{
protected:
    virtual ModuleFactory *createModuleFactory();
};

ModuleFactory *Win32GameEngine::createModuleFactory()
{
    return new W3DModuleFactory;
}

// Globals this unit owns, read from the retail image.
extern "C" void __identifier("??_GGen_dtor_006baf60@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?init@W3DModuleFactory@@UAEXXZ")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?Rva00128F50Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?j_00038848@@YAXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);
// retail 0x0111CAAC: complete code-pointer table; every slot holds a matched function, next dword is zero or another table
extern const void *g_0111CAAC[9];
extern "C" void * __identifier("?g_0111CAAC@@3PAPBXA")[9] =
{
	(void *)__identifier("??_GGen_dtor_006baf60@@UAEPAXI@Z"),
	(void *)__identifier("?init@W3DModuleFactory@@UAEXXZ"),
	(void *)__identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ"),
	(void *)__identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ"),
	(void *)__identifier("?Rva00128F50Noop@@YAXXZ"),
	(void *)__identifier("?j_00038848@@YAXXZ"),
	(void *)__identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z"),
	(void *)__identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ"),
	(void *)__identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")
};

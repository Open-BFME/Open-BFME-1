// cl: /DNDEBUG /MD /GX- /O2 /Ob2

// Open-BFME5: DefaultModuleTemplate (ledger $06 / N=7) ctor
// Retail: shim construct then three vtbl stores at +0/+4/+8.

namespace FXParticleSystem
{

class DefaultModuleTemplate7CtorShim
{
public:
	void construct();
};

extern "C" void * const DefaultModuleTemplate6_vtbl0[4];
extern "C" void * const DefaultModuleTemplate6_vtbl4[1];
extern "C" void * const DefaultModuleTemplate6_vtbl8[4];

template <int N>
class DefaultModuleTemplate
{
public:
	DefaultModuleTemplate();

private:
	void *m_v0;
	void *m_v4;
	void *m_v8;
};

// MSVC mangles DefaultModuleTemplate<7> as @$06
template <int N>
DefaultModuleTemplate<N>::DefaultModuleTemplate()
{
	((DefaultModuleTemplate7CtorShim *)this)->construct();
	m_v0 = (char *)DefaultModuleTemplate6_vtbl0;
	m_v4 = (char *)DefaultModuleTemplate6_vtbl4;
	m_v8 = (char *)DefaultModuleTemplate6_vtbl8;
}

template DefaultModuleTemplate<7>::DefaultModuleTemplate();
}

// The tables below were only declared until now. Each slot is the matched function
// that the retail table reaches, directly or through its incremental-link entry.
// retail 0x0111101C, read from the retail image.
extern "C" void __identifier("??_E?$DefaultModuleTemplate@$06@FXParticleSystem@@UAEPAXI@Z")();
extern "C" int __cdecl _purecall(void);
extern "C" void __identifier("?writeINI@?$DefaultModuleTemplate@$06@FXParticleSystem@@UBEXAAVFile@@I@Z")();
extern "C" void * const DefaultModuleTemplate6_vtbl0[4] =
{
	(void *)&__identifier("??_E?$DefaultModuleTemplate@$06@FXParticleSystem@@UAEPAXI@Z"),
	(void *)&_purecall,
	(void *)&_purecall,
	(void *)&__identifier("?writeINI@?$DefaultModuleTemplate@$06@FXParticleSystem@@UBEXAAVFile@@I@Z"),
};

// retail 0x01111018, read from the retail image.
extern "C" int __cdecl _purecall(void);
extern "C" void * const DefaultModuleTemplate6_vtbl4[1] =
{
	(void *)&_purecall,
};

// retail 0x01111004, read from the retail image.
extern "C" void __identifier("?handle@Rva005DD150@@W7AEXXZ")();
extern "C" void __identifier("?LoadPostProcess@WindModuleInfo@FXParticleSystem@@UAEXXZ")();
extern "C" void __identifier("?GetSnapshotName@WindModuleInfo@FXParticleSystem@@UAEPBDXZ")();
extern "C" void __identifier("?DoXfer@WindModuleInfo@FXParticleSystem@@UAEXAAVXfer@@@Z")();
extern "C" void * const DefaultModuleTemplate6_vtbl8[4] =
{
	(void *)&__identifier("?handle@Rva005DD150@@W7AEXXZ"),
	(void *)&__identifier("?LoadPostProcess@WindModuleInfo@FXParticleSystem@@UAEXXZ"),
	(void *)&__identifier("?GetSnapshotName@WindModuleInfo@FXParticleSystem@@UAEPBDXZ"),
	(void *)&__identifier("?DoXfer@WindModuleInfo@FXParticleSystem@@UAEXAAVXfer@@@Z"),
};

// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: CategoryModuleTemplate (ledger $05 / N=6) empty dual-vtbl dtor.

extern "C" const void *bfmeVftCategoryModuleInfo6[];
#pragma comment(linker, "/alternatename:_bfmeVftCategoryModuleInfo6=??_7?$CategoryModuleInfo@$05@FXParticleSystem@@6B@")
extern "C" const void *bfmeVftModuleTemplate[];
#pragma comment(linker, "/alternatename:_bfmeVftModuleTemplate=??_7ModuleTemplate@FXParticleSystem@@6B@")

namespace FXParticleSystem
{

template <int Category>
class CategoryModuleTemplate
{
};

template <>
class __declspec(novtable) CategoryModuleTemplate<6>
{
public:
	virtual ~CategoryModuleTemplate();
};

// ??1?$CategoryModuleTemplate@$05@FXParticleSystem@@UAE@XZ
CategoryModuleTemplate<6>::~CategoryModuleTemplate()
{
	unsigned char *base = this ? (unsigned char *)this + 4 : 0;
	*(volatile unsigned int *)base = (unsigned int)bfmeVftCategoryModuleInfo6;
	*(volatile unsigned int *)this = (unsigned int)bfmeVftModuleTemplate;
}

}

// BaseY005E7620Ctor.cpp unwinds its composite base at 0x005E9B90, which
// WideSlotSetup.cpp matches under another name.
class MatchedBodyView {};
extern "C" void __identifier( "?setup@Rva005E9B90@@QAEXXZ" )() throw( ... );

class __declspec( novtable ) BaseY005FFBB0Composite
{
public:
	virtual ~BaseY005FFBB0Composite();
};

// ??1BaseY005FFBB0Composite@@UAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
BaseY005FFBB0Composite::~BaseY005FFBB0Composite()
{
	union { void ( *symbol )(); void ( MatchedBodyView::*member )(); } call;
	call.symbol = &__identifier( "?setup@Rva005E9B90@@QAEXXZ" );
	( ( ( MatchedBodyView * )( void * )this )->*call.member )();
}

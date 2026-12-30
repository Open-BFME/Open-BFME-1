// cl: /DNDEBUG /MD /O2
extern "C" void *__identifier( "??_7Rva007E9020Item@@6B@" );
extern "C" void *__identifier( "??_7Rva0063A8D0@@6B@" );
extern void *g_bfmeRva0112B2B8Vt;
extern void *g_bfme5VtD;
extern void *g_bfme5VtE;

class Rva007F4210Object
{
public:
    Rva007F4210Object(void *payload);

    void *m_vptr;
    void *m_secondaryVptr;
    void *m_payload;
    void *m_trailingVptr;
};

// ??0Rva007F4210Object@@QAE@PAX@Z
// Open BFME 2: Code/GameEngine/Source/Common/BfmeMakeBZA.cpp.
Rva007F4210Object::Rva007F4210Object(void *payload)
{
    *(void *volatile *)&m_secondaryVptr = &__identifier( "??_7Rva007E9020Item@@6B@" );
    *(void *volatile *)&m_payload = payload;
    *(void *volatile *)&m_trailingVptr = &__identifier( "??_7Rva0063A8D0@@6B@" );
    *(void *volatile *)&m_vptr = &g_bfmeRva0112B2B8Vt;
    *(void *volatile *)&m_secondaryVptr = &g_bfme5VtD;
    *(void *volatile *)&m_trailingVptr = &g_bfme5VtE;
}

// retail 0x0112B2B0, read from the retail image.
extern "C" void __identifier("?run@Rva007F4440Runner@@UAEXHHH@Z")();
extern "C" void * const __identifier("?g_bfme5VtE@@3PAXA")[1] =
{
	(void *)&__identifier("?run@Rva007F4440Runner@@UAEXHHH@Z"),
};

// retail 0x0112B2B4, read from the retail image.
extern "C" void __identifier("?get@Rva007E9040DwordField@@QBEHXZ")();
extern "C" void * const __identifier("?g_bfme5VtD@@3PAXA")[1] =
{
	(void *)&__identifier("?get@Rva007E9040DwordField@@QBEHXZ"),
};

// retail 0x0112B2B8, read from the retail image.
extern "C" void __identifier("??_GGen007F47E0@@UAEPAXI@Z")();
extern "C" void __identifier("?bfmeFetch@Gen_007f4370@@QAEHXZ")();
extern "C" void __identifier("?lookup@Rva007F4380@@QAEPAURva007E9A50Entry@@PAVRva007E8810Message@@@Z")();
extern "C" void __identifier("?bfmeRegisterZC@BfmeOwnerZC@@QAEXXZ")();
extern "C" void __identifier("?Rva007F4240@@YGXPAVRva007E8810Message@@PBD111111@Z")();
extern "C" void __identifier("?Rva007F4340@@YGXPAVRva007E8810Message@@@Z")();
extern "C" void __identifier("?Rva007F4310@@YGXPAVRva007E8810Message@@@Z")();
extern "C" void * const __identifier("?g_bfmeRva0112B2B8Vt@@3PAXA")[7] =
{
	(void *)&__identifier("??_GGen007F47E0@@UAEPAXI@Z"),
	(void *)&__identifier("?bfmeFetch@Gen_007f4370@@QAEHXZ"),
	(void *)&__identifier("?lookup@Rva007F4380@@QAEPAURva007E9A50Entry@@PAVRva007E8810Message@@@Z"),
	(void *)&__identifier("?bfmeRegisterZC@BfmeOwnerZC@@QAEXXZ"),
	(void *)&__identifier("?Rva007F4240@@YGXPAVRva007E8810Message@@PBD111111@Z"),
	(void *)&__identifier("?Rva007F4340@@YGXPAVRva007E8810Message@@@Z"),
	(void *)&__identifier("?Rva007F4310@@YGXPAVRva007E8810Message@@@Z"),
};

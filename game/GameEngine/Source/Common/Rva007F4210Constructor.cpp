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

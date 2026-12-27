// cl: /DNDEBUG /MD /O2 /EHsc
// Scratch reconstruction of retail 0x003C83E0. Callees carry their
// ledger names; this method's lexical spelling remains unknown.

struct Rva003C83E0Pair { int first, second; };
class LivingWorldRegion;

class Rva003C83E0Campaign
{
public:
    char m_pad00[0x1c];
    unsigned char m_at1C;
    char m_pad1D[3];
    Rva003C83E0Pair m_pair;
};

class Rva003C83E0State { };
class Rva003C83E0Gate { };
class Rva003C83E0ResetSink { };

// The canonical global at 0x012F1028 (EA's "TheLivingWorldLogic", defined in
// game/GameEngine/Source/GameLogic/LivingWorld/LivingWorldLogic.cpp). This TU
// views it through the local Rva003C83E0Campaign struct above.
class LivingWorldLogic;
extern LivingWorldLogic *TheLivingWorldLogic;

static __forceinline Rva003C83E0Campaign *glo012F1028()
{
    return (Rva003C83E0Campaign *)TheLivingWorldLogic;
}
// Existing singleton definitions at 0x012F7048, 0x012F706C and 0x012F4B98.
class Rva006092D0State;
class LivingWorldManager;
class Rva002EECE0;
extern Rva006092D0State *g_rva012F7048LivingWorld;
extern LivingWorldManager *TheLivingWorldManager;
// Retail 0x012F4B98 is ?TheAptPalantir@@3PAVAptPalantir@@A (data_rows.csv,
// GUI/AptPalantirConstructor.cpp); g_rva002eece0 was only a pin.
class AptPalantir;
extern AptPalantir *TheAptPalantir;
#define g_rva002eece0 ( *(Rva002EECE0 **)&TheAptPalantir )

extern "C" void __identifier("?bfmeDisabled@Gen_00609320@@QBEHXZ")();
extern "C" void __identifier("?anyReady@Rva003BD830Owner@@QBE_NXZ")();
extern "C" void __identifier("?isOpen@Rva0060D480CampaignGate@@QBE_NXZ")();
extern "C" void __identifier("?allowed@Rva003BDEC0@@QAE_NXZ")();
extern "C" void __identifier("?rva003C8300@LivingWorldRegionManager@@QAEPAVLivingWorldRegion@@PBUICoord2D@@@Z")();
extern "C" void __identifier("?update@Rva003C6200Owner@@QAEXPAVRva003C6200Item@@_N@Z")();
extern "C" void __identifier("?invoke@Rva00594000@@QAEXPAX@Z")();

template<class Owner> static __forceinline bool callFlag(
    Owner *owner, void (*target)())
{
    typedef bool (Owner::*Method)() const;
    union { void (*plain)(); Method member; } route;
    route.plain = target;
    return (owner->*route.member)();
}

class LivingWorldRegionManager
{
public:
    void rva003C83E0(int force);
private:
    char m_pad00[0x40];
    LivingWorldRegion *m_current;
    int m_count;
};

static __forceinline LivingWorldRegion *callRegionLookup(
    LivingWorldRegionManager *owner, const Rva003C83E0Pair *pair)
{
    typedef LivingWorldRegion *(LivingWorldRegionManager::*Method)(
        const Rva003C83E0Pair *);
    union { void (*plain)(); Method member; } route;
    route.plain = __identifier("?rva003C8300@LivingWorldRegionManager@@QAEPAVLivingWorldRegion@@PBUICoord2D@@@Z");
    return (owner->*route.member)(pair);
}

static __forceinline void callResetSink(Rva003C83E0ResetSink *sink)
{
    typedef void (Rva003C83E0ResetSink::*Method)(int);
    union { void (*plain)(); Method member; } route;
    route.plain = __identifier("?invoke@Rva00594000@@QAEXPAX@Z");
    (sink->*route.member)(0);
}

void LivingWorldRegionManager::rva003C83E0(int force)
{
    if (callFlag((Rva003C83E0State *)g_rva012F7048LivingWorld, __identifier("?bfmeDisabled@Gen_00609320@@QBEHXZ"))
        || callFlag(glo012F1028(), __identifier("?anyReady@Rva003BD830Owner@@QBE_NXZ")))
        return;

    Rva003C83E0Pair pair = glo012F1028()->m_pair;
    if (callFlag((Rva003C83E0Gate *)TheLivingWorldManager, __identifier("?isOpen@Rva0060D480CampaignGate@@QBE_NXZ"))
        && callFlag(glo012F1028(), __identifier("?allowed@Rva003BDEC0@@QAE_NXZ")))
    {
        if (!glo012F1028()->m_at1C)
            return;

        typedef void (LivingWorldRegionManager::*Update)(LivingWorldRegion *, int);
        union { void (*plain)(); Update member; } target;
        target.plain = __identifier("?update@Rva003C6200Owner@@QAEXPAVRva003C6200Item@@_N@Z");
        (this->*target.member)(callRegionLookup(this, &pair), force);
        return;
    }

    if (m_current != 0)
    {
        callResetSink((Rva003C83E0ResetSink *)g_rva002eece0);
        m_current = 0;
        m_count = 0;
    }
}

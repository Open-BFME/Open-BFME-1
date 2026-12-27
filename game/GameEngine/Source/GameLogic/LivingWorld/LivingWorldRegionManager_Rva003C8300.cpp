// cl: /Igame/Libraries/Source/WWVegas/WWLib
// Retail 0x003C8300, 46 bytes. The matched 0x003C8160 callee receives this
// manager and returns a LivingWorldRegion pointer. Retail forwards that EAX
// unchanged; 0x003C83E0 consumes it as the next update's item argument.

#include "../../../../Libraries/Include/Lib/Coord3D.h"

struct ICoord2D { int first, second; };
class LivingWorldRegion;

class Rva003C8300State
{
public:
    virtual void slot00(); virtual void slot01(); virtual void slot02();
    virtual void slot03(); virtual void slot04(); virtual void slot05();
    virtual void slot06(); virtual void slot07();
    virtual void slot08(const ICoord2D *pair, Coord3D *out);
};

class Rva006092D0State;
extern Rva006092D0State *g_rva012F7048LivingWorld;

class LivingWorldRegionManager
{
public:
    LivingWorldRegion *rva003C8300(const ICoord2D *pair);
};

extern "C" void __identifier("?rva003C8160@LivingWorldRegionManager@@QAEPAVLivingWorldRegion@@PAUCoord3D@@@Z")() throw(...);

// The retail call is to this existing ILT, not directly to 0x003C8160.
// Its target's pointer return and Coord3D* argument are independently matched.
static __forceinline LivingWorldRegion *callRegionLookup(
    LivingWorldRegionManager *manager, Coord3D *position)
{
    typedef LivingWorldRegion *(LivingWorldRegionManager::*Lookup)(Coord3D *);
    union { void (*plain)(); Lookup member; } route;
    route.plain = __identifier("?rva003C8160@LivingWorldRegionManager@@QAEPAVLivingWorldRegion@@PAUCoord3D@@@Z");
    return (manager->*route.member)(position);
}

LivingWorldRegion *LivingWorldRegionManager::rva003C8300(
    const ICoord2D *pair)
{
    Coord3D position;
    reinterpret_cast<Rva003C8300State *>(
        g_rva012F7048LivingWorld)->slot08(pair, &position);
    return callRegionLookup(this, &position);
}

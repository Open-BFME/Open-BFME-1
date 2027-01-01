// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
#include "AptValue/AptString.h"

// RVA 0x008AB0E0: slot 10 of the AptString table (VA 0x011367C8), the
// string's member lookup. The key is hashed through the string-method table
// Rva008A9710; id 1 returns the owner's name length as a pooled integer, ids
// 2..13 lazily build and cache one native callable (0x24 bytes, constructor
// 0x00899FC0) per string method: the callbacks 0x008A9E20..0x008AAFD0.
// The body never reads this. Evidence:
// targets/game/reverse/identity_evidence/aptvalue-layout.md.
// The name string. EAStringC's own destructor is not forced inline and this
// body is too large for the compiler to expand it unasked; retail has it
// expanded.
class Rva8CD130String {
public:
    __forceinline Rva8CD130String() {
        m_data = sharedEmptyString012D5298();
        ++m_data->refCount;
    }
    __forceinline ~Rva8CD130String() {
        EAStringData *old = m_data;
        if (--old->refCount == 0) g_rva01337A30AllocPair->free(old);
    }
    EAStringData *m_data;
};
class Rva8CD130Value { public: void getName(Rva8CD130String *output); };

struct R4Word { const char *name; int id; };
const R4Word *Rva008A9710(const char *, unsigned);
void *Rva00897640(unsigned);
class Rva00897670HeaderedDelete { public: static void operator delete(void *, unsigned); };
class Rva00899FC0 : public Rva00897670HeaderedDelete {
public:
    static void *operator new(unsigned n);
    __declspec(noinline) Rva00899FC0(int);
    void *vtable;
    unsigned flags;
    char field08[0x18];
    int field20;
};
// The defining declaration of this class lives in
// game/GameEngine/Source/Common/Rva008A98B0ReleaseAll.cpp (no header covers it);
// the layout members this TU needs are TU-local extensions of that name.
class Rva008A98B0Releasable {
public:
    virtual void slot00();
    virtual void slot04();
    unsigned flags;
};
// The twelve string-method callbacks, by retail VA.
extern "C" void __identifier("?rva008A9E20CodepointStringValue@@YAPAVAptString@@PAVAptValue@@@Z")();
#define Va00CA9E20 __identifier("?rva008A9E20CodepointStringValue@@YAPAVAptString@@PAVAptValue@@@Z")
extern "C" void __identifier("?rva008A9F70CodepointStringValue@@YAPAVAptString@@PAVAptValue@@@Z")();
#define Va00CA9F70 __identifier("?rva008A9F70CodepointStringValue@@YAPAVAptString@@PAVAptValue@@@Z")
extern "C" void __identifier("?rva008AA130@@YAPAURva008C3B60Node@@PAVBfmeHostEAW@@H@Z")();
#define Va00CAA130 __identifier("?rva008AA130@@YAPAURva008C3B60Node@@PAVBfmeHostEAW@@H@Z")
extern "C" void __identifier("?rva008AA2B0@@YAPAURva008C3B60Node@@HH@Z")();
#define Va00CAA2B0 __identifier("?rva008AA2B0@@YAPAURva008C3B60Node@@HH@Z")
extern "C" void __identifier("?findStringValue008A9C30@@YAPAUAptInteger@@PAVRva8CD130Value@@H@Z")();
#define Va00CA9C30 __identifier("?findStringValue008A9C30@@YAPAUAptInteger@@PAVRva8CD130Value@@H@Z")
extern "C" void __identifier("?Rva008A99C0Get@@YAPAVAptValue@@XZ")();
#define Va00CA99C0 __identifier("?Rva008A99C0Get@@YAPAVAptValue@@XZ")
extern "C" void __identifier("?sliceValue008AA420@@YAPAVAptString@@PAVRva8CD130Value@@H@Z")();
#define Va00CAA420 __identifier("?sliceValue008AA420@@YAPAVAptString@@PAVRva8CD130Value@@H@Z")
extern "C" void __identifier("?rva008AA650StringSplit@@YAPAXPAVRva8CD130Value@@H@Z")();
#define Va00CAA650 __identifier("?rva008AA650StringSplit@@YAPAXPAVRva8CD130Value@@H@Z")
extern "C" void __identifier("?substringValue008AAB20@@YAPAVAptString@@PAVRva8CD130Value@@H@Z")();
#define Va00CAAB20 __identifier("?substringValue008AAB20@@YAPAVAptString@@PAVRva8CD130Value@@H@Z")
extern "C" void __identifier("?substringBoundsValue008AACF0@@YAPAVAptString@@PAVRva8CD130Value@@H@Z")();
#define Va00CAACF0 __identifier("?substringBoundsValue008AACF0@@YAPAVAptString@@PAVRva8CD130Value@@H@Z")
extern "C" void __identifier("?rva8AAEC0MakeString@@YAPAVAptString@@PAVBfmeE1233@@@Z")();
#define Va00CAAEC0 __identifier("?rva8AAEC0MakeString@@YAPAVAptString@@PAVBfmeE1233@@@Z")
extern "C" void __identifier("?rva008AAFD0Make@@YAPAVAptString@@PAVBfmeE1233@@@Z")();
#define Va00CAAFD0 __identifier("?rva008AAFD0Make@@YAPAVAptString@@PAVBfmeE1233@@@Z")

// Retail 0x01337AC8..0x01337AF4: one cached callable per string method.
// These are the twelve release-loop slots released by
// ?rva008A98B0ReleaseAll@@YAXXZ, so they carry its defining names.
extern Rva008A98B0Releasable *g_rva008A98B0_0;
extern Rva008A98B0Releasable *g_rva008A98B0_1;
extern Rva008A98B0Releasable *g_rva008A98B0_2;
extern Rva008A98B0Releasable *g_rva008A98B0_3;
extern Rva008A98B0Releasable *g_rva008A98B0_4;
extern Rva008A98B0Releasable *g_rva008A98B0_5;
extern Rva008A98B0Releasable *g_rva008A98B0_6;
extern Rva008A98B0Releasable *g_rva008A98B0_7;
extern Rva008A98B0Releasable *g_rva008A98B0_8;
extern Rva008A98B0Releasable *g_rva008A98B0_9;
extern Rva008A98B0Releasable *g_rva008A98B0_10;
extern Rva008A98B0Releasable *g_rva008A98B0_11;

#define CACHED_METHOD(cache, callback) \
    if (!cache) { \
        cache = (Rva008A98B0Releasable *)new Rva00899FC0((int)callback); \
        cache->flags = (cache->flags & 0xffffc07f) | 0x40; \
        cache->slot00(); \
    } \
    return (int)cache;

int AptString::slotAt28(int ownerValue, int keyValue)
{
    Rva8CD130Value *owner = (Rva8CD130Value *)ownerValue;
    const EAStringC *key = (const EAStringC *)keyValue;
    if (owner) {
        const R4Word *word = Rva008A9710((char *)key->data + 8, key->data->size);
        if (word) {
            switch (word->id) {
            case 1: {
                Rva8CD130String name;
                owner->getName(&name);
                return (int)AptInteger::createInline(((EAStringC *)&name)->bfmeUtf8Length());
            }
            case 2: CACHED_METHOD(g_rva008A98B0_0, Va00CA9E20)
            case 3: CACHED_METHOD(g_rva008A98B0_1, Va00CA9F70)
            case 4: CACHED_METHOD(g_rva008A98B0_2, Va00CAA130)
            case 5: CACHED_METHOD(g_rva008A98B0_3, Va00CAA2B0)
            case 6: CACHED_METHOD(g_rva008A98B0_4, Va00CA9C30)
            case 7: CACHED_METHOD(g_rva008A98B0_5, Va00CA99C0)
            case 8: CACHED_METHOD(g_rva008A98B0_6, Va00CAA420)
            case 9: CACHED_METHOD(g_rva008A98B0_7, Va00CAA650)
            case 10: CACHED_METHOD(g_rva008A98B0_8, Va00CAAB20)
            case 11: CACHED_METHOD(g_rva008A98B0_9, Va00CAACF0)
            case 12: CACHED_METHOD(g_rva008A98B0_10, Va00CAAEC0)
            case 13: CACHED_METHOD(g_rva008A98B0_11, Va00CAAFD0)
            }
        }
    }
    return 0;
}

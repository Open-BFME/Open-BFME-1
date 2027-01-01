// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// RVA 008C3F10, 701B: thiscall; one byte-tested stack argument; ret4.
// Layout/ABI: docs/analysis/0x008cf740.md plus full retail instruction stream.
class BfmeRef008A4B20;
class BfmePtrTable64_008A4B20 { public: int remove(BfmeRef008A4B20 *); };
#include "AptAnimationPoolData.h"
class BfmeNode1220 { public: int bfmeTest1220(int *,int); };
class BfmeNodeDX { public: bool bfmeEmit1281(int,void *,int); };
class BfmeD1046 { public: void bfmeReset1046(int); };
class AptCIH;
AptCIH *Rva008930C0AptLookup(int);
// Retail 0x013377F8: the load tracker; only its drop member (0x00896FF0) is called here.
class BfmeTracker4310 { public: void bfmeDrop(AptCIH *); };
class Rva00896AF0Tracker;
extern Rva00896AF0Tracker *g_bfmeTracker4310;
class BfmeNodeEA;
void __cdecl bfmeUnlink(BfmeNodeEA *);   // retail 0x008BD280
struct State008C3F10 {
    virtual void slot00(); virtual void slot04(int); virtual void slot08();
};
class Rva008CF740Value;
class Rva008CF740 {
public:
    void run(Rva008CF740Value *,Rva008CF740Value *,int);
    int field00; int field04; AptCIH **field08;
};
struct Registry008C3F10 {
    int field00,field04; AptCIH **field08;
template<class V> __forceinline void append(V *value) {
    int capacity=field00;
    int count=field04;
    int *pcount=&field04;
    if (count>=capacity) value->field04 &= ~0x40000000u;
    else { field08[count]=value; ++*pcount; }
}
};
struct Manager008C3F10 {
    char gap00[0xc]; AptCIH **field0C; int field10;
    char gap14[0x125c-0x14]; AptCIH *field125C,*field1260;
    char gap1264[8]; AptCIH *field126C;
    void remove008A1C20(AptCIH *);
};
// Retail 0x013377D8: use the existing data owner; retain the local pointee view.
extern struct BfmePickWorld1284 *gpPool;
class AptValue;
extern AptValue *g_bfmeFallbackDB;
extern unsigned char g_bfmeDispatchEnabled1281;
extern Registry008C3F10 *g_registry01337814;
// Retail's object at 0x01338748 is the Apt stack, defined by Rva00C6DCC0StaticInit.cpp
// as `struct Rva008AE770Stack` and exported as ?Rva008AE770TheStack@@3U....  MSVC 7.1
// mangles a global's class type 3V for `class` but 3U for `struct`, so the global is
// declared under its defining type.  Only the hub's `run` member is called here and
// ?run@Rva008CF740@@ is retail's name for it, so the object stays reached through the
// Rva008CF740 view: only the address-of spelling changes.
struct Rva008AE770Stack;
extern struct Rva008AE770Stack Rva008AE770TheStack;
extern "C" int bfmeObjDAE[178];
class AptCIH {
public:
    virtual void slot00(); virtual void slot04(); virtual void slot08();
    virtual void slot0C(); virtual void slot10(); virtual void slot14();
    virtual void slot18(); virtual void slot1C(); virtual void slot20(int);
    unsigned field04; char gap08[0x48]; State008C3F10 *field50;
    char gap54[0xc]; unsigned field60;
    __forceinline unsigned char invalid() const { return (unsigned char)~(field04>>15)&1; }
    __forceinline bool isKind(unsigned k) const {
        unsigned f=field04; return (f&0x3f)==k && !((unsigned char)~(f>>15)&1);
    }
    __forceinline unsigned char marked() const { return (field04>>30)&1; }
    void ClearCIH(char mode);
    void Remove();
};
void AptCIH::ClearCIH(char mode) {
    if ((field60&0xc0000)==0x40000 || invalid()) return;
    ((Rva008A0E00Owner *)((char *)reinterpret_cast<Manager008C3F10 *>(gpPool)+0x14))->remove(this);
    ((Rva008A0E00Owner *)((char *)reinterpret_cast<Manager008C3F10 *>(gpPool)+0xa28))->remove(this);
    if (reinterpret_cast<Manager008C3F10 *>(gpPool)->field125C==this) reinterpret_cast<Manager008C3F10 *>(gpPool)->field125C=(AptCIH *)g_bfmeFallbackDB;
    if (reinterpret_cast<Manager008C3F10 *>(gpPool)->field1260==this) reinterpret_cast<Manager008C3F10 *>(gpPool)->field1260=(AptCIH *)g_bfmeFallbackDB;
    ((BfmePtrTable64_008A4B20 *)((char *)reinterpret_cast<Manager008C3F10 *>(gpPool)+0x820))->remove((BfmeRef008A4B20 *)this);
    if (g_bfmeDispatchEnabled1281)
        ((BfmePtrTable64_008A4B20 *)((char *)reinterpret_cast<Manager008C3F10 *>(gpPool)+0x924))->remove((BfmeRef008A4B20 *)this);
    ((AptAnimationPoolData *)reinterpret_cast<Manager008C3F10 *>(gpPool))->removeFromBIL((BfmeItemHH *)this);
    for (int i=0;i<reinterpret_cast<Manager008C3F10 *>(gpPool)->field10;++i) {
        if (reinterpret_cast<Manager008C3F10 *>(gpPool)->field0C[i]==this) {
            reinterpret_cast<Manager008C3F10 *>(gpPool)->field0C[i]->slot04();
            reinterpret_cast<Manager008C3F10 *>(gpPool)->field0C[i]=reinterpret_cast<Manager008C3F10 *>(gpPool)->field0C[reinterpret_cast<Manager008C3F10 *>(gpPool)->field10-1];
            --reinterpret_cast<Manager008C3F10 *>(gpPool)->field10;
        }
    }
    if (isKind(18)) reinterpret_cast<Manager008C3F10 *>(gpPool)->remove008A1C20(this);
    if (field50) {
        if (mode==1) {
            if (isKind(13)) {
                ((BfmeNodeDX *)this)->bfmeEmit1281(4,0,0);
                AptCIH *value=(AptCIH *)((BfmeNode1220 *)this)->bfmeTest1220(&bfmeObjDAE[117],0);
                if (value && (value->field04&0x8000) && value->isKind(10)) {
                    ((Rva008CF740 *)&Rva008AE770TheStack)->run((Rva008CF740Value *)this,(Rva008CF740Value *)value,0);
                    AptCIH *top=((Rva008CF740 *)&Rva008AE770TheStack)->field08[((Rva008CF740 *)&Rva008AE770TheStack)->field00-1];
                    if (!top->marked()) top->slot04();
                    --((Rva008CF740 *)&Rva008AE770TheStack)->field00;
                }
            }
            field50->slot00();
            field50->slot08();
        }
        if ((int)(field60&0xffff)>0 && isKind(18) && this!=Rva008930C0AptLookup(0)) {
            if (g_registry01337814->field04<g_registry01337814->field00) {
                ((BfmeD1046 *)((char *)field50+0x24))->bfmeReset1046(1);
                field60 &= ~0x10000u;
                slot20(0);
                field04 |= 0x40000000;
                g_registry01337814->append(this);
                field60=(field60&~0x80000u)|0x40000;
                return;
            }
            field60=(field60&~0x40000u)|0x80000;
        }
        field04 &= 0xffffc03f;
        if (field50) field50->slot04(1);
        field50=0;
    }
    field60 &= ~0x10000u;
    slot20(0);
}

// RVA 008C4310, 111B: EA name from the BFME 1 WorldBuilder label (ea_evidence.csv, chain).
void AptCIH::Remove() {
    ((BfmeTracker4310 *)g_bfmeTracker4310)->bfmeDrop(this);
    Manager008C3F10 *pool=reinterpret_cast<Manager008C3F10 *>(gpPool);
    if (pool->field126C==this) {
        pool->field126C->slot04();
        reinterpret_cast<Manager008C3F10 *>(gpPool)->field126C=0;
    }
    ClearCIH(1);
    unsigned packed=*(unsigned short *)((char *)this+6)&0xfff;
    if (packed>1) {
        bfmeUnlink((BfmeNodeEA *)this);
        if ((field60&0xc0000)==0) field04 &= 0xffff7fff;
    }
    slot04();
}

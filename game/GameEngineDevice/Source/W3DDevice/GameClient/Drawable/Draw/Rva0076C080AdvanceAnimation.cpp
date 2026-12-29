// ?advanceAnimation@Rva0076C080@@QAEXXZ
// cl: /O2 /Ob2 /DNDEBUG /MD /EHsc /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Igame/Libraries/Source/WWVegas/WW3D2 /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug
// stlport
// BFME model-draw animation step (Zero Hour twin: the animation half of W3DModelDraw::doDrawModule).
// Distance fade, per-track frame advance and the transition/idle restart; owner layout is address-derived.
#define __PLACEMENT_VEC_NEW_INLINE
#include "wwmath.h"
#include "ww3d.h"
#include <stddef.h>
#include "hanim.h"
#include <algorithm>
#include <vector>
#include "ascii_string.h"
#pragma intrinsic(sqrt, fabs)
typedef unsigned int U32;
struct Coord0076C080 { float x,y,z; };
class Render0076C080 { public:
    virtual void slot00();
    virtual void slot04();
    virtual void slot08();
    virtual int classID();
    virtual void slot10();
    virtual void slot14();
    virtual void slot18();
    virtual void slot1C();
    virtual void slot20();
    virtual void slot24();
    virtual void slot28();
    virtual void slot2C();
    virtual void slot30();
    virtual void slot34();
    virtual void slot38();
    virtual void slot3C();
    virtual void slot40();
    virtual void slot44();
    virtual void slot48();
    virtual void slot4C();
    virtual void slot50();
    virtual void slot54();
    virtual void slot58();
    virtual void opacity(float);
    virtual void slot60();
    virtual void slot64();
    virtual void slot68();
    virtual void slot6C();
    virtual void slot70();
    virtual void slot74();
    virtual void slot78();
    virtual void slot7C();
    virtual void slot80();
    virtual void slot84();
    virtual void slot88();
    virtual void slot8C();
    virtual void slot90();
    virtual void slot94();
    virtual void slot98();
    virtual void slot9C();
    virtual void slotA0();
    virtual void slotA4();
    virtual void slotA8();
    virtual void slotAC();
    virtual void slotB0();
    virtual void slotB4();
    virtual void slotB8();
    virtual void slotBC();
    virtual void slotC0();
    virtual void slotC4();
    virtual void slotC8();
    virtual void slotCC();
    virtual void slotD0();
    virtual void slotD4();
    virtual void slotD8();
    virtual void slotDC();
    virtual void slotE0();
    virtual void slotE4();
    virtual void slotE8();
    virtual void slotEC();
    virtual void slotF0();
    virtual void slotF4();
    virtual void slotF8();
    virtual void slotFC();
    virtual void slot100();
    virtual void slot104();
    virtual void slot108();
    virtual void slot10C();
    virtual void slot110();
    virtual void slot114();
    virtual void slot118();
    virtual void slot11C();
    virtual void slot120();
    virtual void slot124();
    virtual void slot128();
    virtual void slot12C();
    virtual void slot130();
    virtual void slot134();
    virtual void slot138();
    virtual void slot13C();
    virtual void slot140();
    virtual void slot144();
    virtual void slot148();
    virtual void slot14C();
    virtual void slot150();
    virtual void slot154();
    virtual void slot158();
    virtual void slot15C();
    virtual void slot160();
    virtual void slot164();
    virtual void slot168();
    virtual void slot16C();
    virtual void slot170();
    virtual void slot174();
    virtual void slot178();
    virtual void slot17C();
    virtual void slot180();
    virtual void slot184();
    virtual void slot188();
    virtual void slot18C();
    virtual void hidden(int);
};
class Anim0076C080 { public:
    virtual void slot00();
    virtual void slot04();
    virtual void slot08();
    virtual void slot0C();
    virtual int frames();
    virtual float rate();
};
class View0076C080 { public:
    virtual void slot00();
    virtual void slot04();
    virtual void slot08();
    virtual void slot0C();
    virtual void slot10();
    virtual void slot14();
    virtual void slot18();
    virtual void slot1C();
    virtual void slot20();
    virtual void slot24();
    virtual void slot28();
    virtual void slot2C();
    virtual void slot30();
    virtual void slot34();
    virtual void slot38();
    virtual void slot3C();
    virtual void slot40();
    virtual void slot44();
    virtual void slot48();
    virtual void slot4C();
    virtual void slot50();
    virtual void slot54();
    virtual void slot58();
    virtual void slot5C();
    virtual void slot60();
    virtual void slot64();
    virtual void slot68();
    virtual void slot6C();
    virtual void slot70();
    virtual void slot74();
    virtual void slot78();
    virtual void slot7C();
    virtual void slot80();
    virtual void slot84();
    virtual void slot88();
    virtual void slot8C();
    virtual void slot90();
    virtual void slot94();
    virtual void slot98();
    virtual void slot9C();
    virtual void slotA0();
    virtual void slotA4();
    virtual void slotA8();
    virtual void slotAC();
    virtual void slotB0();
    virtual void slotB4();
    virtual void slotB8();
    virtual void slotBC();
    virtual void slotC0();
    virtual void slotC4();
    virtual void slotC8();
    virtual void slotCC();
    virtual void slotD0();
    virtual void slotD4();
    virtual void slotD8();
    virtual void slotDC();
    virtual void slotE0();
    virtual void slotE4();
    virtual void slotE8();
    virtual void slotEC();
    virtual void slotF0();
    virtual void slotF4();
    virtual void slotF8();
    virtual void slotFC();
    virtual void slot100();
    virtual void slot104();
    virtual void slot108();
    virtual void slot10C();
    virtual void slot110();
    virtual void slot114();
    virtual const Coord0076C080* position();
};
class Interface0076C080 { public:
    virtual void slot00();
    virtual void slot04();
    virtual void slot08();
    virtual void slot0C();
    virtual void slot10();
    virtual void slot14();
    virtual void slot18();
    virtual void slot1C();
    virtual void slot20();
    virtual void slot24();
    virtual void slot28();
    virtual void slot2C();
    virtual void slot30();
    virtual void slot34();
    virtual void slot38();
    virtual void slot3C();
    virtual void slot40();
    virtual void slot44();
    virtual void slot48();
    virtual void slot4C();
    virtual void slot50();
    virtual void slot54();
    virtual void slot58();
    virtual void slot5C();
    virtual void slot60();
    virtual void slot64();
    virtual void slot68();
    virtual void pause(bool);
};

extern "C" void __identifier("?get@BFMERopeDrawableGetPositionShim@@QBEPBUCoord3D@@XZ")() throw(...);
class Coord3D;
class BFMERopeDrawableGetPositionShim { public: __forceinline const Coord3D*get() const
 {
 	union { void (*symbol)(); const Coord3D* (BFMERopeDrawableGetPositionShim::*member)() const; } call;
 	call.symbol = &__identifier("?get@BFMERopeDrawableGetPositionShim@@QBEPBUCoord3D@@XZ");
 	return (this->*call.member)();
 } };
class BfmeThing923B { public: void bfmeGo923B(char); };
class Gen_004181B0 { public: bool bfmeAllows(bool) const; };
class BfmeHostESC { public: void bfmeSendESC(void*,int); };
class Gen_00208330 { public: unsigned char bfmeAny() const; };
// Visible here because the caller 0x00765FB0 depends on what this body leaves untouched.
inline __declspec(noinline) unsigned char Gen_00208330::bfmeAny() const
{
	for (unsigned int i = 0; i < 10; ++i)
	{
		if (((const int *)this)[i])
			return 1;
	}
	return 0;
}
extern "C" void __identifier("?select@Select0076B800@@QAE_NPAUState0076B800@@_NH@Z")() throw(...);
struct BfmeRecord6BE90;
class BfmeRecordHook6BE90 { public: __forceinline void bfmeSelect6BE90( BfmeRecord6BE90*a1, int a2, int a3 )
 {
 	union { void (*symbol)(); void (BfmeRecordHook6BE90::*member)( BfmeRecord6BE90*, int, int ); } call;
 	call.symbol = &__identifier("?select@Select0076B800@@QAE_NPAUState0076B800@@_NH@Z");
 	(this->*call.member)( a1, a2, a3 );
 } };
struct State0076C080;
template<int N> class BitFlags;
extern "C" void __identifier("?rva00765DC0@W3DModelDrawModuleData@@QBEPBUModelConditionInfo@@ABV?$BitFlags@$0HF@@@@Z")() throw(...);
struct RvaModelConditionInfo;
class RvaModuleData { public: __forceinline const RvaModelConditionInfo*findByCondition( const BitFlags<117>&a1 ) const
 {
 	union { void (*symbol)(); const RvaModelConditionInfo* (RvaModuleData::*member)( const BitFlags<117>& ) const; } call;
 	call.symbol = &__identifier("?rva00765DC0@W3DModelDrawModuleData@@QBEPBUModelConditionInfo@@ABV?$BitFlags@$0HF@@@@Z");
 	return (this->*call.member)( a1 );
 } };
struct Data0076C080 {
    unsigned char pad00[0x6a]; bool b6a;
    unsigned char pad6b[0x118-0x6b];
    float f118,f11c,f120; unsigned char pad124[8]; int i12c;
};
struct Track0076C080 {
    Anim0076C080* p00;
    float f04,f08,f0c;
    int i10,i14;
    bool b18,b19;
};
struct Info0076C080 {
    unsigned char pad00[0x2c]; float f2c,f30; bool b34;
};
struct State0076C080 {
    unsigned char pad00[0x2c]; Info0076C080* p2c;
    unsigned char pad30[8]; U32 u38;
};
class View;
class GameLODManager;
extern View* TheTacticalView;
extern GameLODManager* TheGameLODManager;
extern unsigned int g_rva0075b2e0_value;
float minf(float,float);
float maxf(float,float);
class Rva0076C080;
extern "C" void __identifier("?rva00765FB0@Rva0076C080@@QAEXPAUState00765FB0@@M_N11@Z")() throw(...);
class Rva00766A70W3DScriptedModelDraw {
    friend class Rva0076C080;
    __forceinline void apply( void *model, int value, int from, int to, int flags )
    {
    	union { void (*symbol)(); void (Rva00766A70W3DScriptedModelDraw::*member)( void *, int, int, int, int ); } call;
    	call.symbol = &__identifier("?rva00765FB0@Rva0076C080@@QAEXPAUState00765FB0@@M_N11@Z");
    	(this->*call.member)( model, value, from, to, flags );
    }
};
extern "C" void __identifier( "?method@Rva00762900@@QAEXXZ" )() throw( ... );
#define b_00762900 __identifier( "?method@Rva00762900@@QAEXXZ" )
typedef void (__fastcall *Finish0076C080)(Rva0076C080*);
struct State00765FB0;
class Rva0076C080 {
public:
    void rva00765FB0(State00765FB0 *prev, float prevFraction, bool keepFrame, bool useFraction, bool restart);
    void advanceAnimation();
    void finish();
    unsigned char pad00[4]; Data0076C080* p04; void* p08;
    Interface0076C080 secondary;
    unsigned char pad10[4]; State0076C080* p14;
    unsigned char pad18[0x10]; int i28;
    unsigned char pad2c[8]; Render0076C080* p34;
    unsigned char pad38[0x74-0x38]; float f74,f78,f7c,f80;
    unsigned char pad84[0x9c-0x84]; U32 u9c;
    unsigned char pada0[0xdc-0xa0]; Track0076C080 tracks[3];
    unsigned char pad130[0x148-0x130]; U32 u148[4];
    unsigned char pad158[0x173-0x158]; bool b173; U32 u174;
    unsigned char pad178[0x1fc-0x178]; bool b1fc;
    unsigned char pad1fd[0x230-0x1fd]; bool b230,b231;
};
inline void Rva0076C080::finish() { ((Finish0076C080)&b_00762900)(this); }
inline bool testFlagBit0076C080(U32 flags, int bit) { return ((flags>>bit)&1)!=0; }
// ?complete0075B980@@YA_NPAVRender0076C080@@ABUTrack0076C080@@_N@Z
static bool complete0075B980(Render0076C080* r, const Track0076C080& t, bool flag)
{
    if (r && r->classID()==25 && t.p00) {
        switch (t.i10) {
        case 0: case 1: case 3: case 5: if (flag) return t.b18; return false;
        case 2: if (t.p00->frames()-1.0f <= t.f04) break; return false;
        case 6: if (t.f04 <= 0.0f) break; return false;
        }
    }
    return true;
}

// ---- retail 0x00765FB0: declarations the animation-selection body needs ----
inline bool isEmpty00765FB0(const AsciiString &s)
{
	struct H
	{
		int r;
		unsigned short length;
	};
	const H *h = *(const H *const *)&s;
	return h == 0 || h->length == 0;
}
class Rva007657F0
{
public:
	HAnimClass *resolve(const AsciiString &model, bool variant, int index);
};
struct Anim00765FB0
{
	AsciiString name, previousName;
	unsigned char pad08[8];
	float duration;
	int mode;
	float blend, minSpeed, maxSpeed;
	unsigned char flag;
	bool weaponTiming;
	unsigned char pad26[0x38 - 0x26];
};
struct State00765FB0
{
	int getMode() const
	{
		if (!animations.empty() && current >= 0)
			return animations[current].mode;
		return 1;
	}
	AsciiString name;
	unsigned char pad04[0x2c - 4];
	_STL::vector<Anim00765FB0> animations;
	unsigned int flags;
	unsigned char pad3c[0x48 - 0x3c];
	AsciiString script;
	int current;
	unsigned char pad50[0x6c - 0x50];
	bool restart;
	unsigned char pad6d[0xbc - 0x6d];
};
struct Data00765FB0
{
	unsigned char pad00[0x24];
	State00765FB0 *first, *last;
	unsigned char pad2c[0x108 - 0x2c];
	bool numbered, fixedNumber;
};
struct Owner00765FB0
{
	unsigned char pad00[0x34];
	AsciiString name;
};
class Object;
class Drawable;
struct Drawable00765FB0
{
	Object *getObject() const { return object; }
	unsigned char pad00[0xfc];
	Object *object;
	unsigned char pad100[0x110 - 0x100];
	unsigned char flags;
};
struct View00765FB0
{
	Drawable00765FB0 *getDrawable() const { return drawable; }
	void *vptr;
	Data00765FB0 *data;
	Drawable00765FB0 *drawable;
	void *secondary;
	Owner00765FB0 *model;
	State00765FB0 *state;
	unsigned char pad18[0x10];
	int selected;
	unsigned char pad2c[8];
	Render0076C080 *render;
	unsigned char pad38[0x6c - 0x38];
	int lastSelected;
	unsigned char pad70[0xa0 - 0x70];
	int numbering;
	unsigned char pada4[0xdc - 0xa4];
	Track0076C080 slots[3];
	unsigned char pad130[0x173 - 0x130];
	bool transition;
	State00765FB0 *next;
	unsigned char pad178[0x230 - 0x178];
	bool sequential;
};
class Rva00765AC0
{
public:
	unsigned char ready() const;
	int m_pad;
	void *m_slots[10];
	char p2[0xc];
	unsigned int m_bits;
	char p3[4];
	bool m_override;
};
// ?ready@Rva00765AC0@@QBEEXZ
unsigned char Rva00765AC0::ready() const
{
	for (unsigned int i = 0; i < 10; ++i)
	{
		if (m_slots[i] != 0)
		{
			if (m_override)
				return 1;
			return ((m_bits >> 5) & 1) != 0;
		}
	}
	return 1;
}
class AnimConditionInfo
{
public:
	int bfmeValue(void) const;
	int pickRandomAnimation(int avoid, int limit) const;
};
class AssistedTargetingObjectShim
{
public:
	void *find(int);
};
enum WeaponStatus
{
	WEAPON_STATUS_3 = 3
};
class Weapon
{
	friend class Rva0076C080;
	WeaponStatus bfmeComputeStatus(bool *) const;

public:
	int getPreAttackDelay(const Object *, const Object *, const Coord3D *) const;
};
class Rva001E18A0
{
public:
	int difference() const;
};
class BfmeThing941B
{
public:
	int bfmeGo941B(void *, void *);
};
struct Rva002E4470Context;
class Rva002E4470Owner
{
public:
	AsciiString run(const char *, unsigned long, Rva002E4470Context *);
};
class LuaScriptEngine;
extern LuaScriptEngine *TheLuaScriptEngine;
class Gen_00762E10
{
public:
	Gen_00762E10() : source(0), fraction(0.0f), finish(false) {}
	~Gen_00762E10();
	Gen_00762E10(void *d) : source(d), fraction(0.0f), finish(false) {}
	AsciiString previous, transition, animation;
	void *source;
	float fraction;
	bool finish;
};
class BfmeHostYB
{
public:
	void bfmeResetYB(int);
};
class Rva0075C990
{
public:
	bool test();
	char p[0xdc];
	int a;
	char q[0x18];
	int b;
};
struct State0076B800;
class Select0076B800
{
public:
	bool select(State0076B800 *, bool, int);
};
class Obj0075B520;
// ?rva0075b520@@YAHPAVObj0075B520@@H@Z
int rva0075b520(Obj0075B520 *p, int alt)
{
	if (p && (((Drawable00765FB0 *)p)->flags & 0x20))
		return 2;
	return alt;
}
// Same body as in Rva007739F0ModelVariant.cpp, which owns the 0x0075B4A0 row. Both callers need it defined in
// their own file, ahead of them, because retail keeps registers across the call that this body leaves alone.
__declspec(noinline) int rva0075B4A0(const Drawable *drawable, bool *forcedLow)
{
	int level = *(int *)((char *)TheGameLODManager + 0x16c4);
	if (level != 4 && drawable && (((const Drawable00765FB0 *)drawable)->flags & 0x20))
	{
		if (forcedLow)
			*forcedLow = true;
		level = 1;
	}
	switch (level)
	{
	case 0:
	case 1:
		return 2;
	case 2:
		return 1;
	case 3:
	case 4:
		return 0;
	}
	return 0;
}
// Two callees as this caller sees them: 0x0075CE50 gets the owner in ecx although its body ignores it, and
// 0x00760660 gets the flag as a byte and the end frame as a float.
class Draw00765FB0
{
public:
	int randomFrame0075CE50(int frames);
	void play00760660(HAnimClass *motion, unsigned char flag, int mode, float blend, float start, float end,
	                  int channel, float rate);
};
#pragma comment(linker, "/alternatename:?randomFrame0075CE50@Draw00765FB0@@QAEHH@Z=?bfmeGo1028B@@YGXH@Z")
#pragma comment(                                                                                             \
    linker, "/alternatename:?play00760660@Draw00765FB0@@QAEXPAVHAnimClass@@EHMMMHM@Z=?update@Rva00760660Owner@@QAEXPAVRva00760660Ref@@HHMMHHM@Z")
float GetGameClientRandomValueReal(float, float, char *, int);
extern char g_bfmeTag1028[];
class DrawVirtuals00765FB0
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0C();
	virtual void slot10();
	virtual void slot14();
	virtual void slot18();
	virtual void slot1C();
	virtual void slot20();
	virtual void slot24();
	virtual void slot28();
	virtual void slot2C();
	virtual void slot30();
	virtual void slot34();
	virtual void slot38();
	virtual void slot3C();
	virtual void slot40();
	virtual void slot44();
	virtual void slot48();
	virtual void slot4C();
	virtual void slot50();
	virtual void slot54();
	virtual void slot58();
	virtual void slot5C();
	virtual void slot60();
	virtual void slot64();
	virtual void slot68();
	virtual void slot6C();
	virtual void slot70();
	virtual void slot74();
	virtual void slot78();
	virtual void slot7C();
	virtual void slot80();
	virtual void slot84();
	virtual void slot88();
	virtual void slot8C();
	virtual void slot90();
	virtual void slot94();
	virtual void slot98();
	virtual void slot9C();
	virtual void slotA0();
	virtual void slotA4();
	virtual void slotA8();
	virtual void slotAC();
	virtual void slotB0();
	virtual void slotB4();
	virtual void slotB8();
	virtual void slotBC();
	virtual void slotC0();
	virtual void slotC4();
	virtual void slotC8();
	virtual void slotCC();
	virtual void slotD0();
	virtual void slotD4();
	virtual void slotD8();
	virtual void slotDC();
	virtual void slotE0();
	virtual void slotE4();
	virtual void slotE8();
	virtual void slotEC();
	virtual void slotF0();
	virtual void slotF4();
	virtual int vf8();
	virtual int vfc(int frames);
};
// ?advanceAnimation@Rva0076C080@@QAEXXZ
void Rva0076C080::advanceAnimation()
{
    if (!p34 || !p14) return;
    const Data0076C080* d=p04;
    *((bool*)p34+0xc4)=false;
    if (b231 && d->f120 < 1.0f) {
        Coord0076C080 camera;
        const Coord0076C080* cameraPtr=((View0076C080*)TheTacticalView)->position();
        camera.x=cameraPtr->x; camera.y=cameraPtr->y;
        float cx=camera.x, cy=camera.y;
        const Coord0076C080* pos=(const Coord0076C080*)((BFMERopeDrawableGetPositionShim*)p08)->get();
        float dx=cx-pos->x,dy=cy-pos->y;
        float dist=dx*dx+dy*dy;
        if (dist >= d->f118*d->f118) {
            ((BfmeThing923B*)p08)->bfmeGo923B(1);
            p34->hidden(0);
            p34->opacity(1.0f);
            if (d->i12c>=0) *(int*)((char*)p34+0xa0)=0;
        } else {
            float opacity;
            if (dist <= d->f11c*d->f11c) opacity=d->f120;
            else {
                float distance=WWMath::Sqrt(dist);
                float a=distance-d->f11c;
                float b=d->f118-d->f11c;
                opacity=((b-a)*d->f120+a)/b;
            }
            if (TheGameLODManager && *(int*)((char*)TheGameLODManager+0x16c4)<=1) {
                ((BfmeThing923B*)p08)->bfmeGo923B(0);
                p34->hidden(1);
                if (d->i12c>=0) *(int*)((char*)p34+0xa0)=0;
            } else {
                if (opacity>0.0f) {
                    ((BfmeThing923B*)p08)->bfmeGo923B(1);
                    p34->hidden(0);
                } else {
                    ((BfmeThing923B*)p08)->bfmeGo923B(0);
                    p34->hidden(1);
                }
                p34->opacity(opacity);
                *((bool*)p34+0xc4)=true;
                if (d->i12c>=0) *(int*)((char*)p34+0xa0)=d->i12c;
            }
        }
    }
    if (!tracks[0].p00 && !tracks[1].p00) {
        if (b173) {
            State0076C080* next=(State0076C080*)((const RvaModuleData*)d)->findByCondition(*(const BitFlags<117>*)u148);
            if (next) {
                b230=false;
                ((BfmeRecordHook6BE90*)this)->bfmeSelect6BE90((BfmeRecord6BE90*)next,0,0);
            }
            u174=0;
            b173=false;
        }
        return;
    }
    U32 now=g_rva0075b2e0_value;
    U32 elapsed=now-u9c;
    u9c=now;
    if (b1fc) {
        b1fc=false;
        elapsed=WW3D::Get_Frame_Time();
    }
    Gen_004181B0* drawable=(Gen_004181B0*)p08;
    secondary.pause(!drawable->bfmeAllows(d->b6a));
    if (!tracks[0].p00 && tracks[1].p00) {
        ((BfmeHostESC*)this)->bfmeSendESC(0,1);
        if (tracks[2].p00) {
            ((BfmeHostESC*)this)->bfmeSendESC((void*)1,2);
            float blend=tracks[1].f0c;
            if (blend>0.0f) f74=f78=maxf(1.0f,minf(blend,tracks[1].p00->frames()-1.0f));
            else f74=f78=maxf(1.0f,minf(5.0f,tracks[1].p00->frames()-1.0f));
        }
    }
    for (int i=0;i<3;++i) {
        Track0076C080& t=tracks[i];
        if (t.p00) {
            float delta=t.p00->rate()*f80*f7c*elapsed*0.001f;
            float last=t.p00->frames()-1.0f;
            t.f08=t.f04;
            t.b18=false;
            switch(t.i10) {
            case 1:
                t.f04+=delta;
                if (t.f04>last) { int loops=(int)(t.f04/last); t.f04-=loops*last; t.b18=true; }
                break;
            case 2:
                t.f04+=delta;
                if (t.f04>last) { t.f04=last; t.b18=true; }
                break;
            case 3:
                t.f04+=t.i14*delta;
                if (t.i14==1) {
                    if (t.f04>last) { int loops=(int)(t.f04/last); float wrapped=loops*last; t.f04=(wrapped+last)-t.f04; t.i14=-1; t.b18=true; }
                } else if (t.f04<0.0f) {
                    int loops=(int)(fabs(t.f04)/last);
                    if (loops>0) t.f04=loops*last+t.f04;
                    t.i14=1; t.f04=-t.f04; t.b18=true;
                }
                break;
            case 5:
                t.f04-=delta;
                if (t.f04<0.0f) { int loops=(int)(fabs(t.f04)/last); float wrapped=loops*last; t.f04=t.f04+(wrapped+last); t.b18=true; }
                break;
            case 6:
                t.f04-=delta;
                if (t.f04<0.0f) { t.f04=0.0f; t.b18=true; }
                break;
            }
        }
    }
    if (tracks[0].p00 && tracks[1].p00) {
        f74-=tracks[1].p00->rate()*f80*f7c*elapsed*0.001f;
        if (f74<0.0f) {
            ((BfmeHostESC*)this)->bfmeSendESC(0,1);
            if (tracks[2].p00) {
                ((BfmeHostESC*)this)->bfmeSendESC((void*)1,2);
                float blend=tracks[1].f0c;
                if (blend>0.0f) f74=f78=maxf(1.0f,minf(blend,tracks[1].p00->frames()-1.0f));
                else f74=f78=maxf(1.0f,minf(5.0f,tracks[1].p00->frames()-1.0f));
            } else f74=0.0f;
        }
    }
    if (!tracks[0].p00 || !tracks[1].p00) {
        if (complete0075B980(p34,tracks[0],b173) && p34 && p14 && i28!=-1) {
            const State0076C080* state=p14;
            if (b173) {
                State0076C080* next=(State0076C080*)((const RvaModuleData*)d)->findByCondition(*(const BitFlags<117>*)u148);
                if (next) {
                    u174=0;
                    b230=false;
                    ((BfmeRecordHook6BE90*)this)->bfmeSelect6BE90((BfmeRecord6BE90*)next,0,0);
                    if (!u174) b173=false;
                    return;
                }
                u174=0;
                b173=false;
            }
            if (!((Gen_00208330*)((char*)state+4))->bfmeAny())
                reinterpret_cast<Rva00766A70W3DScriptedModelDraw*>(this)->apply((void*)state,(int)0xBF800000,0,0,0);
            else if (testFlagBit0076C080(state->u38,5))
                reinterpret_cast<Rva00766A70W3DScriptedModelDraw*>(this)->apply((void*)state,(int)0xBF800000,0,0,0);
        }
    }
    const Info0076C080* info=p14->p2c+i28;
    if (info && info->f2c>0.0f && info->f30>info->f2c && tracks[0].p00) {
        float frame=tracks[0].f04;
        float end=info->f30>tracks[0].p00->frames() ? (float)tracks[0].p00->frames() : info->f30;
        float opacity;
        if (frame<info->f2c) opacity=info->b34?0.0f:1.0f;
        else if (frame>end) opacity=info->b34?1.0f:0.0f;
        else {
            float ratio=(frame-info->f2c)/(end-info->f2c);
            opacity=info->b34?ratio:1.0f-ratio;
        }
        if (opacity>0.0f) { ((BfmeThing923B*)p08)->bfmeGo923B(1); p34->hidden(0); }
        else { ((BfmeThing923B*)p08)->bfmeGo923B(0); p34->hidden(1); }
        p34->opacity(opacity);
    }
    finish();
}

// Compile-time checks of the retail storage view (not semantic member names).
typedef char CheckTrackSize0076C080[sizeof(Track0076C080)==0x1c?1:-1];
typedef char CheckInfoSize0076C080[sizeof(Info0076C080)==0x38?1:-1];
typedef char CheckRender0076C080[offsetof(Rva0076C080,p34)==0x34?1:-1];
typedef char CheckTracks0076C080[offsetof(Rva0076C080,tracks)==0xdc?1:-1];
typedef char CheckFlags0076C080[offsetof(Rva0076C080,u148)==0x148?1:-1];
typedef char CheckTransition0076C080[offsetof(Rva0076C080,b173)==0x173?1:-1];
typedef char CheckSync0076C080[offsetof(Rva0076C080,b1fc)==0x1fc?1:-1];
typedef char CheckTail0076C080[offsetof(Rva0076C080,b231)==0x231?1:-1];

// Retail 0x0076BF20: 278-byte construction-animation update.
// Both clamps use the native reference-returning min; the first reference
// survives Get_Num_Frames. The 0.01f constant is retail 0x01076C24 (0x3c23d70a).
struct Engine0076BF20 {
    unsigned char unknown00[0x30];
    int mode30;
    unsigned int unknown34;
    float value38;
};
class GameEngine;
extern GameEngine *TheGameEngine;

class Rva0076BF20ObjectBuildRate;
struct ClientObject0076BF20 {
    unsigned char unknown00[0xFC];
    Rva0076BF20ObjectBuildRate *animationStateFC;
};

class Rva0076BF20AnimationUpdate {
public:
    unsigned char unknown00[8];
    ClientObject0076BF20 *object08;
    unsigned char unknown0C[0xD0];
    HAnimClass *animationDC;
    float currentFrameE0;
    float previousFrameE4;
    unsigned char unknownE8[0x68];
    unsigned char enabled150;
    unsigned char unknown151[0xBB];
    float animationValue20C;

    void update();
};

// Object storage observed at retail +0x220; the named BfmeHostYA callee
// below is independently matched at 0x001C3460 (ECX receiver; ST0 result).
class Rva0076BF20ObjectBuildRate {
public:
    unsigned char unknown00[0x220];
    float value220;
};
class BfmeHostYA { public: float bfmeGetYA(); };

void Rva0076BF20AnimationUpdate::update()
{
    if ((enabled150 & 0x10) == 0)
        return;
    if (!animationDC)
        return;
    Rva0076BF20ObjectBuildRate *buildRate = object08->animationStateFC;
    if (!buildRate)
        return;

    if (((Engine0076BF20 *)TheGameEngine)->mode30 == 1)
        animationValue20C = buildRate->value220;

    if (animationValue20C == 0.0f) {
        previousFrameE4 = 0.0f;
        currentFrameE0 = 0.0f;
        return;
    }

    float nextFrame = ((BfmeHostYA *)buildRate)->bfmeGetYA() * ((Engine0076BF20 *)TheGameEngine)->value38
        + animationValue20C * 0.01f;

    const float one = 1.0f;
    const float &clamped = std::min(nextFrame, one);
    int lastFrame = animationDC->Get_Num_Frames() - 1;
    float lastFrameAsFloat = static_cast<float>(lastFrame);
    float product = lastFrameAsFloat * clamped;
    float frameLimit = std::min(product, lastFrameAsFloat);

    if (frameLimit > currentFrameE0) {
        previousFrameE4 = currentFrameE0;
        currentFrameE0 = frameLimit;
    }
}


// Retail 0x00765FB0 (2190 B): picks the next animation of the current draw state (scripted through Lua, sequential
// or random), resolves its motion and starts it on the first channel. It lives in this file because its callee
// complete0075B980 is file-static and gets its arguments in registers.
// ?rva00765FB0@Rva0076C080@@QAEXPAUState00765FB0@@M_N11@Z
void Rva0076C080::rva00765FB0(State00765FB0 *prev, float prevFraction, bool keepFrame, bool useFraction,
                              bool restart)
{
	View00765FB0 *view = (View00765FB0 *)this;
	// Set before the early returns: this fixes the order of two later register reloads.
	int count = 0;

	if (!view->state || !view->model)
		return;
	Object *object = view->getDrawable()->getObject();
	Data00765FB0 *data = view->data;
	bool scripted = !isEmpty00765FB0(view->state->script);
	int oldIndex = view->selected;
	if (restart)
	{
		prev = 0;
		oldIndex = -1;
		view->lastSelected = 0;
	}
	count = view->state->animations.size();
	Anim00765FB0 *info = 0;
	if (count <= 0 && !scripted)
	{
		if (view->render)
		{
			((BfmeHostYB *)this)->bfmeResetYB(0);
			((BfmeHostYB *)this)->bfmeResetYB(1);
			view->render->slotB4();
		}
		view->selected = -1;
		return;
	}
	if (!keepFrame)
	{
		if (view->render && count == 0)
		{
			((BfmeHostYB *)this)->bfmeResetYB(0);
			((BfmeHostYB *)this)->bfmeResetYB(1);
			view->render->slotB4();
		}
		view->selected = -1;
		if (scripted)
		{
			int chosen = -1;
			Gen_00762E10 context;
			context.source = view->getDrawable();
			if (prev)
			{
				if (oldIndex >= 0 && oldIndex < count)
					context.animation = prev->animations[oldIndex].previousName;
				if (prev != view->state)
				{
					context.previous = prev->name;
					context.fraction = prevFraction;
				}
			}
			AsciiString result = ((Rva002E4470Owner *)TheLuaScriptEngine)->run(
			    view->state->script.str(), view->state->script.getLength(), (Rva002E4470Context *)&context);
			if (view->transition && ((StringBase<char> &)context.transition).isNotEmpty())
			{
				view->transition = false;
				view->next = 0;
			}
			if (((StringBase<char> &)context.transition).isNotEmpty() && !view->transition)
			{
				State00765FB0 *it;
				for (it = data->first; it != data->last; ++it)
				{
					if (it->name.compareNoCase(context.transition) == 0)
					{
						view->transition = true;
						view->next = view->state;
						view->sequential = false;
						((Select0076B800 *)this)->select((State0076B800 *)it, false, 0);
						return;
					}
				}
			}
			Track0076C080 *slot = &view->slots[0];
			if (view->slots[1].p00)
				slot = &view->slots[1];
			if (prev && context.finish)
			{
				bool done = complete0075B980(view->render, *slot, false);
				if (!done)
				{
					view->transition = true;
					view->next = view->state;
					slot->b18 = done;
					view->state = prev;
					view->selected = 0;
					return;
				}
			}
			if (!isEmpty00765FB0(result))
			{
				for (int i = 0; i < count; ++i)
				{
					const AsciiString &animationName = view->state->animations[i].name;
					if (animationName.compareNoCase(result) == 0)
					{
						chosen = i;
						break;
					}
				}
				if (chosen != -1)
					view->selected = chosen;
				else
					view->selected = 0;
			}
		}
		if (count < 1)
		{
			view->selected = -1;
			return;
		}
		if (count == 1)
			view->selected = 0;
		else if (view->sequential && count > 1)
			view->selected = (oldIndex + 1) % count;
		else if (view->selected < 0)
		{
			int avoid = -1;
			if (prev == view->state)
				avoid = oldIndex;
			int maximum = ((DrawVirtuals00765FB0 *)this)->vf8();
			AnimConditionInfo *current = (AnimConditionInfo *)view->state;
			if (((Rva00765AC0 *)current)->ready())
				maximum = 9999;
			view->selected = current->pickRandomAnimation(avoid, maximum);
		}
	}
	info = &view->state->animations[view->selected];
	if (!useFraction && !keepFrame && prev == view->state && !view->state->restart &&
	    view->selected == oldIndex)
	{
		if (((Rva0075C990 *)this)->test() || !complete0075B980(view->render, view->slots[0], false) ||
		    ((Gen_00208330 *)((char *)view->state + 4))->bfmeAny())
			return;
	}
	HAnimClass *motion = 0;
	if (data->fixedNumber)
		motion = ((Rva007657F0 &)view->state->animations[view->selected])
		             .resolve(view->model->name, true, rva0075B4A0((Drawable *)view->getDrawable(), 0));
	else if (data->numbered)
		motion = ((Rva007657F0 &)view->state->animations[view->selected])
		             .resolve(view->model->name, true,
		                      rva0075b520((Obj0075B520 *)view->getDrawable(), view->numbering));
	else
		motion =
		    ((Rva007657F0 &)view->state->animations[view->selected]).resolve(view->model->name, false, 0);
	if (!motion && view->state->animations.size() > 1)
	{
		for (unsigned int i = 0; i < view->state->animations.size(); ++i)
		{
			if (i != (unsigned int)view->selected)
			{
				if (data->fixedNumber)
					motion = ((Rva007657F0 &)view->state->animations[i])
					             .resolve(view->model->name, true,
					                      rva0075B4A0((Drawable *)view->getDrawable(), 0));
				else if (data->numbered)
					motion = ((Rva007657F0 &)view->state->animations[i])
					             .resolve(view->model->name, true,
					                      rva0075b520((Obj0075B520 *)view->getDrawable(), view->numbering));
				else
					motion = ((Rva007657F0 &)view->state->animations[i]).resolve(view->model->name, false, 0);
				if (motion)
				{
					view->selected = i;
					break;
				}
			}
		}
	}
	view->lastSelected = view->selected;
	if (!motion)
		return;
	int start = 0, direction = 1;
	if (keepFrame)
	{
		start = (int)view->slots[0].f04;
		direction = view->slots[0].i14;
	}
	else
	{
		if (view->state->getMode() == 6 || ((AnimConditionInfo *)view->state)->bfmeValue() == 5)
		{
			start = motion->Get_Num_Frames() - 1;
			direction = -1;
		}
		if (useFraction && prevFraction >= 0.0)
			start = (int)(prevFraction * motion->Get_Num_Frames());
		else
		{
			State00765FB0 *state = view->state;
			if ((unsigned char)(state->flags & 1))
			{
				if (((Rva00765AC0 *)state)->ready() && *(int *)((char *)TheGameLODManager + 0x170c) > 0)
					start = ((Draw00765FB0 *)this)->randomFrame0075CE50(motion->Get_Num_Frames());
				else
					start = ((DrawVirtuals00765FB0 *)this)->vfc(motion->Get_Num_Frames());
			}
			else if (testFlagBit0076C080(state->flags, 1))
				start = 0;
			else if (testFlagBit0076C080(state->flags, 2))
				start = motion->Get_Num_Frames() - 1;
			else
			{
				if ((state->flags & 0x1d0) && prev && prev != state && (prev->flags & 0x1d0) &&
				    ((prev->flags & state->flags) & 0x1d0) && prevFraction >= 0.0)
					start = (int)(prevFraction * motion->Get_Num_Frames());
			}
		}
	}
	float rate = 1.0f;
	if (info->minSpeed != 1.0f || info->maxSpeed != 1.0f)
		rate = GetGameClientRandomValueReal(info->minSpeed, info->maxSpeed, g_bfmeTag1028, 3995);
	if (info->weaponTiming && object)
	{
		Weapon *weapon = (Weapon *)((AssistedTargetingObjectShim *)object)->find(0);
		if (weapon)
		{
			int duration = (int)(info->duration * 0.005f), time;
			if (weapon->bfmeComputeStatus(0) == WEAPON_STATUS_3)
				time = ((Rva001E18A0 *)weapon)->difference();
			else
				time = weapon->getPreAttackDelay(object, 0, 0) +
				       ((BfmeThing941B *)weapon)->bfmeGo941B(object, 0);
			float fd = (float)duration;
			float ft = (float)time;
			rate = fd / ft;
		}
	}
	float blend = info->blend;
	int mode = info->mode;
	if (view->sequential)
	{
		rate = 1;
		start = 0;
		blend = 0;
		if (mode == 2 && count == 1)
			mode = 1;
	}
	float end = (float)direction * -0.00001f;
	end += (float)start;
	((Draw00765FB0 *)this)->play00760660(motion, info->flag, mode, blend, (float)start, end, 0, rate);
	motion->Release_Ref();
}

// retail 0x01123918
extern char g_bfmeTag1028[92];
extern "C" const char __identifier("?g_bfmeTag1028@@3PADA")[92] = "F:\\bfme\\Code\\gameenginedevice\\Source\\W3DDevice\\GameClient\\Drawable\\W3DScriptedModelDraw.cpp";

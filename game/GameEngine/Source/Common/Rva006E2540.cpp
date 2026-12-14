// Retail RVA 0x006E2540, 1126 bytes. Identity remains address-derived.
// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWMath
#include "ascii_string.h"
#include "wwmath.h"

struct Triple006E2540 {
    float x,y,z;
    void set(float a,float b,float c) { x=a; y=b; z=c; }
};
struct Box006E2540 { Triple006E2540 lo,hi; };
class Gen_0039B020 { public: unsigned char bfmeFlag() const; };
// Retail 0x012F0FE0 is owned by
// RetailGlobalWeatherSystem *TheGlobalWeatherSystem (data_rows.csv).
// Retired spelling this TU alone emitted: ?g_012F0FE0@@3PAVGen_0039B020@@A
struct RetailGlobalWeatherSystem;
extern RetailGlobalWeatherSystem *TheGlobalWeatherSystem;
// ILT 0x0000D7B5 -> matched GameClientRandomVariable::getValue (0x00096F60).
class GameClientRandomVariable { public: float getValue() const; char data[12]; };
struct BfmeVecBC { float x, y, z; };
class BfmeObjBC { public: BfmeVecBC *bfmeGoBC(BfmeVecBC *); };
class BfmeObjB3 { public: unsigned bfmeGoB3(); };
class Rva006E22E0Host { public: AsciiString copyStringAt9C(); };
class Open2Triple;
class Open2Triple5;
class Sink006E2540 {
public:
    void read(Open2Triple *);
    void write(const Open2Triple5 *);
    void adjust(Triple006E2540 *,bool);
};
// Retail 0x012F8058 is owned by RTS3DScene *W3DDisplay::m_3DScene
// (data_rows.csv); the local view carries the three methods this TU calls.
// Retired spelling this TU alone emitted: ?g_012F8058@@3PAVSink006E2540@@A
class RTS3DScene;
class W3DDisplay { public: static RTS3DScene *m_3DScene; };
static inline Sink006E2540 *sceneAt() { return (Sink006E2540 *)W3DDisplay::m_3DScene; }
struct State006E2540 { int pad; unsigned color; };
// Retail 0x01306EEC is owned by W3DShadowManager *TheW3DShadowManager
// (data_rows.csv); the local view reads the same colour word at +4.
// Retired spelling this TU alone emitted: ?g_01306EEC@@3PAUState006E2540@@A
class W3DShadowManager;
extern W3DShadowManager *TheW3DShadowManager;
class Terrain006E2540 {
public:
    virtual void p00(); virtual void p04(); virtual void p08(); virtual void p0c();
    virtual void p10(); virtual void p14(); virtual void p18(); virtual void p1c();
    virtual void slot20(Box006E2540 *);
};
// Retail 0x012EF4CC is owned by TerrainLogic *TheTerrainLogic (data_rows.csv).
// This TU's vtable-ABI view of it is Terrain006E2540; slot20() is the same
// call, so the cast at the use is free and the bytes match.
// Retired spelling this TU alone emitted: ?g_012EF4CC@@3PAVTerrain006E2540@@A
class TerrainLogic;
extern TerrainLogic *TheTerrainLogic;
class Client006E2540 {
public:
    virtual void p00(); virtual void p04(); virtual void p08(); virtual void p0c();
    virtual void p10(); virtual void p14(); virtual void p18(); virtual void p1c();
    virtual void p20(); virtual void p24(); virtual void p28(); virtual void p2c();
    virtual void p30(); virtual void p34(); virtual void p38(); virtual void p3c();
    virtual void p40(); virtual void p44(); virtual void p48(); virtual void p4c();
    virtual void p50(); virtual void p54(); virtual void p58(); virtual void p5c();
    virtual void p60(); virtual void p64(); virtual unsigned slot68();
};
// Retail 0x012F1464 is owned by GameClient *TheGameClient (data_rows.csv).
// This TU's vtable-ABI view of it is Client006E2540; the slot68() virtual
// slot is identical, so the cast is free and bytes match.
class Client0009A580;
// Retail 0x012F1464: use the existing data owner; retain the local pointee view.
extern class GameClient *TheGameClient;
static inline Client006E2540 *clientAt() { return (Client006E2540 *)reinterpret_cast<Client0009A580 *>(TheGameClient); }
class Display006E2540 {
public:
    virtual void pad0();
    virtual void pad1();
    virtual void pad2();
    virtual void pad3();
    virtual void pad4();
    virtual void pad5();
    virtual void pad6();
    virtual void pad7();
    virtual void pad8();
    virtual void pad9();
    virtual void pad10();
    virtual void pad11();
    virtual void pad12();
    virtual void pad13();
    virtual void pad14();
    virtual void pad15();
    virtual void pad16();
    virtual void pad17();
    virtual void pad18();
    virtual void pad19();
    virtual void pad20();
    virtual void pad21();
    virtual void pad22();
    virtual void pad23();
    virtual void pad24();
    virtual void pad25();
    virtual void pad26();
    virtual void pad27();
    virtual void pad28();
    virtual void pad29();
    virtual void pad30();
    virtual void pad31();
    virtual void pad32();
    virtual void pad33();
    virtual void pad34();
    virtual void pad35();
    virtual void pad36();
    virtual void pad37();
    virtual void pad38();
    virtual void pad39();
    virtual void pad40();
    virtual void pad41();
    virtual void pad42();
    virtual void pad43();
    virtual void pad44();
    virtual void pad45();
    virtual void pad46();
    virtual void pad47();
    virtual void pad48();
    virtual void pad49();
    virtual void pad50();
    virtual void pad51();
    virtual void pad52();
    virtual void pad53();
    virtual void pad54();
    virtual void pad55();
    virtual void pad56();
    virtual void pad57();
    virtual void pad58();
    virtual void pad59();
    virtual void pad60();
    virtual void pad61();
    virtual void pad62();
    virtual void pad63();
    virtual void pad64();
    virtual void pad65();
    virtual void pad66();
    virtual void pad67();
    virtual void pad68();
    virtual void pad69();
    virtual void pad70();
    virtual void pad71();
    virtual void pad72();
    virtual void pad73();
    virtual void pad74();
    virtual void pad75();
    virtual void pad76();
    virtual void pad77();
    virtual void pad78();
    virtual void pad79();
    virtual void pad80();
    virtual void pad81();
    virtual void pad82();
    virtual void pad83();
    virtual void pad84();
    virtual void pad85();
    virtual void pad86();
    virtual void pad87();
    virtual void pad88();
    virtual void pad89();
    virtual void pad90();
    virtual void pad91();
    virtual void pad92();
    virtual void pad93();
    virtual void pad94();
    virtual void pad95();
    virtual void pad96();
    virtual void pad97();
    virtual void pad98();
    virtual void pad99();
    virtual void pad100();
    virtual void pad101();
    virtual void pad102();
    virtual void pad103();
    virtual void pad104();
    virtual void pad105();
    virtual void pad106();
    virtual void pad107();
    virtual void pad108();
    virtual void pad109();
    virtual void pad110();
    virtual void pad111();
    virtual void pad112();
    virtual void pad113();
    virtual void pad114();
    virtual void pad115();
    virtual void pad116();
    virtual void pad117();
    virtual void pad118();
    virtual void pad119();
    virtual void pad120();
    virtual void pad121();
    virtual void pad122();
    virtual void pad123();
    virtual void pad124();
    virtual void pad125();
    virtual void pad126();
    virtual void pad127();
    virtual void pad128();
    virtual void pad129();
    virtual void pad130();
    virtual void pad131();
    virtual void pad132();
    virtual void pad133();
    virtual void pad134();
    virtual void pad135();
    virtual void pad136();
    virtual void pad137();
    virtual void slot228(int);
};
// Retail 0x012F7FE0 is owned by
// BaseHeightMapRenderObjClass *TheTerrainRenderObject (data_rows.csv). The local
// vtable-ABI view carries the slot this TU calls, so cast at the use.
// Retired spelling this TU alone emitted: ?g_012F7FE0@@3PAVDisplay006E2540@@A
class BaseHeightMapRenderObjClass;
extern BaseHeightMapRenderObjClass *TheTerrainRenderObject;

class Matrix3D;
#include "../../../Libraries/Include/Lib/Coord3D.h"
class FXList { public: static void doFXPos(const FXList *,const Coord3D *,const Matrix3D *,float,const Coord3D *); };
class FXListStore { public: const FXList *findFXList(const char *) const; };
extern FXListStore *TheFXListStore;

class Rva006E2540 {
public:
    void update();
    float probability() const { return f50; }
    char pad00[0x2c];
    Triple006E2540 f2c;
    char pad38[0x14];
    bool f4c;
    char pad4d[3];
    float f50;
    char pad54[0x10];
    GameClientRandomVariable f64;
    float f70;
    GameClientRandomVariable f74;
    bool f80, f81;
    char pad82[0x2e];
    int fb0, fb4;
    bool fb8;
    char padb9[3];
    int fbc;
    float fc0;
    Triple006E2540 fc4,fd0,fdc;
    unsigned fe8;
    const FXList *fec;
    unsigned ff0;
    int ff4;
};
// Retail keeps both colour copies at one stack slot; the fade factor stays on the x87 stack.
void Rva006E2540::update() {
    if(fb0==0) return;
    Triple006E2540 value;
    if(fb0==2) {
        value=f2c;
        unsigned char on = TheGlobalWeatherSystem ? ((Gen_0039B020 *)TheGlobalWeatherSystem)->bfmeFlag() : 0;
        if(on) {
            if(fb8) {
                // Retail mixes x87 float copies with raw 32-bit transfers here; these
                // unsigned views preserve MSVC 7.1 codegen, not portable C++ aliasing.
                unsigned *d=(unsigned*)&fc4, *s=(unsigned*)&value; fc4.x=value.x; fc4.y=value.y; d[2]=s[2];
                if(--fbc<=0) {
                    fb8=false; fbc=0; fc0=0; ff4=0; fc4.set(0,0,0);
                    if(f4c) {sceneAt()->write(reinterpret_cast<const Open2Triple5*>(&fd0)); if(TheW3DShadowManager) ((State006E2540 *)TheW3DShadowManager)->color=fe8;}
                    sceneAt()->adjust(&fdc,true);
                    fd0.set(0,0,0); fdc.set(0,0,0);
                    return;
                }
                if(f81) {
                    fc0=f74.getValue();
                    if(fc0>0.9) fc0=0.9f;
                    sceneAt()->adjust(&fdc,true);
                    fdc.set(fc0,fc0,fc0);
                    sceneAt()->adjust(&fdc,false);
                }
                if(f80) {
                    float chance=f70;
                    if(WWMath::Random_Float()<chance && f4c) {
                        reinterpret_cast<BfmeObjBC*>(this)->bfmeGoBC(reinterpret_cast<BfmeVecBC*>(&value));
                        sceneAt()->write(reinterpret_cast<const Open2Triple5*>(&value));
                    }
                }
                return;
            }
            float random=WWMath::Random_Float();
            if(random < probability() && ++ff4>3) {
                Triple006E2540 other;
                fb8=true;
                fbc=(int)f64.getValue();
                fc0=f74.getValue();
                if(fc0>0.9) fc0=0.9f;
                fdc.set(fc0,fc0,fc0);
                if(f4c) {
                    sceneAt()->read(reinterpret_cast<Open2Triple*>(&fd0));
                    reinterpret_cast<BfmeObjBC*>(this)->bfmeGoBC(reinterpret_cast<BfmeVecBC*>(&other));
                    sceneAt()->write(reinterpret_cast<const Open2Triple5*>(&other));
                    if(TheW3DShadowManager) {
                        unsigned saved=((State006E2540 *)TheW3DShadowManager)->color;
                        fe8=saved;
                        ((State006E2540 *)TheW3DShadowManager)->color=reinterpret_cast<BfmeObjB3*>(this)->bfmeGoB3();
                    }
                }
                sceneAt()->adjust(&fdc,false);
                if(!fec) {
                    AsciiString name=reinterpret_cast<Rva006E22E0Host*>(this)->copyStringAt9C();
                    if(name.isNotEmpty()) fec=TheFXListStore->findFXList(name.str());
                }
                if(fec) {
                    Box006E2540 box;
                    ((Terrain006E2540 *)TheTerrainLogic)->slot20(&box);
                    Coord3D pos;
                    pos.x=(box.lo.x+box.hi.x)*0.5f;
                    pos.y=(box.lo.y+box.hi.y)*0.5f;
                    pos.z=0;
                    FXList::doFXPos(fec,&pos,0,0,0);
                }
            }
        }
        unsigned *d=(unsigned*)&fc4; unsigned *s=(unsigned*)&value; d[0]=s[0]; fc4.y=value.y; d[2]=s[2];
    }
    else {
        double factor=1.0-(float)fb4*0.00392156862745098;
        value=f2c;
        fc4.x=value.x*factor;
        fc4.y=value.y*factor;
        fc4.z=value.z*factor;
        if(clientAt()->slot68()%10==0) ((Display006E2540 *)TheTerrainRenderObject)->slot228(0);
    }
}

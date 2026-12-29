// W3DDisplay::draw, retail 0x006F3FC0 (1184 B), with the 30-byte clamp_006eab10
// (0x006EAB10) and the static frame counter draw shares with it. The two bodies
// are one unit because clamp_006eab10's body is a load/dec/store of a file
// static that only draw and clamp reference, and an extern spelling of that
// counter emits `dec dword ptr [mem]` (1174 B, 146 diffs) instead of the native
// load/dec/store. Zero Hour's W3DDisplay.cpp has draw; BFME's split TUs each
// own one W3DDisplay method, so this one owns draw + clamp.
//
// Identity: ?draw@W3DDisplay@@UAEXXZ is vtable 0x0111EDD0 slot 7 reached through
// ILT 0x000093EF (tools/ilt_oracle.py check CONFIRMED). Handoff and trials:
// targets/game/reverse/attempt_support/20261111-006f3fc0-w3ddisplay-draw.md
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/sweep
#include <windows.h>
void * __cdecl operator new[](unsigned);
void __cdecl operator delete[](void *);
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();
class W3DView { public: bool updateCameraMovements(); };
class BfmeQ1087 { public: void bfmeGo1087A(); };
class DebugDisplayInterface;
typedef void DebugDisplayCallback006F3FC0(DebugDisplayInterface *,void *,FILE *);
extern "C" void __identifier("?Rva006E8DC0@@YAXXZ")() throw(...); void j_0003413f(); void j_0000d779();
struct StrideValue006F3FC0
{
    unsigned value;
    // ??0StrideValue006F3FC0@@QAE@I@Z absent-from-retail
    explicit StrideValue006F3FC0(unsigned v) : value(v) {}
    // ??BStrideValue006F3FC0@@QBEIXZ absent-from-retail
    operator unsigned() const { return value; }
};
extern "C" void __identifier("?gatherAnimationDebuggingInfo@W3DDisplay@@IAEXXZ")() throw(...);
extern "C" void __identifier("?gatherNetworkStats@W3DDisplay@@IAEXXZ")() throw(...);
class W3DDisplay {
public:
 virtual void draw();
 char pad04[0x28]; DebugDisplayCallback006F3FC0 *callback2c; char pad30[0xe1]; unsigned char field111;
 __forceinline void rva006F2CC0()
 {
 	union { void (*symbol)(); void (W3DDisplay::*member)(); } call;
 	call.symbol = &__identifier("?gatherAnimationDebuggingInfo@W3DDisplay@@IAEXXZ");
 	(this->*call.member)();
 } __forceinline void rva006EE800()
 {
 	union { void (*symbol)(); void (W3DDisplay::*member)(); } call;
 	call.symbol = &__identifier("?gatherNetworkStats@W3DDisplay@@IAEXXZ");
 	(this->*call.member)();
 } bool rva006EB500(unsigned);
protected:
 // Retail 0x006F0300 through ILT 0x00022BEC; ilt_oracle confirms this protected decoration.
 void gatherDebugStats();
 void updateAverageFPS();
 void captureScreen(char *,unsigned);
 // ?captureScreen@W3DDisplay@@IAEXPADUStrideValue006F3FC0@@@Z absent-from-retail
 void captureScreen(char *p,StrideValue006F3FC0 stride) { captureScreen(p,stride.value); }
 void saveScreenShot(char *,unsigned,unsigned);
};
class RvaDrawSlots { public:
 virtual void slot00();
 virtual void slot04();
 virtual void slot08();
 virtual void slot0c();
 virtual void slot10();
 virtual void slot14();
 virtual void slot18();
 virtual void slot1c();
 virtual void slot20();
 virtual void slot24();
 virtual void slot28();
 virtual void slot2c();
 virtual void slot30();
 virtual void slot34();
 virtual void slot38();
 virtual void slot3c();
 virtual void slot40();
 virtual void slot44();
 virtual void slot48();
 virtual void slot4c();
 virtual void slot50();
 virtual void slot54();
 virtual void slot58();
 virtual void slot5c();
 virtual void slot60();
 virtual void slot64();
 virtual void slot68();
 virtual void slot6c();
 virtual void slot70();
 virtual W3DView *slot74();
 virtual void slot78();
 virtual void slot7c();
 virtual void slot80();
 virtual void slot84();
 virtual void slot88();
 virtual void slot8c();
 virtual void slot90();
 virtual void slot94();
 virtual void slot98();
 virtual void slot9c();
 virtual void slota0();
 virtual void slota4();
 virtual void slota8();
 virtual void slotac();
 virtual void slotb0();
 virtual void slotb4();
 virtual void slotb8();
 virtual void slotbc();
 virtual void slotc0();
 virtual void slotc4();
 virtual void slotc8();
 virtual void slotcc();
 virtual void slotd0();
 virtual void slotd4();
 virtual void slotd8();
 virtual void slotdc();
 virtual void slote0();
 virtual void slote4();
 virtual void slote8();
 virtual void slotec();
 virtual void slotf0();
 virtual void slotf4();
 virtual void slotf8();
 virtual void slotfc();
 virtual void slot100();
 virtual void slot104();
 virtual void slot108();
 virtual void slot10c();
 virtual void slot110();
 virtual void slot114();
 virtual void slot118();
 virtual void slot11c();
 virtual void slot120();
 virtual void slot124();
};
class Rva006F3FC0ClientSlots { public:
 virtual void slot00();
 virtual void slot04();
 virtual void slot08();
 virtual void slot0c();
 virtual void slot10();
 virtual void slot14();
 virtual void slot18();
 virtual void slot1c();
 virtual void slot20();
 virtual void slot24();
 virtual void slot28();
 virtual void slot2c();
 virtual void slot30();
 virtual void slot34();
 virtual void slot38();
 virtual void slot3c();
 virtual void slot40();
 virtual void slot44();
 virtual void slot48();
 virtual void slot4c();
 virtual void slot50();
 virtual void slot54();
 virtual void slot58();
 virtual void slot5c();
 virtual void slot60();
 virtual void slot64();
 virtual unsigned slot68();
};
class Rva006F3FC0Client : public Rva006F3FC0ClientSlots { public: char pad04[0xc0]; unsigned char fieldc4; };
class Rva006F3FC0Tactical { public:
 virtual void slot00();
 virtual void slot04();
 virtual void slot08();
 virtual void slot0c();
 virtual void slot10();
 virtual void slot14();
 virtual void slot18();
 virtual void slot1c();
 virtual void slot20();
 virtual void slot24();
 virtual void slot28();
 virtual void slot2c();
 virtual void slot30();
 virtual void slot34();
 virtual void slot38();
 virtual void slot3c();
 virtual void slot40();
 virtual void slot44();
 virtual void slot48();
 virtual void slot4c();
 virtual void slot50();
 virtual void slot54();
 virtual void slot58();
 virtual void slot5c();
 virtual void slot60();
 virtual void slot64();
 virtual void slot68();
 virtual void slot6c();
 virtual void slot70();
 virtual bool slot74();
 virtual void slot78();
 virtual void slot7c();
 virtual void slot80();
 virtual void slot84();
 virtual void slot88();
 virtual void slot8c();
 virtual void slot90();
 virtual void slot94();
 virtual void slot98();
 virtual void slot9c();
 virtual void slota0();
 virtual void slota4();
 virtual void slota8();
 virtual void slotac();
 virtual void slotb0();
 virtual void slotb4();
 virtual void slotb8();
 virtual void slotbc();
 virtual void slotc0();
 virtual void slotc4();
 virtual void slotc8();
 virtual void slotcc();
 virtual void slotd0();
 virtual void slotd4();
 virtual int slotd8();
};
class BfmeGameLogicPause { public: char pad00[0x10c]; int field10c; char pad110[0xd]; unsigned char field11d; bool isGamePaused(); };
class ScriptEngine { public: bool isTimeFast(); };
class TerrainTracksRenderObjClassSystem { public: void update(); };
class WW3D { public: static void Sync(unsigned); };
namespace Debug_Statistics { void Begin_Statistics(); }
void Rva00754A10();
struct Rva006F3FC0Global {
 char pad00[0x1e]; unsigned char field1e; char pad1f[0xb9a];
 unsigned char fieldbb9; char padbba[0x9f]; unsigned char fieldc59; char padc5a[0x272];
 int fieldecc; unsigned char fielded0,fielded1; char paded2[2]; float fielded4,fielded8;
};
class GlobalData;
class GameClient;
class View;
extern "C" GlobalData *__identifier("?TheWritableGlobalData@@3PAVGlobalData@@A");
#define TheGlobalData __identifier("?TheWritableGlobalData@@3PAVGlobalData@@A")
extern GameClient *TheGameClient;
extern "C" BfmeGameLogicPause *__identifier("?TheGameLogic@@3PAVGameLogic@@A");
#define TheGameLogic __identifier("?TheGameLogic@@3PAVGameLogic@@A")
extern ScriptEngine *TheScriptEngine;
extern View *TheTacticalView;
extern TerrainTracksRenderObjClassSystem *TheTerrainTracksRenderObjClassSystem;
extern int TheW3DFrameLengthInMsec;
extern "C" int __identifier("?s_value@Rva0075B2F0@@2HA");
#define g_bfmeY1058 __identifier("?s_value@Rva0075B2F0@@2HA")
// Retail's counter at 0x012F804C is TU-local: only this unit's draw and the
// 0x006EAB10 callback touch it, and draw's load/dec/store schedule needs that.
static int g_006eab10;
// ?clamp_006eab10@@YG_NHH@Z
bool __stdcall clamp_006eab10(int a, int)
{
	if (g_006eab10 > 0)
		g_006eab10 = 0;
	else
		g_006eab10 = a;
	return true;
}
extern unsigned g_rva0075b2e0_value;
// 0x012BAA5C: initialized to 1 in retail .data and referenced only by draw.
static int Rva012BAA5C = 1;
#define Rva012ED5C8 reinterpret_cast<Rva006F3FC0Global *>(TheGlobalData)
#define Rva012F1464 reinterpret_cast<Rva006F3FC0Client *>(TheGameClient)
#define Rva012F0898 TheGameLogic
#define Rva012F076C TheScriptEngine
#define Rva012F1600 reinterpret_cast<Rva006F3FC0Tactical *>(TheTacticalView)
#define Rva012F9D98 TheTerrainTracksRenderObjClassSystem
// The recorded int at 0x012BAA2C (g_bfmeY1058) read as the unsigned counter draw owns.
#define bfmeY1058Unsigned (*reinterpret_cast<unsigned *>(&g_bfmeY1058))
#define Rva012F8064 g_rva0075b2e0_value
// The recorded int at 0x012BB1CC (TheW3DFrameLengthInMsec) read as unsigned.
#define bfmeFrameLengthUnsigned (*reinterpret_cast<unsigned *>(&TheW3DFrameLengthInMsec))
#define Rva012F804C g_006eab10
extern HWND ApplicationHWnd;

//DECLARE_PERF_TIMER(BigAssRenderLoop)
// W3DDisplay::draw ===========================================================
/** Draw the entire W3D Display */
//=============================================================================
//DECLARE_PERF_TIMER(W3DDisplay_draw)
// ?draw@W3DDisplay@@UAEXXZ
void W3DDisplay::draw()
{
    //USE_PERF_TIMER(W3DDisplay_draw)
    if (ApplicationHWnd && IsIconic(ApplicationHWnd)) return;
    updateAverageFPS();
    reinterpret_cast<BfmeQ1087 *>(this)->bfmeGo1087A();
    // compute debug statistics for display later
    if (callback2c==reinterpret_cast<DebugDisplayCallback006F3FC0 *>(__identifier("?Rva006E8DC0@@YAXXZ"))) gatherDebugStats();
    else if (callback2c==reinterpret_cast<DebugDisplayCallback006F3FC0 *>(j_0003413f)) rva006F2CC0();
    else if (callback2c==reinterpret_cast<DebugDisplayCallback006F3FC0 *>(j_0000d779)) rva006EE800();
    bool frozen = !Rva012F1464->fieldc4;
    /// @todo: I'm assuming the first view is our main 3D view.
    W3DView *view = reinterpret_cast<RvaDrawSlots *>(this)->slot74();
    // hack to let client spin fast in network games but still do effects at the same pace. -MDC
    unsigned delta = Rva012F1464->slot68() - bfmeY1058Unsigned;
    if (frozen) delta=0;
    else bfmeY1058Unsigned = Rva012F1464->slot68();
    bool fast=false;
    if (!Rva012F0898->isGamePaused() && Rva012ED5C8->fieldc59) fast=true;
    if (Rva012F076C->isTimeFast()) fast=true;
    if (!frozen && fast && !Rva012F0898->field11d && (Rva012F1464->slot68()%30)!=0) {
        view->updateCameraMovements();  // Update camera motion effects.
        Rva012F8064 += bfmeFrameLengthUnsigned;
        WW3D::Sync(Rva012F8064);
        return;
    }
    Debug_Statistics::Begin_Statistics(); //reset all counters (polygons, vertices, etc) before drawing
    //update state of all the terrain tracks (fade, remove, etc.)
    /// @todo: Is there a better place to put per-frame updates like this?
    if (Rva012ED5C8->fieldbb9!=1 && Rva012F9D98) Rva012F9D98->update();
    /// @todo Decouple framerate from timestep
    // for now, use constant time steps to avoid animations running independent of framerate
    Rva012F8064 += bfmeFrameLengthUnsigned*delta;
    // allow W3D to update its internals
    //	WW3D::Sync( GetTickCount() );
    WW3D::Sync(Rva012F8064);
    // Fast & Frozen time limits the time to 33 fps.
    static int prevTime=timeGetTime();
    int now=timeGetTime();
    if (Rva012F1600->slotd8()>1) {
        --Rva012BAA5C;
        if (Rva012BAA5C>1) return;
        Rva012BAA5C=Rva012F1600->slotd8();
        // limit the framerate, because while fast time is on, the game logic is running as fast as it can.
    } else prevTime=now-30; // do the first frame immediately.
    if (field111) return;
    do {
        if (Rva012ED5C8->fieldbb9!=1) {
            // limit the framerate
            while (Rva012ED5C8->field1e && now-prevTime <29) now=timeGetTime();
            prevTime=now;
        }
        if (Rva012F804C>0 && Rva012ED5C8->fieldecc) {
            Rva012ED5C8->fielded0=true;
            Rva012ED5C8->fielded4=6.28318530718f/(float)Rva012ED5C8->fieldecc;
            RECT rect;
            POINT point;
            GetClientRect(ApplicationHWnd,&rect);
            point.x=rect.left; point.y=rect.top;
            ClientToScreen(ApplicationHWnd,&point);
            rect.left=point.x; rect.top=point.y;
            point.x=rect.right; point.y=rect.bottom;
            ClientToScreen(ApplicationHWnd,&point);
            rect.right=point.x; rect.bottom=point.y;
            int width=rect.right-rect.left;
            int height=rect.bottom-rect.top;
            char *image=new char[Rva012ED5C8->fieldecc*height*width*3];
            for(int i=0; i<Rva012ED5C8->fieldecc; ++i) {
                Rva012ED5C8->fielded8=((float)i*(-6.28318530718f))/(float)Rva012ED5C8->fieldecc;
                Rva012ED5C8->fielded1=(i==Rva012ED5C8->fieldecc-1);
                if (!rva006EB500(now)) frozen=false;
                int count=Rva012ED5C8->fieldecc;
                captureScreen(image+((count/2+i)%count)*width*3,StrideValue006F3FC0(count*width*3));
            }
            --Rva012F804C;
            saveScreenShot(image,Rva012ED5C8->fieldecc*width,height);
            delete []image;
            Rva012ED5C8->fielded0=false;
        } else if (!rva006EB500(now)) break;
    } while (frozen && !Rva012F1600->slot74() &&
             (Rva012F0898->field10c==1 || Rva012F0898->field10c==5 || Rva012F0898->isGamePaused()));
    if (Rva012F804C>0 && !Rva012ED5C8->fieldecc) {
        --Rva012F804C;
        reinterpret_cast<RvaDrawSlots *>(this)->slot124();
    }
    Rva00754A10();
}  // end draw

// Evidence: primary W3DDisplay vtable 0x0111EDD0 slot 7 -> ILT 0x000093EF -> RVA 0x006F3FC0.
// Boundary ends with ret at 0x006F445F, size 1184 (Ghidra fragmented size 1178 is stale).
// Complete screenshot branch naturally produces the aligned frame; do not add explicit align.

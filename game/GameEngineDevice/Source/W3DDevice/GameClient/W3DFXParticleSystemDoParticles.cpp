// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Igame/Libraries/Source/WWVegas /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WW3D2 /Igame/Libraries/Source/WWVegas/WWDebug /Igame/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/shims/sweep /Iinputs/reference/shims/smudgenopool
// stlport
// Evidence: targets/game/reverse/identity_evidence/006fa9b0-render-count-recovery.md
#define Matrix4x4 Matrix4
#define __PLACEMENT_VEC_NEW_INLINE
#include "winbase_shim.h"
#include "camera.h"
#include "ww3d.h"
#include "rinfo.h"
#include "aabox.h"
#include "vector2.h"
#include "texture.h"
#include "color.h"
#include "ascii_string.h"
typedef int Int;
typedef float Real;
typedef bool Bool;
#include <GameClient/Smudge.h>
#include <vector>
#include <list>
#include <stddef.h>

class BaseHeightMapRenderObjClass {
public:
    bool getMaximumVisibleBox(const FrustumClass &, AABoxClass *, bool);
};
extern BaseHeightMapRenderObjClass *TheTerrainRenderObject;
struct Rva006FA9B0SmudgeProbe { unsigned char m_beforeProbe[0x40]; int m_probeColor; };
class SnowManager;
class W3DSnowManager { public: void render(RenderInfoClass &); };
extern SnowManager *TheSnowManager;
class GlobalData;
extern GlobalData *TheWritableGlobalData;
struct Rva006FA9B0GlobalData { unsigned char m_beforeHeat[0x1d]; bool m_useHeatEffects; };
int g_bfmeVal991 = 0;		// 0x012F822C
#define g_get_006f9ff0 WW3D::Are_Static_Sort_Lists_Enabled()
extern bool Rva012D6D75;
extern const char g_bfmeEmptyAscii[];
float GetGameClientRandomValueReal(float, float, char *, int);
class Rva005C30A0Owner {
public:
    float Rva005C30A0() const;
    float Rva005C3120() const;
};
class Rva005C3160Owner { public: float Rva005C3160() const; };
class Rva005C3180 { public: int dispatch() const; };
struct Rva006FA9B0Particle {
    unsigned char m_beforePosition[0x1c];
    Vector3 m_position;
    unsigned char m_beforeNext[0x14];
    Rva006FA9B0Particle *m_systemNext;
};
class Rva006FA9B0Renderer {
public:
    virtual void slot00();
    virtual void slot04();
    virtual void slot08();
    virtual void slot0c();
    virtual int render(RenderInfoClass &, const AABoxClass &, int *);
};
#include "../../../../Libraries/Source/templates/templates_trackingptr.h"

namespace FXParticleSystem
{
class ParticleSystem
{
public:
    unsigned char m_beforeKind[0xc];
    int m_kind;
    AsciiString m_name;
    unsigned char m_beforePriority[0x10];
    unsigned int m_deferredIndex24;
    unsigned char m_beforeHandles[0x70];
    TrackingPtr<ParticleSystem> *m_firstTrackingPtr, *m_lastTrackingPtr;
    Rva006FA9B0Particle *m_firstParticle;
    unsigned char m_beforeRenderer[0x124];
    Rva006FA9B0Renderer *m_renderer;
};
}
class BfmeHandleCX {
public:
    TextureClass *p;
    BfmeHandleCX() : p(0) {}
    ~BfmeHandleCX() { if (p) p->Release_Ref(); }
};
class ParticleSystemManager {
public:
    virtual void slot00(); virtual void slot04(); virtual void slot08();
    virtual void slot0c(); virtual void slot10(); virtual void slot14();
    virtual void slot18(); virtual void slot1c(); virtual void slot20();
    virtual void slot24(); virtual void setOnScreenParticleCount(int);
    unsigned char m_beforeList[0x7c];
    std::list<TrackingPtr<FXParticleSystem::ParticleSystem> > m_allParticleSystemList;
};
extern ParticleSystemManager *TheParticleSystemManager;
class W3DParticleSystemManager {
public:
    virtual void doParticles006FA9B0(RenderInfoClass &);
    unsigned char m_beforeFieldCount[0x84];
    int m_fieldParticleCount;
    unsigned char m_beforeOnScreen[4];
    int m_onScreenParticleCount;
    unsigned char m_beforeReady[0x28];
    bool m_readyToRender;
    std::vector<TrackingPtr<FXParticleSystem::ParticleSystem> > m_deferred[2];
};
typedef char check_owner_renderer[offsetof(FXParticleSystem::ParticleSystem,m_renderer)==0x1c8?1:-1];
typedef char check_handle[sizeof(TrackingPtr<FXParticleSystem::ParticleSystem>)==12?1:-1];
typedef char check_ready[offsetof(W3DParticleSystemManager,m_readyToRender)==0xbc?1:-1];
typedef char check_deferred[offsetof(W3DParticleSystemManager,m_deferred)==0xc0?1:-1];

// ?doParticles006FA9B0@W3DParticleSystemManager@@UAEXAAVRenderInfoClass@@@Z
void W3DParticleSystemManager::doParticles006FA9B0(RenderInfoClass &rinfo)
{
    if (!m_readyToRender) return;
    // external mechanism must tell us when it's OK to render again...
    m_readyToRender=false;
    //reset each frame
    g_bfmeVal991=0;
    if (TheSmudgeManager) TheSmudgeManager->setSmudgeCountLastFrame(0); //keep track of visible smudges
    const FrustumClass &frustum=rinfo.Camera.Get_Frustum();
    AABoxClass bbox;
    //Get a bounding box around our visible universe.  Bounded by terrain and the sky
    //so much tighter fitting volume than what's actually visible.  This will cull
    //particles falling under the ground.
    TheTerrainRenderObject->getMaximumVisibleBox(frustum,&bbox,true);
    //@todo lorenzen sez: put these in registers for sure
    float bcX=bbox.Center.X, bcY=bbox.Center.Y, bcZ=bbox.Center.Z;
    float beX=bbox.Extent.X, beY=bbox.Extent.Y, beZ=bbox.Extent.Z;
    SmudgeSet *set=0;
    if (TheSmudgeManager) set=TheSmudgeManager->addSmudgeSet(); //global smudge set through which all smudges are rendered.
    BfmeHandleCX texture;
    std::list<TrackingPtr<FXParticleSystem::ParticleSystem> > &systems=TheParticleSystemManager->m_allParticleSystemList;
    for (std::list<TrackingPtr<FXParticleSystem::ParticleSystem> >::iterator it=systems.begin();it!=systems.end();++it) {
        TrackingPtr<FXParticleSystem::ParticleSystem> sys(*it);
        if (!sys.m_obj) continue;
        // only look at particle/point style systems
        if (sys.m_obj->m_kind==6) continue;
        if (g_get_006f9ff0 && sys.m_obj->m_deferredIndex24>0 && sys.m_obj->m_deferredIndex24<2) {
            m_deferred[sys.m_obj->m_deferredIndex24].push_back(sys);
            continue;
        }
        const char *name=sys.m_obj->m_name.str();
        //temporary hack that checks if texture name starts with "SMUD" - if so, we can assume it's a smudge type
        if (/*sys->isUsingSmudge()*/ *(const unsigned int *)name==0x44554d53) {
            if (TheSmudgeManager && TheSmudgeManager->getHardwareSupport() &&
                ((Rva006FA9B0GlobalData *)TheWritableGlobalData)->m_useHeatEffects) {
                bool gotColor=false;
                //set-up all the per-particle
                for (Rva006FA9B0Particle *p=sys.m_obj->m_firstParticle;p;p=p->m_systemNext) {
                    const Vector3 *pos=&p->m_position;
                    float psize=((Rva005C30A0Owner *)p)->Rva005C30A0();
                    //Cull particle to edges of screen and terrain.
                    if (WWMath::Fabs(pos->X-bcX)>(beX+psize)) continue;
                    if (WWMath::Fabs(pos->Y-bcY)>(beY+psize)) continue;
                    if (WWMath::Fabs(pos->Z-bcZ)>(beZ+psize)) continue;
                    if (!gotColor) {
                        RGBColor *color=(RGBColor *)((Rva005C3180 *)p)->dispatch();
                        ((Rva006FA9B0SmudgeProbe *)TheSmudgeManager)->m_probeColor=color->getAsInt();
                        gotColor=true;
                    }
                    Smudge *smudge=set->addSmudgeToSet();
                    float jitter=((Rva005C30A0Owner *)p)->Rva005C3120();
                    smudge->m_pos.Set(pos->X,pos->Y,pos->Z);
                    smudge->m_offset.Set(
                        GetGameClientRandomValueReal(-2.0f*jitter,2.0f*jitter,"F:\\bfme\\Code\\gameenginedevice\\Source\\W3DDevice\\GameClient\\W3DFXParticleSystem.cpp",189),
                        GetGameClientRandomValueReal(-jitter,jitter,"F:\\bfme\\Code\\gameenginedevice\\Source\\W3DDevice\\GameClient\\W3DFXParticleSystem.cpp",189));
                    smudge->m_size=psize;
                    smudge->m_opacity=((Rva005C3160Owner *)p)->Rva005C3160();
                    ++g_bfmeVal991;
                }
            }
            continue;
        }
        Rva006FA9B0Renderer *renderer=sys.m_obj->m_renderer;
        if (renderer) {
            int count=renderer->render(rinfo,bbox,&m_fieldParticleCount);
            m_onScreenParticleCount+=count;
        }
    }// next system
    if (g_get_006f9ff0) {
        bool sorting=Rva012D6D75;
        if (sorting) Rva012D6D75=0;
        for (int pass=1;pass>=0;--pass) {
            int i=m_deferred[pass].size()-1;
            if (i>=0) {
                int byteOffset=i*sizeof(TrackingPtr<FXParticleSystem::ParticleSystem>);
                for (;i>=0;--i,byteOffset-=sizeof(TrackingPtr<FXParticleSystem::ParticleSystem>)) {
                    TrackingPtr<FXParticleSystem::ParticleSystem> sys(*(TrackingPtr<FXParticleSystem::ParticleSystem> *)((char *)m_deferred[pass].begin()+byteOffset));
                    if (!sys.m_obj) continue;
                    Rva006FA9B0Renderer *renderer=sys.m_obj->m_renderer;
                    if (renderer)
                        m_onScreenParticleCount+=renderer->render(rinfo,bbox,&m_fieldParticleCount);
                }
            }
            m_deferred[pass].clear();
        }
        if (sorting) Rva012D6D75=1;
    }
    /// @todo lorenzen sez: this should be debug only:
    TheParticleSystemManager->setOnScreenParticleCount(m_onScreenParticleCount);
    //Draw any particles belonging to weather effects
    if (TheSnowManager) ((W3DSnowManager *)TheSnowManager)->render(rinfo);
}

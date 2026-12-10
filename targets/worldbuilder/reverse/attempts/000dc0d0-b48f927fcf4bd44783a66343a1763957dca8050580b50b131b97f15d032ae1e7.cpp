#include <afxwin.h>

// The engine GlobalData instance the WorldBuilder toggles read and write through
// one pointer. Its identity is unproven, so the datum keeps an address-derived
// name; fields are named only where a recovered handler witnesses the role.
class Rva1064B30Object
{
public:
    unsigned char m_unrecovered_000[0x38];
    bool m_useCloudMap;                 // 0x38, ID_VIEW_SHOWCLOUDS
    unsigned char m_unrecovered_039[0x7];
    int m_extraBlends;                  // 0x40, ID_VIEW_SHOWEXTRABLENDS (1 <-> 2)
    bool m_useLightMap;                 // 0x44, ID_VIEW_SHOWMACROTEXTURE
    unsigned char m_unrecovered_045[0x47];
    bool m_showSoftWaterEdge;           // 0x8c, ID_VIEW_SHOWSOFTWATER
};

extern Rva1064B30Object *Rva1064B30;

// The engine terrain-render pointer the impassable-area handlers read through a
// null check; no export, string or class record names it, so the datum keeps an
// address-derived name and only the flag byte its own bias proves is named.
class Rva104AEC0Object
{
public:
    unsigned char m_unrecovered_0000[0x3014];
    bool m_showImpassableAreas;         // 0x3014, ID_VIEW_SHOWIMPASSABLEAREAS
};

extern Rva104AEC0Object *Rva104AEC0;

// Two .data bytes the map-boundary and ambient-sound toggles publish after their
// profile writes; nothing names them, so both keep address-derived names.
extern bool Rva100C89C;
extern bool Rva100C89D;

// The 2D region the entire-map refresh re-renders; only its size is witnessed.
struct IRegion2D
{
    int m_minX;
    int m_minY;
    int m_maxX;
    int m_maxY;
};

// The one virtual dispatch a recovered handler makes: the whole-map refresh calls
// the terrain view's updateHeightMapInView through slot 0x198. Slots 0x000..0x194
// are unnamed; only their count is witnessed, so they stay opaque declarations.
struct WbView3dVtbl
{
    virtual void m_unrecoveredSlot000();
    virtual void m_unrecoveredSlot004();
    virtual void m_unrecoveredSlot008();
    virtual void m_unrecoveredSlot00C();
    virtual void m_unrecoveredSlot010();
    virtual void m_unrecoveredSlot014();
    virtual void m_unrecoveredSlot018();
    virtual void m_unrecoveredSlot01C();
    virtual void m_unrecoveredSlot020();
    virtual void m_unrecoveredSlot024();
    virtual void m_unrecoveredSlot028();
    virtual void m_unrecoveredSlot02C();
    virtual void m_unrecoveredSlot030();
    virtual void m_unrecoveredSlot034();
    virtual void m_unrecoveredSlot038();
    virtual void m_unrecoveredSlot03C();
    virtual void m_unrecoveredSlot040();
    virtual void m_unrecoveredSlot044();
    virtual void m_unrecoveredSlot048();
    virtual void m_unrecoveredSlot04C();
    virtual void m_unrecoveredSlot050();
    virtual void m_unrecoveredSlot054();
    virtual void m_unrecoveredSlot058();
    virtual void m_unrecoveredSlot05C();
    virtual void m_unrecoveredSlot060();
    virtual void m_unrecoveredSlot064();
    virtual void m_unrecoveredSlot068();
    virtual void m_unrecoveredSlot06C();
    virtual void m_unrecoveredSlot070();
    virtual void m_unrecoveredSlot074();
    virtual void m_unrecoveredSlot078();
    virtual void m_unrecoveredSlot07C();
    virtual void m_unrecoveredSlot080();
    virtual void m_unrecoveredSlot084();
    virtual void m_unrecoveredSlot088();
    virtual void m_unrecoveredSlot08C();
    virtual void m_unrecoveredSlot090();
    virtual void m_unrecoveredSlot094();
    virtual void m_unrecoveredSlot098();
    virtual void m_unrecoveredSlot09C();
    virtual void m_unrecoveredSlot0A0();
    virtual void m_unrecoveredSlot0A4();
    virtual void m_unrecoveredSlot0A8();
    virtual void m_unrecoveredSlot0AC();
    virtual void m_unrecoveredSlot0B0();
    virtual void m_unrecoveredSlot0B4();
    virtual void m_unrecoveredSlot0B8();
    virtual void m_unrecoveredSlot0BC();
    virtual void m_unrecoveredSlot0C0();
    virtual void m_unrecoveredSlot0C4();
    virtual void m_unrecoveredSlot0C8();
    virtual void m_unrecoveredSlot0CC();
    virtual void m_unrecoveredSlot0D0();
    virtual void m_unrecoveredSlot0D4();
    virtual void m_unrecoveredSlot0D8();
    virtual void m_unrecoveredSlot0DC();
    virtual void m_unrecoveredSlot0E0();
    virtual void m_unrecoveredSlot0E4();
    virtual void m_unrecoveredSlot0E8();
    virtual void m_unrecoveredSlot0EC();
    virtual void m_unrecoveredSlot0F0();
    virtual void m_unrecoveredSlot0F4();
    virtual void m_unrecoveredSlot0F8();
    virtual void m_unrecoveredSlot0FC();
    virtual void m_unrecoveredSlot100();
    virtual void m_unrecoveredSlot104();
    virtual void m_unrecoveredSlot108();
    virtual void m_unrecoveredSlot10C();
    virtual void m_unrecoveredSlot110();
    virtual void m_unrecoveredSlot114();
    virtual void m_unrecoveredSlot118();
    virtual void m_unrecoveredSlot11C();
    virtual void m_unrecoveredSlot120();
    virtual void m_unrecoveredSlot124();
    virtual void m_unrecoveredSlot128();
    virtual void m_unrecoveredSlot12C();
    virtual void m_unrecoveredSlot130();
    virtual void m_unrecoveredSlot134();
    virtual void m_unrecoveredSlot138();
    virtual void m_unrecoveredSlot13C();
    virtual void m_unrecoveredSlot140();
    virtual void m_unrecoveredSlot144();
    virtual void m_unrecoveredSlot148();
    virtual void m_unrecoveredSlot14C();
    virtual void m_unrecoveredSlot150();
    virtual void m_unrecoveredSlot154();
    virtual void m_unrecoveredSlot158();
    virtual void m_unrecoveredSlot15C();
    virtual void m_unrecoveredSlot160();
    virtual void m_unrecoveredSlot164();
    virtual void m_unrecoveredSlot168();
    virtual void m_unrecoveredSlot16C();
    virtual void m_unrecoveredSlot170();
    virtual void m_unrecoveredSlot174();
    virtual void m_unrecoveredSlot178();
    virtual void m_unrecoveredSlot17C();
    virtual void m_unrecoveredSlot180();
    virtual void m_unrecoveredSlot184();
    virtual void m_unrecoveredSlot188();
    virtual void m_unrecoveredSlot18C();
    virtual void m_unrecoveredSlot190();
    virtual void m_unrecoveredSlot194();
    virtual void m_updateHeightMapInView(void *pHeightMap, int bShowImpassable,
                                         IRegion2D &range);
    virtual void m_unrecoveredSlot19C();
    virtual void m_unrecoveredSlot1A0();
    virtual void m_invalObjectInView(void *pObject);
};

// The document pointer the entire-map refresh reaches its height map through.
struct WbDocView
{
    unsigned char m_unrecovered_000[0x54];
    void *m_heightMap;                  // 0x54
};

// Only the fields the recovered handlers read are named; the rest stays unnamed storage.
class WbView3d
{
    unsigned char m_unrecovered_000[0x54];
    WbDocView *m_doc;                   // 0x54
    unsigned char m_unrecovered_058[0x11];
    bool m_showModels;
    unsigned char m_unrecovered_06A[0x1];
    bool m_showGarrisoned;
    unsigned char m_unrecovered_06C[0x1B8];
    bool m_showWireframe;
    unsigned char m_unrecovered_225[0x33];
    bool m_projection;
    bool m_showEntireMap;
    bool m_showShadows;
    unsigned char m_unrecovered_25B[0x1];
    bool m_showLayersList;
    bool m_showMapBoundaries;
    bool m_showAmbientSounds;
    unsigned char m_unrecovered_25F[0x1];
    bool m_showBoundingBoxes;
    bool m_showSightRanges;
    bool m_showWeaponRanges;
    bool m_highlightTestArt;
    bool m_showLetterbox;
    unsigned char m_unrecovered_265[0xF];
    int m_partialMapSize;

protected:
    void OnUpdateViewShowwireframe(CCmdUI *pCmdUI);
    void OnUpdateViewShowSoftWater(CCmdUI *pCmdUI);
    void OnViewShowclouds();
    void OnViewExtraBlends();
    void OnViewShowimpassableareas();
    void OnUpdateViewShowimpassableareas(CCmdUI *pCmdUI);
    void OnViewShowMapBoundaries();
    void OnViewShowAmbientSounds();
    void OnViewShowentire3dmap();
    void OnUpdateViewShowentire3dmap(CCmdUI *pCmdUI);
    void OnUpdateViewShowtopdownview(CCmdUI *pCmdUI);
    void OnUpdateViewShowshadows(CCmdUI *pCmdUI);
    void OnUpdateViewLayersList(CCmdUI *pCmdUI);
    void OnUpdateViewShowMapBoundaries(CCmdUI *pCmdUI);
    void OnUpdateViewShowAmbientSounds(CCmdUI *pCmdUI);
    void OnUpdateViewBoundingBoxes(CCmdUI *pCmdUI);
    void OnUpdateViewSightRanges(CCmdUI *pCmdUI);
    void OnUpdateViewWeaponRanges(CCmdUI *pCmdUI);
    void OnUpdateHighlightTestArt(CCmdUI *pCmdUI);
    void OnUpdateShowLetterbox(CCmdUI *pCmdUI);
    void OnUpdateViewShowModels(CCmdUI *pCmdUI);
    void OnUpdateViewGarrisoned(CCmdUI *pCmdUI);
    void OnUpdateViewPartialmapsize96x96(CCmdUI *pCmdUI);
    void OnUpdateViewPartialmapsize192x192(CCmdUI *pCmdUI);
    void OnUpdateViewPartialmapsize160x160(CCmdUI *pCmdUI);
    void OnUpdateViewPartialmapsize128x128(CCmdUI *pCmdUI);
    void OnViewShowwireframe();
    void OnShowLetterbox();
    void OnUpdateViewShowmacrotexture(CCmdUI *pCmdUI);
    void OnUpdateViewShowclouds(CCmdUI *pCmdUI);
    void OnViewShowmacrotexture();
    void OnUpdateViewShowExtraBlends(CCmdUI *pCmdUI);
    void OnViewShowModels();
    void resetRenderObjects();
};

void WbView3d::OnUpdateViewShowwireframe(CCmdUI *pCmdUI)
{
    pCmdUI->SetCheck(m_showWireframe ? 1 : 0);
}

void WbView3d::OnUpdateViewShowentire3dmap(CCmdUI *pCmdUI)
{
    pCmdUI->SetCheck(m_showEntireMap ? 1 : 0);
}

void WbView3d::OnUpdateViewShowtopdownview(CCmdUI *pCmdUI)
{
    pCmdUI->SetCheck(m_projection ? 1 : 0);
}

void WbView3d::OnUpdateViewShowshadows(CCmdUI *pCmdUI)
{
    pCmdUI->SetCheck(m_showShadows ? 1 : 0);
}

void WbView3d::OnUpdateViewLayersList(CCmdUI *pCmdUI)
{
    pCmdUI->SetCheck(m_showLayersList ? 1 : 0);
}

void WbView3d::OnUpdateViewShowMapBoundaries(CCmdUI *pCmdUI)
{
    pCmdUI->SetCheck(m_showMapBoundaries ? 1 : 0);
}

void WbView3d::OnUpdateViewShowAmbientSounds(CCmdUI *pCmdUI)
{
    pCmdUI->SetCheck(m_showAmbientSounds ? 1 : 0);
}

void WbView3d::OnUpdateViewBoundingBoxes(CCmdUI *pCmdUI)
{
    pCmdUI->SetCheck(m_showBoundingBoxes ? 1 : 0);
}

void WbView3d::OnUpdateViewSightRanges(CCmdUI *pCmdUI)
{
    pCmdUI->SetCheck(m_showSightRanges ? 1 : 0);
}

void WbView3d::OnUpdateViewWeaponRanges(CCmdUI *pCmdUI)
{
    pCmdUI->SetCheck(m_showWeaponRanges ? 1 : 0);
}

void WbView3d::OnUpdateHighlightTestArt(CCmdUI *pCmdUI)
{
    pCmdUI->SetCheck(m_highlightTestArt ? 1 : 0);
}

void WbView3d::OnUpdateShowLetterbox(CCmdUI *pCmdUI)
{
    pCmdUI->SetCheck(m_showLetterbox ? 1 : 0);
}

void WbView3d::OnUpdateViewShowModels(CCmdUI *pCmdUI)
{
    pCmdUI->SetCheck(m_showModels ? 1 : 0);
}

void WbView3d::OnUpdateViewGarrisoned(CCmdUI *pCmdUI)
{
    pCmdUI->SetCheck(m_showGarrisoned ? 1 : 0);
}

void WbView3d::OnUpdateViewPartialmapsize96x96(CCmdUI *pCmdUI)
{
    pCmdUI->SetCheck(m_partialMapSize == 97 ? 1 : 0);
}

void WbView3d::OnUpdateViewPartialmapsize192x192(CCmdUI *pCmdUI)
{
    pCmdUI->SetCheck(m_partialMapSize == 192 ? 1 : 0);
}

void WbView3d::OnUpdateViewPartialmapsize160x160(CCmdUI *pCmdUI)
{
    pCmdUI->SetCheck(m_partialMapSize == 161 ? 1 : 0);
}

void WbView3d::OnUpdateViewPartialmapsize128x128(CCmdUI *pCmdUI)
{
    pCmdUI->SetCheck(m_partialMapSize == 129 ? 1 : 0);
}

void WbView3d::OnViewShowwireframe()
{
    m_showWireframe = !m_showWireframe;
    ::AfxGetApp()->WriteProfileInt("MainFrame", "ShowWireframe", m_showWireframe ? 1 : 0);
}

void WbView3d::OnShowLetterbox()
{
    bool show = !m_showLetterbox;
    m_showLetterbox = show;
    ::AfxGetApp()->WriteProfileInt("MainFrame", "ShowLetterBox", show ? 1 : 0);
}

void WbView3d::OnUpdateViewShowmacrotexture(CCmdUI *pCmdUI)
{
    pCmdUI->SetCheck(Rva1064B30->m_useLightMap ? 1 : 0);
}

void WbView3d::OnUpdateViewShowclouds(CCmdUI *pCmdUI)
{
    pCmdUI->SetCheck(Rva1064B30->m_useCloudMap ? 1 : 0);
}

void WbView3d::OnViewShowmacrotexture()
{
    Rva1064B30->m_useLightMap = !Rva1064B30->m_useLightMap;
}

void WbView3d::OnUpdateViewShowExtraBlends(CCmdUI *pCmdUI)
{
    pCmdUI->SetCheck(Rva1064B30->m_extraBlends > 1 ? 1 : 0);
}

void WbView3d::OnUpdateViewShowSoftWater(CCmdUI *pCmdUI)
{
    pCmdUI->SetCheck(Rva1064B30->m_showSoftWaterEdge ? 1 : 0);
}

void WbView3d::OnViewShowclouds()
{
    Rva1064B30->m_useCloudMap = !Rva1064B30->m_useCloudMap;
    ::AfxGetApp()->WriteProfileInt("GameOptions", "cloudMap", Rva1064B30->m_useCloudMap);
}

void WbView3d::OnViewExtraBlends()
{
    Rva1064B30->m_extraBlends = Rva1064B30->m_extraBlends == 1 ? 2 : 1;
    ::AfxGetApp()->WriteProfileInt("MainFrame", "ShowExtraBlends",
                                   Rva1064B30->m_extraBlends > 1 ? 1 : 0);
}

void WbView3d::OnViewShowimpassableareas()
{
    if (Rva104AEC0) {
        Rva104AEC0->m_showImpassableAreas = !Rva104AEC0->m_showImpassableAreas;
    }
}

void WbView3d::OnUpdateViewShowimpassableareas(CCmdUI *pCmdUI)
{
    bool showImpassable = false;
    if (Rva104AEC0) {
        showImpassable = Rva104AEC0->m_showImpassableAreas;
    }
    pCmdUI->SetCheck(showImpassable ? 1 : 0);
}

void WbView3d::OnViewShowMapBoundaries()
{
    m_showMapBoundaries = !m_showMapBoundaries;
    ::AfxGetApp()->WriteProfileInt("MainFrame", "ShowMapBoundaries",
                                   m_showMapBoundaries ? 1 : 0);
    Rva100C89C = m_showMapBoundaries;
}

void WbView3d::OnViewShowAmbientSounds()
{
    m_showAmbientSounds = !m_showAmbientSounds;
    ::AfxGetApp()->WriteProfileInt("MainFrame", "ShowAmbientSounds",
                                   m_showAmbientSounds ? 1 : 0);
    Rva100C89D = m_showAmbientSounds;
}

void WbView3d::OnViewShowentire3dmap()
{
    m_showEntireMap = !m_showEntireMap;
    IRegion2D range = {0, 0, 0, 0};
    reinterpret_cast<WbView3dVtbl *>(this)->m_updateHeightMapInView(
        m_doc->m_heightMap, false, range);
    reinterpret_cast<CWnd *>(this)->Invalidate(false);
    ::AfxGetApp()->WriteProfileInt("MainFrame", "ShowEntireMap",
                                   m_showEntireMap ? 1 : 0);
}

void WbView3d::OnViewShowModels()
{
    const bool showModels = !m_showModels;
    m_showModels = showModels;
    ::AfxGetApp()->WriteProfileInt("MainFrame", "ShowModels", showModels ? 1 : 0);
    resetRenderObjects();
    reinterpret_cast<WbView3dVtbl *>(this)->m_invalObjectInView(NULL);
}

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

// Only the fields the recovered handlers read are named; the rest stays unnamed storage.
class WbView3d
{
    unsigned char m_unrecovered_000[0x69];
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

#include <afxwin.h>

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

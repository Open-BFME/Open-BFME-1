#include <afxwin.h>

// Only the fields the recovered handlers read are named; the rest stays unnamed storage.
class WbView3d
{
    unsigned char m_unrecovered_000[0x224];
    bool m_showWireframe;
    unsigned char m_unrecovered_225[0x33];
    bool m_projection;
    bool m_showEntireMap;
    bool m_showShadows;

protected:
    void OnUpdateViewShowwireframe(CCmdUI *pCmdUI);
    void OnUpdateViewShowentire3dmap(CCmdUI *pCmdUI);
    void OnUpdateViewShowtopdownview(CCmdUI *pCmdUI);
    void OnUpdateViewShowshadows(CCmdUI *pCmdUI);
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

#include <afxwin.h>

class CMainFrame : public CFrameWnd
{
    // 0x2510 bytes of frame state before the camera-options window; the MFC
    // class record only bounds the whole object, so this span stays unnamed.
    unsigned char m_unrecovered_000[0x2510 - sizeof(CFrameWnd)];

protected:
    // Offset 0x2510. The only witnessed use is CWnd::ShowWindow, so the member
    // keeps the base type its one call proves.
    CWnd m_cameraOptions;

    void OnViewBrushfeedback();
    void OnUpdateViewBrushfeedback(CCmdUI *pCmdUI);
    void OnEditCameraoptions();
};

// The donor's inline accessors would be authored definitions here; the
// handlers read the flag directly instead.
class DrawObject
{
    friend class CMainFrame;

protected:
    static bool m_disableFeedback;
};

void CMainFrame::OnViewBrushfeedback()
{
    if (!DrawObject::m_disableFeedback) {
        DrawObject::m_disableFeedback = true;
        ::AfxGetApp()->WriteProfileInt("MainFrame", "ShowBrushFeedback", 0);
    } else {
        DrawObject::m_disableFeedback = false;
        ::AfxGetApp()->WriteProfileInt("MainFrame", "ShowBrushFeedback", 1);
    }
}

void CMainFrame::OnUpdateViewBrushfeedback(CCmdUI *pCmdUI)
{
    pCmdUI->SetCheck(!DrawObject::m_disableFeedback ? 1 : 0);
}

void CMainFrame::OnEditCameraoptions()
{
    m_cameraOptions.ShowWindow(SW_SHOWNA);
}

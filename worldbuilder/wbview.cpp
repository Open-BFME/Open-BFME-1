#include <afxwin.h>

// Only the fields the recovered handlers read are named; the rest stays unnamed storage.
class WbView
{
    unsigned char m_unrecovered_000[0x78];
    bool m_lockHorizontal;
    unsigned char m_unrecovered_079[0x7f];
    bool m_pickInfantry;
    unsigned char m_unrecovered_0F9[0x0d];

protected:
    void OnLockHorizontal();
    void OnUpdateLockHorizontal(CCmdUI *pCmdUI);
    void OnPickInfantry();
};

void WbView::OnLockHorizontal()
{
    m_lockHorizontal = !m_lockHorizontal;
}

void WbView::OnUpdateLockHorizontal(CCmdUI *pCmdUI)
{
    pCmdUI->SetCheck(m_lockHorizontal ? 1 : 0);
}

void WbView::OnPickInfantry()
{
    m_pickInfantry = !m_pickInfantry;
}

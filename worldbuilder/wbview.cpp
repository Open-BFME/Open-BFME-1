#include <afxwin.h>

// The map-object list the mirror update walks; no export, string or class record
// names the datum, so it keeps an address-derived name and only the fields the
// walk tests are named.
class MapObject
{
public:
    unsigned char m_unrecovered_000[0x4];
    MapObject *m_next;                  // 0x04
    unsigned char m_unrecovered_008[0x18];
    unsigned char m_drawFlags;          // 0x20, FLAG_DRAWS_IN_MIRROR bit 0
    unsigned char m_unrecovered_021[0x23];
    unsigned char m_selectionFlags;     // 0x44, selected bit 0
};

class Rva1064AE4Object
{
public:
    MapObject *m_firstMapObject;
};

extern Rva1064AE4Object *Rva1064AE4;

// Only the fields the recovered handlers read are named; the rest stays unnamed storage.
class WbView
{
    unsigned char m_unrecovered_000[0x68];
    bool m_showObjects;                 // 0x68
    unsigned char m_unrecovered_069;
    bool m_showNames;                   // 0x6A
    unsigned char m_unrecovered_06B;
    bool m_showWaypoints;               // 0x6C
    bool m_showPolygonTriggers;         // 0x6D
    bool m_showTerrain;                 // 0x6E
    unsigned char m_unrecovered_06F[0x9];
    bool m_lockHorizontal;
    unsigned char m_unrecovered_079[0x7d];

    // Sixteen pick-category bytes at 0xF6..0x105: each OnPick handler inverts
    // its own byte, its OnUpdate handler checks that byte, and OnPickAnything
    // fills the whole block with 1s. Only the eight offsets a body reads are
    // named; the other eight keep unnamed storage.
    unsigned char m_unrecovered_0F6[0x2];
    bool m_pickInfantry;                // 0xF8
    bool m_pickShrubbery;               // 0xF9
    bool m_pickManMade;                 // 0xFA
    bool m_pickNatural;                 // 0xFB
    bool m_pickDebris;                  // 0xFC
    unsigned char m_unrecovered_0FD;
    bool m_pickSounds;                  // 0xFE
    unsigned char m_unrecovered_0FF[0x2];
    bool m_pickRoads;                   // 0x101
    bool m_pickWaypoints;               // 0x102
    unsigned char m_unrecovered_103[0x3];
    unsigned char m_unrecovered_106[0xB];
    bool m_snapToGrid;                  // 0x111

protected:
    void OnLockHorizontal();
    void OnUpdateLockHorizontal(CCmdUI *pCmdUI);
    void OnPickInfantry();
    void OnUpdatePickInfantry(CCmdUI *pCmdUI);
    void OnUpdatePickShrubbery(CCmdUI *pCmdUI);
    void OnUpdatePickManMade(CCmdUI *pCmdUI);
    void OnUpdatePickNatural(CCmdUI *pCmdUI);
    void OnUpdatePickDebris(CCmdUI *pCmdUI);
    void OnUpdatePickWaypoints(CCmdUI *pCmdUI);
    void OnUpdatePickRoads(CCmdUI *pCmdUI);
    void OnUpdatePickSounds(CCmdUI *pCmdUI);
    void OnUpdateViewShowObjects(CCmdUI *pCmdUI);
    void OnUpdateViewShowwaypoints(CCmdUI *pCmdUI);
    void OnUpdateViewShowpolygontriggers(CCmdUI *pCmdUI);
    void OnViewShowpolygontriggers();
    void OnUpdateObjectpropertiesReflectsinmirror(CCmdUI *pCmdUI);
    void OnUpdateShowNames(CCmdUI *pCmdUI);
    void OnUpdateShowTerrain(CCmdUI *pCmdUI);
    void OnUpdateViewSnaptogrid(CCmdUI *pCmdUI);
    void OnPickAnything();
    void OnPickWaypoints();
    void OnPickRoads();
    void OnPickSounds();
    void OnPickDebris();
    void OnPickNatural();
    void OnPickManMade();
    void OnPickShrubbery();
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

void WbView::OnPickShrubbery()
{
    m_pickShrubbery = !m_pickShrubbery;
}

void WbView::OnPickManMade()
{
    m_pickManMade = !m_pickManMade;
}

void WbView::OnPickNatural()
{
    m_pickNatural = !m_pickNatural;
}

void WbView::OnPickDebris()
{
    m_pickDebris = !m_pickDebris;
}

void WbView::OnPickSounds()
{
    m_pickSounds = !m_pickSounds;
}

void WbView::OnPickRoads()
{
    m_pickRoads = !m_pickRoads;
}

void WbView::OnPickWaypoints()
{
    m_pickWaypoints = !m_pickWaypoints;
}

void WbView::OnPickAnything()
{
    // Pick every category: the sixteen byte flags at 0xF6..0x105 all go to 1.
    unsigned char *flags = reinterpret_cast<unsigned char *>(&m_unrecovered_0F6);
    for (int i = 0; i < 16; ++i) {
        flags[i] = 1;
    }
}

void WbView::OnUpdatePickInfantry(CCmdUI *pCmdUI)
{
    pCmdUI->SetCheck(m_pickInfantry ? 1 : 0);
}

void WbView::OnUpdateShowNames(CCmdUI *pCmdUI)
{
    pCmdUI->SetCheck(m_showNames ? 1 : 0);
}

void WbView::OnUpdateShowTerrain(CCmdUI *pCmdUI)
{
    pCmdUI->SetCheck(m_showTerrain ? 1 : 0);
}

void WbView::OnUpdateViewSnaptogrid(CCmdUI *pCmdUI)
{
    pCmdUI->SetCheck(m_snapToGrid ? 1 : 0);
}

void WbView::OnUpdatePickShrubbery(CCmdUI *pCmdUI)
{
    pCmdUI->SetCheck(m_pickShrubbery ? 1 : 0);
}

void WbView::OnUpdatePickManMade(CCmdUI *pCmdUI)
{
    pCmdUI->SetCheck(m_pickManMade ? 1 : 0);
}

void WbView::OnUpdatePickNatural(CCmdUI *pCmdUI)
{
    pCmdUI->SetCheck(m_pickNatural ? 1 : 0);
}

void WbView::OnUpdatePickDebris(CCmdUI *pCmdUI)
{
    pCmdUI->SetCheck(m_pickDebris ? 1 : 0);
}

void WbView::OnUpdatePickWaypoints(CCmdUI *pCmdUI)
{
    pCmdUI->SetCheck(m_pickWaypoints ? 1 : 0);
}

void WbView::OnUpdatePickRoads(CCmdUI *pCmdUI)
{
    pCmdUI->SetCheck(m_pickRoads ? 1 : 0);
}

void WbView::OnUpdatePickSounds(CCmdUI *pCmdUI)
{
    pCmdUI->SetCheck(m_pickSounds ? 1 : 0);
}

void WbView::OnUpdateViewShowObjects(CCmdUI *pCmdUI)
{
    pCmdUI->SetCheck(m_showObjects ? 1 : 0);
}

void WbView::OnUpdateViewShowwaypoints(CCmdUI *pCmdUI)
{
    pCmdUI->SetCheck(m_showWaypoints ? 1 : 0);
}

void WbView::OnUpdateViewShowpolygontriggers(CCmdUI *pCmdUI)
{
    pCmdUI->SetCheck(m_showPolygonTriggers ? 1 : 0);
}

void WbView::OnViewShowpolygontriggers()
{
    m_showPolygonTriggers = !m_showPolygonTriggers;
    ::AfxGetApp()->WriteProfileInt("MainFrame", "ShowPolygonTriggers",
                                   m_showPolygonTriggers ? 1 : 0);
}

void WbView::OnUpdateObjectpropertiesReflectsinmirror(CCmdUI *pCmdUI)
{
    bool reflects = false;
    bool multiple = false;
    bool first = true;

    for (MapObject *pMapObj = Rva1064AE4->m_firstMapObject; pMapObj; pMapObj = pMapObj->m_next) {
        if ((pMapObj->m_selectionFlags & 1) == 0) {
            continue;
        }
        if ((pMapObj->m_drawFlags & 1) != 0) {
            if (!first && !reflects) {
                multiple = true;
            }
            reflects = true;
        } else if (!first && reflects) {
            multiple = true;
        }
        first = false;
    }

    int val = 0;
    if (reflects) {
        val = 1;
    }
    if (multiple) {
        val = 2;
    }
    pCmdUI->SetCheck(val);
}

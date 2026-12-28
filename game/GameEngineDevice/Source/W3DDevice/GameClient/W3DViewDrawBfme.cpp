// cl: /O2 /DNDEBUG /MD /Igame/Libraries/Include /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWMath
//
// W3DView::draw, retail 0x0073E050 (5,129 bytes), reached through ILT 0x0002BD5A
// from slot 12 of the SubsystemInterface table 0x01121764. That base sits at
// +0xFC, so `this` arrives as the sub-object and every View call goes through
// this-0xFC. The structure follows Open BFME 2's W3DViewDraw.cpp and Zero Hour's
// W3DView::draw: the scene with its screen filter, the glow passes, the debug-AI
// overlays (path, goal 3, waypoints 7, bridges 2), the ten drawable icon stages
// and the 2D scene. BFME 1 has no separate bloom manager branch, writes the
// custom pass mode directly, and reads the goal and current cells of the selected
// object where BFME 2 asks for finished positions.
//
// Display::drawLine is inline here as in the header: the compiler expands it in
// some places and calls the shared copy 0x00479E00 in others, exactly like retail.
#include "../../../../GameEngine/Include/Common/ScalarTypes.h"
#include "Lib/Coord2D.h"
#include "Lib/Coord3D.h"
#include "Lib/ICoord2D.h"
#include "../../../../GameEngine/Include/Common/Enums/FilterTypes.h"
#include "../../../../GameEngine/Include/Common/Enums/FilterModes.h"
#include "../../../../Libraries/Source/WWVegas/WWMath/vector3.h"
struct IRegion2D { ICoord2D lo; ICoord2D hi; };
class CameraClass;
enum CustomScenePassModes { SCENE_PASS_DEFAULT, SCENE_PASS_ALPHA_MASK };

#define SLOTS4(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3();
#define SLOTS16(p) SLOTS4(p##a) SLOTS4(p##b) SLOTS4(p##c) SLOTS4(p##d)

class RTS3DScene {
public:
	void doRender(CameraClass *camera);
	void setCustomPassMode(CustomScenePassModes mode) { m_customPassMode = mode; }
	CustomScenePassModes getCustomPassMode() { return m_customPassMode; }
	char m_pad0[0x18];
	int ExtraPassPolyRenderMode;
	char m_pad1c[0x868 - 0x1c];
	CustomScenePassModes m_customPassMode;
};
class RTS2DScene { public: void doRender(CameraClass *camera); };
class W3DDisplay { public: static RTS3DScene *m_3DScene; static RTS2DScene *m_2DScene; };

class Display {
public:
	SLOTS4(a) SLOTS4(b) virtual void c0(); virtual void c1(); virtual void c2();
	virtual UnsignedInt getWidth(); virtual UnsignedInt getHeight();
	virtual void d1(); virtual void d2(); virtual void d3();
	SLOTS16(e) SLOTS4(f) SLOTS4(g) SLOTS4(h)
	virtual void beginLines(); // +0xB0
	virtual void hh1();
	virtual void drawLineBatched(Real startX, Real startY, Real endX, Real endY, Real lineWidth, UnsignedInt color); // +0xB8
	virtual void hh3();
	SLOTS4(i) virtual void j0(); virtual void j1(); virtual void j2();
	virtual void endLines(); // +0xDC
	void drawLine(Real startX, Real startY, Real endX, Real endY, Real lineWidth, UnsignedInt color)
	{
		beginLines();
		drawLineBatched(startX, startY, endX, endY, lineWidth, color);
		endLines();
	}
};
extern Display *TheDisplay;

class BaseHeightMapRenderObjClass { public: char m_pad[0x301C]; float m_minWaterOpacity; Real getMinOpacity() const { return m_minWaterOpacity; } };
extern BaseHeightMapRenderObjClass *TheTerrainRenderObject;

class DX8Wrapper { public: static void Clear(bool clear_color, bool clear_z_stencil, bool clear_stencil, const Vector3 &color, float dest_alpha = 0.0f, float z = 1.0f, unsigned int stencil = 0); };

class GlobalData { public: char m_pad0[0xA88]; int m_debugAI; char m_padA8C[0xDBD - 0xA8C]; bool field0DBD; };
extern GlobalData *TheWritableGlobalData;

class GameLODManager { public: char m_pad0[0x16C4]; int m_level; };
extern GameLODManager *TheGameLODManager;

// 0x00421E10 returns the address of the active glow settings block.
struct GlowSettings { bool m_enabled; char m_pad01[0x20]; bool m_multiPass; };
unsigned int __cdecl bfmeCurrentCU();
static inline GlowSettings *getGlowSettings() { return (GlowSettings *)bfmeCurrentCU(); }

class W3DShaderManager {
public:
	static bool filterPreRender(FilterTypes filter, bool &skipRender, CustomScenePassModes &scenePassMode);
	static bool filterPostRender(FilterTypes filter, FilterModes mode, Coord2D &scrollDelta, bool &doExtraRender);
};
// BFME passes the display size as a fifth word; the dispatcher 0x00716A50 is
// recorded under Zero Hour's four-argument name and forwards the extra word.
typedef bool (__cdecl *FilterPostRender)(FilterTypes filter, FilterModes mode, Coord2D &scrollDelta, bool &doExtraRender, Coord2D &size);
#define FILTER_POST_RENDER ((FilterPostRender)&W3DShaderManager::filterPostRender)

extern UnsignedInt HighlightColorIndex;

bool ClipLine2D(ICoord2D *p1, ICoord2D *p2, ICoord2D *c1, ICoord2D *c2, IRegion2D *clipRegion);

class PathNode {
public:
	PathNode *getNext() { return m_next; }
	const Coord3D *getPosition() const { return &m_pos; }
	int getLayer() const { return m_layer; }
	PathNode *m_next;
	int m_id;
	char m_pad8[4];
	Coord3D m_pos;
	int m_layer;
};
class Path { public: PathNode *getFirstNode() { return m_path; } int m_0; PathNode *m_path; };

struct BridgeInfo {
	BridgeInfo();
	Coord3D from, to; Real bridgeWidth;
	Coord3D fromLeft, fromRight, toLeft, toRight;
	Int m_rest[8];
};
class Bridge {
public:
	Bridge *getNext() { return m_next; }
	void getBridgeInfo(BridgeInfo *info) { *info = m_bridgeInfo; }
	int m_0; Bridge *m_next; int m_8; BridgeInfo m_bridgeInfo;
};
extern "C" void __identifier( "?m@Gen_003d5c90@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva003D5C50FieldAddress@@QAEPADXZ" )() throw( ... );
class Pathfinder {
public:
	__forceinline Path * rva003D5C90(  )
	{
		union { void (*symbol)(); Path * (Pathfinder::*member)(  ); } call;
		call.symbol = &__identifier( "?m@Gen_003d5c90@@QAEHXZ" );
		return (this->*call.member)(  );
	} // the debug path
	__forceinline const Coord3D * rva003D5C50(  )
	{
		union { void (*symbol)(); const Coord3D * (Pathfinder::*member)(  ); } call;
		call.symbol = &__identifier( "?get@Rva003D5C50FieldAddress@@QAEPADXZ" );
		return (this->*call.member)(  );
	} // the debug path's target position
	Bridge *getFirstBridge() { return m_firstBridge; }
	char m_pad0[0x858]; Bridge *m_firstBridge;
};
class AI { public: Pathfinder *pathfinder() { return m_pathfinder; } char m_pad0[0xC]; Pathfinder *m_pathfinder; };
extern AI *TheAI;

class Object {
public:
	const ICoord2D *getPathfindGoalCell() const { return &m_pathfindGoalCell; }
	const ICoord2D *getPathfindCurrentCell() const { return &m_pathfindCurCell; }
	char m_pad0[0x9C]; ICoord2D m_pathfindGoalCell; ICoord2D m_pathfindCurCell;
};
class Drawable { public: Object *getObject() { return m_object; } char m_pad0[0xFC]; Object *m_object; };
void drawablePostDraw(Drawable *draw, void *userData);

class InGameUI {
public:
	SLOTS16(a) SLOTS16(b) SLOTS16(c) SLOTS4(d) SLOTS4(e) SLOTS4(f)
	virtual Int getSelectCount(); // +0xF0
	virtual void g1(); virtual void g2(); virtual void g3(); virtual void g4();
	virtual Drawable *getFirstSelectedDrawable(); // +0x104
};
extern InGameUI *TheInGameUI;

class Waypoint {
public:
	Waypoint *getNext() { return m_next; }
	Int getNumLinks() { return m_numLinks; }
	Waypoint *getLink(Int ndx) { if (ndx >= 0 && ndx < 8) return m_links[ndx]; return 0; }
	const Coord3D *getLocation() const { return &m_location; }
	char m_pad0[0xC]; Coord3D m_location; int m_18; Waypoint *m_next; Waypoint *m_links[8]; int m_40; Waypoint *m_44; int m_48; Int m_numLinks;
};
class TerrainLogic {
public:
	SLOTS4(a) virtual void b0(); virtual void b1(); virtual void b2();
	virtual Real getGroundHeight(Real x, Real y, Int a, Coord3D *normal, Int b); // +0x1C
	SLOTS16(c) SLOTS4(d) virtual void e0(); virtual void e1();
	virtual Waypoint *getFirstWaypoint(); // +0x78
};
extern TerrainLogic *TheTerrainLogic;

class GameClient {
public:
	SLOTS16(a) SLOTS4(b) virtual void c0(); virtual void c1();
	virtual void iterateDrawables(void (*func)(Drawable *, void *), void *userData); // +0x58
	void resetRenderedObjectCount() { m_renderedObjectCount = 0; }
	void drawIconUIGroup(int stage);
	char m_pad4[0xC0 - 4]; int m_renderedObjectCount;
};
extern GameClient *TheGameClient;

class View {
public:
	SLOTS4(a) SLOTS4(b) SLOTS4(c) virtual void d0(); virtual void d1(); virtual void d2();
	virtual Int getWidth(); // +0x3C
	virtual void d4();
	virtual Int getHeight(); // +0x44
	virtual void d6(); virtual void d7(); SLOTS4(e) SLOTS4(f) SLOTS4(g) SLOTS16(h) SLOTS16(i) SLOTS16(j) SLOTS4(k) virtual void m0(); virtual void m1(); virtual void m2();
	virtual Int worldToScreenTriReturn(const Coord3D *w, ICoord2D *s); // +0x15C
	char m_pad4[0xFC - 4];
};
class SubsystemInterface { public: SLOTS4(s) SLOTS4(t) SLOTS4(u) virtual void draw(); int m_4; };

class W3DView : public View, public SubsystemInterface {
public:
	CameraClass *m_3DCamera; CameraClass *m_2DCamera;
	FilterModes m_viewFilterMode; FilterTypes m_viewFilter;
	bool m_isWireFrameEnabled; bool m_nextWireFrameEnabled;
	virtual void draw();
private:
	void calcDeltaScroll(Coord2D &screenDelta);
};

void W3DView::draw( void )
{
	Bool skipRender = false;
	Bool doExtraRender = false;
	CustomScenePassModes origPassMode = W3DDisplay::m_3DScene->getCustomPassMode();
	CustomScenePassModes customScenePassMode = origPassMode;
	Bool preRenderResult = false;

	if (m_viewFilterMode && m_viewFilter > 0 && m_viewFilter < 10)
	{
		preRenderResult = W3DShaderManager::filterPreRender(m_viewFilter, skipRender, customScenePassMode);
	}

	if (!skipRender)
	{
		W3DDisplay::m_3DScene->setCustomPassMode(customScenePassMode);
		W3DDisplay::m_3DScene->doRender( m_3DCamera );
		W3DDisplay::m_3DScene->ExtraPassPolyRenderMode = 0;
		m_isWireFrameEnabled = m_nextWireFrameEnabled;
	}

	if (m_viewFilterMode && preRenderResult && m_viewFilter > 0 && m_viewFilter < 10)
	{
		Coord2D deltaScroll;
		calcDeltaScroll(deltaScroll);
		Coord2D displaySize;
		displaySize.x = (Real)TheDisplay->getWidth();
		displaySize.y = (Real)TheDisplay->getHeight();
		if (!FILTER_POST_RENDER(m_viewFilter, m_viewFilterMode, deltaScroll, doExtraRender, displaySize))
		{
			m_viewFilter = (FilterTypes)9;
			m_viewFilterMode = (FilterModes)15;
		}
	}

	if (doExtraRender)
	{
		DX8Wrapper::Clear(false, true, true, Vector3(0.0f,0.0f,0.0f), TheTerrainRenderObject->getMinOpacity());
		W3DDisplay::m_3DScene->setCustomPassMode(SCENE_PASS_DEFAULT);
		W3DDisplay::m_3DScene->doRender( m_3DCamera );
		Coord2D deltaScroll;
		Coord2D displaySize;
		displaySize.x = (Real)TheDisplay->getWidth();
		displaySize.y = (Real)TheDisplay->getHeight();
		FILTER_POST_RENDER(m_viewFilter, m_viewFilterMode, deltaScroll, doExtraRender, displaySize);
	}

	Bool lowLOD = false;
	if (TheGameLODManager && TheGameLODManager->m_level <= 1)
		lowLOD = true;

	Bool specialFilter = false;
	if (m_viewFilter == 7 || m_viewFilter == 6 || m_viewFilter == 8)
		specialFilter = true;

	if (origPassMode == 0 && specialFilter)
	{
		Bool skip = false;
		Bool always = true;
		customScenePassMode = SCENE_PASS_DEFAULT;
		if (m_viewFilter == 8)
			always = false;
		if (getGlowSettings()->m_enabled || always)
		{
			W3DShaderManager::filterPreRender((FilterTypes)4, skip, origPassMode);
			if (!skip)
			{
				Coord2D delta;
				delta.x = 0.0f;
				delta.y = 0.0f;
				Coord2D size;
				size.x = (Real)TheDisplay->getWidth();
				size.y = (Real)TheDisplay->getHeight();
				DX8Wrapper::Clear(false, true, true, Vector3(0.0f,0.0f,0.0f), TheTerrainRenderObject->getMinOpacity());
				W3DDisplay::m_3DScene->setCustomPassMode((CustomScenePassModes)6);
				W3DDisplay::m_3DScene->doRender( m_3DCamera );
				HighlightColorIndex = 0;
				Bool extra;
				FILTER_POST_RENDER((FilterTypes)4, (FilterModes)6, delta, extra, size);
				FILTER_POST_RENDER((FilterTypes)4, (FilterModes)6, delta, extra, size);
			}
		}
		W3DDisplay::m_3DScene->setCustomPassMode(SCENE_PASS_DEFAULT);
	}
	else if (origPassMode == 0 && getGlowSettings()->m_enabled && !lowLOD)
	{
		Bool skip = true;
		W3DShaderManager::filterPreRender((FilterTypes)4, skip, origPassMode);
		if (!skip)
		{
			Coord2D delta;
			delta.x = 0.0f;
			delta.y = 0.0f;
			Coord2D size;
			size.x = (Real)TheDisplay->getWidth();
			size.y = (Real)TheDisplay->getHeight();
			DX8Wrapper::Clear(false, true, true, Vector3(0.0f,0.0f,0.0f), TheTerrainRenderObject->getMinOpacity());
			Bool extra;
			if (!getGlowSettings()->m_multiPass)
			{
				W3DDisplay::m_3DScene->setCustomPassMode((CustomScenePassModes)3);
				if (!TheWritableGlobalData->field0DBD)
					W3DDisplay::m_3DScene->doRender( m_3DCamera );
				FILTER_POST_RENDER((FilterTypes)4, (FilterModes)6, delta, extra, size);
				FILTER_POST_RENDER((FilterTypes)4, (FilterModes)6, delta, extra, size);
			}
			else
			{
				W3DDisplay::m_3DScene->setCustomPassMode((CustomScenePassModes)6);
				W3DDisplay::m_3DScene->doRender( m_3DCamera );
				HighlightColorIndex = 0;
				FILTER_POST_RENDER((FilterTypes)4, (FilterModes)6, delta, extra, size);
				FILTER_POST_RENDER((FilterTypes)4, (FilterModes)6, delta, extra, size);
				W3DShaderManager::filterPreRender((FilterTypes)4, skip, origPassMode);
				W3DDisplay::m_3DScene->setCustomPassMode((CustomScenePassModes)4);
				W3DDisplay::m_3DScene->doRender( m_3DCamera );
				HighlightColorIndex = 1;
				FILTER_POST_RENDER((FilterTypes)4, (FilterModes)6, delta, extra, size);
				FILTER_POST_RENDER((FilterTypes)4, (FilterModes)6, delta, extra, size);
				W3DShaderManager::filterPreRender((FilterTypes)4, skip, origPassMode);
				W3DDisplay::m_3DScene->setCustomPassMode((CustomScenePassModes)5);
				W3DDisplay::m_3DScene->doRender( m_3DCamera );
				HighlightColorIndex = 2;
				FILTER_POST_RENDER((FilterTypes)4, (FilterModes)6, delta, extra, size);
				FILTER_POST_RENDER((FilterTypes)4, (FilterModes)6, delta, extra, size);
			}
			W3DDisplay::m_3DScene->setCustomPassMode(SCENE_PASS_DEFAULT);
		}
	}

	if( TheWritableGlobalData->m_debugAI )
	{
		// setup screen clipping region
		IRegion2D clipRegion;
		clipRegion.lo.x = 0;
		clipRegion.lo.y = 0;
		clipRegion.hi.x = getWidth();
		clipRegion.hi.y = getHeight();

		if (TheAI->pathfinder()->rva003D5C90())
		{
			UnsignedInt color = 0xFFFFFF00;
			ICoord2D start, end;
			PathNode *prevNode = TheAI->pathfinder()->rva003D5C90()->getFirstNode();

			if (worldToScreenTriReturn( prevNode->getPosition(), &start ) == 0) {
				TheDisplay->drawLine( start.x-3, start.y-3, start.x+3, start.y-3, 1.0f, color );
				TheDisplay->drawLine( start.x+3, start.y-3, start.x+3, start.y+3, 1.0f, color );
				TheDisplay->drawLine( start.x+3, start.y+3, start.x-3, start.y+3, 1.0f, color );
				TheDisplay->drawLine( start.x-3, start.y+3, start.x-3, start.y-3, 1.0f, color );
			}
			for( PathNode *node = prevNode->getNext(); node; node = node->getNext() )
			{
				Int k;
				Coord3D s, e;
				Coord3D delta;
				s = *node->getPosition();
				e = *prevNode->getPosition();
				delta.x = e.x-s.x;
				delta.y = e.y-s.y;
				delta.z = e.z-s.z;
				color = 0xFFFFFF00;
				if (node->getLayer() == 16)
					color = 0xFF0000FF;
				else if (node->getLayer() > 1 && node->getLayer() < 16)
					color = 0xFF00FFFF;
				for (k = 0; k<10; k++) {
					Real factor1 = (k)/10.0;
					Real factor2 = (k+1)/10.0;
					s = *node->getPosition();
					e = *node->getPosition();
					s.x += delta.x*factor1;
					s.y += delta.y*factor1;
					s.z += delta.z*factor1;
					e.x += delta.x*factor2;
					e.y += delta.y*factor2;
					e.z += delta.z*factor2;
					Bool onScreen1 = worldToScreenTriReturn( &e, &end ) == 0;
					Bool onScreen2 = worldToScreenTriReturn( &s, &start ) == 0;
					if (!onScreen1 && !onScreen2) {
						continue; // neither point visible.
					}
					ICoord2D clipStart, clipEnd;
					if( ClipLine2D( &start, &end, &clipStart, &clipEnd, &clipRegion ) ) {
						TheDisplay->drawLine( clipStart.x, clipStart.y, clipEnd.x, clipEnd.y, 1.0f, color );
					}
				}
				prevNode = node;
				if (node->getNext()) {
					if (worldToScreenTriReturn( node->getPosition(), &start ) == 0) {
						TheDisplay->drawLine( start.x-4, start.y, start.x+3, start.y, 1.0f, color );
					}
				}
			}
			color = 0xFFFFFF00;
			if (prevNode && worldToScreenTriReturn( prevNode->getPosition(), &start ) == 0) {
				TheDisplay->drawLine( start.x-4, start.y, start.x+3, start.y, 1.0f, color );
				TheDisplay->drawLine( start.x, start.y-4, start.x, start.y+3, 1.0f, color );
			}
			color = 0xFFFF0000;
			const Coord3D *pos = TheAI->pathfinder()->rva003D5C50();
			if (worldToScreenTriReturn( pos, &start ) == 0) {
				TheDisplay->drawLine( start.x-3, start.y, start.x+3, start.y, 1.0f, color );
				TheDisplay->drawLine( start.x, start.y-3, start.x, start.y+3, 1.0f, color );
			}
		}

		if (TheWritableGlobalData->m_debugAI == 3 && TheInGameUI->getSelectCount() == 1)
		{
			Object *obj = TheInGameUI->getFirstSelectedDrawable()->getObject();
			ICoord2D start = *obj->getPathfindGoalCell();
			ICoord2D end = *obj->getPathfindCurrentCell();
			if (start.x != -1)
			{
				Coord3D goalPos, pathPos;
				goalPos.x = start.x * 10;
				goalPos.y = start.y * 10;
				goalPos.z = 0;
				goalPos.z = TheTerrainLogic->getGroundHeight(goalPos.x, goalPos.y, 1, 0, 1);
				pathPos.x = end.x * 10;
				pathPos.y = end.y * 10;
				pathPos.z = 0;
				pathPos.z = TheTerrainLogic->getGroundHeight(pathPos.x, pathPos.y, 1, 0, 1);
				Bool onScreen1 = worldToScreenTriReturn( &goalPos, &start ) == 0;
				Bool onScreen2 = worldToScreenTriReturn( &pathPos, &end ) == 0;
				ICoord2D clipStart, clipEnd;
				if ((onScreen1 || onScreen2) && ClipLine2D( &start, &end, &clipStart, &clipEnd, &clipRegion ))
					TheDisplay->drawLine( clipStart.x, clipStart.y, clipEnd.x, clipEnd.y, 1.0f, 0xFF00FF00 );
			}
		}

		if (TheWritableGlobalData->m_debugAI == 7)
		{
			IRegion2D clipRegion;
			clipRegion.lo.x = 0;
			clipRegion.lo.y = 0;
			clipRegion.hi.x = getWidth();
			clipRegion.hi.y = getHeight();
			for (Waypoint *way = TheTerrainLogic->getFirstWaypoint(); way; way = way->getNext())
			{
				for (Int i = -1; i < way->getNumLinks(); i++)
				{
					Waypoint *link = (i < 0) ? way->m_44 : way->getLink(i);
					if (!link)
						continue;
					Coord3D s, e, delta;
					const Coord3D *sp = way->getLocation();
					s.x = sp->x; s.y = sp->y; s.z = sp->z;
					const Coord3D *ep = link->getLocation();
					e.x = ep->x; e.y = ep->y; e.z = ep->z;
					delta.x = e.x - s.x;
					delta.y = e.y - s.y;
					delta.z = e.z - s.z;
					for (Int k = 0; k < 10; k++)
					{
						double factor1 = k/10.0;
						double factor2 = (k+1)/10.0;
						s = *way->getLocation();
						e = *way->getLocation();
						s.x += delta.x*factor1;
						s.y += delta.y*factor1;
						s.z += delta.z*factor1;
						e.x += delta.x*factor2;
						e.y += delta.y*factor2;
						e.z += delta.z*factor2;
						ICoord2D start, end;
						Bool onScreen1 = worldToScreenTriReturn( &e, &end ) == 0;
						Bool onScreen2 = worldToScreenTriReturn( &s, &start ) == 0;
						if (!onScreen1 && !onScreen2)
							continue;
						ICoord2D clipStart, clipEnd;
						if (ClipLine2D( &start, &end, &clipStart, &clipEnd, &clipRegion ))
							TheDisplay->drawLine( clipStart.x, clipStart.y, clipEnd.x, clipEnd.y, 1.0f, i < 0 ? 0xFFFF0000 : 0xFFFFFF00 );
					}
				}
			}
		}

		if (TheWritableGlobalData->m_debugAI == 2)
		{
			IRegion2D clipRegion;
			clipRegion.lo.x = 0;
			clipRegion.lo.y = 0;
			clipRegion.hi.x = getWidth();
			clipRegion.hi.y = getHeight();
			for (Bridge *bridge = TheAI->pathfinder()->getFirstBridge(); bridge; bridge = bridge->getNext())
			{
				BridgeInfo info;
				bridge->getBridgeInfo(&info);
				for (Int i = 0; i < 3; i++)
				{
					Coord3D from, to;
					UnsignedInt color = 0xFFFF0000;
					if (i == 0) {
						from = info.from;
						to = info.to;
					} else if (i == 1) {
						color = 0xFF00FF00;
						from = info.fromLeft;
						to = info.fromRight;
					} else {
						color = 0xFF00FF00;
						from = info.toLeft;
						to = info.toRight;
					}
					ICoord2D start, end;
					Bool onScreen1 = worldToScreenTriReturn( &to, &end ) == 0;
					Bool onScreen2 = worldToScreenTriReturn( &from, &start ) == 0;
					if (!onScreen1 || !onScreen2)
						continue;
					ICoord2D clipStart, clipEnd;
					if (ClipLine2D( &start, &end, &clipStart, &clipEnd, &clipRegion ))
						TheDisplay->drawLine( clipStart.x, clipStart.y, clipEnd.x, clipEnd.y, 1.0f, color );
				}
			}
		}
	}

	TheGameClient->resetRenderedObjectCount();
	TheGameClient->iterateDrawables( drawablePostDraw, (View *)this );

	for (Int layer = 0; layer < 10; layer++)
		TheGameClient->drawIconUIGroup(layer);

	// Render 2D scene
	W3DDisplay::m_2DScene->doRender( m_2DCamera );
}

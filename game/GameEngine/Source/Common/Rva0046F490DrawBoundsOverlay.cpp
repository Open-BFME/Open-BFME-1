// cl: /DNDEBUG /MD /EHsc /O2 /Ob2
// Retail 0x0046F490: draws the RadialClockOverlay1/2 images over [pos, pos+size).
// Sibling of Rva0046F3D0DrawImageAt.cpp; no named caller, so owners stay address-derived.

#include "../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

#include "../../Include/Common/ScalarTypes.h"


#include "../../../Libraries/Source/math/MathCoord2D.h"

class Image;

class ImageCollection
{
public:
	const Image *findImageByName(const AsciiString &name);
};
extern ImageCollection *TheMappedImageCollection;

// Returned through hidden storage: retail 0x0046CA40 ends `ret 8` and its
// fallback path writes {1.0f, 0} into the caller's slot.
struct Rva0046CA40Result
{
	Rva0046CA40Result(Real value, Int arg) : threshold(value), m_arg(arg) {}
	Real threshold;
	Int m_arg;
};

struct Rva00579160Manager
{
	Rva0046CA40Result computeThreshold(void *obj);	// retail ILT 0x0002E249 -> 0x0046CA40
};
// Nothing defines computeThreshold; bind the call to its pinned ILT.
#pragma comment(linker, "/alternatename:?computeThreshold@Rva00579160Manager@@QAE?AURva0046CA40Result@@PAX@Z=?lookupThreshold_0046CA40@Rva0046CA40Owner@@QAE?AURva0046CA40Result@@PBD@Z")
// Retail's manager global at 0x012F19E8 is EA's WindowManager singleton (defined
// in GameClient/GUI/WindowManager.cpp); the TU-local Rva00579160Manager view
// above is reached by casting the canonical global.
class WindowManager;
extern WindowManager *g_rva012F19E8WindowManager;

// Retail 0x0046EC50 (ILT 0x00034338): thiscall, `ret 0x1c`, forwards its seven
// arguments to Display slot 0xD0 between slots 0xB0 and 0xDC.
class Display
{
public:
	void bfmeRunD(const Image *image, Real x0, Real y0, Real x1, Real y1, Real value, Int color);
	// Nothing defines this name; its pin is the five-byte ILT ?j_00034338@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeRunD@Display@@QAEXPBVImage@@MMMMMH@Z=?bfmeRunD@Bfme5Host@@QAEXHHHHHHH@Z")
};
extern Display *TheDisplay;

struct LocalPlayerTemplateView
{
	char m_pad[0x118];
	char m_flag118;
};

struct Rva002EE330Player
{
	char m_pad[0x4];
	LocalPlayerTemplateView *m_template04;
};

struct Rva002EE330PlayerList
{
	char m_pad[0xc];
	Rva002EE330Player *m_localPlayer;
};

// retail [0x012ED748] EA's `PlayerList *ThePlayerList;`; the TU-local view type
// above is cast to at each use so the decorated name is the canonical one.
class PlayerList;
extern PlayerList *ThePlayerList;

static __forceinline Rva002EE330PlayerList *thePlayers()
{
	return (Rva002EE330PlayerList *)ThePlayerList;
}

struct Rva006C9270GlobalData
{
	char m_pad[0x1214];
	Int m_color1214;
	Int m_color1218;
};
class GlobalData;								///< retail pointee at 0x012ED5C8
extern GlobalData *TheWritableGlobalData;		///< retail [0x012ED5C8]

void Rva0046F490DrawBoundsOverlay(const Coord2D *pos, const Coord2D *size, void *self)
{
	Rva0046CA40Result result = ((Rva00579160Manager *)g_rva012F19E8WindowManager)->computeThreshold(self);
	if (result.threshold >= 0.0f && result.threshold < 1.0f)
	{
		static const Image *overlay1 = TheMappedImageCollection->findImageByName(AsciiString("RadialClockOverlay1"));
		static const Image *overlay2 = TheMappedImageCollection->findImageByName(AsciiString("RadialClockOverlay2"));

		Int color = 0;
		if (thePlayers() && thePlayers()->m_localPlayer)
		{
			LocalPlayerTemplateView *t = thePlayers()->m_localPlayer->m_template04;
			if (t && t->m_flag118)
				color = ((Rva006C9270GlobalData *)TheWritableGlobalData)->m_color1218;
			else
				color = ((Rva006C9270GlobalData *)TheWritableGlobalData)->m_color1214;
		}

		if (overlay1 && result.m_arg)
			TheDisplay->bfmeRunD(overlay1, pos->x, pos->y, pos->x + size->x,
				pos->y + size->y, result.threshold * 100.0f, result.m_arg);
		if (overlay2)
			TheDisplay->bfmeRunD(overlay2, pos->x, pos->y, pos->x + size->x,
				pos->y + size->y, result.threshold * 100.0f, color);
	}
}

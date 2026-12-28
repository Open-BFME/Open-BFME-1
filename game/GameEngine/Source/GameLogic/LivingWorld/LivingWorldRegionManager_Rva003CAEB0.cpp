// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
//
// Retail 0x003CAEB0 (782 bytes): the cursor hover update of the living-world
// region manager.  Its matched sibling 0x003CB290 (LivingWorldRegionManager_
// Rva003CB290.cpp) reaches it through ILT 0x000483BA with its own this.
// The body asks the campaign object at 0x012F1028 for the cursor position,
// turns it into a world position, looks the region up with the matched member
// 0x003C8160, and swaps the mouseover and mouseout border effects when the
// region under the cursor changed.
//
// The region holder at +0x04, its effect owner at +0x40 and the 0x003BAD00
// owner ABI are the layout the sibling already uses.  Names without other
// evidence stay address-derived.

#include "ascii_string.h"
#include "../../../../Libraries/Include/Lib/Coord3D.h"
#include "../../../../Libraries/Include/Lib/ICoord2D.h"

class Glo012F1028Type
{
public:
	char m_pad00[0x1C];
	unsigned char m_cursorValid;	// +0x1C
	char m_pad1D[3];
	ICoord2D m_cursor;				// +0x20
};

extern "C" Glo012F1028Type *__identifier("?TheLivingWorldLogic@@3PAVLivingWorldLogic@@A");
#define Glo012F1028 __identifier("?TheLivingWorldLogic@@3PAVLivingWorldLogic@@A")

class Glo012F7048CampaignGateMode
{
public:
	virtual void slot00() = 0;
	virtual void slot04() = 0;
	virtual void slot08() = 0;
	virtual void slot0C() = 0;
	virtual void slot10() = 0;
	virtual void slot14() = 0;
	virtual void slot18() = 0;
	virtual void slot1C() = 0;
	virtual void slot20(const ICoord2D *screen, Coord3D *world) = 0;
};

extern "C" Glo012F7048CampaignGateMode *__identifier("?g_rva012F7048LivingWorld@@3PAVRva006092D0State@@A");
#define Glo012F7048 __identifier("?g_rva012F7048LivingWorld@@3PAVRva006092D0State@@A")

class LivingWorldRegion
{
public:
	int owner() const { return m_owner; }
	const void *effectKey() const { return m_effectKey; }

private:
	char m_pad00[0x28];
	char m_effectKey[0x8C];			// +0x28
	int m_owner;					// +0xB4
};

extern int __cdecl Rva003C92A0(int first, int second);

extern "C" void __identifier("?notify04@Rva003BAD00Owner@@QAEXHH@Z")() throw(...);
extern "C" void __identifier("?notify08@Rva003BAD00Owner@@QAEXHH@Z")() throw(...);
static __forceinline int rva003CAEB0StrRef(const AsciiString &s) { return (int)&s; }
class Rva003BAD00Owner
{
public:
	__forceinline void notify04(const AsciiString &key, int value)
	{
		union { void (*symbol)(); void (Rva003BAD00Owner::*member)(const AsciiString &, int); } call;
		call.symbol = &__identifier("?notify04@Rva003BAD00Owner@@QAEXHH@Z");
		(this->*call.member)(key, value);
	}
	__forceinline void notify08(const AsciiString &key, int value)
	{
		union { void (*symbol)(); void (Rva003BAD00Owner::*member)(const AsciiString &, int); } call;
		call.symbol = &__identifier("?notify08@Rva003BAD00Owner@@QAEXHH@Z");
		(this->*call.member)(key, value);
	}
	void notify0C(int key, int payload, int value);
};

class LivingWorldRegionManager
{
public:
	void rva003CAEB0();
	LivingWorldRegion *rva003C8160(Coord3D *position);

private:
	Rva003BAD00Owner *effectOwner() { return (Rva003BAD00Owner *)((char *)m_regions + 0x40); }

	void *m_vtable;
	void *m_regions;				// +0x04
	void *m_selectedRegion;			// +0x08
	LivingWorldRegion *m_hoverRegion;	// +0x0C
};

// ?rva003CAEB0@LivingWorldRegionManager@@QAEXXZ
void LivingWorldRegionManager::rva003CAEB0()
{
	if (!Glo012F1028->m_cursorValid)
		return;

	ICoord2D screen;
	Coord3D world;
	screen = Glo012F1028->m_cursor;
	Glo012F7048->slot20(&screen, &world);

	LivingWorldRegion *region = rva003C8160(&world);
	if (region == m_hoverRegion)
		return;

	Rva003BAD00Owner *owner = effectOwner();
	if (m_hoverRegion)
	{
		owner->notify08(AsciiString("MouseoverEffectFlareupOwned"), 1);
		owner->notify08(AsciiString("MouseoverEffectFlareupContested"), 1);

		LivingWorldRegion *previous = m_hoverRegion;
		if (Rva003C92A0(previous->owner(), previous->owner()) == 1)
		{
			owner->notify08(AsciiString("MouseoutEffectFlareupOwned"), 1);
			owner->notify0C(rva003CAEB0StrRef(AsciiString("MouseoutEffectFlareupOwned")), (int)m_hoverRegion->effectKey(), 1);
			owner->notify04(AsciiString("MouseoutEffectFlareupOwned"), 1);
		}
		else
		{
			owner->notify08(AsciiString("MouseoutEffectFlareupContested"), 1);
			owner->notify0C(rva003CAEB0StrRef(AsciiString("MouseoutEffectFlareupContested")), (int)m_hoverRegion->effectKey(), 1);
			owner->notify04(AsciiString("MouseoutEffectFlareupContested"), 1);
		}
	}

	if (region)
	{
		int newOwner = region->owner();
		if (Rva003C92A0(newOwner, newOwner) == 1)
		{
			owner->notify0C(rva003CAEB0StrRef(AsciiString("MouseoverEffectFlareupOwned")), (int)region->effectKey(), 1);
			owner->notify04(AsciiString("MouseoverEffectFlareupOwned"), 0);
		}
		else
		{
			owner->notify0C(rva003CAEB0StrRef(AsciiString("MouseoverEffectFlareupContested")), (int)region->effectKey(), 1);
			owner->notify04(AsciiString("MouseoverEffectFlareupContested"), 0);
		}
	}

	m_hoverRegion = region;
}

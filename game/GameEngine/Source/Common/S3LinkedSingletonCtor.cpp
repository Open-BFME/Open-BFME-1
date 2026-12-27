// Retail 0x00490420, 40 bytes, from targets/game/reverse/reloc_names.csv.
//
// It has no call at all: its base constructor is inline and consists
// of storing the base vftable and pushing this onto a global singly-linked
// list at +0x04. The derived vftable then overwrites the base's, which is the
// ordinary two-vptr-store shape of a constructor with a polymorphic base. The
// flag at +0x0C is written as a byte, so it is a bool.



// Retail 0x012F3350: use the existing data owner; retain the local pointee view.
#include "../../Include/Common/bfme_table_slot.h"

extern "C" void __identifier("??_GGen_004902A0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GLoadScreen@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?update@LoadScreen@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?returnTrue@Rva00490460VirtualBool@@UAE_NXZ")() throw(...);

extern class Gen_004902A0 *g_bfmeHeadCA;			// 0x012F3350

class BfmeLinkedSingleton
{
public:
	BfmeLinkedSingleton(void)
	{
		m_bfmeNext = reinterpret_cast<BfmeLinkedSingleton *>(g_bfmeHeadCA);

		g_bfmeHeadCA = reinterpret_cast<Gen_004902A0 *>(static_cast<BfmeLinkedSingleton *>(this));
	}

	BFME_TABLE_BASE
	BFME_TABLE_SLOT( screen0, BfmeLinkedSingleton, "??_GGen_004902A0@@UAEPAXI@Z" )
	virtual void screen1() = 0;

	BfmeLinkedSingleton *m_bfmeNext;				// +0x04
};

class Gen_00490420 : public BfmeLinkedSingleton
{
public:
	BFME_TABLE_SLOT( screen0, BfmeLinkedSingleton, "??_GLoadScreen@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( screen1, BfmeLinkedSingleton, "?update@LoadScreen@@UAEXH@Z" )
	virtual void screen2() = 0;
	virtual void screen3() = 0;
	virtual void screen4() = 0;
	BFME_TABLE_SLOT( screen5, BfmeLinkedSingleton, "?returnTrue@Rva00490460VirtualBool@@UAE_NXZ" )
	Gen_00490420(void);


private:
	int m_bfme0008;							// +0x08
	bool m_bfme000C;						// +0x0C
};

// ??0Gen_00490420@@QAE@XZ
Gen_00490420::Gen_00490420(void)
	: m_bfme0008(0),
	  m_bfme000C(true)
{
}

// Address-derived struct-returning forwarder at retail RVA 0x005C36C0.
// The guarded pointer at +0x1C4 is independently proven to be the receiver:
// retail leaves it in ECX for the call through ILT 0x0002F4AA to the matched
// 0x005FAE40 body.  The public owner and method identity remain unknown.

#include "../../Include/Common/ScalarTypes.h"

// ?rva005FAE40@Rva005FAE40Receiver@@QAE?AURva005C36C0Vec3@@PAXM00@Z is pinned at ILT 0x0002F4AA, the 5-byte row ?j_0002f4aa@@YAXXZ whose target is an
// already-matched body; nothing defines the name, so bind it to the stub row
// the retail call uses rather than adding a second voice of that body.
#pragma comment(linker, "/alternatename:?rva005FAE40@Rva005FAE40Receiver@@QAE?AURva005C36C0Vec3@@PAXM00@Z=?bfmeGet1269@BfmeA1269@@QAEXPAUBfmeVec1269@@HHHH@Z")

// Retail 0x01075334 is the single float defined once by
// game/GameEngine/Source/Common/BfmeConv1813.cpp as ?g_bfmeDefaultBU@@3MA
// (targets/game/reverse/data_rows.csv); this TU only reads it, so the
// declaration drops `const` to mangle as the defining object spells it.
extern Real g_bfmeDefaultBU;
extern const Real g_rva0107533C;

struct Rva005C36C0Vec3
{
	Rva005C36C0Vec3(Real xValue, Real yValue, Real zValue)
		: x(xValue), y(yValue), z(zValue) {}

	Real x;
	Real y;
	Real z;
};

class BfmeG1269
{
public:
	unsigned char m_head[0xAB4];
	Real m_valueAB4;
};

// Retail's global at 0x012ED5C8 is Common/GlobalData.cpp's GlobalData
// *TheWritableGlobalData; only the +0xAB4 real is needed here, so the
// reference takes the canonical type and BfmeG1269 is a view cast in.
class GlobalData;
extern GlobalData *TheWritableGlobalData;

class Rva005FAE40Receiver
{
public:
	Rva005C36C0Vec3 rva005FAE40(void *owner, Real scale, void *first, void *second);
};

class Rva005C36C0Owner
{
public:
	Rva005C36C0Vec3 rva005C36C0(void *first, void *second);

private:
	unsigned char m_head[0x180];
	void *m_value180;
	unsigned char m_mid[0x40];
	Rva005FAE40Receiver *m_receiver;
};

Rva005C36C0Vec3 Rva005C36C0Owner::rva005C36C0(void *first, void *second)
{
	if (m_receiver != 0)
		return m_receiver->rva005FAE40(m_value180,
			(*(volatile Real *)&( (BfmeG1269 *)TheWritableGlobalData )->m_valueAB4 + g_bfmeDefaultBU) * g_rva0107533C,
			first, second);

	return Rva005C36C0Vec3(0, 0, 0);
}

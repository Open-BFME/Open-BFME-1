// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: bounds-centre effect point helper at retail 0x00259CD0 (near-twin of 0x0025D6E0, constant 1 vs 2).

#include "../../../../Include/Common/ScalarTypes.h"

struct Coord3D_259CD0
{
	Real x;
	Real y;
	Real z;
};

struct Region3D_259CD0
{
	Coord3D_259CD0 lo;
	Coord3D_259CD0 hi;
};

struct BfmeModeAZC
{
	unsigned char pad[0x0c];
	int mode;
	void bfmeStopAZC(int value);
	// Nothing defines this name; its pin is the five-byte ILT ?j_0003db77@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeStopAZC@BfmeModeAZC@@QAEXH@Z=?j_0003db77@@YAXXZ")
};

// Retail 0x012f0fe0: use the existing data owner; retain the local pointee view.
extern struct RetailGlobalWeatherSystem *TheGlobalWeatherSystem;
extern const Real g_rva0107533C;

class BfmeThingCOF
{
public:
	virtual void slot00();
	virtual void slot01();
	virtual void slot02();
	virtual void slot03();
	virtual void slot04();
	virtual void slot05();
	virtual void slot06();
	virtual void slot07();
	virtual void slot08();
	virtual void slot09();
	virtual void slot10();
	virtual void slot11();
	virtual void slot12();
	virtual void slot13();
	virtual void slot14();
	virtual void slot15();
	virtual void slot16();
	virtual void slot17();
	virtual void slot18();
	virtual void slot19();
	virtual void slot20();
	virtual void slot21();
	virtual void slot22();
	virtual void slot23();
	virtual void slot24();
	virtual void slot25();
	bool bfmeAskCOF();
	// Nothing defines this name; its pin is the five-byte ILT ?j_00011f77@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeAskCOF@BfmeThingCOF@@QAE_NXZ=?j_00011f77@@YAXXZ")
	void bfmeRunCOF(void *, void *, void *, void *);
	// Nothing defines this name; its pin is the five-byte ILT ?j_0001bb21@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeRunCOF@BfmeThingCOF@@QAEXPAX000@Z=?j_0001bb21@@YAXXZ")

	private:
		unsigned char pad[0x214 - 0x04];

	public:
		BfmeThingCOF *containedBy;
};

class TerrainLogic_259CD0
{
public:
	virtual void slot00();
	virtual void slot01();
	virtual void slot02();
	virtual void slot03();
	virtual void slot04();
	virtual void slot05();
	virtual void slot06();
	virtual void slot07();
	virtual void getExtentIncludingBorder(Region3D_259CD0 *extent);
};

// Retail 0x012EF4CC is EA's singleton; only its type spelling matters for the
// mangled name, so this TU declares it canonically and keeps its own TU-local
// view of the vtable for the members it touches.
class TerrainLogic;

extern TerrainLogic *TheTerrainLogic;

class Rva00259CD0Dispatch
{
public:
	void apply(Coord3D_259CD0 *subject);

private:
	unsigned char pad[4];
	BfmeThingCOF *thing;
};

// ?apply@Rva00259CD0Dispatch@@QAEXPAUCoord3D_259CD0@@@Z
void Rva00259CD0Dispatch::apply(Coord3D_259CD0 *subject)
{
	if (reinterpret_cast<BfmeModeAZC *>(TheGlobalWeatherSystem)->mode == 1)
		return;

	BfmeThingCOF *object = thing;
	reinterpret_cast<BfmeModeAZC *>(TheGlobalWeatherSystem)->bfmeStopAZC(1);
	if (object->containedBy != 0)
	{
		Region3D_259CD0 extent;
		((TerrainLogic_259CD0 *)TheTerrainLogic)->getExtentIncludingBorder(&extent);
		Coord3D_259CD0 point;
		point.x = (extent.lo.x + extent.hi.x) * g_rva0107533C;
		point.y = (extent.lo.y + extent.hi.y) * g_rva0107533C;
		point.z = subject->z;
		BfmeThingCOF *containedBy = object->containedBy;
		if (containedBy != 0 && !containedBy->bfmeAskCOF())
			containedBy->bfmeRunCOF(&point, 0, 0, 0);
	}
}

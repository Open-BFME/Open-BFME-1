// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: FreezingRain effect point helper at retail 0x0025D6E0.

#include "../../../../Include/Common/ScalarTypes.h"

#include "../../../../../Libraries/Source/math/MathCoord3D.h"

struct Region3D
{
	Coord3D lo;
	Coord3D hi;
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

class TerrainLogic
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
	virtual void getExtentIncludingBorder(Region3D *extent);
};

extern TerrainLogic *TheTerrainLogic;

// Retail ILT 0x00011F77 (body 0x0042DAA0) proves the predicate checked here
// is FXList::bfmeIsBlocked; the receiver is respelled at the call site.
class FXList
{
public:
	bool bfmeIsBlocked();
};

class Rva0025D7E0FreezingRainDispatch
{
public:
	void apply(Coord3D *subject);

private:
	unsigned char pad[4];
	BfmeThingCOF *thing;
};

// ?apply@Rva0025D7E0FreezingRainDispatch@@QAEXPAVCoord3D@@@Z
void Rva0025D7E0FreezingRainDispatch::apply(Coord3D *subject)
{
	if (reinterpret_cast<BfmeModeAZC *>(TheGlobalWeatherSystem)->mode == 2)
		return;

	BfmeThingCOF *object = thing;
	reinterpret_cast<BfmeModeAZC *>(TheGlobalWeatherSystem)->bfmeStopAZC(2);
	if (object->containedBy != 0)
	{
		Region3D extent;
		TheTerrainLogic->getExtentIncludingBorder(&extent);
		Coord3D point;
		point.x = (extent.lo.x + extent.hi.x) * g_rva0107533C;
		point.y = (extent.lo.y + extent.hi.y) * g_rva0107533C;
		point.z = subject->z;
		BfmeThingCOF *containedBy = object->containedBy;
		if (containedBy != 0 && !((FXList *)containedBy)->bfmeIsBlocked())
			containedBy->bfmeRunCOF(&point, 0, 0, 0);
	}
}

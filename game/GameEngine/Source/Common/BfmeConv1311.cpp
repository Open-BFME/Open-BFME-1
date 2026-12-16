// Open-BFME5 conversions.

class BfmeBaseTEC
{
public:
	void bfmeTwoTEC();
	// Nothing defines this name; its pin is the five-byte ILT ?j_00017a7b@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeTwoTEC@BfmeBaseTEC@@QAEXXZ=?j_00017a7b@@YAXXZ")
	void bfmeThreeTEC();
	// Nothing defines this name; its pin is the five-byte ILT ?j_000216ca@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeThreeTEC@BfmeBaseTEC@@QAEXXZ=?j_000216ca@@YAXXZ")
};

class BfmeThingTEC
{
public:
	int bfmeGoTEC();
	void bfmeOneTEC();
	// Nothing defines this name; its pin is the five-byte ILT ?j_0002ac7f@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeOneTEC@BfmeThingTEC@@QAEXXZ=?j_0002ac7f@@YAXXZ")
};

int BfmeThingTEC::bfmeGoTEC()
{
	bfmeOneTEC();
	BfmeBaseTEC *b = (BfmeBaseTEC *)((char *)this - 0x10);
	b->bfmeTwoTEC();
	b->bfmeThreeTEC();
	return 1;
}

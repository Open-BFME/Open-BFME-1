// Open-BFME5 conversions.

struct BfmeBlockVKT
{
	int m_bfmeArr[10];
};

class BfmeThingVKT
{
public:
	BfmeThingVKT *bfmeInitVKT(const BfmeBlockVKT &a, const BfmeBlockVKT &b);
	void bfmeBaseVKT();
	// Nothing defines this name; its pin is the five-byte ILT ?j_00025e1e@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeBaseVKT@BfmeThingVKT@@QAEXXZ=?j_00025e1e@@YAXXZ")
	int m_bfme00;
	BfmeBlockVKT m_bfme04;
	BfmeBlockVKT m_bfme2c;
};

BfmeThingVKT *BfmeThingVKT::bfmeInitVKT(const BfmeBlockVKT &a, const BfmeBlockVKT &b)
{
	bfmeBaseVKT();
	m_bfme04 = a;
	m_bfme2c = b;
	return this;
}

struct BfmeStateVKU
{
	BfmeBlockVKT m_bfme00;
	BfmeBlockVKT m_bfme28;
};

// Retail calls the five-byte ILT entry for 0x369ad0 with this signature.
void j_00022be7();
typedef void (__cdecl *BfmeCallVKUCall)(void *a, int b, BfmeStateVKU *c, int d);

// The INI `EmotionNugget` block reaches this address, 0x0037A9A0, from both
// its `ModelConditions` and its `ModelConditionsClear` keys (docs/ini_schema.md
// -- the FieldParse entry supplies the store, which is why one callback serves
// two keys). It runs the flag-list parse and then mirrors the parsed set into
// the second set 0x28 bytes on.
void __cdecl parseEmotionNuggetModelConditions(void *a, int unused, BfmeStateVKU *b)
{
	reinterpret_cast<BfmeCallVKUCall>(j_00022be7)(a, 0, b, 0);
	b->m_bfme28 = b->m_bfme00;
}

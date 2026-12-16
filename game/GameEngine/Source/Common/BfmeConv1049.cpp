// Open-BFME5 conversions.

void __stdcall bfmeNote1049(int h, int n);
// Nothing defines this name; its pin is the five-byte ILT ?j_00047807@@YAXXZ, a matched
// gen-thunk that pin_consistency routes to the body the call was byte-matched
// against, so bind it there.
#pragma comment(linker, "/alternatename:?bfmeNote1049@@YGXHH@Z=?j_00047807@@YAXXZ")
void bfmeFree1049(void *p);
// Nothing defines this name; its pin is the five-byte ILT ?j_00012e90@@YAXXZ, a matched
// gen-thunk that pin_consistency routes to the body the call was byte-matched
// against, so bind it there.
#pragma comment(linker, "/alternatename:?bfmeFree1049@@YAXPAX@Z=?j_00012e90@@YAXXZ")

class BfmeA1049
{
public:
	void bfmeGo1049A(int unused);
	void bfmeStepA1049(void);
	// Nothing defines this name; its pin is the five-byte ILT ?j_00014182@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeStepA1049@BfmeA1049@@QAEXXZ=?j_00014182@@YAXXZ")
	void bfmeStepB1049(void);
	// Nothing defines this name; its pin is the five-byte ILT ?j_00004156@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeStepB1049@BfmeA1049@@QAEXXZ=?j_00004156@@YAXXZ")

	char m_bfmePad[0x44];
	void *m_bfmeP;
	int m_bfmeH;
	char m_bfmePad2[0x58];
	int m_bfmeKind;
};

void BfmeA1049::bfmeGo1049A(int unused)
{
	if (m_bfmeKind == 3)
		bfmeNote1049(m_bfmeH, 3);

	bfmeStepA1049();
	bfmeFree1049(m_bfmeP);
	bfmeStepB1049();
}


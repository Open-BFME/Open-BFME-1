// Open-BFME5 conversions.

struct BfmeCellSHA
{
	int m_bfme00;
	int m_bfme04;
};

class BfmeMakerSHA
{
public:
	void bfmeFillSHA(BfmeCellSHA *out, int *key);
	// Nothing defines this name; its pin is the five-byte ILT ?j_00009b10@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeFillSHA@BfmeMakerSHA@@QAEXPAUBfmeCellSHA@@PAH@Z=?j_00009b10@@YAXXZ")
};

class BfmeStoreSHA
{
public:
	void bfmeUseSHA(int *key);
	// Nothing defines this name; its pin is the five-byte ILT ?j_0001a37a@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeUseSHA@BfmeStoreSHA@@QAEXPAH@Z=?j_0001a37a@@YAXXZ")
};

class BfmeThingSHA
{
public:
	void bfmeGoSHA(int key);
	char m_bfmePad[0x10];
	BfmeStoreSHA m_bfmeStore;
	char m_bfmePad2[0xb];
	BfmeMakerSHA m_bfmeMaker;
};

void BfmeThingSHA::bfmeGoSHA(int key)
{
	BfmeCellSHA cell;
	m_bfmeMaker.bfmeFillSHA(&cell, &key);
	m_bfmeStore.bfmeUseSHA(&key);
}

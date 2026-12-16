class BfmeBaseCH
{
public:
	~BfmeBaseCH();
	// Nothing defines this name; its pin is the five-byte ILT ?j_0001a910@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:??1BfmeBaseCH@@QAE@XZ=?j_0001a910@@YAXXZ")

	unsigned char m_bfmeHeadCH[0xc];
};

class BfmeMemCH
{
public:
	~BfmeMemCH();
	// Nothing defines this name; its pin is the five-byte ILT ?j_0002d6a5@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:??1BfmeMemCH@@QAE@XZ=?j_0002d6a5@@YAXXZ")

	unsigned char m_bfmeHeadCH[0x10];
};

class BfmeTmpACH : public BfmeBaseCH
{
public:
	BfmeTmpACH(void *value) throw();
	// Nothing defines this name; its pin is the five-byte ILT ?j_0000af47@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:??0BfmeTmpACH@@QAE@PAX@Z=?j_0000af47@@YAXXZ")
	~BfmeTmpACH() {}

	void bfmeUseCH(void *owner) throw();
	// Nothing defines this name; its pin is the five-byte ILT ?j_0001ec40@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeUseCH@BfmeTmpACH@@QAEXPAX@Z=?j_0001ec40@@YAXXZ")

	BfmeMemCH m_bfmeMemCH;
};

class BfmeOwnCH
{
public:
	BfmeOwnCH *bfmeMakeCH(void *value);
};

BfmeOwnCH *BfmeOwnCH::bfmeMakeCH(void *value)
{
	BfmeTmpACH(value).bfmeUseCH(this);

	return this;
}

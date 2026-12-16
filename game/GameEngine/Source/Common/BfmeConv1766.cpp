class BfmeTmpCF
{
public:
	BfmeTmpCF(void);
	// Nothing defines this name; its pin is the five-byte ILT ?j_0001cf8a@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:??0BfmeTmpCF@@QAE@XZ=?j_0001cf8a@@YAXXZ")
	~BfmeTmpCF();
	// Nothing defines this name; its pin is the five-byte ILT ?j_00012eb3@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:??1BfmeTmpCF@@QAE@XZ=?j_00012eb3@@YAXXZ")

	void bfmeRunCF(void *first, void *second);
	// Nothing defines this name; its pin is the five-byte ILT ?j_0002af72@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeRunCF@BfmeTmpCF@@QAEXPAX0@Z=?j_0002af72@@YAXXZ")

	unsigned char m_bfmeHeadCF[0x24];
};

void __cdecl bfmeMakeCF(void *first, void *second)
{
	BfmeTmpCF tmp;

	tmp.bfmeRunCF(first, second);
}

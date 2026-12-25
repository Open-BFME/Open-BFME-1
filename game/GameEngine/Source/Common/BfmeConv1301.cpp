// cl: /Od /Gy
// Open-BFME5 conversions.

class BfmeThingSUA
{
public:
	void bfmeOneSUA(char a);
	void bfmeTwoSUA(char a);
	void bfmeThreeSUA(char a, int b);
	void bfmeFourSUA(int a, int b);
	void bfmeFwdOneSUA(char a, int b);
	void bfmeFwdTwoSUA(int a, char b);
	void bfmeFwdThreeSUA(char a, int b);
	void bfmeFwdFourSUA(int a, int b);
};

void BfmeThingSUA::bfmeOneSUA(char a)
{
	bfmeFwdOneSUA(a, 0);
}

void BfmeThingSUA::bfmeTwoSUA(char a)
{
	bfmeFwdTwoSUA(1, a);
}

void BfmeThingSUA::bfmeThreeSUA(char a, int b)
{
	bfmeFwdThreeSUA(a, b);
}

void BfmeThingSUA::bfmeFourSUA(int a, int b)
{
	bfmeFwdFourSUA(a, b);
}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:?bfmeFwdOneSUA@BfmeThingSUA@@QAEXDH@Z=?find@?$basic_string@DURva00653990CharTraits@@V?$allocator@D@_STL@@@_STL@@QBEIDI@Z")
#pragma comment(linker, "/alternatename:?bfmeFwdTwoSUA@BfmeThingSUA@@QAEXHD@Z=?bfmeAssignV16@BfmeStrV16@@QAEPAV1@ID@Z")
#pragma comment(linker, "/alternatename:?bfmeFwdThreeSUA@BfmeThingSUA@@QAEXDH@Z=?bfmeRFindChV40@@YGHDI@Z")
#pragma comment(linker, "/alternatename:?bfmeFwdFourSUA@BfmeThingSUA@@QAEXHH@Z=?_M_fill_assign@?$vector@PAXV?$allocator@PAX@_STL@@@_STL@@QAEXIABQAX@Z")

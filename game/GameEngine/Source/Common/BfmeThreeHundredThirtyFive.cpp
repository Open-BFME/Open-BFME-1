extern "C" unsigned char bfmeVftSG[];

class BfmeThingSG
{
public:
	void bfmeTailSG();
	void bfmeResetSG();
	void *m_bfmeVft;
	unsigned char m_bfmeGap[8];
	void *m_bfmeOne;
	unsigned char m_bfmeGapTwo[0x20];
	void *m_bfmeTwo;
};

void BfmeThingSG::bfmeResetSG()
{
	m_bfmeVft = bfmeVftSG;
	m_bfmeOne = 0;
	m_bfmeTwo = 0;
	bfmeTailSG();
}

// Other files call this body under the names below. A member wrapper would
// call the body and return, so the jump is written on the symbol itself.
extern "C" void __cdecl __identifier( "?bfmeResetSG@BfmeThingSG@@QAEXXZ" )();
// ??1Gen_dtor_0059dde0@@UAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1Gen_dtor_0059dde0@@UAE@XZ" )()
{
	__identifier( "?bfmeResetSG@BfmeThingSG@@QAEXXZ" )();
}

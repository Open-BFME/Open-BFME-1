extern "C" unsigned char bfmeVftSF[];

class BfmeThingSF
{
public:
	void bfmeTailSF();
	void bfmeResetSF();
	void *m_bfmeVft;
	unsigned char m_bfmeGap[8];
	void *m_bfmeOne;
	unsigned char m_bfmeGapTwo[0x20];
	void *m_bfmeTwo;
	void *m_bfmeThree;
};

void BfmeThingSF::bfmeResetSF()
{
	m_bfmeVft = bfmeVftSF;
	m_bfmeOne = 0;
	m_bfmeTwo = 0;
	m_bfmeThree = 0;
	bfmeTailSF();
}

// Other files call this body under the names below. A member wrapper would
// call the body and return, so the jump is written on the symbol itself.
extern "C" void __cdecl __identifier( "?bfmeResetSF@BfmeThingSF@@QAEXXZ" )();
// ??1CrossFadeImage@@MAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1CrossFadeImage@@MAE@XZ" )()
{
	__identifier( "?bfmeResetSF@BfmeThingSF@@QAEXXZ" )();
}

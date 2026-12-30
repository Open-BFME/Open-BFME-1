extern "C" unsigned char bfmeVftSE[];

class BfmeThingSE
{
public:
	void bfmeTailSE();
	void bfmeResetSE();
	void *m_bfmeVft;
	unsigned char m_bfmeGap[8];
	void *m_bfmeOne;
	unsigned char m_bfmeGapTwo[0x24];
	void *m_bfmeTwo;
};

void BfmeThingSE::bfmeResetSE()
{
	m_bfmeVft = bfmeVftSE;
	m_bfmeOne = 0;
	m_bfmeTwo = 0;
	bfmeTailSE();
}

// Other files call this body under the names below. A member wrapper would
// call the body and return, so the jump is written on the symbol itself.
extern "C" void __cdecl __identifier( "?bfmeResetSE@BfmeThingSE@@QAEXXZ" )();
// ??1Gen_dtor_0059b8c0@@UAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??1Gen_dtor_0059b8c0@@UAE@XZ" )()
{
	__identifier( "?bfmeResetSE@BfmeThingSE@@QAEXXZ" )();
}

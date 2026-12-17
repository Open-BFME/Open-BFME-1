class BfmeOtherDQF
{
	unsigned char m_bfmeHead[4];
};

class BfmeSubDQF
{
public:
	void bfmeCallDQF(BfmeOtherDQF *other);
};

// symbols.csv pins this name at 0x00988F60, the matched
// ParticleBufferClass::Get_Texture (ParticleBufferClassGetTextureThunk.cpp):
// __thiscall with the caller's return slot as its one stack argument, so bind
// the call to that row's name.
#pragma comment(linker, "/alternatename:?bfmeCallDQF@BfmeSubDQF@@QAEXPAVBfmeOtherDQF@@@Z=?Get_Texture@ParticleBufferClass@@QBE?AVTextureHandleClass@1@XZ")

class BfmeThingDQF
{
public:
	BfmeOtherDQF *bfmeGoDQF(BfmeOtherDQF *other);
	unsigned char m_bfmeHead[0x130];
	BfmeSubDQF *m_bfmeSub;
};

BfmeOtherDQF *BfmeThingDQF::bfmeGoDQF(BfmeOtherDQF *other)
{
	volatile int tmp = 0;
	m_bfmeSub->bfmeCallDQF(other);
	return other;
}

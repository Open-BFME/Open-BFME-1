extern const float g_rva01075350;

class BfmeRoomZE
{
public:
	BfmeRoomZE(const BfmeRoomZE &other);
	// Nothing defines this name; its pin is the five-byte ILT ?j_000416af@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:??0BfmeRoomZE@@QAE@ABV0@@Z=?j_000416af@@YAXXZ")
	~BfmeRoomZE();

	int m_bfmeHandleZE;
};

class BfmeAZE
{
public:
	unsigned char m_bfmeHeadZE[8];
	BfmeRoomZE m_bfmeRoomZE;
	unsigned char m_bfmeMidZE[4];
	float m_bfmeRangeZE;
};

class BfmeDZE
{
public:
	unsigned char m_bfmeHeadZE[0x344];
	unsigned char m_bfmeFlagsZE;
};

class BfmeBZE
{
public:
	unsigned char m_bfmeHeadZE[0xfc];
	BfmeDZE *m_bfmeDZE;
};

class BfmeA1087
{
public:
	void bfmeSendZE(BfmeBZE *target, BfmeRoomZE room, float range);
	// Nothing defines this name; its pin is the five-byte ILT ?j_0001c2ba@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeSendZE@BfmeA1087@@QAEXPAVBfmeBZE@@VBfmeRoomZE@@M@Z=?j_0001c2ba@@YAXXZ")
};

// 0x012F7FE0 is retail's terrain render object singleton, defined by
// game/GameEngineDevice/Source/W3DDevice/GameClient/BaseHeightMap.cpp
// (matched data row ?TheTerrainRenderObject@@3PAVBaseHeightMapRenderObjClass@@A).
// Only the global's spelling changes; the send call keeps the TU-local view.
class BaseHeightMapRenderObjClass;

extern BaseHeightMapRenderObjClass *TheTerrainRenderObject;

class BfmeOwnZE
{
public:
	void bfmeTickZE(void *unused);

	unsigned char m_bfmeHeadZE[4];
	BfmeAZE *m_bfmeAZE;
	BfmeBZE *m_bfmeBZE;
};

void BfmeOwnZE::bfmeTickZE(void *unused)
{
	BfmeAZE *source = m_bfmeAZE;
	BfmeBZE *target = m_bfmeBZE;

	if (source && target && source->m_bfmeRangeZE != g_rva01075350
		&& target->m_bfmeDZE && (target->m_bfmeDZE->m_bfmeFlagsZE & 1))
		reinterpret_cast<BfmeA1087 *>(TheTerrainRenderObject)->bfmeSendZE(target,
			source->m_bfmeRoomZE, source->m_bfmeRangeZE);
}
// Retail spells the singleton `BfmeGameCW *g_bfmeGameCW`
// (?g_bfmeGameCW@@3PAVBfmeGameCW@@A). This TU only calls one member on it
// through its own BfmeGameCZ view, so the class is only forward-declared.
class BfmeGameCW;
// Retail 0x012F706C is ?TheLivingWorldManager@@3PAVLivingWorldManager@@A (data_rows.csv,
// LivingWorld/LivingWorldManager.cpp); g_bfmeGameCW was only a pin.
class LivingWorldManager;
extern LivingWorldManager *TheLivingWorldManager;
#define g_bfmeGameCW ( *(BfmeGameCW **)&TheLivingWorldManager )

class BfmeSlotCZ
{
public:
	void *m_bfmeHeadCZ;
};

class BfmeReqCZ
{
public:
	BfmeReqCZ(BfmeSlotCZ *slot, int mode);
	// Nothing defines this name; its pin is the five-byte ILT ?j_0001ec13@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:??0BfmeReqCZ@@QAE@PAVBfmeSlotCZ@@H@Z=?j_0001ec13@@YAXXZ")
	~BfmeReqCZ();
	// Nothing defines this name; its pin is the five-byte ILT ?j_00026f35@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:??1BfmeReqCZ@@QAE@XZ=?j_00026f35@@YAXXZ")

	unsigned char m_bfmeHeadCZ[0x49];
	unsigned char m_bfmeFlagCZ;
	unsigned char m_bfmeTailCZ[0x26];
};

class BfmeGameCZ
{
public:
	void bfmeSendCZ(BfmeReqCZ *req);
	// Nothing defines this name; its pin is the five-byte ILT ?j_00031e9e@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeSendCZ@BfmeGameCZ@@QAEXPAVBfmeReqCZ@@@Z=?addAudioHandle@Rva006145C0Owner@@QAEXPAX@Z")
};

class BfmeHostCZ
{
public:
	char bfmeRunCZ();

	unsigned char m_bfmeHeadCZ[0xc];
	BfmeSlotCZ m_bfmeSlotCZ;
};

char BfmeHostCZ::bfmeRunCZ()
{
	BfmeSlotCZ *slot = &m_bfmeSlotCZ;

	if (slot->m_bfmeHeadCZ != 0)
	{
		BfmeReqCZ req(slot, 1);

		req.m_bfmeFlagCZ = 1;
		((BfmeGameCZ *)g_bfmeGameCW)->bfmeSendCZ(&req);
	}

	return 1;
}

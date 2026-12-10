// cl: /DNDEBUG /MD /EHsc
// Open-BFME: RankPoints::RankPoints, retail 0x004DAFA0 (206 bytes, RET at
// +0xCD, INT3 after). Replaces the byte-assembled PopupPlayerInfo_RankPoints_ctor.asm.
//
// Identity: SetUpGameSpy (0x006377D0) allocates 0x30 bytes and calls this
// constructor through ILT 0x00037155; the Zero Hour twin is
// RankPoints::RankPoints in GeneralsMD PopupPlayerInfo.cpp, which seeds
// m_ranks[0] and asks TheGameSpyConfig for the other ranks in the same order.
// BFME's RankPoints is the compact 0x30-byte layout (the Zero Hour struct has
// three more floats): int m_ranks[10] plus m_winMultiplier = 3.0f at +0x28 and
// m_lostMultiplier = 1.0f at +0x2C, read by the landed consumers
// PopupPlayerInfoRankPointsFromStats.cpp (0x004DA980) and
// PopupPlayerInfoCalculateRank.cpp (0x004DA530).
//
// getPointsForRank is slot 10 (+0x28) of the GameSpyConfig vtable VA
// 0x01118050 (installed by the matched ??0GameSpyConfig 0x00628BA0): ILT
// 0x000414B6 -> ?getPointsForRank@GameSpyConfig@@UAEHH@Z (0x006282F0). The
// other slots are not used here and keep opaque names.

class GameSpyConfigInterface
{
public:
	virtual void slot00();
	virtual void slot01();
	virtual void slot02();
	virtual void slot03();
	virtual void slot04();
	virtual void slot05();
	virtual void slot06();
	virtual void slot07();
	virtual void slot08();
	virtual void slot09();
	virtual int getPointsForRank(int rank);	// +0x28
};

extern GameSpyConfigInterface *TheGameSpyConfig;

struct RankPoints
{
	RankPoints();

	int m_ranks[10];
	float m_winMultiplier;		// +0x28
	float m_lostMultiplier;		// +0x2C
};
typedef char RankPointsSize30[(sizeof(RankPoints) == 0x30) ? 1 : -1];

// An object whose class has an EMPTY user-declared destructor: it becomes
// EH state 0 of the constructor with a NULL unwind action.
class RankPointsEmptyDtorLocal
{
public:
	// ??1RankPointsEmptyDtorLocal@@QAE@XZ absent-from-retail (empty, never referenced)
	~RankPointsEmptyDtorLocal() {}
};

// Destructible local of the deleted code in the constructor (see below).
class RankPointsDeadLocal
{
public:
	// ??0RankPointsDeadLocal@@QAE@XZ absent-from-retail (dead code only)
	RankPointsDeadLocal() : m_text(0) {}
	// ??1RankPointsDeadLocal@@QAE@XZ absent-from-retail (dead code only)
	~RankPointsDeadLocal() { delete[] m_text; }

	char *m_text;
};

// Retail wraps the body in a VC7.1 EH frame (fs-first registration, ESI saved
// after it) whose FuncInfo (RVA 0x00E1B278) holds one state {0: -1} with a
// NULL action, no try block and no state store. That frame comes from the
// empty-destructor local (state 0) together with two destructible locals in
// code the optimizer deletes; without them the same body is 171 bytes with no
// frame. The deleted code itself cannot be recovered from the bytes: the dead
// loop only reproduces its EH footprint (docs/shape_levers.md, frame-only
// stub row; same lever as 0x003C7D20 and 0x0072EAA0).
RankPoints::RankPoints()
{
	RankPointsEmptyDtorLocal scope;

	m_ranks[0] = 0;
	m_ranks[1] = TheGameSpyConfig->getPointsForRank(1);
	m_ranks[2] = TheGameSpyConfig->getPointsForRank(2);
	m_ranks[3] = TheGameSpyConfig->getPointsForRank(3);
	m_ranks[4] = TheGameSpyConfig->getPointsForRank(4);
	m_ranks[5] = TheGameSpyConfig->getPointsForRank(5);
	m_ranks[6] = TheGameSpyConfig->getPointsForRank(6);
	m_ranks[7] = TheGameSpyConfig->getPointsForRank(7);
	m_ranks[8] = TheGameSpyConfig->getPointsForRank(8);
	m_ranks[9] = TheGameSpyConfig->getPointsForRank(9);

	m_winMultiplier = 3.0f;
	m_lostMultiplier = 1.0f;

	for (int i = 0; i < 0; ++i)
	{
		RankPointsDeadLocal a;
		RankPointsDeadLocal b;
	}
}

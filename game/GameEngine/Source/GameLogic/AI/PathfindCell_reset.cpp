// cl: /DNDEBUG /MD /EHsc

extern void *g_rva012F1094;

// Retail reaches PathfindCellInfo::releaseToPool through the five-byte ILT
// thunk at RVA 0x000203D8 (`?j_000203d8@@YAXXZ`, body 0x007F6E10), which the
// ledger names as below. Naming that body keeps the reference resolvable at
// link time and reproduces retail's call rel32.
extern "C" void __identifier("?releaseInto@MixFileInfoBuffer@@QAEXPAX@Z")();

class PathfindCellInfo
{
public:
	void releaseToPool(void *pool);
};

static __forceinline void bfmeReleaseToPool(PathfindCellInfo *info, void *pool)
{
	union
	{
		void (*raw)();
		void (PathfindCellInfo::*member)(void *);
	} call;

	call.raw = __identifier("?releaseInto@MixFileInfoBuffer@@QAEXPAX@Z");
	(info->*call.member)(pool);
}

class PathfindCell
{
public:
	~PathfindCell();
	void reset();

private:
	PathfindCellInfo *m_info;
	int m_zoneAndGoals;
	unsigned short m_cellTypeAndUnitFlags;
	unsigned short m_layerFlags;
	unsigned int m_pathFlags;
};

// ??1PathfindCell@@QAE@XZ
// Retail 0x003F6EA0 (17 bytes, int3 padding after the ret), directly before
// reset(). PathfindLayer::bfmeReset hands its ILT 0x00036AB1 to the eh vector
// destructor iterator for the 16-byte cell array, and ilt_oracle confirms the
// name; see targets/game/reverse/identity_evidence/003f6ea0-PathfindCell-dtor.md.
PathfindCell::~PathfindCell()
{
	PathfindCellInfo *cellInfoRecord = m_info;
	if (cellInfoRecord != 0)
		bfmeReleaseToPool(cellInfoRecord, &g_rva012F1094);
}

void PathfindCell::reset()
{
	PathfindCellInfo *cellInfoRecord = m_info;
	if (cellInfoRecord != 0) {
		bfmeReleaseToPool(cellInfoRecord, &g_rva012F1094);
		m_info = 0;
	}

	unsigned int resetPathFlags = m_pathFlags;
	resetPathFlags &= 0xfe000040;
	resetPathFlags |= 0x40;
	m_zoneAndGoals = 0;
	m_layerFlags = 0;
	m_cellTypeAndUnitFlags = 0;
	m_pathFlags = resetPathFlags;
}

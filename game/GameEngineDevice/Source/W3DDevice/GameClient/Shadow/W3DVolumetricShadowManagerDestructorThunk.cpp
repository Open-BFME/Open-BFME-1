// cl: /DNDEBUG /MD /EHsc

// ??1W3DVolumetricShadowManager@@QAE@XZ, retail 0x007BDE90, 286 bytes.
//
// De-lifted from the __emit dump. The call chain is the already-matched
// W3DRadarResetLock/bfmeUnlock1179 scoped-lock pair (BfmeConv1696.cpp),
// GenAlpha::h00024D2A (GenAlpha_h00024D2A.cpp), the geometry manager's two
// HashTableClass tables, TheW3DBufferManager's real W3DBufferManager
// teardown, and two BFME-only shadow vertex/index buffer pools absent from
// the Zero Hour source, which only frees D3D resources and the geometry
// manager.

void W3DRadarResetLock(void);
char bfmeUnlock1179(void);
void __cdecl operator delete(void *);
void __cdecl operator delete[](void *);

class BfmeScopedFM
{
public:
	BfmeScopedFM(void) {}
	~BfmeScopedFM(void) { bfmeUnlock1179(); }
	int m_bfmePadFM;
};

class GenAlpha
{
public:
	void h00024D2A();
};

class HashTableClass
{
public:
	~HashTableClass();
};

class HAnimManagerClass
{
public:
	void Free_All_Anims();
};

class W3DBufferManager
{
public:
	~W3DBufferManager();
};

extern W3DBufferManager *TheW3DBufferManager;	// 0x01306DE8

// Same 24-byte pools as the initializers at 0x00C6C5E0 and 0x00C6C600.
// The buffer starts at +4 and the ownership flag is at +0x0D.
class Vector3;
struct ShadowPool
{
    char m_prefix[4];
    Vector3 *m_buffer;
    int m_available;
    unsigned char m_flags[4];
    int m_count;
    int m_growthStep;
};
extern ShadowPool ShadowPoolA;
extern ShadowPool ShadowPoolB;

class W3DShadowGeometryManagerFM
{
public:
	HashTableClass *GeomPtrTable;
	HashTableClass *MissingGeomTable;
};

class W3DVolumetricShadowManager
{
	void *m_shadowList;
	void *m_dynamicShadowVolumesToRender;
	W3DShadowGeometryManagerFM *m_W3DShadowGeometryManager;
public:
	~W3DVolumetricShadowManager();
};

// ??1W3DVolumetricShadowManager@@QAE@XZ
W3DVolumetricShadowManager::~W3DVolumetricShadowManager()
{
	W3DRadarResetLock();
	BfmeScopedFM scope;

	reinterpret_cast<GenAlpha *>(this)->h00024D2A();

	W3DShadowGeometryManagerFM *mgr = m_W3DShadowGeometryManager;
	if (mgr)
	{
		reinterpret_cast<HAnimManagerClass *>(mgr)->Free_All_Anims();

		HashTableClass *geomTable = mgr->GeomPtrTable;
		if (geomTable)
		{
			geomTable->~HashTableClass();
			operator delete(geomTable);
		}
		mgr->GeomPtrTable = 0;

		HashTableClass *missingTable = mgr->MissingGeomTable;
		if (missingTable)
		{
			missingTable->~HashTableClass();
			operator delete(missingTable);
		}
		mgr->MissingGeomTable = 0;

		operator delete(mgr);
	}
	m_W3DShadowGeometryManager = 0;

	delete TheW3DBufferManager;
	TheW3DBufferManager = 0;

	ShadowPoolA.m_count = 0;
	if (ShadowPoolA.m_buffer)
	{
		if (ShadowPoolA.m_flags[1])
		{
			operator delete[](ShadowPoolA.m_buffer);
			ShadowPoolA.m_buffer = 0;
		}
	}
	ShadowPoolA.m_flags[1] = false;
	ShadowPoolA.m_available = 0;

	ShadowPoolB.m_count = 0;
	if (ShadowPoolB.m_buffer)
	{
		if (ShadowPoolB.m_flags[1])
		{
			operator delete[](ShadowPoolB.m_buffer);
			ShadowPoolB.m_buffer = 0;
		}
	}
	ShadowPoolB.m_flags[1] = false;
	ShadowPoolB.m_available = 0;
}

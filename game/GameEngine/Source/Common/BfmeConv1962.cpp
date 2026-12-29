// The stand-in callee has no body of its own: the ledger pins the name to the
// address its call was byte-matched against, so the call must reach the body
// defined there.  A TU-local alias onto the row at that address (its ?j_ ILT
// stub where the address holds one, which is the spelling retail's REL32
// encodes) adds no code; tools/alias_guard.py judges each pair `ok`.
#pragma comment(linker, "/alternatename:?bfmeGetERU@BfmeMgrERU@@QAE?AVBfmeHandleERU@@H@Z=?findParticleSystemByID@ParticleSystemManager@@AAE?AVBfmeParticleSystemHandle@@W4ParticleSystemID@@@Z")
#pragma comment(linker, "/alternatename:?bfmeStartERU@BfmeThingERU@@QAEXXZ=?j_00013075@@YAXXZ")
#pragma comment(linker, "/alternatename:?bfmeStopERU@BfmeThingERU@@QAEXXZ=?destroy@ParticleSystem@@QAEXXZ")
// Retail's global at 0x012F64BC is ParticleSystemManager *TheParticleSystemManager;
// only the global's spelling matters to the link, so the pointee keeps this
// TU's own handle-list view (BfmeMgrERU) and is cast at the use.
class ParticleSystemManager;

class BfmeThingERU
{
public:
	void bfmeStartERU();
	void bfmeStopERU();
};

extern "C" void __identifier("?bfmeNullSystemZA@@YAPAVParticleSystemZA@@XZ")() throw(...);
static __forceinline BfmeThingERU * bfmeDefaultERU()
{
    typedef BfmeThingERU * (__cdecl *Function)();
    return reinterpret_cast<Function>(&__identifier("?bfmeNullSystemZA@@YAPAVParticleSystemZA@@XZ"))();
}

class BfmeHandleERU
{
public:
	~BfmeHandleERU() throw();

	BfmeThingERU *m_bfmePtrERU;
	unsigned char m_bfmeTailERU[8];
};

class BfmeMgrERU
{
public:
	BfmeHandleERU bfmeGetERU(int id);
};

extern ParticleSystemManager *TheParticleSystemManager;

class BfmeHostERU
{
public:
	void bfmeClearERU();

	unsigned char m_bfmeHeadERU[4];
	int m_bfmeIdERU;
	char m_bfmeActiveERU;
};

void BfmeHostERU::bfmeClearERU()
{
	int id = m_bfmeIdERU;

	if (id != 0 && m_bfmeActiveERU != 0)
	{
		BfmeHandleERU handle = ((BfmeMgrERU *)TheParticleSystemManager)->bfmeGetERU(id);

		if (handle.m_bfmePtrERU != 0)
		{
			handle.m_bfmePtrERU->bfmeStartERU();

			BfmeThingERU *thing = handle.m_bfmePtrERU;

			if (thing == 0)
				thing = bfmeDefaultERU();

			thing->bfmeStopERU();
		}
	}

	m_bfmeIdERU = 0;
}

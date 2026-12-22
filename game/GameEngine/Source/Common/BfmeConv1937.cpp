#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@AAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@QAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
// The stand-in callee has no body of its own: the ledger pins the name to the
// address its call was byte-matched against, so the call must reach the body
// defined there.  A TU-local alias onto the row at that address (its ?j_ ILT
// stub where the address holds one, which is the spelling retail's REL32
// encodes) adds no code; tools/alias_guard.py judges each pair `ok`.
#pragma comment(linker, "/alternatename:?bfmeStartCW@BfmeHostCW@@QAEXXZ=?j_00020ba3@@YAXXZ")
#pragma comment(linker, "/alternatename:?bfmeStopCW@ParticleSystemManager@@QAEXABVBFMERetailAsciiString@@@Z=?j_000234f2@@YAXXZ")
class BFMERetailAsciiString
{
public:
	BFMERetailAsciiString(const char *text);
	void releaseBuffer();

	void *m_bfmeBufCW;
};

// Destroys through a differently named helper so this TU emits no colliding
// ??1BFMERetailAsciiString@@QAE@XZ COMDAT (retail keeps the 0x0000D828 carve).
class BfmeRetString : public BFMERetailAsciiString
{
public:
	BfmeRetString(const char *text) : BFMERetailAsciiString(text) {}
	~BfmeRetString() { releaseBuffer(); }
};

class ParticleSystemManager
{
public:
	void bfmeStopCW(const BFMERetailAsciiString &name);
};

extern ParticleSystemManager *TheParticleSystemManager;

class BfmeHostCW
{
public:
	void bfmeSpawnCW(const char *name);
	void bfmeStartCW();
};

void BfmeHostCW::bfmeSpawnCW(const char *name)
{
	bfmeStartCW();

	{
		const BfmeRetString &text = BfmeRetString(name);

		TheParticleSystemManager->bfmeStopCW(text);
	}
}

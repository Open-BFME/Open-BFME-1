#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@AAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@QAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
// The stand-in callee has no body of its own: the ledger pins the name to the
// address its call was byte-matched against, so the call must reach the body
// defined there.  A TU-local alias onto the row at that address (its ?j_ ILT
// stub where the address holds one, which is the spelling retail's REL32
// encodes) adds no code; tools/alias_guard.py judges each pair `ok`.
#pragma comment(linker, "/alternatename:?bfmeEraseCA@BfmeMapCA@@QAEXPAUBfmeIterCA@@@Z=?j_00016f36@@YAXXZ")
#pragma comment(linker, "/alternatename:?bfmeFindCA@BfmeMapCA@@QAEPAVBfmeNodeCA@@PBVBFMERetailAsciiString@@@Z=?j_00031d68@@YAXXZ")
#pragma comment(linker, "/alternatename:?bfmeStopCA@BfmeThingCA@@QAEXH@Z=?j_00036f7a@@YAXXZ")
class BFMERetailAsciiString
{
public:
	BFMERetailAsciiString(const char *s) throw();
	void releaseBuffer();

private:
	char *m_bfmeDataCA;
};

// Destroys through a differently named helper so this TU emits no colliding
// ??1BFMERetailAsciiString@@QAE@XZ COMDAT (retail keeps the 0x0000D828 carve).
class BfmeRetString : public BFMERetailAsciiString
{
public:
	BfmeRetString(const char *s) throw() : BFMERetailAsciiString(s) {}
	__forceinline ~BfmeRetString() { releaseBuffer(); }
};

class BfmeThingCA
{
public:
	virtual void bfmeDropCA(int flag);

	void bfmeStopCA(int a) throw();
};

class BfmeNodeCA
{
public:
	unsigned char m_bfmeHeadCA[8];
	BfmeThingCA *m_bfme08CA;
};

struct BfmeIterCA
{
	BfmeNodeCA *m_bfmeNodeCA;
	void *m_bfmeMapCA;
};

class BfmeMapCA
{
public:
	BfmeNodeCA *bfmeFindCA(const BFMERetailAsciiString *k) throw();
	void bfmeEraseCA(BfmeIterCA *it) throw();
};

class BfmeHostCA
{
public:
	void bfmeRemoveCA(const char *name);

	unsigned char m_bfmeHeadCA[0x1a8];
	BfmeThingCA *m_bfme1A8CA;
	unsigned char m_bfmeMidCA[0x224 - 0x1ac];
	BfmeMapCA m_bfme224CA;
};

void BfmeHostCA::bfmeRemoveCA(const char *name)
{
	if (name == 0)
		return;

	BfmeRetString key(name);

	BfmeMapCA *m = &m_bfme224CA;

	BfmeNodeCA *n = m->bfmeFindCA(&key);

	if (n != 0)
	{
		BfmeThingCA *t = n->m_bfme08CA;

		if (t != 0)
		{
			if (m_bfme1A8CA == t)
			{
				m_bfme1A8CA->bfmeStopCA(0);

				m_bfme1A8CA = 0;
			}

			t->bfmeDropCA(1);
		}

		BfmeIterCA it;

		it.m_bfmeNodeCA = n;
		it.m_bfmeMapCA = m;

		m->bfmeEraseCA(&it);
	}
}

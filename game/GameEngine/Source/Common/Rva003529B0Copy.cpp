// cl: /O2 /Ob0

extern "C" void __identifier("??_GScriptGroup@@MAEPAXI@Z")() throw(...);
extern "C" void __identifier("?loadPostProcess@ScriptGroup@@MAEXXZ")() throw(...);
extern "C" void __identifier("?GetSnapshotName@ScriptGroup@@MAEPBDXZ")() throw(...);
extern "C" void __identifier("?xfer@ScriptGroup@@MAEXPAVXfer@@@Z")() throw(...);

// Retail VA010E855C: four existing ILT entries (vtable_lookup.py), the vftable installed by
// the script-record constructors, copy constructors and clone.
void *g_ScriptNodeVftable[4] = {
	reinterpret_cast<void *>(&__identifier("??_GScriptGroup@@MAEPAXI@Z")),
	reinterpret_cast<void *>(&__identifier("?loadPostProcess@ScriptGroup@@MAEXXZ")),
	reinterpret_cast<void *>(&__identifier("?GetSnapshotName@ScriptGroup@@MAEPBDXZ")),
	reinterpret_cast<void *>(&__identifier("?xfer@ScriptGroup@@MAEXPAVXfer@@@Z")),
};

class Rva003525E0Pair
{
public:
	Rva003525E0Pair(const Rva003525E0Pair &other);

private:
	void *m_a;
	void *m_b;
};

class Rva003529B0
{
	void *m_vptr;
	Rva003525E0Pair m_04;
	char m_0C;
	char m_0D;
	char m_0E;

public:
	Rva003529B0(const Rva003529B0 *other);
};

Rva003529B0::Rva003529B0(const Rva003529B0 *other)
	: m_04(*(other ? &other->m_04 : 0))
{
	m_vptr = g_ScriptNodeVftable;
	m_0C = other->m_0C;
	m_0D = other->m_0D;
	m_0E = 0;
}

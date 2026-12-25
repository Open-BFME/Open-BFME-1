// cl: /DNDEBUG /MD /EHsc /O2 /Ob2
//
// Open-BFME5: a named object constructor at retail 0x0060AAE0, 67 bytes.  The
// caller's name is copied into the by-value argument the base initialiser
// takes, and the vftable lands between two of the field stores.

class StringBaseNarrowBG
{
protected:
	StringBaseNarrowBG(const StringBaseNarrowBG &other) throw();

	~StringBaseNarrowBG(void) throw();

	char *m_bfmeNarrowBG;
};

class AsciiStringBG : public StringBaseNarrowBG
{
public:
	AsciiStringBG(const AsciiStringBG &other) throw() : StringBaseNarrowBG(other)
	{
	}

	~AsciiStringBG(void) throw()
	{
	}
};

// The class's table at retail 0x01115C60: ten slots, ended by zero dwords. Each
// slot names the link thunk it holds, by its ledger row.
extern void j_0002259d();
extern void j_00038997();
extern void j_0002441a();
extern void j_00025ced();
extern void j_00037290();
extern void j_00037df3();
extern void j_00005b78();
extern void j_00010069();
extern void j_0002c25a();
extern void j_00005498();
extern "C" void *const bfmeVftableBG[] = {
	reinterpret_cast<void *>(&j_0002259d),
	reinterpret_cast<void *>(&j_00038997),
	reinterpret_cast<void *>(&j_0002441a),
	reinterpret_cast<void *>(&j_00025ced),
	reinterpret_cast<void *>(&j_00037290),
	reinterpret_cast<void *>(&j_00037df3),
	reinterpret_cast<void *>(&j_00005b78),
	reinterpret_cast<void *>(&j_00010069),
	reinterpret_cast<void *>(&j_0002c25a),
	reinterpret_cast<void *>(&j_00005498),
};

class BfmeNamedBG
{
public:
	BfmeNamedBG(const AsciiStringBG &name);

	void bfmeBaseInitBG(AsciiStringBG name) throw();

	void *volatile m_bfmeVfptrBG;
	char m_bfmePadBG[0x9c];
	volatile char m_bfmeFlagBG;
	char m_bfmePadBBG[3];
	volatile int m_bfmeABG;
	volatile int m_bfmeBBG;
	volatile int m_bfmeCBG;
};

BfmeNamedBG::BfmeNamedBG(const AsciiStringBG &name)
{
	bfmeBaseInitBG(name);

	m_bfmeFlagBG = 0;

	m_bfmeABG = 0;

	m_bfmeBBG = 0;

	m_bfmeVfptrBG = (void *)bfmeVftableBG;

	m_bfmeCBG = 0;
}

// BfmeNamedBG's own destructor (BfmeNamedDtorBG.cpp, retail 0x0060AB40) calls
// this base sibling's dtor last; it lives here, in the same TU as the
// constructor, purely so the file keeps a matched row (check_orphans) while
// staying out-of-line (undefined at the call site, so it cannot be elided).
class BfmeNamedBaseBG
{
public:
	virtual ~BfmeNamedBaseBG();
};

// ??1BfmeNamedBaseBG@@UAE@XZ present-unmatched
BfmeNamedBaseBG::~BfmeNamedBaseBG()
{
}

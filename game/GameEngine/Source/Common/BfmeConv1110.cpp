// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /D_STLP_USE_STATIC_LIB /D_STLP_LINK_TIME_INSTANTIATION
// stlport
// Open-BFME5 conversions.
#include <map>

struct BfmeNode1110
{
	char m_bfmePad[8];
	BfmeNode1110 *m_bfme08;
	char m_bfmePad1[4];
	int m_bfme10;
	int m_bfme14;
};

struct BfmeW1110
{
	char m_bfmePad[0x4c];
	BfmeNode1110 *m_bfme4c;
	char m_bfmePad1[0x108];
	int m_bfme158;
};

int __cdecl bfmeGo1110A(BfmeW1110 *w)
{
	BfmeNode1110 *h = w->m_bfme4c;
	BfmeNode1110 *p = h->m_bfme08;
	int best = 0;
	int val = 0;

	while (p != h) {
		int v = p->m_bfme14;

		if ((unsigned int)v >= (unsigned int)best) {
			val = p->m_bfme10;
			best = v;
		}
		p = reinterpret_cast<BfmeNode1110 *>(_STL::_Rb_global<bool>::_M_increment(
			reinterpret_cast<_STL::_Rb_tree_node_base *>(p)));
		h = w->m_bfme4c;
	}
	if (!best)
		return -1;
	return w->m_bfme158 >= best ? 0 : val;
}

class BfmeR1110
{
public:
	char m_bfmePad[8];
	unsigned int m_bfme08;
};

// ILT 0x00022A70 reaches the ledger's four-byte Team instance-list advance at
// 0x000C8A30.
class Team
{
public:
	Team *_bfme_nextInInstanceList() const;
};

struct BfmeQ1110
{
	char m_bfmePad[0xc];
	unsigned int m_bfme0c;
	char m_bfmePad1[0x264];
	BfmeR1110 *m_bfme274;
};

struct BfmeM1110
{
	char m_bfmePad[8];
	BfmeM1110 *m_bfme08;
	char m_bfmePad1[0xc];
	BfmeQ1110 *m_bfme18;
};

class Xfer;

class SubsystemInterface
{
public:
	virtual ~SubsystemInterface();

private:
	void *m_name;
};

class Snapshot
{
public:
	virtual ~Snapshot();

protected:
	virtual void LoadPostProcess() = 0;
	virtual const char *GetSnapshotName() = 0;
	virtual void DoXfer(Xfer &xfer) = 0;
};

// Slot 1 of the TeamFactory Snapshot table 0x01085F08, so `this` is
// TeamFactory+8. It reseeds the two ID counters above every loaded ID.
class TeamFactory : public SubsystemInterface, public Snapshot
{
protected:
	virtual void LoadPostProcess(void);

private:
	BfmeM1110 *m_bfme04;
	char m_bfmePad1[8];
	unsigned int m_bfme10;
	unsigned int m_bfme14;
};

void TeamFactory::LoadPostProcess(void)
{
	BfmeM1110 *h = m_bfme04;
	BfmeM1110 *p;

	m_bfme14 = 0;
	m_bfme10 = 0;
	p = h->m_bfme08;
	while (p != h) {
		BfmeQ1110 *q = p->m_bfme18;
		unsigned int a = q->m_bfme0c;
		BfmeR1110 *r;

		if (a >= m_bfme10)
			m_bfme10 = a + 1;
		r = q->m_bfme274;
		while (r) {
			unsigned int b = r->m_bfme08;

			if (b >= m_bfme14)
				m_bfme14 = b + 1;
			r = reinterpret_cast<BfmeR1110 *>(reinterpret_cast<Team *>(r)->_bfme_nextInInstanceList());
		}
		p = reinterpret_cast<BfmeM1110 *>(_STL::_Rb_global<bool>::_M_increment(
			reinterpret_cast<_STL::_Rb_tree_node_base *>(p)));
		h = m_bfme04;
	}
}

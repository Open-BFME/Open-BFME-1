// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS
// stlport
// BFME retail 0x000EA390, 305 bytes: ScoreKeeper constructor.
// The BFME object derives from Snapshot.  Its vptr is therefore the first
// word, while the four ThingTemplate count maps begin at +0x144.

#include <map>

#include "../../../Include/Common/ScalarTypes.h"

class ThingTemplate;
typedef _STL::map<const ThingTemplate *, Int> ObjectCountMap;

class BfmeStringTail
{
public:
	BfmeStringTail(void) : m_data(0), m_length(0), m_capacity(3) { }
	~BfmeStringTail(void);

private:
	void *m_data;
	Int m_length;
	Int m_capacity;
};

extern "C" const int __identifier("??_7Snapshot@@6B@")[];
extern "C" const int __identifier("??_7ScoreKeeper@@6B@")[];

class Snapshot
{
public:
	void *m_vptr;
	inline Snapshot() {}
	inline ~Snapshot(void) { m_vptr = const_cast<int *>(__identifier("??_7Snapshot@@6B@")); }
};

class ScoreKeeper : public Snapshot
{
public:
	ScoreKeeper(void);
	void reset(Int playerIdx);

private:
	struct Pad004 { unsigned char bytes[0x140]; Pad004(void **slot, void *v) { *(volatile void **)slot = v; } } m_pad004;
	ObjectCountMap m_objectsBuilt;
	ObjectCountMap m_objectsDestroyed[32];
	ObjectCountMap m_objectsLost;
	ObjectCountMap m_objectsCaptured;
	BfmeStringTail m_tail;
};

typedef char VerifyScoreKeeperSize[sizeof(ScoreKeeper) == 0x2F4 ? 1 : -1];

// ??0ScoreKeeper@@QAE@XZ
ScoreKeeper::ScoreKeeper(void)
	: m_pad004(&m_vptr, const_cast<int *>(__identifier("??_7ScoreKeeper@@6B@")))
{
	reset(0);
}

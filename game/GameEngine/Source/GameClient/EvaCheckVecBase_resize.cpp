// cl: /O2

// EvaCheckVecBase::resize, retail 0x00425E40. Two-argument form the one-arg
// wrapper at 0x00426100 forwards to. Fill value is 24 bytes by value; shrink
// inlines __copy and reuses the count slot as the unused iterator-tag address.

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/Eva.h
struct EvaCheck
{
	char m_b[24];
};

struct EvaCheckCopyTag
{
};

// Retail calls the five-byte ILT entry for 0x422a20 with this signature.
void j_0000320b();
typedef EvaCheck * (__cdecl *EvaCheckCopyCall)(EvaCheck *first, EvaCheck *last, EvaCheck *result,
	const EvaCheckCopyTag &, int *);

class EvaCheckVecBase
{
public:
	EvaCheck *begin() { return m_start; }
	EvaCheck *end() { return m_finish; }
	unsigned size() const { return (unsigned)(m_finish - m_start); }

	void resize(int n, EvaCheck value);
	void fillInsert(EvaCheck *pos, unsigned n, const EvaCheck &value);
	// Nothing defines this name; its pin is the five-byte ILT ?j_00047429@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?fillInsert@EvaCheckVecBase@@QAEXPAUEvaCheck@@IABU2@@Z=?j_00047429@@YAXXZ")

	EvaCheck *m_start;
	EvaCheck *m_finish;
	EvaCheck *m_end;
};

void EvaCheckVecBase::resize(int n, EvaCheck value)
{
	if ((unsigned)n < size())
	{
		EvaCheck *dest = m_start + n;
		m_finish = reinterpret_cast<EvaCheckCopyCall>(j_0000320b)(end(), end(), dest,
			*reinterpret_cast<EvaCheckCopyTag *>(&n), (int *)0);
	}
	else
		fillInsert(end(), (unsigned)n - size(), value);
}

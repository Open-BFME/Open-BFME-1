// cl: /DNDEBUG /MD
//
// Retail 0x006AAC20: thiscall returning a 9-byte pair-shaped result.  Calls
// grow(m_count+1) at +0x10 then a helper that fills a local {dword dword byte}
// and copies it to the hidden return slot.  Same outline as STLport
// hashtable::insert_unique (resize then insert_unique_noresize).

struct Rva006AAC20Iter
{
	int a;
	int b;
};

struct Rva006AAC20Result
{
	Rva006AAC20Iter first;
	char second;
	Rva006AAC20Result() {}
	Rva006AAC20Result(const Rva006AAC20Result &other)
		: first(other.first), second(other.second) {}
};

class Rva006AAC20
{
public:
	Rva006AAC20Result go(void *arg);

private:
	void grow(int n);
	// Nothing defines this name; its pin is the five-byte ILT ?j_000256cb@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?grow@Rva006AAC20@@AAEXH@Z=?j_000256cb@@YAXXZ")
	void makeInto(Rva006AAC20Result *dest, void *arg);
	// Nothing defines this name; its pin is the five-byte ILT ?j_00005a42@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?makeInto@Rva006AAC20@@AAEXPAURva006AAC20Result@@PAX@Z=?j_00005a42@@YAXXZ")

	char m_lead[0x10];
	int m_count;
};

Rva006AAC20Result Rva006AAC20::go(void *arg)
{
	grow(m_count + 1);
	Rva006AAC20Result tmp;
	makeInto(&tmp, arg);
	return tmp;
}

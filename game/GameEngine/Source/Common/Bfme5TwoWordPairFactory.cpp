// Constructs a returned two-member record from two non-trivial four-byte
// values.  The EH state protects the first member while the second is copied.

class BfmeWordEL
{
public:
	BfmeWordEL(const BfmeWordEL &other);
	~BfmeWordEL(void);

private:
	int m_value;
};

struct BfmePairEL
{
	BfmePairEL(const BfmeWordEL &firstValue, const BfmeWordEL &secondValue)
		: first(firstValue), second(secondValue)
	{
	}
	~BfmePairEL(void);

	BfmeWordEL first;
	BfmeWordEL second;
};

// ?bfmeMakePairEL@@YA?AUBfmePairEL@@ABVBfmeWordEL@@0@Z
BfmePairEL __cdecl bfmeMakePairEL(
	const BfmeWordEL &first,
	const BfmeWordEL &second)
{
	return BfmePairEL(first, second);
}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:??0BfmeWordEL@@QAE@ABV0@@Z=??0?$StringBase@D@@AAE@ABV0@@Z")

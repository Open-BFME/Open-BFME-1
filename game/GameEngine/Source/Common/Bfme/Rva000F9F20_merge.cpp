// cl: /DNDEBUG /MD /EHsc
// Structural BFME recovery, retail 0x000F9F20 (53 bytes).
// Retail OR-merges six consecutive dwords from a source record into this.

struct Rva000F9F20
{
	unsigned m_word0;
	unsigned m_word1;
	unsigned m_word2;
	unsigned m_word3;
	unsigned m_word4;
	unsigned m_word5;

	void merge(const Rva000F9F20 &source);
};

// Select-any COMDAT: a strong definition would collide in the link with the
// inline copy in HordeContainRva00245BF0.cpp.
inline __declspec(noinline) void Rva000F9F20::merge(const Rva000F9F20 &source)
{
	m_word0 |= source.m_word0;
	m_word1 |= source.m_word1;
	m_word2 |= source.m_word2;
	m_word3 |= source.m_word3;
	m_word4 |= source.m_word4;
	m_word5 |= source.m_word5;
}

// ?forceRva000F9F20Merge@@YAPAXXZ absent-from-retail
void *forceRva000F9F20Merge()
{
	void (Rva000F9F20::*function)(const Rva000F9F20 &source) = &Rva000F9F20::merge;
	return *(void **)&function;
}

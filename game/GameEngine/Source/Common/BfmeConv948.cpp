// Open-BFME5 conversions.

struct BfmeDim948
{
	char m_bfmePad[8];
	int m_bfmeW;
	int m_bfmeH;
};

// Retail ILT 0x00017049 reaches the matched STLport bool subscript at
// 0x002CB9E0. Declare the specialization without its inline body.
namespace _STL
{
template <class T> class allocator;
template <class T, class Alloc> class vector;
template <> class vector<bool, allocator<bool> >
{
public:
	bool operator[](unsigned int i) const;
	int m_bfmeData;
};
}

class BfmeMap948C
{
public:
	bool bfmeGo948C(int x, int y);
	char m_bfmePad[0x2ff4];
	BfmeDim948 *m_bfmeDim;
	char m_bfmePad2[0x28];
	_STL::vector<bool, _STL::allocator<bool> > m_bfmeGrid;
};

bool BfmeMap948C::bfmeGo948C(int x, int y)
{
	BfmeDim948 *d = m_bfmeDim;
	int w = d->m_bfmeW;
	if (x >= 0 && y >= 0 && y < d->m_bfmeH && x < w)
		return m_bfmeGrid[w * y + x];
	return false;
}

class BfmeMap948D
{
public:
	bool bfmeGo948D(int x, int y);
	char m_bfmePad[0x2ff4];
	BfmeDim948 *m_bfmeDim;
	char m_bfmePad2[0x3c];
	_STL::vector<bool, _STL::allocator<bool> > m_bfmeGrid;
};

bool BfmeMap948D::bfmeGo948D(int x, int y)
{
	BfmeDim948 *d = m_bfmeDim;
	int w = d->m_bfmeW;
	if (x >= 0 && y >= 0 && y < d->m_bfmeH && x < w)
		return m_bfmeGrid[w * y + x];
	return false;
}

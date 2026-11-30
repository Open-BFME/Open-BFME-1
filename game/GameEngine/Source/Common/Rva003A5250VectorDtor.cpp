// cl: /EHsc /D_STLP_USE_STATIC_LIB
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@AAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@QAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
// stlport

// STLport vector destructor at retail 0x003A5250.  The destroy loop advances
// by 0x14 bytes and releases two narrow-string members at offsets +8 and
// +0xC.  The neighboring 0x003A53D0 vector destructor and the matched
// Gen003A4310 element destructor establish the family and member layout.

class BFMERetailAsciiString
{
public:


	__forceinline void reset()
	{
		releaseBuffer();
	}

public:
	void releaseBuffer();
	char *m_data;
};
// Destroys through a differently named helper so this TU emits no
// ??1BFMERetailAsciiString COMDAT: retail has exactly one selected copy of that
// thunk (the ledger's 0x0000D828 carve) and every emitter here collided with it
// (census duplicate, 28 units). The body is unchanged, so call sites still
// inline to ?releaseBuffer@BFMERetailAsciiString at 0x00887940.
class BfmeRetString : public BFMERetailAsciiString
{
public:
	BfmeRetString() { }
	~BfmeRetString() { releaseBuffer(); }
};


class Rva003A5250Element
{
public:
	~Rva003A5250Element()
	{
		m_fieldA.reset();
		m_fieldB.reset();
	}

private:
	unsigned char m_pad00[8];
	BfmeRetString m_fieldA;
	BfmeRetString m_fieldB;
	unsigned char m_tail[4];
};

#include <vector>

template class _STL::vector<Rva003A5250Element>;

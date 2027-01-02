// Open-BFME5 conversions.

#include "../../../Libraries/Source/Apt/AptObject/AptObject.h"

class BfmeE1224;

// Retail body at 0x0089CC10; declared in
// Rva0089CC10ConditionalOffset.cpp, spelled here by its defining name so the
// call resolves to ?get@Rva0089CC10Object@@QBEHXZ.
class Rva0089CC10Object
{
public:
	int get() const;
	int m_bfme00;
};

class BfmeA1224
{
public:
	BfmeE1224 *bfmeAt1224(int i);
	char m_bfmePad00[8];
	Rva0089CC10Object m_bfme08;
	char m_bfmePad0c[0x1c - 0x0c];
	int m_bfme1c;
	BfmeE1224 *m_bfme20;
	int m_bfme24;
	BfmeE1224 *m_bfme28;
	BfmeE1224 *m_bfme2c;
};

BfmeE1224 *BfmeA1224::bfmeAt1224(int i)
{
	int n;

	if (i == 0)
		return m_bfme20;
	if (i == 1)
		return m_bfme28;
	if (i == 2)
		return m_bfme2c;
	n = m_bfme08.get() + (m_bfme1c & 0xff) + 3;
	if (i >= 3 && i < n)
		// This is an AptObject: retail calls AptObject::slotAt10 (0x00899430).
		return (BfmeE1224 *)reinterpret_cast<AptObject *>(this)->AptObject::slotAt10(i - 3);
	return 0;
}

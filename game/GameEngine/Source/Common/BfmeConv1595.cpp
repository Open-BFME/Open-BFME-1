// Open-BFME5 conversions.

// The string members are retail's StringBase<char> (one 4-byte Header*), and the
// clear call at 0x00887940 is the matched StringBase<char>::releaseBuffer body
// (StringBase.cpp), which retail declares private, so each caller here is its
// friend. Declared, not defined: this TU calls that body, it does not own it.
#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("??_GGen_dtor_003a89c0@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GGen_dtor_003a8a20@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GGen_dtor_003a8b10@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GGen_dtor_003a8b80@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GGen_dtor_003ab430@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?noop@Rva003AA7D0Owner@@QAEXXZ")() throw(...);
extern "C" void __identifier("?name@Rva003AA7E0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_003A6540@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
template <typename T>
class StringBase
{
protected:
	T *m_data;

private:
	void releaseBuffer();

	friend class BfmeStrVSV;
	friend class BfmeOwnVSV;
};

class BfmeStrVSV : private StringBase<char>
{
public:
	BfmeStrVSV() { m_data = 0; }
	~BfmeStrVSV() { releaseBuffer(); }
};

class BfmeOwnVSV
{
public:
	BfmeOwnVSV();
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( bfmeSlot0VSV, BfmeOwnVSV, "??_GGen_dtor_003a89c0@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( bfmeSlot1VSV, BfmeOwnVSV, "??_GGen_dtor_003a8a20@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( bfmeSlot2VSV, BfmeOwnVSV, "??_GGen_dtor_003a8b10@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( bfmeSlot3VSV, BfmeOwnVSV, "??_GGen_dtor_003a8b80@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( bfmeSlot4VSV, BfmeOwnVSV, "??_GGen_dtor_003ab430@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( bfmeSlot5VSV, BfmeOwnVSV, "?noop@Rva003AA7D0Owner@@QAEXXZ" )
	BFME_TABLE_SLOT( bfmeSlot6VSV, BfmeOwnVSV, "?name@Rva003AA7E0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( bfmeSlot7VSV, BfmeOwnVSV, "?bfmeSeed@Gen_003A6540@@QAEXPAVBfmeSeedTarget@@@Z" )
	BfmeStrVSV m_bfme04;
	int m_bfme08;
	int m_bfme0c;
	char m_bfme10;
	BfmeStrVSV m_bfme14;
	BfmeStrVSV m_bfme18;
	int m_bfme1c;
};

BfmeOwnVSV::BfmeOwnVSV()
	: m_bfme08(0), m_bfme0c(0), m_bfme10(0), m_bfme1c(0)
{
	m_bfme04.releaseBuffer();
}

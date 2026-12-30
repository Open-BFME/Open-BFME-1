// cl: /O2 /Ob0
#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("??_GGen_dtor_003a8a20@@UAEPAXI@Z")() throw(...);

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AsciiString.h
// Retail's AsciiString adds no members of its own to StringBase<char> and this
// file only copies one, which retail encodes as a direct call to the base copy
// ctor at 0x00887B60. This TU is compiled /Ob0, so nothing here may rely on a
// forwarder being inlined away: the member is spelled as the base it copies.
template <typename T>
class StringBase
{
private:
	friend class Rva003A89F0;
	StringBase(const StringBase<T> &src);

private:
	void *m_data;
};

typedef StringBase<char> AsciiString;

class Rva003A89F0
{
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( handle, Rva003A89F0, "??_GGen_dtor_003a8a20@@UAEPAXI@Z" )
	AsciiString m_04;
	char m_08;

public:
	Rva003A89F0(const Rva003A89F0 &other);
};

Rva003A89F0::Rva003A89F0(const Rva003A89F0 &other)
	: m_04(other.m_04)
	, m_08(other.m_08)
{
}

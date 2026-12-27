// Open-BFME5 conversions.

// The string this body returns is retail's StringBase<char>: both copy calls in
// the body go to 0x00887B60, which targets/game/reverse/functions.csv owns as
// ??0?$StringBase@D@@AAE@ABV0@@Z (game/Libraries/Source/string/StringBase.cpp).
// BfmeStrVTM keeps this ledger's placeholder spelling -- the mangled name
// ?bfmeNameVTM@BfmeOwnVTM@@QAE?AVBfmeStrVTM@@XZ depends on it -- and adds no
// data. Copy from the AsciiString base so the return slot is constructed
// by StringBase<char> without a separate BfmeStrVTM copy operation.
#include "../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

class BfmeStrVTM : public AsciiString
{
public:
	BfmeStrVTM(const AsciiString &other) : AsciiString(other) {}
};

struct BfmeNodeVTM
{
	BfmeNodeVTM *m_bfme00;
	int m_bfme04;
	BfmeStrVTM m_bfme08;
};

class BfmeHostVTM
{
public:
	char m_bfmePad000[0x174];
	BfmeNodeVTM *volatile m_bfme174;
};

// The fallback the body loads as the immediate 0x01336E50. This is the one
// spelling at that VA that game/ actually defines:
// game/GameEngine/Source/Common/Bfme/Rva00C6DC10StaticInit.cpp, and
// targets/game/reverse/dir32_addresses.csv records this exact name for it.
extern "C" AsciiString __identifier("?TheEmptyString@AsciiString@@2V1@A");
#define Rva01336E50EmptyString __identifier("?TheEmptyString@AsciiString@@2V1@A")

class BfmeOwnVTM
{
public:
	BfmeStrVTM bfmeNameVTM();
};

BfmeStrVTM BfmeOwnVTM::bfmeNameVTM()
{
	BfmeHostVTM *host = *(BfmeHostVTM **)((char *)this - 0xe0);
	BfmeNodeVTM *head = host->m_bfme174;
	BfmeNodeVTM *node;
	int count = 0;
	const AsciiString *source;

	for (node = head->m_bfme00; node != head; node = node->m_bfme00)
		++count;

	if (count == 1)
		source = &host->m_bfme174->m_bfme00->m_bfme08;
	else
		source = &Rva01336E50EmptyString;

	return *source;
}
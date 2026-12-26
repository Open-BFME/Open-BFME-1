// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib

// Open-BFME5: CommandSet::operator=, retail 0x0049CDA0, 64 bytes. The body
// carried only a machine byte-dump row; the symbols.csv pin names it from
// ControlBar::newCommandSetOverride, which copies the original over a fresh
// override through it.
//
// Memberwise all the way down: the base assignment first, then the name at
// +0x0C through AsciiString's own assignment, then twenty command pointers at
// +0x10, then one more word at +0x60, and this comes back in eax.
//
// The twenty are copied by a loop the compiler strength-reduces: it holds the
// distance between the two objects in a register and indexes the destination
// with it, so there is one address to step rather than two.

#include "../../../../Include/Common/ScalarTypes.h"

#include "ascii_string.h"

class ScienceInfoBase
{
public:
	ScienceInfoBase &operator=(const ScienceInfoBase &other); // ILT 0x00048725

private:
	char m_bfmeHead[0x0C];
};

class CommandSetCommand;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/ControlBar.h
class CommandSet : public ScienceInfoBase
{
public:
	CommandSet &operator=(const CommandSet &other);

private:
	AsciiString m_name;					// +0x0C
	CommandSetCommand *m_command[20];			// +0x10
	Int m_next;						// +0x60
};

// ??4CommandSet@@QAEAAV0@ABV0@@Z
CommandSet &CommandSet::operator=(const CommandSet &other)
{
	ScienceInfoBase::operator=(other);

	m_name = other.m_name;

	for (Int i = 0; i < 20; ++i)
		m_command[i] = other.m_command[i];

	m_next = other.m_next;

	return *this;
}

// Link-Census: the name below has a byte-matched retail definition under another name.
#pragma comment(linker, "/alternatename:??4ScienceInfoBase@@QAEAAV0@ABV0@@Z=?m@Gen_00094900@@QAEPAXH@Z")

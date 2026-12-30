// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib

// By-value getters of three living world records. Retail holds one 32-byte copy
// of the string getter per class and member, so each keeps its own name here.
// The owning classes are not recovered; the names are the retail addresses.

#include "ascii_string.h"

struct Rva003C1C50Coord
{
	int x;
	int y;
};

// 0x30-byte item record walked at 0x003AD8B0.
class Rec003AD8B0
{
public:
	AsciiString rva003AD260(void) const;
	AsciiString rva003AD290(void) const;
	AsciiString rva003AD2C0(void) const;
	AsciiString rva003AD2F0(void) const;
	AsciiString rva003AD320(void) const;
	AsciiString rva003AD350(void) const;
	Rva003C1C50Coord rva003AC9F0(void) const;

private:
	int m_00;
	AsciiString m_04;
	AsciiString m_08;
	AsciiString m_0c;
	Rva003C1C50Coord m_10;
	int m_18;
	AsciiString m_1c;
	AsciiString m_20;
	AsciiString m_24;
};

AsciiString Rec003AD8B0::rva003AD260() const
{
	return m_04;
}

AsciiString Rec003AD8B0::rva003AD290() const
{
	return m_08;
}

AsciiString Rec003AD8B0::rva003AD2C0() const
{
	return m_0c;
}

AsciiString Rec003AD8B0::rva003AD2F0() const
{
	return m_1c;
}

AsciiString Rec003AD8B0::rva003AD320() const
{
	return m_20;
}

AsciiString Rec003AD8B0::rva003AD350() const
{
	return m_24;
}

Rva003C1C50Coord Rec003AD8B0::rva003AC9F0() const
{
	return m_10;
}

// 0x20-byte entry walked at 0x003AE490.
class Glo012F1024Item32
{
public:
	AsciiString rva003AD3B0() const;
	AsciiString rva003AD3E0() const;
	AsciiString rva003AD410() const;

private:
	int m_00;
	AsciiString m_04;
	char m_pad08[0x0c];
	AsciiString m_14;
	AsciiString m_18;
};

AsciiString Glo012F1024Item32::rva003AD3B0() const
{
	return m_04;
}

AsciiString Glo012F1024Item32::rva003AD3E0() const
{
	return m_14;
}

AsciiString Glo012F1024Item32::rva003AD410() const
{
	return m_18;
}

// 0x24-byte region record walked at 0x0061A0F0 and 0x0061B500.
struct Rva00619C40Entry
{
	AsciiString rva006196C0();
	AsciiString rva006196F0();

	int m_00;
	AsciiString m_04;
	char m_pad08[0x14];
	AsciiString m_1c;
};

AsciiString Rva00619C40Entry::rva006196C0()
{
	return m_1c;
}

AsciiString Rva00619C40Entry::rva006196F0()
{
	return m_04;
}

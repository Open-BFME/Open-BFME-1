// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// readable body of ?getUnicodeVersion@Version@@QAE?AVUnicodeString@@XZ: game/GameEngine/Source/Common/version.cpp
//
// Retail 0x000AEE00, 331 bytes. The ZH `_DEBUG || _INTERNAL` arm (retail
// fetches "Version:Format3" / "Version:Format4", never Format2): format
// major.minor.build, plus the local build number and the first two letters of
// m_buildUser when m_localBuildNum is set; return by value (hidden sret, ret 4).
// No " Debug"/" Internal" suffix concat follows in retail.

#include "../../../Libraries/Source/string/StringBase.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AsciiString.h
class AsciiString : public StringBase<char>
{
public:
	AsciiString(const AsciiString &other) : StringBase<char>(other) {}
	~AsciiString() {}
};

// ?getCharAt@AsciiString@@QBEDH@Z is only the pin at 0x00038A14, a 5 B ILT jmp to
// the real 23 B body ?getCharAt@?$StringBase@D@@QBEDH@Z at 0x0007FB80 (matched in
// string/StringBase.cpp). Declaring it on AsciiString emitted a COMDAT retail has
// no name for, so the base gets the body and the call sites mangle to it.
template <> inline char StringBase<char>::getCharAt(int index) const
{
	return m_data ? m_data->data[index] : 0;
}

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/UnicodeString.h
class UnicodeString : private StringBase<unsigned short>
{
public:
	UnicodeString() : StringBase<unsigned short>() {}
	UnicodeString(const unsigned short *text) : StringBase<unsigned short>(text) {}
	UnicodeString(const UnicodeString &other) : StringBase<unsigned short>(other) {}
	~UnicodeString() {}
	void translate(const AsciiString &src);
	void __cdecl format(UnicodeString fmt, ...);
	const unsigned short *str() const { return m_data ? m_data->data : L""; }
};

// upstream: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/GameText.h
// declares fetch(const Char*) before fetch(AsciiString); MSVC lays the overload
// pair out reversed, so the const char* one lands in slot 10 (+0x28) as retail calls.
class GameTextInterface
{
public:
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual void v4();
	virtual void v5();
	virtual void v6();
	virtual void v7();
	virtual void v8();
	virtual UnicodeString fetch(const char *label, bool *exists = 0);
	virtual UnicodeString fetch(AsciiString label, bool *exists = 0);
};

extern GameTextInterface *TheGameText;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/version.h
// Every offset is read where the ZH twin reads that member by one of the four
// getUnicode* bodies: +0x0..+0xC getUnicodeVersion 0x000AEE00, +0x10
// getUnicodeBuildLocation 0x000AF220, +0x14 getUnicodeBuildUser 0x000AF3B0,
// +0x18/+0x1C getUnicodeBuildTime 0x000AF080.
class Version
{
public:
	UnicodeString getUnicodeVersion();

private:
	int m_major;
	int m_minor;
	int m_buildNum;
	int m_localBuildNum;
	AsciiString m_buildLocation;
	AsciiString m_buildUser;
	AsciiString m_buildTime;
	AsciiString m_buildDate;
};

// ?getUnicodeVersion@Version@@QAE?AVUnicodeString@@XZ
UnicodeString Version::getUnicodeVersion()
{
	UnicodeString version;

	if (!m_localBuildNum)
		version.format(TheGameText->fetch("Version:Format3").str(), m_major, m_minor, m_buildNum);
	else
		version.format(TheGameText->fetch("Version:Format4").str(), m_major, m_minor, m_buildNum, m_localBuildNum,
			m_buildUser.getCharAt(0), m_buildUser.getCharAt(1));

	return version;
}

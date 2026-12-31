// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// readable body of ?setVersion@Version@@QAEXHHHHVAsciiString@@000@Z: game/GameEngine/Source/Common/version.cpp
//
// Retail 0x000AEB50, 188 bytes. Four int stores then four StringBase::set
// assigns (user, location, time, date) and dtors of the by-value strings.

template <typename T>
struct StringInlineData
{
	int m_refCount;
	int m_length;
	T m_text[1];
};

#include "../../../Libraries/Source/string/StringBase.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AsciiString.h
#include "../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/version.h
class Version
{
public:
	void setVersion(int major, int minor, int buildNum, int localBuildNum,
		AsciiString user, AsciiString location,
		AsciiString buildTime, AsciiString buildDate);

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

// ?setVersion@Version@@QAEXHHHHVAsciiString@@000@Z
void Version::setVersion(int major, int minor, int buildNum, int localBuildNum,
	AsciiString user, AsciiString location,
	AsciiString buildTime, AsciiString buildDate)
{
	m_major = major;
	m_minor = minor;
	m_buildNum = buildNum;
	m_localBuildNum = localBuildNum;
	m_buildUser = user;
	m_buildLocation = location;
	m_buildTime = buildTime;
	m_buildDate = buildDate;
}

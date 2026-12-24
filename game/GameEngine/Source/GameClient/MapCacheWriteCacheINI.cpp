// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Iinputs/vendor/stlport /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Include
// MapCache::writeCacheINI, retail 0x004550C0, 1814 bytes. BFME extends Zero
// Hour's writer: isScenarioMP, displayName and description as quoted-printable
// Unicode, and eight PlayerPosition blocks.

#include <stdio.h>
#include <string.h>
#include <stl/_config.h>
#include <list>
#include <map>
#include <set>
#include "ascii_string.h"
#include "Lib/Coord3D.h"

typedef int Int;
typedef unsigned int UnsignedInt;
typedef unsigned short UnsignedShort;
typedef bool Bool;
typedef float Real;

// A view with an inline copy constructor, which retail shows in the by-value
// arguments; unicode_string.h declares it out of line.
class UnicodeString : private StringBase<UnsignedShort>
{
public:
	UnicodeString() : StringBase<UnsignedShort>() {}
	UnicodeString(const UnicodeString &other) : StringBase<UnsignedShort>(other) {}
	~UnicodeString() {}
	const UnsignedShort *str() const;
};

struct Region3D
{
	Coord3D lo, hi;
};

struct WinTimeStamp
{
	UnsignedInt m_lowTimeStamp;
	UnsignedInt m_highTimeStamp;
};

struct PlayerSlot
{
	Bool m_human;
	Bool m_computer;
	Bool m_loadAIScripts;
	Int m_forcePlayerTeam;
	std::set<AsciiString> m_factions;
	bool equals(const PlayerSlot &other) const
	{
		if (m_human != other.m_human) return false;
		if (m_computer != other.m_computer) return false;
		if (m_loadAIScripts != other.m_loadAIScripts) return false;
		if (m_forcePlayerTeam != other.m_forcePlayerTeam) return false;
		return m_factions == other.m_factions;
	}
	Int getForcePlayerTeam() const { return m_forcePlayerTeam; }
};

class WaypointMap : public std::map<AsciiString, Coord3D>
{
public:
	Int m_numStartSpots;
};

typedef std::list<Coord3D> Coord3DList;

class MapMetaData
{
public:
	MapMetaData();
	MapMetaData &operator=(const MapMetaData &);
	~MapMetaData();

	UnicodeString m_displayName;
	UnicodeString m_description;
	Region3D m_extent;
	Int m_numPlayers;
	Bool m_isMultiplayer;
	Bool m_isScenarioMP;
	Bool m_isOfficial;
	UnsignedInt m_filesize;
	UnsignedInt m_CRC;
	WinTimeStamp m_timestamp;
	WaypointMap m_waypoints;
	Coord3DList m_supplyPositions;
	Coord3DList m_techPositions;
	AsciiString m_fileName;
	PlayerSlot m_players[8];
	unsigned char m_tail[8];
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/GlobalData.h
class GlobalData
{
public:
	unsigned char _pad_b7d[0xB7D];
	Bool m_buildMapCache;
};

extern GlobalData *TheWritableGlobalData;

class FileSystem
{
public:
	Bool createDirectory(AsciiString directory);
};

extern FileSystem *TheFileSystem;

AsciiString AsciiStringToQuotedPrintable(AsciiString original);
AsciiString UnicodeStringToQuotedPrintable(UnicodeString original);

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/MapUtil.h
class MapCache : public std::map<AsciiString, MapMetaData>
{
public:
	AsciiString getUserMapDir() const;
	AsciiString getMapDir() const;

private:
	void writeCacheINI(bool userDir);
};

// ?writeCacheINI@MapCache@@AAEX_N@Z
// ascii_string.h declares these out of line; retail inlines them down to the
// counted StringBase calls.
static inline void appendChar(AsciiString &text, const char c)
{
	text.StringBase<char>::concat(&c, 1);
}

static inline bool startsWithNoCase(const AsciiString &text, const char *prefix)
{
	return text.StringBase<char>::startsWithNoCase(prefix, prefix ? (Int)strlen(prefix) : 0);
}

void MapCache::writeCacheINI(bool userDir)
{
	AsciiString mapDir;
	if (!userDir || TheWritableGlobalData->m_buildMapCache)
		mapDir.set(getMapDir());
	else
		mapDir.set(getUserMapDir());

	AsciiString filepath(mapDir);
	appendChar(filepath, '\\');

	TheFileSystem->createDirectory(mapDir);
	filepath.StringBase<char>::concat("MapCache.ini", 12);

	FILE *fp = fopen(filepath.str(), "w");
	if (fp == 0)
		return;

	fprintf(fp, "; FILE: %s /////////////////////////////////////////////////////////////\n", filepath.str());
	fprintf(fp, "; This INI file is auto-generated - do not modify\n");
	fprintf(fp, "; /////////////////////////////////////////////////////////////////////////////\n");
	mapDir.toLower();

	MapCache::iterator it = begin();
	MapMetaData md;
	while (it != end())
	{
		Coord3D pos;
		if (startsWithNoCase(it->first, mapDir.str()))
		{
			md = it->second;
			fprintf(fp, "\nMapCache %s\n", AsciiStringToQuotedPrintable(it->first.str()).str());
			fprintf(fp, "  fileSize = %u\n", md.m_filesize);
			fprintf(fp, "  fileCRC = %u\n", md.m_CRC);
			fprintf(fp, "  timestampLo = %d\n", md.m_timestamp.m_lowTimeStamp);
			fprintf(fp, "  timestampHi = %d\n", md.m_timestamp.m_highTimeStamp);
			fprintf(fp, "  isOfficial = %s\n", md.m_isOfficial ? "yes" : "no");
			fprintf(fp, "  isMultiplayer = %s\n", md.m_isMultiplayer ? "yes" : "no");
			fprintf(fp, "  isScenarioMP = %s\n", md.m_isScenarioMP ? "yes" : "no");
			fprintf(fp, "  numPlayers = %d\n", md.m_numPlayers);
			fprintf(fp, "  extentMin = X:%2.2f Y:%2.2f Z:%2.2f\n", md.m_extent.lo.x, md.m_extent.lo.y, md.m_extent.lo.z);
			fprintf(fp, "  extentMax = X:%2.2f Y:%2.2f Z:%2.2f\n", md.m_extent.hi.x, md.m_extent.hi.y, md.m_extent.hi.z);
			fprintf(fp, "  displayName = %s\n", UnicodeStringToQuotedPrintable(md.m_displayName).str());
			fprintf(fp, "  description = %s\n", UnicodeStringToQuotedPrintable(md.m_description).str());

			WaypointMap::iterator itw = md.m_waypoints.begin();
			while (itw != md.m_waypoints.end())
			{
				pos = itw->second;
				fprintf(fp, "  %s = X:%2.2f Y:%2.2f Z:%2.2f\n", itw->first.str(), pos.x, pos.y, pos.z);
				++itw;
			}

			Coord3DList::iterator itc3d = md.m_techPositions.begin();
			while (itc3d != md.m_techPositions.end())
			{
				pos = *itc3d;
				fprintf(fp, "  techPosition = X:%2.2f Y:%2.2f Z:%2.2f\n", pos.x, pos.y, pos.z);
				++itc3d;
			}

			itc3d = md.m_supplyPositions.begin();
			while (itc3d != md.m_supplyPositions.end())
			{
				pos = *itc3d;
				fprintf(fp, "  supplyPosition = X:%2.2f Y:%2.2f Z:%2.2f\n", pos.x, pos.y, pos.z);
				++itc3d;
			}

			for (Int i = 0; i < 8; ++i)
			{
				PlayerSlot *slot = &md.m_players[i];
				static PlayerSlot s_default = { 1, 1, 1, (Int)-1 };
				if (slot->equals(s_default))
					continue;
				Int number = i + 1;
				fprintf(fp, "  PlayerPosition %d\n", number);
				fprintf(fp, "    Human = %s\n", slot->m_human ? "Yes" : "No");
				fprintf(fp, "    Computer = %s\n", slot->m_computer ? "Yes" : "No");
				fprintf(fp, "    LoadAIScripts = %s\n", slot->m_loadAIScripts ? "Yes" : "No");
				fprintf(fp, "    ForcePlayerTeam = %d\n", slot->getForcePlayerTeam());
				if (!slot->m_factions.empty())
				{
					fprintf(fp, "    AllowedFactions =");
					std::set<AsciiString> &factions = slot->m_factions;
					for (std::set<AsciiString>::iterator f = factions.begin();
						f != factions.end(); ++f)
						fprintf(fp, " %s", f->str());
					fprintf(fp, "\n");
				}
				fprintf(fp, "  END\n");
			}
			fprintf(fp, "END\n\n");
		}
		++it;
	}

	fclose(fp);
}

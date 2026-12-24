// cl: /Igame/Libraries/Source/WWVegas/WWLib /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS
// stlport
//
// Retail 0x0052A2E0 (1,306 bytes), the skirmish screen's version of the map list
// population at 0x00456A90 (Rva00453480MapFilter.cpp).

#include <vector>
#include <map>

class MapMetaData;
class MapCache;
extern MapCache *TheMapCache;

// The map collector 0x00453480 is only declared here: retail reads the vector's
// begin pointer again after the sort, which its visible body would prevent.
typedef std::vector<const MapMetaData *> Rva00453480Vector;
extern "C" void Rva00453480Collect(unsigned int flags, Rva00453480Vector *out);

#include "ascii_string.h"
#include "unicode_string.h"
#include "../../../../Libraries/Include/Lib/ICoord2D.h"

class GameWindow;

class Image
{
public:
	int getImageWidth() const { return m_imageSize.x; }

private:
	char field00[0x24];
	ICoord2D m_imageSize;
};

class ImageCollection
{
public:
	const Image *findImageByName(const AsciiString &);
};
extern ImageCollection *TheMappedImageCollection;

class SkirmishPreferences
{
public:
	SkirmishPreferences();
	virtual ~SkirmishPreferences();
	UnicodeString getUserName();

private:
	char field04[0x14];
};

class SkirmishBattleHonors
{
public:
	SkirmishBattleHonors(UnicodeString);
	virtual ~SkirmishBattleHonors();
	int getEnduranceMedal(AsciiString, int) const;

private:
	char field04[0x38];
};

class MapMetaData
{
public:
	UnicodeString bfme_getDisplayName();

	char field00[0x24];
	bool m_isMultiplayer;
	char field25[0x2b];
	AsciiString m_fileName;
};

int GadgetListBoxGetNumColumns(GameWindow *);
int GadgetListBoxGetColumnWidth(GameWindow *, int);
void GadgetListBoxReset(GameWindow *);
int GadgetListBoxAddEntryImage(GameWindow *, const Image *, int, int, int, int, bool, int);
int GadgetListBoxAddEntryText(GameWindow *, UnicodeString, int, int, int, bool);
void GadgetListBoxSetItemData(GameWindow *, void *, int, int);

struct Q3SortElem4;
struct Q3SortCompare
{
	bool field0;
	Q3SortCompare() : field0(false) {}
};
void Rva004568C0(Q3SortElem4 *, Q3SortElem4 *, Q3SortCompare);

class SkirmishScreenState
{
public:
	void rva0052A2E0(int flags);

private:
	char m_unmodelled00[0x16];
	bool m_updating;
	char m_unmodelled17[0x108 - 0x17];
	GameWindow *m_mapList;
	std::vector<AsciiString> m_mapNames;
};

// Refill the skirmish screen's map list: one conquest star per map (best
// difficulty beaten) when the list has a second column, then the display name.
// The file names go to m_mapNames in row order. Flag 0x40 appends to the list.
// ?rva0052A2E0@SkirmishScreenState@@QAEXH@Z
void SkirmishScreenState::rva0052A2E0(int flags)
{
	if (TheMapCache && m_mapList)
	{
		const Image *noneImage = 0;
		const Image *easyImage = 0;
		const Image *mediumImage = 0;
		const Image *hardImage = 0;
		const Image *hardGlowImage = 0;
		SkirmishBattleHonors *battleHonors = 0;
		int w = 10, h = 10;

		m_updating = true;
		int numColumns = GadgetListBoxGetNumColumns(m_mapList);
		if (numColumns > 1)
		{
			noneImage = TheMappedImageCollection->findImageByName("AptDifficultyNotConquered");
			easyImage = TheMappedImageCollection->findImageByName("AptDifficultyEasyConquered");
			mediumImage = TheMappedImageCollection->findImageByName("AptDifficultyMedConquered");
			hardImage = TheMappedImageCollection->findImageByName("AptDifficultyHardConquered");
			hardGlowImage = TheMappedImageCollection->findImageByName("AptDifficultyHardGlowConquered");
			SkirmishPreferences prefs;
			battleHonors = new SkirmishBattleHonors(prefs.getUserName());
			w = hardImage ? hardImage->getImageWidth() : 10;
			if (GadgetListBoxGetColumnWidth(m_mapList, 0) < w) w = GadgetListBoxGetColumnWidth(m_mapList, 0);
			h = w;
		}
		if (!(flags & 0x40))
		{
			GadgetListBoxReset(m_mapList);
			m_mapNames.clear();
		}
		std::vector<const MapMetaData *> maps;
		Rva00453480Collect(flags, &maps);
		Rva004568C0((Q3SortElem4 *)maps.begin(), (Q3SortElem4 *)maps.end(), Q3SortCompare());
		for (std::vector<const MapMetaData *>::iterator it = maps.begin(); it != maps.end(); ++it)
		{
			MapMetaData *md = (MapMetaData *)*it;
			int index = -1, imageItemData = -1;
			if (numColumns > 1 && md->m_isMultiplayer)
			{
				int numEasy = battleHonors->getEnduranceMedal(md->m_fileName.str(), 2);
				int numMedium = battleHonors->getEnduranceMedal(md->m_fileName.str(), 3);
				int numHard = battleHonors->getEnduranceMedal(md->m_fileName.str(), 4);
				int numHardGlow = battleHonors->getEnduranceMedal(md->m_fileName.str(), 5);
				if (numHardGlow) {
					imageItemData = 4;
					index = GadgetListBoxAddEntryImage(m_mapList, hardGlowImage, index, 0, w, h, true, -1);
				}
				else if (numHard) {
					imageItemData = 3;
					index = GadgetListBoxAddEntryImage(m_mapList, hardImage, index, 0, w, h, true, -1);
				}
				else if (numMedium) {
					imageItemData = 2;
					index = GadgetListBoxAddEntryImage(m_mapList, mediumImage, index, 0, w, h, true, -1);
				}
				else if (numEasy) {
					imageItemData = 1;
					index = GadgetListBoxAddEntryImage(m_mapList, easyImage, index, 0, w, h, true, -1);
				}
				else {
					imageItemData = 0;
					index = GadgetListBoxAddEntryImage(m_mapList, noneImage, index, 0, w, h, true, -1);
				}
			}
			index = GadgetListBoxAddEntryText(m_mapList, md->bfme_getDisplayName(), -1, index, numColumns - 1, true);
			m_mapNames.push_back(md->m_fileName);
			if (numColumns > 1)
				GadgetListBoxSetItemData(m_mapList, (void *)imageItemData, index, 1);
		}
		if (battleHonors)
		{
			delete battleHonors;
			battleHonors = 0;
		}
		m_updating = false;
	}
}

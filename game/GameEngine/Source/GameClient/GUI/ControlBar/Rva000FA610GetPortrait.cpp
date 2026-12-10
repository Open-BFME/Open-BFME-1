// cl: /DNDEBUG /DWIN32 /MD /EHsc
// Open-BFME: GondorGandalf portrait chooser, retail 0x000FA610, 392 bytes.
//
// this is a named image-key: AsciiString at +0, cached Image* at +4, flag at
// +0x38. In multiplayer/skirmish, a GondorGandalf key whose player lacks
// SCIENCE_GandalftheWhite returns HIGandalTheGrey. Else ThingFactory
// findTemplate(name) + getSelectedPortraitImage. Address-derived owner;
// image names do not identify the class.

#include <string.h>

extern void j_00016fae();

// Buffer internals are owned by the existing StringBase implementation.
template <typename T> struct StringInlineData;

template <typename T> class StringBase
{
	friend class AsciiString;
private:
	StringBase() : m_data( 0 ) {}
	StringBase( const T *text );
	StringBase( const StringBase<T> &other );
	// Retail releases through StringBase<char>::releaseBuffer (0x00887940)
	// directly, not the out-of-line ~StringBase<char> at 0x0005E490.
	~StringBase() { releaseBuffer(); }
	void releaseBuffer();
	StringInlineData<T> *m_data;
public:
	int compare(const StringBase<T> &other) const;	// 0x0005FEB0 (ILT 0x000220C5)
};

class AsciiString : private StringBase<char>
{
public:
	AsciiString() : StringBase<char>() {}
	AsciiString( const char *text ) : StringBase<char>( text ) {}
	AsciiString( const AsciiString &other ) : StringBase<char>( other ) {}
	~AsciiString() {}
	int compare(const AsciiString &other) const	// retail calls StringBase<char>::compare (0x0005FEB0)
	{
		return reinterpret_cast<const StringBase<char> *>(this)->compare(*reinterpret_cast<const StringBase<char> *>(&other));
	}
};

class Image;
class Player;

#include "../../../../Include/Common/Enums/ScienceType.h"

class GameLogicPortraitShim
{
public:
	bool isInMultiplayerOrSkirmishGame();
};

class ScienceStore
{
public:
	ScienceType getScienceFromInternalName(const AsciiString &name) const;
};

// Retail's singleton is ?TheMappedImageCollection@@3PAVImageCollection@@A: the
// class is ImageCollection. No game header declares it (its Zero Hour
// GameClient/Image.h cannot be used here), so this TU declares the member it
// calls only.
class ImageCollection
{
public:
	const Image *findImageByName(const AsciiString &name);
};

class ThingTemplatePortraitShim
{
public:
	const Image *getSelectedPortraitImage() const;
};

class ThingTemplate;

class ThingFactory;

class BfmeThingFactory
{
public:
	const ThingTemplate *findTemplate(const AsciiString &name);
};

// Retail calls the 0x00016FAE ILT thunk (a 5-byte thiscall slot) straight from
// the two constructors, so the call is emitted against the thunk name.
class Rva00016FAE
{
};

class ZeroPrefix
{
public:
	ZeroPrefix() : image(0), value08(0) {}
	const Image *image;
	int value08;
};

class OneBlock
{
public:
	OneBlock() : value0c(1), value10(1) {}
	int value0c;
	int value10;
};

class ZeroBlock
{
public:
	int values[6];
};

class GameLogic;
extern GameLogic *TheGameLogic;
static inline GameLogicPortraitShim *TheGameLogicView() { return (GameLogicPortraitShim *)TheGameLogic; }
extern ScienceStore *TheScienceStore;
extern ImageCollection *TheMappedImageCollection;
extern ThingFactory *TheThingFactory;

class Rva000FA610
{
public:
	Rva000FA610();
	Rva000FA610(const unsigned char *source, int unused);
	const Image *getPortrait(Player *player);

	AsciiString m_name;
	ZeroPrefix m_prefix;
	OneBlock m_one;
	ZeroBlock m_zero;
	int m_value2c;
	int m_value30;
	int m_value34;
	unsigned char m_flag;
	int m_value3c;
	int m_value40;
	Rva00016FAE m_value44;
};

class Player
{
public:
	bool hasScience(ScienceType science) const;
};

Rva000FA610::Rva000FA610(const unsigned char *source, int unused)
	: m_name(*(const AsciiString *)(source + 0x20)), m_prefix(), m_one()
{
	memset(&m_zero, 0, sizeof(m_zero));
	m_value2c = *(const unsigned short *)(source + 0x47a);
	m_value30 = -1;
	m_value34 = (int)*(const float *)(source + 0x3bc);
	m_flag = 0;
	m_value3c = 0;
	m_value40 = -1;
	typedef void (Rva00016FAE::*Init)();
	union { void (*fn)(); Init call; } init = { j_00016fae };
	(m_value44.*init.call)();
}

// ??0Rva000FA610@@QAE@XZ
Rva000FA610::Rva000FA610()
	: m_name(), m_prefix(), m_one()
{
	memset(&m_zero, 0, sizeof(m_zero));
	m_value30 = -1;
	m_value2c = 0;
	m_value34 = 0;
	m_flag = 0;
	m_value3c = 0;
	m_value40 = -1;
	typedef void (Rva00016FAE::*Init)();
	union { void (*fn)(); Init call; } init = { j_00016fae };
	(m_value44.*init.call)();
}

// ?getPortrait@Rva000FA610@@QAEPBVImage@@PAVPlayer@@@Z
const Image *Rva000FA610::getPortrait(Player *player)
{
	if (m_flag)
		return m_prefix.image;

	if (TheGameLogicView()->isInMultiplayerOrSkirmishGame())
	{
		static AsciiString gondor("GondorGandalf");
		if (m_name.compare(gondor) == 0)
		{
			static AsciiString scienceName("SCIENCE_GandalftheWhite");
			ScienceType st = TheScienceStore->getScienceFromInternalName(scienceName);
			if (st != SCIENCE_INVALID)
			{
				if (!player->hasScience(st))
				{
					static const Image *cached = 0;
					if (cached)
						return cached;
					cached = TheMappedImageCollection->findImageByName(
						AsciiString("HIGandalTheGrey"));
					if (cached)
						return cached;
				}
			}
		}
	}

	const ThingTemplate *tmpl = ((BfmeThingFactory *)TheThingFactory)->findTemplate(m_name);
	if (tmpl != 0)
	{
		ThingTemplatePortraitShim *portrait = (ThingTemplatePortraitShim *)tmpl;
		if (portrait->getSelectedPortraitImage() != 0)
			return portrait->getSelectedPortraitImage();
	}
	return 0;
}

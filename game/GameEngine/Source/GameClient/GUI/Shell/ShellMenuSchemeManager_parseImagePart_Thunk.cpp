// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS
// stlport
// readable body of ?parseImagePart@ShellMenuSchemeManager@@: game/GameEngine/Source/GameClient/GUI/Shell/ShellMenuScheme.cpp

#include <list>

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/INI.h
struct FieldParse;

class INI
{
public:
	void initFromINI(void *, const FieldParse *);
	static void parseICoord2D(INI *, void *, void *, const void *);
	static void parseMappedImage(INI *, void *, void *, const void *);
	static void parseColorInt(INI *, void *, void *, const void *);
	static void parseInt(INI *, void *, void *, const void *);
};

struct FieldParse
{
	const char *token;
	void (__cdecl *parse)(INI *, void *, void *, const void *);
	const void *userData;
	int offset;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/ShellMenuScheme.h
class ShellMenuSchemeImage
{
public:
	ShellMenuSchemeImage();

private:
	unsigned char m_name[4];
	int m_position[2];
	int m_size[2];
	void *m_image;
};

class ShellMenuSchemeLine
{
public:
	ShellMenuSchemeLine()
	{
		m_startPos[0] = m_startPos[1] = 0;
		m_endPos[0] = m_endPos[1] = 0;
		m_color = 0x00ffffff;
		m_width = 1;
	}

private:
	int m_startPos[2];
	int m_endPos[2];
	int m_width;
	unsigned int m_color;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/ShellMenuScheme.h
class ShellMenuScheme
{
private:
	unsigned char m_pad00[4];
	_STL::list<ShellMenuSchemeImage *> m_imageList;
	_STL::list<ShellMenuSchemeLine *> m_lineList;

	friend class ShellMenuSchemeManager;
};

// Retail 0x0110B638 (64 bytes): the ImagePart field-parse table. ImageName is
// parsed through ILT 0x0000FC3B (-> INI::parseMappedImage 0x000BAAA0). The dir32
// record's older spelling of the datum is ?g_shellMenuSchemeImageFieldParse@@3QBEB.
extern const FieldParse g_shellMenuSchemeImageFieldParse[] =
{
	{ "Position", INI::parseICoord2D, 0, 0x04 },
	{ "Size", INI::parseICoord2D, 0, 0x0C },
	{ "ImageName", INI::parseMappedImage, 0, 0x14 },
	{ 0, 0, 0, 0 }
};
// Retail 0x0110B6A0 (80 bytes): the LinePart field-parse table (older
// record spelling ?g_shellMenuSchemeLineFieldParse@@3QBEB); its four
// entries are StartPosition/EndPosition/Color/Width at +0x00/+0x10/+0x20/+0x30
// then a terminator.
extern const FieldParse g_shellMenuSchemeLineFieldParse[] =
{
	{ "StartPosition", INI::parseICoord2D, 0, 0x00 },
	{ "EndPosition", INI::parseICoord2D, 0, 0x08 },
	{ "Color", INI::parseColorInt, 0, 0x14 },
	{ "Width", INI::parseInt, 0, 0x10 },
	{ 0, 0, 0, 0 }
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/ShellMenuScheme.h
class ShellMenuSchemeManager
{
public:
	static void __cdecl parseImagePart(INI *, void *, void *, const void *);
	static void __cdecl parseLinePart(INI *, void *, void *, const void *);
};

// ?parseImagePart@ShellMenuSchemeManager@@SAXPAVINI@@PAX1PBX@Z
void __cdecl ShellMenuSchemeManager::parseImagePart(INI *ini, void *instance,
	void *, const void *)
{
	ShellMenuSchemeImage *schemeImage = new ShellMenuSchemeImage;
	ini->initFromINI(schemeImage, g_shellMenuSchemeImageFieldParse);

	if (schemeImage != 0)
	{
		ShellMenuScheme *scheme = static_cast<ShellMenuScheme *>(instance);
		scheme->m_imageList.push_back(schemeImage);
	}
}

// ?parseLinePart@ShellMenuSchemeManager@@SAXPAVINI@@PAX1PBX@Z
void __cdecl ShellMenuSchemeManager::parseLinePart(INI *ini, void *instance,
	void *, const void *)
{
	ShellMenuSchemeLine *schemeLine = new ShellMenuSchemeLine;
	ini->initFromINI(schemeLine, g_shellMenuSchemeLineFieldParse);

	if (schemeLine != 0)
	{
		ShellMenuScheme *scheme = static_cast<ShellMenuScheme *>(instance);
		scheme->m_lineList.push_back(schemeLine);
	}
}

// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHs-c- /Igame/Libraries/Source/WWVegas/WWLib
// readable body of ?populateGameFonts@HeaderTemplateManager@@AAEXXZ: game/GameEngine/Source/GameClient/GUI/HeaderTemplate.cpp
// Lift the HeaderTemplateManager::populateGameFonts __emit thunk to clean C++.
//
// Verbatim Zero Hour HeaderTemplate.cpp: walk the header-template list and give
// each entry the font its name, adjusted point size and bold flag select. The
// DEBUG_ASSERTCRASH between the two compiles away in release.
//
// Retail pins what ZH leaves symbolic: the list header is at this+0x00 with
// nodes linking through +0x00 and holding their element at +0x08, and a
// HeaderTemplate keeps m_font at +0x00, m_fontName at +0x08, m_point at +0x0C
// and m_bold at +0x10. adjustFontSize returns an Int here, which is why the
// point size goes through fild/fstp before being passed as a Real.

#include "../../../Include/Common/ScalarTypes/Int.h"
#include "../../../Include/Common/ScalarTypes/Real.h"
typedef unsigned char Bool;

class GameFont;

// Embedded by value in HeaderTemplate: retail passes its address with
// lea eax,[esi+8], not the stored word, so this cannot be a pointer field.
#include "ascii_string.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/HeaderTemplate.h
class HeaderTemplate
{
public:
	GameFont *m_font;										///< retail this+0x00
	unsigned char m_unreconstructed_04[4];
	AsciiString m_fontName;								///< retail this+0x08
	Int m_point;											///< retail this+0x0C
	Bool m_bold;											///< retail this+0x10
};

struct HeaderTemplateNode
{
	HeaderTemplateNode *m_next;								///< retail this+0x00
	unsigned char m_unreconstructed_04[4];
	HeaderTemplate *m_template;								///< retail this+0x08
};

// View of the one member read off the language singleton here.  The global
// itself is retail's TheGlobalLanguageData, a GlobalLanguage*; that class is
// declared by Common/System/game_engine_subsystems.h and by the upstream
// GameClient/GlobalLanguage.h, so only the member this TU calls is spelled out
// and it is reached through a cast.  adjustFontSize is called through the ILT
// thunk at 0x00004E67, so no name for it is emitted here.
class GlobalLanguageData
{
public:
	Int adjustFontSize(Int point);							///< ILT thunk at 0x00004E67
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/GameFont.h
class FontLibrary
{
public:
};

class GlobalLanguage;
extern GlobalLanguage *TheGlobalLanguageData;				///< retail [0x012F1484]
extern FontLibrary *TheFontLibrary;							///< retail [0x012F1B38]
extern "C" void __cdecl __identifier("?getFont@FontLibraryBFMERetail@@QAEPAVGameFont@@PAVAsciiString@@ME@Z")() throw(...);

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/HeaderTemplate.h
class HeaderTemplateManager
{
	void populateGameFonts(void);

	HeaderTemplateNode *m_headerTemplateList;				///< retail this+0x00
};

// ?populateGameFonts@HeaderTemplateManager@@AAEXXZ
void HeaderTemplateManager::populateGameFonts(void)
{
	union { void (*raw)(); GameFont *(FontLibrary::*member)(AsciiString *, Real, Bool); }
		fontCall = { __identifier("?getFont@FontLibraryBFMERetail@@QAEPAVGameFont@@PAVAsciiString@@ME@Z") };
	HeaderTemplateNode *it = m_headerTemplateList->m_next;
	while (it != m_headerTemplateList)
	{
		HeaderTemplate *hTemplate = it->m_template;
		Real pointSize = (Real)reinterpret_cast<GlobalLanguageData *>( TheGlobalLanguageData )->adjustFontSize(hTemplate->m_point);
		GameFont *font = (TheFontLibrary->*fontCall.member)(
			&hTemplate->m_fontName, pointSize, hTemplate->m_bold);

		hTemplate->m_font = font;

		it = it->m_next;
	}
}

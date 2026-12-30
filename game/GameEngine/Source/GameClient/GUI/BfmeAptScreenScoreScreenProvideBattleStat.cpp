// cl: /DNDEBUG /MD /EHsc
// RVA 0x00570300. Formats one cell of the 7x3 battle statistics table at +0x294
// of the score screen; the middle column prints as a multiplier ("x %d"). The
// score screen constructor 0x00578160 registers it as a provider through ILT
// 0x000289B6.

extern "C" int __declspec(dllimport) __cdecl sprintf(
	char *buffer, const char *format, ... );

class BfmeAptScreenScoreScreen
{
public:
	void provideBattleStat( int index, char *text, bool setting );

	unsigned char m_unmodelled00[0x294];
	int m_battleStats[7][3];				// +0x294
};

void BfmeAptScreenScoreScreen::provideBattleStat(
	int index, char *text, bool setting )
{
	if (setting)
		return;

	*(short *)text = '0';
	int column = index % 3;
	int row = index / 3;
	if (row < 0 || row >= 7 || column < 0 || column >= 3)
		return;

	if (column == 1)
		sprintf(text, "x %d", m_battleStats[row][1]);
	else
		sprintf(text, "%d", m_battleStats[row][column]);
}

// Other files register or call this body under the names below. A member wrapper would
// call the body and return, so the jump is written on the symbol itself.
extern "C" void __cdecl __identifier( "?provideBattleStat@BfmeAptScreenScoreScreen@@QAEXHPAD_N@Z" )();
// ?rva00570300@BfmeAptScreenScoreScreen@@QAEXHPAD_N@Z absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "?rva00570300@BfmeAptScreenScoreScreen@@QAEXHPAD_N@Z" )()
{
	__identifier( "?provideBattleStat@BfmeAptScreenScoreScreen@@QAEXHPAD_N@Z" )();
}

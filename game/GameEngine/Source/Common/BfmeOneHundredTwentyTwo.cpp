// cl: /DNDEBUG /MD /D_STLP_USE_STATIC_LIB
// stlport
// STLport facet index initialization.

#include <ostream>
#include <istream>

extern template _STL::locale::id
_STL::num_put<char, _STL::ostreambuf_iterator<char, _STL::char_traits<char> > >::id;
extern template _STL::locale::id
_STL::num_get<char, _STL::istreambuf_iterator<char, _STL::char_traits<char> > >::id;

int g_bfmeSlot00VA = 0;		// retail 0x0130BD18
int g_bfmeSlot01VA = 0;		// retail 0x0130BD14
int g_bfmeSlot02VA = 0;		// retail 0x0130BD10
int g_bfmeSlot03VA = 0;		// retail 0x0130BD0C
int g_bfmeSlot05VA = 0;		// retail 0x0130BD08
int g_bfmeSlot07VA = 0;		// retail 0x0130BD04
int g_bfmeSlot08VA = 0;		// retail 0x0130BD00
int g_bfmeSlot09VA = 0;		// retail 0x0130BCFC
int g_bfmeSlot10VA = 0;		// retail 0x0130BCF8
int g_bfmeSlot11VA = 0;		// retail 0x0130BCF4
int g_bfmeSlot12VA = 0;		// retail 0x0130BCF0
int g_bfmeSlot13VA = 0;		// retail 0x0130BCEC
int g_bfmeSlot14VA = 0;		// retail 0x0130BCE8
int g_bfmeSlot15VA = 0;		// retail 0x0130BCE4
int g_bfmeSlot16VA = 0;		// retail 0x0130BCE0
int g_bfmeSlot17VA = 0;		// retail 0x0130BCDC
int g_bfmeSlot18VA = 0;		// retail 0x0130BCD8
int g_bfmeSlot19VA = 0;		// retail 0x0130BCD4
int g_bfmeSlot20VA = 0;		// retail 0x0130BCD0
int g_bfmeSlot21VA = 0;		// retail 0x0130BCCC
int g_bfmeSlot22VA = 0;		// retail 0x0130BCC8
int g_bfmeSlot23VA = 0;		// retail 0x0130BCC4

void bfmeAssignSlotsVA(void)
{
	g_bfmeSlot00VA = 8;
	g_bfmeSlot01VA = 9;
	g_bfmeSlot02VA = 10;
	g_bfmeSlot03VA = 11;
	_STL::num_get<char>::id._M_index = 12;
	g_bfmeSlot05VA = 13;
	_STL::num_put<char>::id._M_index = 14;
	g_bfmeSlot07VA = 15;
	g_bfmeSlot08VA = 16;
	g_bfmeSlot09VA = 17;
	g_bfmeSlot10VA = 18;
	g_bfmeSlot11VA = 19;
	g_bfmeSlot12VA = 27;
	g_bfmeSlot13VA = 28;
	g_bfmeSlot14VA = 29;
	g_bfmeSlot15VA = 30;
	g_bfmeSlot16VA = 31;
	g_bfmeSlot17VA = 32;
	g_bfmeSlot18VA = 33;
	g_bfmeSlot19VA = 34;
	g_bfmeSlot20VA = 35;
	g_bfmeSlot21VA = 36;
	g_bfmeSlot22VA = 37;
	g_bfmeSlot23VA = 38;
}

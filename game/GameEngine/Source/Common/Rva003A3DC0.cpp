// Retail 0x003A3DC0, 48 bytes.
// The body looks up a target through TheLivingWorldManager and dispatches its retail thunk.
// receiver name stays RVA-derived because no caller proves a semantic owner.

class LivingWorldManager;
extern LivingWorldManager *TheLivingWorldManager;

class AsciiString;
struct Rva006122A0Item;

class Rva006122A0Mgr
{
public:
	Rva006122A0Item *find(const AsciiString &name);
};

class Rva003A3DC0Target
{
public:
	void apply(void *first, void *second, void *third, unsigned char flag);
};

extern "C" void __identifier("?rva0060B900@Rva0060B900@@QAEXPAXPBURva0060B900Pair@@PAV?$vector@UGen_t_0060b500_m4pod@@V?$allocator@UGen_t_0060b500_m4pod@@@_STL@@@_STL@@E@Z")();

class Rva003A3DC0Owner
{
public:
	void rva003A3DC0(void *key);

	unsigned char m_head[4];
	unsigned char m_first[8];
	unsigned char m_second[0x11];
	unsigned char m_flag;
	unsigned char m_middle[0x2a];
	unsigned char m_third[4];
};

void Rva003A3DC0Owner::rva003A3DC0(void *key)
{
	Rva006122A0Mgr *game = reinterpret_cast<Rva006122A0Mgr *>(TheLivingWorldManager);
	Rva003A3DC0Target *target = reinterpret_cast<Rva003A3DC0Target *>(
		game->find(*reinterpret_cast<AsciiString *>(key)));

	typedef void (Rva003A3DC0Target::*Apply)(void *, void *, void *, unsigned char);
	union
	{
		void (*function)();
		Apply member;
	} route;
	route.function = __identifier("?rva0060B900@Rva0060B900@@QAEXPAXPBURva0060B900Pair@@PAV?$vector@UGen_t_0060b500_m4pod@@V?$allocator@UGen_t_0060b500_m4pod@@@_STL@@@_STL@@E@Z");
	(target->*route.member)(m_first, m_second, m_third, m_flag);
}

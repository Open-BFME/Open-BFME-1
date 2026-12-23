// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /DBFME_STLP_NODE_ALLOC /Iinputs/reference/shims/stlp_nodealloc
// stlport
// Retail RVA 0x005847F0 (205 bytes). While the living world logic is active
// and not in the state its byte +0x2D marks, collects a list of ids from the
// game logic and places a banner for each of them (0x00584330).  Without that
// it only clears the field at +0x40.  The guarded call at 0x0050D3B0 runs it on
// TheBannerUI, so the class is BannerUI; no evidence names the method.
#include <vector>

class GameLogic;
extern GameLogic *TheGameLogic;

// 0x003838B0 moves `this` to a sub-object of the game logic and jumps on, so
// the argument passes through it.
class Rva003838B0
{
public:
	void invoke();
};

class LivingWorldLogic
{
public:
	bool isFlag2C() const { return m_flag2C; }
	bool isFlag2D() const { return m_flag2C && m_flag2D; }

private:
	char pad[0x2c];
	bool m_flag2C;
	bool m_flag2D;
};
extern LivingWorldLogic *TheLivingWorldLogic;

class BannerUI
{
public:
	void rva005847F0();
	int rva00584330(int id);

private:
	char pad[0x40];
	int at40;
};

static inline void collectObjectIds(_STL::vector<int> *ids)
{
	union
	{
		void (Rva003838B0::*thunk)();
		void (Rva003838B0::*typed)(_STL::vector<int> *);
	} collect;
	collect.thunk = &Rva003838B0::invoke;
	(reinterpret_cast<Rva003838B0 *>(TheGameLogic)->*collect.typed)(ids);
}

void BannerUI::rva005847F0()
{
	if (TheGameLogic)
	{
		if (TheLivingWorldLogic && TheLivingWorldLogic->isFlag2C()
			&& !TheLivingWorldLogic->isFlag2D())
		{
			_STL::vector<int> ids;
			collectObjectIds(&ids);
			for (_STL::vector<int>::iterator it = ids.begin(); it != ids.end(); ++it)
				rva00584330(*it);
		}
		at40 = -1;
	}
}

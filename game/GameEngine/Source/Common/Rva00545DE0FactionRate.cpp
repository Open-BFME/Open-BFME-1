// cl: /DNDEBUG /MD /EHsc

// Retail 0x00545DE0, 345 bytes, called by the online home screen member at
// 0x00547730.  It turns a player's wins and losses with one faction into a share of
// all players' win rates: the player's win percentage divided by the sum of the
// four global ones.  The four global blocks are filled by 0x00545D00.  No name
// was recovered, so it keeps the address.

extern unsigned int g_Va012F4A10[8];
extern unsigned int g_Va012F4A30[8];
extern unsigned int g_Va012F4A50[8];
extern unsigned int g_Va012F4A70[8];
extern float g_bfmeScaleBC;

struct Rva00545DE0Record
{
	int wins[4];
	int losses[4];
};

template <class T> inline const T &maxOf(const T &a, const T &b)
{
	return b > a ? b : a;
}

// Win percentage; a player without games counts as one game.
static __forceinline float winRate(const Rva00545DE0Record &record, int faction)
{
	int wins = record.wins[faction];
	int games = record.losses[faction] + wins;
	const int &divisor = maxOf(games, 1);
	float total = (float)divisor;
	return (float)(wins * 100) / total;
}

float Rva00545DE0(int *counts, int category)
{
	float first = winRate(*(const Rva00545DE0Record *)g_Va012F4A10, category);
	float second = winRate(*(const Rva00545DE0Record *)g_Va012F4A30, category);
	float third = winRate(*(const Rva00545DE0Record *)g_Va012F4A50, category);
	float fourth = winRate(*(const Rva00545DE0Record *)g_Va012F4A70, category);
	float share = winRate(*(const Rva00545DE0Record *)counts, category);
	float sum = first + second + third + fourth;
	float one = 1.0f;
	const float &divisor = one > sum ? one : sum;
	share /= divisor;
	share *= g_bfmeScaleBC;
	return share;
}

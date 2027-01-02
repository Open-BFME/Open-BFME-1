// The table at 0x0112BC0C.
extern "C" void *__identifier( "??_7Rva007FAD50Deleting@@6B@" )[];

// Retail jumps to the one-argument class operator delete and passes the size as well.
struct Gen007F0170
{
	static void operator delete(void *what);
};
typedef void (__cdecl *Gen007F0170SizedFree)(void *what, unsigned int bytes);

class BfmeThingVF
{
public:
	void *bfmeKillVF(int flags);
	void *m_bfmeVft;
};

void *BfmeThingVF::bfmeKillVF(int flags)
{
	m_bfmeVft = __identifier( "??_7Rva007FAD50Deleting@@6B@" );
	if ((flags & 1) != 0)
		((Gen007F0170SizedFree)&Gen007F0170::operator delete)(this, 0xd8);
	return this;
}

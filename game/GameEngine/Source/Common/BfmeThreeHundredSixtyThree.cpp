// The table at 0x0112BC0C.
extern "C" void *__identifier( "??_7Rva007FAD50Deleting@@6B@" )[];

void bfmeFreeSizedVF(void *what, unsigned int bytes);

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
		bfmeFreeSizedVF(this, 0xd8);
	return this;
}

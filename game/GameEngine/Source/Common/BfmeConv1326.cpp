// Open-BFME5 conversions.

extern void *g_bfmeVftTXA[];

void __stdcall bfmeReleaseATXA(void *p);
void __stdcall bfmeReleaseBTXA(void *p);
void bfmeFreeArrayTXA(void *p);

class BfmeThingTXA
{
public:
	void *bfmeDelTXA(unsigned char flags);
	void bfmeDtorTXA();
	void *m_bfmeVft;
	char m_bfmePad[8];
	void *m_bfmeBuf;
	char m_bfmePad2[8];
	void *m_bfmeB;
	void *m_bfmeA;
};

void *BfmeThingTXA::bfmeDelTXA(unsigned char flags)
{
	m_bfmeVft = g_bfmeVftTXA;
	bfmeDtorTXA();
	if (m_bfmeA)
		bfmeReleaseATXA(m_bfmeA);
	if (m_bfmeB)
		bfmeReleaseBTXA(m_bfmeB);
	if (m_bfmeBuf)
		bfmeFreeArrayTXA(m_bfmeBuf);
	if (flags & 1)
		::operator delete(this);
	return this;
}

extern "C" void *__identifier("??_7Rva009C85B0@@6B@")[];
#define g_bfmeVftTXB __identifier("??_7Rva009C85B0@@6B@")

class BfmeResTXB
{
public:
	virtual void bfmeReleaseTXB(int f) = 0;
};

class LocalFileSystem;
class ArchiveFileSystem;
extern LocalFileSystem *TheLocalFileSystem;
extern ArchiveFileSystem *TheArchiveFileSystem;


class BfmeThingTXB
{
public:
	void *bfmeDelTXB(unsigned char flags);
	void *m_bfmeVft;
};

void *BfmeThingTXB::bfmeDelTXB(unsigned char flags)
{
	m_bfmeVft = g_bfmeVftTXB;
	if (TheLocalFileSystem)
		reinterpret_cast<BfmeResTXB *>(TheLocalFileSystem)->bfmeReleaseTXB(1);
	TheLocalFileSystem = 0;
	if (TheArchiveFileSystem)
		reinterpret_cast<BfmeResTXB *>(TheArchiveFileSystem)->bfmeReleaseTXB(1);
	TheArchiveFileSystem = 0;
	if (flags & 1)
		::operator delete(this);
	return this;
}

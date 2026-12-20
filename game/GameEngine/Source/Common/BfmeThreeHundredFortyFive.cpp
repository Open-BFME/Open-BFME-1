extern "C" unsigned char bfmeVftTF[];

class ThreadClass
{
public:
	ThreadClass(const char *name);
};

class BfmeThingTF
{
public:
	BfmeThingTF *bfmeInitTF(void *what);
	void *m_bfmeVft;
	unsigned char m_bfmeGap[0x4c];
	void *m_bfmeWhat;
};

BfmeThingTF *BfmeThingTF::bfmeInitTF(void *what)
{
	reinterpret_cast<ThreadClass *>(this)->ThreadClass::ThreadClass(0);
	m_bfmeWhat = what;
	m_bfmeVft = bfmeVftTF;
	return this;
}

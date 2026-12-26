#define LocomotorVftTable __identifier("??_7Locomotor@@6B@")
extern "C" unsigned char LocomotorVftTable[];

class BfmeThingTH
{
public:
	void bfmeBaseTH(void *what);
	BfmeThingTH *bfmeInitTH(void *what);
	void *volatile m_bfmeVft;
	void *volatile m_bfmeNext;
};

BfmeThingTH *BfmeThingTH::bfmeInitTH(void *what)
{
	m_bfmeVft = LocomotorVftTable;
	m_bfmeNext = 0;
	bfmeBaseTH(what);
	return this;
}

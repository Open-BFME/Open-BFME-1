extern "C" unsigned char __identifier("??_7Rva007B12F0Base@@6B@")[];
#define bfmeVftTA __identifier("??_7Rva007B12F0Base@@6B@")

class BfmeThingTA
{
public:
	void bfmeBaseTA();
	BfmeThingTA *bfmeInitTA();
	void *m_bfmeVft;
};

BfmeThingTA *BfmeThingTA::bfmeInitTA()
{
	m_bfmeVft = bfmeVftTA;
	bfmeBaseTA();
	return this;
}

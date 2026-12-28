extern "C" unsigned char __identifier("??_7Rva007B12F0Base@@6B@")[];
#define bfmeVftTA __identifier("??_7Rva007B12F0Base@@6B@")

// Matched in game/GameEngine/Source/Common/Rva007AF200Base1050.cpp (0x007AF200).
class BfmeB1050
{
public:
	void bfmeBase1050();
};

class BfmeThingTA
{
public:
	BfmeThingTA *bfmeInitTA();
	void *m_bfmeVft;
};

BfmeThingTA *BfmeThingTA::bfmeInitTA()
{
	m_bfmeVft = bfmeVftTA;
	((BfmeB1050 *)this)->bfmeBase1050();
	return this;
}

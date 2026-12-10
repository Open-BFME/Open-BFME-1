struct BfmeHolderRM
{
	unsigned char m_bfmeHead[0x64];
	int m_bfmeWhat;
};

#include "../../Include/Common/ScalarTypes.h"

// Retail 0x001C8B20, matched in
// game/GameEngine/Source/GameLogic/Object/Object_updateSupplyStatus.cpp and
// reached through ILT 0x00006613; this unit only calls it.
class Object
{
public:
	void updateSupplyStatus(Int maxSupply, Int currentSupply);
};

struct BfmeOuterRM
{
	BfmeHolderRM *m_bfmeHolder;
	Object *m_bfmeSink;
};

class BfmeThingRM
{
public:
	bool bfmeDrainRM();
	unsigned char m_bfmeHead[0xb8];
	int m_bfmeCount;
};

bool BfmeThingRM::bfmeDrainRM()
{
	int many = m_bfmeCount;
	if (many == 0)
		return false;
	m_bfmeCount = --many;
	((BfmeOuterRM *)((char *)this - 0x340))->m_bfmeSink->updateSupplyStatus(
		((BfmeOuterRM *)((char *)this - 0x340))->m_bfmeHolder->m_bfmeWhat, many);
	return true;
}

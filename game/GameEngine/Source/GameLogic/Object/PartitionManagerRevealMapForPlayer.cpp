// cl: /DNDEBUG /MD /EHsc
// readable body of ?revealMapForPlayer@PartitionManager@@QAEXH@Z: game/GameEngine/Source/GameLogic/Object/PartitionManager.cpp
// BFME's public PartitionManager is a thin delegate over its implementation
// pointer.  This TU models only the ABI slice exercised by the retail body.

#include "../../../Include/Common/ScalarTypes.h"



// The per-cell sweep target at 0x008FC3B0 is owned by the ShroudManager
// pimpl element class (see game/GameEngine/Source/Common/RTS/
// ShroudManagerImpl008FBA40.cpp, ledger row 0x008FC3B0).  No header declares
// it, so this TU only needs the forward declaration and the one method; the
// pointers below are the same objects the retail body passes in thiscall.
class ShroudManagerImpl;

class ShroudManagerImpl008FBA40Element
{
public:
	void updatePlayerCells008FC3B0(ShroudManagerImpl *manager, Int playerIndex);
	// 0x008FC300, matched under this class too (ShroudManagerImpl008FBA40.cpp).
	void updatePlayerCells008FC300(ShroudManagerImpl *manager, Int playerIndex);
};

class PartitionManagerImpl008F8D60Element
{
private:
	char m_data[0x68];
};

class PartitionManagerImpl008F8D60
{
public:
	void revealMapForPlayer(Int playerIndex);

private:
	char m_head[0x24];
	Int m_width;
	Int m_height;
	PartitionManagerImpl008F8D60Element *m_elements;
};

// The permanent reveal's sweep at 0x008F8DB0 is matched under this name
// (Common/BfmeConv1519.cpp); its receiver is the same implementation object.
class BfmeMgrVNR
{
public:
	void bfmeUpdateVNR(Int playerIndex);
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/PartitionManager.h
class PartitionManager
{
public:
	void revealMapForPlayer(Int playerIndex);
	void revealMapForPlayerPermanently(Int playerIndex);

private:
	char m_bfmeHead[0x0c];
	PartitionManagerImpl008F8D60 *m_impl;
};

void PartitionManager::revealMapForPlayer(Int playerIndex)
{
	m_impl->revealMapForPlayer(playerIndex);
}

void PartitionManager::revealMapForPlayerPermanently(Int playerIndex)
{
	reinterpret_cast<BfmeMgrVNR *>(m_impl)->bfmeUpdateVNR(playerIndex);
}

void PartitionManagerImpl008F8D60::revealMapForPlayer(Int playerIndex)
{
	if (playerIndex < 0 || playerIndex >= 16) {
		return;
	}

	PartitionManagerImpl008F8D60Element *element = m_elements;
	PartitionManagerImpl008F8D60Element *end = element + m_width * m_height;
	while (element != end) {
		reinterpret_cast<ShroudManagerImpl008FBA40Element *>(element)->updatePlayerCells008FC300(
			reinterpret_cast<ShroudManagerImpl *>(this), playerIndex);
		reinterpret_cast<ShroudManagerImpl008FBA40Element *>(element)->updatePlayerCells008FC3B0(
			reinterpret_cast<ShroudManagerImpl *>(this), playerIndex);
		++element;
	}
}

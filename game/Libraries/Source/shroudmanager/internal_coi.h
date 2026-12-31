#pragma once

// A "cell and object intersection": links one object's shroud data to one cell. The object
// owns an array of them; each cell keeps a list of the ones that point to it.
// EA's names: worldbuilder.exe asserts m_cell and m_owningObj, and names AddToCell,
// RemoveFromCell and GetObject. The other names are this file's own.

#include "shroudmanager_data.h"

class ShroudManagerCell;

class ShroudManagerCOI
{
public:
	void AddToCell( ShroudManagerCell *cell );
	void RemoveFromCell();

	ShroudManager::Data *GetObject() const { return m_owningObj; }
	ShroudManagerCOI *GetNext() const { return m_next; }

private:
	friend class ShroudManager::Data;

	ShroudManagerCell *m_cell;		// +0x00
	ShroudManager::Data *m_owningObj;	// +0x04
	ShroudManagerCOI **m_prevLink;		// +0x08
	ShroudManagerCOI *m_next;		// +0x0c
};

// What ShroudManager::Data allocates. Retail hands this constructor and destructor to the
// array helpers, and dir32_addresses.csv records the two addresses under this class name.
class Element : public ShroudManagerCOI
{
public:
	Element() {}
	~Element() {}
};

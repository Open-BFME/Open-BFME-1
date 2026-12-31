#pragma once

#include "shroudmanager.h"

// The shroud manager's data for one object. EA's names: worldbuilder.exe names the class,
// its functions in capitals, m_owningObj, m_ghostObj, m_prevDirty, m_COI and
// m_numTotalCOI. The other members' names describe their use.

class ShroudClient;
class ShroudGhostClient;
class ShroudManagerCell;
class ShroudManagerCOI;
class Element;
class ShroudManagerImpl;
class ShroudObjectClient;
class Xfer;
struct Coord3D;
struct Region3D;
enum CellShroudStatus;

enum ObjectShroudStatus
{
	OBJECTSHROUD_INVALID,
	OBJECTSHROUD_CLEAR,
	OBJECTSHROUD_PARTIAL_CLEAR,
	OBJECTSHROUD_FOGGED,
	OBJECTSHROUD_SHROUDED
};

class ShroudManager::Data
{
public:
	Data( ShroudObjectClient *owningObj, ShroudManagerImpl *manager, Data **prevEntry );
	~Data();

	bool KeepAsGhost();
	char EverSeenByPlayer( int playerIndex );
	void makeDirty();
	void maybePrepend();
	void Rva008F8BC0Release();
	void friend_updateCellsTouched();
	void Rva008F7B50SnapShot( int playerIndex );
	ObjectShroudStatus GetShroudedStatus( int playerIndex );
	void InvalidateShroudedStatusForPlayer( int player );

	Data *GetNext() const { return m_next; }

private:
	friend class ShroudManagerImpl;

	void Rva008F7990UndoReveals();
	void RemoveFromDirtyList();
	void AllocCOI( int count );
	void Rva008F7EC0RemoveFromAllCells();
	bool AddToSingleCell( ShroudManagerCOI *coi, ShroudManagerCell *cell );
	bool DoRectFill( float centerX, float centerY, float halfsizeX, float halfsizeY, float angle );
	bool DoCircleFill( float centerX, float centerY, float radius );
	bool DoSmallFill( float centerX, float centerY, float radius );
	void UpdateCellsTouched();

	ShroudManagerImpl *m_manager;			// +0x00
	ShroudObjectClient *m_owningObj;		// +0x04
	ShroudGhostClient *m_ghostObj;			// +0x08
	Data **m_prev;					// +0x0c
	Data *m_next;					// +0x10
	Data **m_prevDirty;				// +0x14
	Data *m_nextDirty;				// +0x18
	Element *m_COI;			// +0x1c
	int m_numTotalCOI;				// +0x20
	int m_shroudedness[MAX_PLAYER];			// +0x24
	int m_shroudednessPrevious[MAX_PLAYER];		// +0x64
	char m_everSeen[MAX_PLAYER];			// +0xa4
	int m_lastCellX;				// +0xb4
	int m_lastCellY;				// +0xb8
	int m_lookerRadius;				// +0xbc
	unsigned int m_lookerMask;			// +0xc0
	int m_valueRadius[MAX_VALUES];			// +0xc4
	unsigned int m_valueMask[MAX_VALUES];		// +0xcc
	unsigned int m_value[MAX_VALUES];		// +0xd4
	bool m_forceUpdate;				// +0xdc
};

inline void ShroudManager::Data::InvalidateShroudedStatusForPlayer( int player )
{
	m_shroudedness[player] = OBJECTSHROUD_INVALID;
}

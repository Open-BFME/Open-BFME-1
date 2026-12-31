#pragma once

#include "../../../GameEngine/Include/Common/ScalarTypes.h"
#include "../../../GameEngine/Source/Common/System/subsystem_interface.h"
#include "../../../GameEngine/Source/Common/System/snapshot.h"

class Xfer;
class ShroudManagerImpl;
class ShroudObjectClient;
class ShroudGhostClient;
struct Coord3D;
struct Region3D;
enum CellShroudStatus;
enum ObjectShroudStatus;

// TheShroudManager: hides what a player cannot see, and keeps two values per cell and player.
// Each function passes its call on to ShroudManagerImpl. worldbuilder.exe names the class and
// the functions called, not these; those whose names are not proven carry their address.
class ShroudManager : public SubsystemInterface, public Snapshot
{
public:
	enum { MAX_PLAYER = 16, MAX_VALUES = 2 };
	typedef void (__cdecl *NotifyCallback)( int x, int y, int status );

	class Data;

	ShroudManager();
	virtual ~ShroudManager();
	virtual void init();
	virtual void reset();
	virtual void update();
	virtual void LoadPostProcess();
	virtual const char *GetSnapshotName();
	virtual void DoXfer( Xfer &xfer );

	void Rva008F7370SetUndoDelay( unsigned int delay );
	void Rva008F7380SetNotify( int playerIndex, NotifyCallback callback );
	void Rva008F7390SetExtents( const Region3D &extents, float cellSize );
	void Rva008F73A0RegisterObject( ShroudObjectClient *obj );
	void Rva008F73B0RegisterGhostForObject( ShroudObjectClient *obj, ShroudGhostClient *ghost );
	void Rva008F73C0UnRegisterObject( ShroudObjectClient *obj );
	void revealMapForPlayer( int playerIndex );
	void revealMapForPlayerPermanently( int playerIndex );
	void Rva008F73F0SetEnabled( bool enabled );
	void Rva008F7400UndoRevealMapForPlayerPermanently( int playerIndex );
	void Rva008F7410ShroudMapForPlayer( int playerIndex );
	void Rva008F7420Notify();
	CellShroudStatus getShroudStatusForPlayer( int playerIndex, const Coord3D *position ) const;
	ObjectShroudStatus getPropShroudStatusForPlayer( int playerIndex, const Coord3D *position ) const;
	void Rva008F7450GetMostValuableLocation( unsigned int mask, int valueIndex, Coord3D *location ) const;
	bool Rva008F7460GetNearestGroupWithValue( const Coord3D *source, unsigned int mask, int valueIndex, int valueRequired, Coord3D *location ) const;
	int Rva008F7470GetValue( const Coord3D *position, int valueIndex, unsigned int mask ) const;
	void doShroudReveal( const Coord3D *position, float radius, unsigned int mask );
	void undoShroudReveal( const Coord3D *position, float radius, unsigned int mask );
	void Rva008F77E0ChangeValue( const Coord3D *position, float radius, int valueIndex, int delta, unsigned int mask );

private:
	ShroudManagerImpl *m_impl;	// +0x0c
};

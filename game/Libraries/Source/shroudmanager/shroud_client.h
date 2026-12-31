#pragma once

// What the shroud manager needs from the things it hides: an object, or the ghost that
// stands in for it. Slot orders are retail's. EA's worldbuilder.exe names ShroudGetData,
// ShroudHideIfFogged and ShroudGetValueRangeAndMask; the other names describe the calls.

#include "shroudmanager_data.h"

class AsciiString;
class GeometryInfo;
struct Coord3D;

class ShroudClient
{
public:
	virtual const GeometryInfo *ShroudGetGeometryInfo() const = 0;
	virtual const Coord3D *ShroudGetPosition() const = 0;
	virtual float ShroudGetOrientation() const = 0;
	virtual void ShroudSetData( ShroudManager::Data *data ) = 0;
	virtual ShroudManager::Data *ShroudGetData() const = 0;
};

class ShroudGhostClient : public virtual ShroudClient
{
public:
	virtual void detach() = 0;
	virtual void reset() = 0;
	virtual void snapShot( int playerIndex ) = 0;
	virtual void freeSnapShot( int playerIndex ) = 0;
};

class ShroudObjectClient : public virtual ShroudClient
{
public:
	virtual AsciiString ShroudGetName() const = 0;
	virtual void ShroudCellChanged() = 0;
	virtual ShroudGhostClient *ShroudCreateGhost() = 0;
	virtual float ShroudGetLookerRangeAndMask( unsigned int *mask ) = 0;
	virtual float ShroudGetValueRangeAndMask( int valueIndex, unsigned int *value, unsigned int *mask ) = 0;
	virtual bool ShroudHideIfFogged( int playerIndex ) = 0;
};

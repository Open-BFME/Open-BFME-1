// cl: /DNDEBUG /MD
// ?Rva003E4190@Pathfinder@@QAEXPAVObject@@@Z

#include <math.h>

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

#include "../../../Include/Common/ScalarTypes.h"



#include "../../../../Libraries/Include/Lib/Coord3D.h"

#include "../../../../Libraries/Include/Lib/ICoord2D.h"

#include "../../../Include/Common/Enums/PathfindLayerEnum.h"




extern "C" void __identifier("?bfmeScale@Gen_001BEC20@@QBEHXZ")() throw(...);
class BFMEObjectLayerQuery
{
public:
	__forceinline Int getLayer() const
	{
		union { void (*symbol)(); Int (BFMEObjectLayerQuery::*member)() const; } call;
		call.symbol = &__identifier("?bfmeScale@Gen_001BEC20@@QBEHXZ");
		return (this->*call.member)();
	}
	// Nothing defines this name; its pin is the five-byte ILT ?j_0003a391@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
};

class Object : public BFMEObjectLayerQuery
{
public:
	void setLayer(PathfindLayerEnum layer);

	char m_pad[0x38];
	Coord3D m_position;
};

class PathfindCell
{
public:
	char m_pad[0x0c];
	unsigned int m_flags;

	Int getLayer() const { return (m_flags >> 6) & 0x3f; }
	Int getType() const { return m_flags & 7; }
};

class PathfindLayer
{
public:
	Bool isUsed();
};

struct Rva003FD060TerrainLogic
{
	virtual void slot0();
	virtual void slot1();
	virtual void slot2();
	virtual void slot3();
	virtual void slot4();
	virtual void slot5();
	virtual void slot6();
	virtual Real bfmeHeightABE(Real x, Real y, Int layer, Int normal, Int clip);
};

class TerrainLogic;
extern TerrainLogic *TheTerrainLogic;

static __forceinline Rva003FD060TerrainLogic *localTerrainLogic()
{
	return (Rva003FD060TerrainLogic *)TheTerrainLogic;
}
extern const Real g_bfmeDirectionWeight1285;

static __forceinline Real bfmeFloatFromBits(Int bits)
{
	union
	{
		Int bits;
		Real value;
	} floating;
	floating.bits = bits;
	return floating.value;
}

class Pathfinder
{
public:
	PathfindCell *bfmeObjectCell(Object *object);
	// Nothing defines this name; its pin is the five-byte ILT ?j_00022e5d@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeObjectCell@Pathfinder@@QAEPAVPathfindCell@@PAVObject@@@Z=?j_00022e5d@@YAXXZ")
	Bool worldToCell(const Coord3D *worldPosition, ICoord2D *cellIndex);
	PathfindCell *getCell(PathfindLayerEnum layer, Int cellX, Int cellY);

	void Rva003E4190(Object *object);
};

void Pathfinder::Rva003E4190(Object *object)
{
	Int oldLayer = object->getLayer();
	PathfindCell *currentCell = bfmeObjectCell(object);
	Coord3D worldPosition;
	worldPosition.x = object->m_position.x;
	worldPosition.y = object->m_position.y;
	worldPosition.z = object->m_position.z;

	if (currentCell == 0)
		return;

	Int cellLayer = currentCell->getLayer();
	if (cellLayer == oldLayer)
		return;

	register Int yBits = *(volatile Int *)&worldPosition.y;
	_ReadWriteBarrier();
	if (fabs(localTerrainLogic()->bfmeHeightABE(worldPosition.x, bfmeFloatFromBits(yBits),
		cellLayer, 0, 1) - worldPosition.z) < g_bfmeDirectionWeight1285)
		object->setLayer((PathfindLayerEnum)currentCell->getLayer());

	Int layerNumber = 2;
	PathfindLayer *layer;
	layer = (PathfindLayer *)((char *)this + 0x8e4);
	do
	{
		if (layer->isUsed())
		{
			ICoord2D cellIndex;
			if (!worldToCell(&worldPosition, &cellIndex))
			{
				PathfindCell *candidate = getCell((PathfindLayerEnum)layerNumber,
					cellIndex.x, cellIndex.y);
				if (candidate != 0 && candidate->getLayer() == layerNumber &&
					candidate->getType() != 5)
				{
					if (fabs(localTerrainLogic()->bfmeHeightABE(worldPosition.x,
						bfmeFloatFromBits(yBits),
						layerNumber, 0, 1) - worldPosition.z) < g_bfmeDirectionWeight1285)
					{
						object->setLayer((PathfindLayerEnum)layerNumber);
						return;
					}
				}
			}
		}

		++layerNumber;
		layer = (PathfindLayer *)((char *)layer + 0x44);
	} while (layerNumber <= 15);
}

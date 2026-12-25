// BFME AIUpdateInterface::chooseGoodLocomotorFromCurrentSet, retail 0x00270D40.
// The BFME object and AIUpdate layouts differ from the reference headers.

#include "../../../../Include/Common/ScalarTypes.h"



#include "../../../../../Libraries/Include/Lib/Coord3D.h"

#include "../../../../Include/Common/Enums/PathfindLayerEnum.h"




class AIGroup;

class Locomotor
{
};

class LocomotorSet
{
public:
	Locomotor *findLocomotor(Int surfaces);

private:
	char m_unreconstructed[0x24];
};

class Pathfinder
{
public:
	Locomotor *chooseBestLocomotorForPosition(PathfindLayerEnum layer,
		LocomotorSet *locomotorSet, const Coord3D *position);
};

class AI
{
public:
	Pathfinder *pathfinder() const
	{
		return *reinterpret_cast<Pathfinder * const *>(
			reinterpret_cast<const char *>(this) + 0x0C);
	}
};

extern AI *TheAI;

class Object
{
public:
	Int getLayer() const;
	AIGroup *getGroup();

	const Coord3D *getPosition() const
	{
		return reinterpret_cast<const Coord3D *>(
			reinterpret_cast<const char *>(this) + 0x38);
	}
};

class AIUpdateInterface
{
	protected:
	void chooseGoodLocomotorFromCurrentSet();

	char m_unreconstructed_000[0x08];
	Object *m_object;
	char m_unreconstructed_00C[0x1A8 - 0x0C];
	LocomotorSet m_locomotorSet;
	Locomotor *m_curLocomotor;
};

// ?chooseGoodLocomotorFromCurrentSet@AIUpdateInterface@@IAEXXZ
void AIUpdateInterface::chooseGoodLocomotorFromCurrentSet()
{
	Pathfinder *pathfinder = TheAI->pathfinder();
	Locomotor *previous = m_curLocomotor;
	Locomotor *current = pathfinder->chooseBestLocomotorForPosition(
		static_cast<PathfindLayerEnum>(m_object->getLayer()), &m_locomotorSet,
		m_object->getPosition());

	if (current == 0)
	{
		if (previous != 0)
			current = previous;
		else
			current = m_locomotorSet.findLocomotor(1);
	}

	m_curLocomotor = current;

	if (previous != m_curLocomotor)
	{
		AIGroup *group = m_object->getGroup();
		if (group)
		{
			group = m_object->getGroup();
			reinterpret_cast<unsigned char *>(group)[0x10] = 1;
		}

		reinterpret_cast<unsigned int *>(reinterpret_cast<char *>(m_curLocomotor) + 0x40)[0] &= ~8u;
		reinterpret_cast<unsigned int *>(reinterpret_cast<char *>(m_curLocomotor) + 0x40)[0] &= ~0x10u;
		reinterpret_cast<unsigned int *>(reinterpret_cast<char *>(m_curLocomotor) + 0x40)[0] &= ~0x40u;
	}
}

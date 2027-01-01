// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include/Lib/BaseType.h
#include "../../../Libraries/Source/math/MathCoord3D.h"


// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Object.h
class Object
{
public:
	void setPosition(const Coord3D *position); // retail ILT 0x0003A1A7; called via j_0003a1a7 below
};

extern void j_0003a1a7();
typedef void (Object::*Rva21E970SetPositionCall)(const Coord3D *);

struct Rva21E970Data
{
	char gap[0x170];
	bool enabled;
};

struct Rva21E970Node
{
	Rva21E970Node *next;
	Rva21E970Node *previous;
	Object *object;
};

class Rva21E970PositionPropagation
{
public:
	void propagate(void);

private:
	unsigned long unknown;
	Rva21E970Data *m_data;
	Object *m_anchor;
	char m_gap[0x2C];
	Rva21E970Node *m_objects;
};

void Rva21E970PositionPropagation::propagate(void)
{
	if (!m_data->enabled)
		return;

	Rva21E970Node *node = m_objects->next;

	while (node != m_objects) {
		union { void (*raw)(); Rva21E970SetPositionCall member; } call;
		call.raw = j_0003a1a7;
		(node->object->*call.member)((const Coord3D *)((const char *)m_anchor + 0x38));
		node = node->next;
	}
}

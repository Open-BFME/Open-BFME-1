// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
//
// Rva00249C50HordeContain::finishReset, retail 0x0024C010 (519 bytes, RET at
// +0x206).  Second half of resetContainState (0x00249C50): moves every
// contained horde to the owner's position, gathers the members of all those
// hordes in one list and hands it to resetPair.  The class and the method
// keep the names of the matched caller; the real ones are not recovered.

#define _STLP_USE_STATIC_LIB 1
#define _STLP_NO_EXCEPTIONS 1
#define BFME_STLP_NODE_ALLOC 1
#include <list>
#include "../../../../../Libraries/Include/Lib/Coord3D.h"

struct HordeContainTransformRow
{
	HordeContainTransformRow() {}
	HordeContainTransformRow(const HordeContainTransformRow &other) { X = other.X; Y = other.Y; Z = other.Z; W = other.W; }
	HordeContainTransformRow &operator=(const HordeContainTransformRow &other)
	{
		X = other.X; Y = other.Y; Z = other.Z; W = other.W;
		return *this;
	}

	float X, Y, Z, W;
};

// The owner's 3x4 transform; the fourth column is the position.
class HordeContainTransform
{
public:
	HordeContainTransform() {}
	__forceinline HordeContainTransform(const HordeContainTransform &other)
	{
		m_row[0] = other.m_row[0];
		m_row[1] = other.m_row[1];
		m_row[2] = other.m_row[2];
	}

	float getX() const { return m_row[0].W; }
	float getY() const { return m_row[1].W; }
	float getZ() const { return m_row[2].W; }

private:
	HordeContainTransformRow m_row[3];
};

class Thing
{
public:
	void setPosition(const Coord3D *position);                    // 0x00132CE0
	// By value: retail keeps the unused store of the copy's Z.
	HordeContainTransform getTransform() const { return m_transform; }

private:
	void *m_vtable;
	void *m_template;
	HordeContainTransform m_transform;                             // +0x08
	unsigned char unused_38[0x1fc - 0x38];
};

class HordeContainInterface;

class ContainModuleInterface
{
public:
#define SLOT(N) virtual int slot##N() = 0
	SLOT(00); SLOT(01); SLOT(02); SLOT(03); SLOT(04); SLOT(05); SLOT(06); SLOT(07);
	SLOT(08); SLOT(09); SLOT(10); SLOT(11); SLOT(12); SLOT(13); SLOT(14); SLOT(15);
	SLOT(16); SLOT(17); SLOT(18); SLOT(19); SLOT(20); SLOT(21); SLOT(22); SLOT(23);
	SLOT(24); SLOT(25);
	virtual HordeContainInterface *getHordeContainInterface() = 0;
#undef SLOT
};

typedef _STL::list<class Object *> BfmeMemberList;

class HordeContainInterface
{
public:
#define SLOT(N) virtual int slot##N() = 0
	SLOT(00); SLOT(01); SLOT(02); SLOT(03); SLOT(04); SLOT(05); SLOT(06); SLOT(07);
	SLOT(08); SLOT(09); SLOT(10); SLOT(11); SLOT(12); SLOT(13); SLOT(14); SLOT(15);
	SLOT(16); SLOT(17); SLOT(18); SLOT(19); SLOT(20); SLOT(21); SLOT(22); SLOT(23);
	SLOT(24); SLOT(25); SLOT(26); SLOT(27); SLOT(28); SLOT(29); SLOT(30); SLOT(31);
	SLOT(32); SLOT(33); SLOT(34); SLOT(35); SLOT(36); SLOT(37); SLOT(38); SLOT(39);
	SLOT(40); SLOT(41); SLOT(42); SLOT(43); SLOT(44); SLOT(45); SLOT(46); SLOT(47);
	SLOT(48); SLOT(49); SLOT(50); SLOT(51); SLOT(52); SLOT(53); SLOT(54); SLOT(55);
	SLOT(56); SLOT(57); SLOT(58);
	virtual BfmeMemberList *getMemberList() = 0;
#undef SLOT
};

class Object : public Thing
{
public:
	ContainModuleInterface *m_contain;                            // +0x1FC
};

class Rva00249C50HordeContain
{
public:
	void resetPair(void *first, void *second);                    // 0x002206F0
	void finishReset();

private:
	unsigned char unused_000[8];
	Thing *m_owner;                                               // +0x08
	unsigned char unused_00c[0x38 - 0x0c];
	BfmeMemberList m_members;                                     // +0x38
	unsigned char unused_03c[0x4c - 0x3c];
	unsigned char m_pairState;                                    // +0x4C
};

// ?finishReset@Rva00249C50HordeContain@@QAEXXZ
void Rva00249C50HordeContain::finishReset()
{
	BfmeMemberList output;
	BfmeMemberList contained;
	BfmeMemberList members(m_members);

	for (BfmeMemberList::iterator it = members.begin(); it != members.end(); ++it)
	{
		Object *member = *it;
		if (member != 0 && member->m_contain != 0)
		{
			HordeContainInterface *horde = member->m_contain->getHordeContainInterface();
			if (horde != 0)
			{
				// Read from the list again before the position is built.
				Object *hordeObject = *it;
				HordeContainTransform transform = m_owner->getTransform();
				Coord3D position;
				position.x = transform.getX();
				position.y = transform.getY();
				position.z = transform.getZ();
				hordeObject->setPosition(&position);

				contained = *horde->getMemberList();
				for (BfmeMemberList::iterator inner = contained.begin();
					inner != contained.end(); ++inner)
					output.push_back(*inner);
			}
		}
	}

	resetPair(&output, &m_pairState);
}

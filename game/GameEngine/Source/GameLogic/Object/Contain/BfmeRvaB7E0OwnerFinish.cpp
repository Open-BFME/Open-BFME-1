// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// stlport
// RVA 0x0022ED10: links or unlinks a contained object's drawable with its
// container's drawable and shows the seat's bone, "FIREPOINT01" when the
// +0x20 map has no entry for the object. Owner names stay address-derived.
#include <map>
#include "ascii_string.h"

enum DrawableID { DRAWABLE_ID_0022ED10_FORCE_INT = 0x7fffffff };

class Drawable
{
public:
	DrawableID getID() const;
	void rva00411DD0(bool flag);
};

// 0x00411F30 and 0x00411EA0 take the other drawable's id in a pointer slot.
class BfmeArg1158;
class BfmeOwner1158
{
public:
	void bfmeSubCAll1158(BfmeArg1158 *arg);
	void bfmeSubAAll1158(BfmeArg1158 *arg);
};

// 0x00416C20 is matched with a bool first argument; this call pushes the id.
class Rva00416C20Call {};
typedef void (Rva00416C20Call::*Rva00416C20Dispatch)(int id, AsciiString name);
extern void j_000418e4();

struct Rva00228310Less : std::less<int> {};
typedef std::map<int, AsciiString, Rva00228310Less> Map0022ED10;

class BfmeRvaB7E0Object
{
public:
	virtual void slot0();
	virtual void slot1();
	virtual void slot2();
	virtual void slot3();
	virtual void slot4();
	virtual void slot5();
	virtual void slot6();
	virtual void slot7();
	virtual void slot8();
	virtual void slot9();
	virtual Drawable *drawable();

	unsigned getFlags() const { return m_flags094; }

	char pad004[0x70];
	int m_id;
	char pad078[0x1c];
	unsigned m_flags094;
};

class BfmeRvaB7E0Owner
{
public:
	void finish(BfmeRvaB7E0Object *object, bool flag);
};

void BfmeRvaB7E0Owner::finish(BfmeRvaB7E0Object *object, bool flag)
{
	if (!object)
		return;
	Drawable *rider = object->drawable();
	if (!rider)
		return;
	Drawable *owner = (*(BfmeRvaB7E0Object **)((char *)this - 0x18))->drawable();
	if (!owner)
		return;

	if (!(object->getFlags() & 0x10000000))
	{
		if (flag)
			((BfmeOwner1158 *)owner)->bfmeSubCAll1158((BfmeArg1158 *)rider->getID());
		else
			((BfmeOwner1158 *)owner)->bfmeSubAAll1158((BfmeArg1158 *)rider->getID());

		unsigned id = object->m_id;
		Map0022ED10 *map = (Map0022ED10 *)((char *)this + 0x20);
		Map0022ED10::iterator it = map->find(id);
		union { void (*raw)(); Rva00416C20Dispatch call; } show = { j_000418e4 };
		if (it != map->end())
			(((Rva00416C20Call *)rider)->*show.call)(owner->getID(), (*map)[id]);
		else
			(((Rva00416C20Call *)rider)->*show.call)(owner->getID(), AsciiString("FIREPOINT01"));
	}
	rider->rva00411DD0(flag);
}

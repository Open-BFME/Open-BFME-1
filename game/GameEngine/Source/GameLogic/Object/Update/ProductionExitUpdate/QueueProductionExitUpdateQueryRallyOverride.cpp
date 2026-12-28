// Retail 0x002D0A80, 429 bytes. Query a nearby rally override object.
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /O2 /Ob1 /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS
// stlport

#include <bitset>

#include "../../../../../Include/Common/ScalarTypes.h"




#include "../../../../../../Libraries/Include/Lib/Coord3D.h"

#include "../../../../../Include/Common/BitFlags/BitFlags.h"

typedef BitFlags<192> KindOfMaskType;
extern const KindOfMaskType KINDOFMASK_NONE;

struct Rva0021FC80Mask
{
	_STL::bitset<192> bits;
	enum BogusInitType { kInit = 0 };
	Rva0021FC80Mask() {}
	Rva0021FC80Mask(BogusInitType, Int first, Int second)
	{
		bits._Unchecked_set((size_t)first);
		bits._Unchecked_set((size_t)second);
	}
};


class AttributeHandleStandIn
{
public:
	// Declared only: retail's call at +0x38 goes through ILT 0x0003747A to the
	// matched constructor ??0Gen003A0410@@QAE@XZ (0x003A0410). The link binds this
	// name there through the /alternatename in OpenContainModuleDataCtorThunk.cpp;
	// a second body here would be the copy every other user of the name gets.
	AttributeHandleStandIn();
	~AttributeHandleStandIn();
private:
	UnsignedInt m_handle;
};

class Rva0039FF30Filter : public AttributeHandleStandIn
{
public:
	void setMasks(Rva0021FC80Mask, Rva0021FC80Mask);
};

class Object;
class PartitionFilter
{
public:
	PartitionFilter() : m_next(0) {}
	virtual ~PartitionFilter() {}
	virtual bool Allow(const Object &object) const = 0;
	virtual unsigned int AllowPlayer() const;
	PartitionFilter *m_next;
};

class Rva00265150RJFilter : public PartitionFilter
{
public:
	Rva00265150RJFilter(void *subobject, void *extra, Bool match)
		: m_subobject(subobject), m_extra(extra), m_match(match) {}
	virtual ~Rva00265150RJFilter() {}
	virtual bool Allow(const Object &) const;
	void *m_subobject;
	void *m_extra;
	Bool m_match;
};

class PartitionManager
{
public:
	Object *getClosestObject(const Coord3D *, Real, Int, PartitionFilter *);
};
extern PartitionManager *ThePartitionManager;

class ExitInterface
{
public:
	virtual void slot00() = 0;
	virtual void slot01() = 0;
	virtual void slot02() = 0;
	virtual void slot03() = 0;
	virtual void slot04() = 0;
	virtual void slot05() = 0;
	virtual Bool slot06() = 0;
};

class Rva002D0A80ContainView
{
public:
	virtual void slot00() = 0;
	virtual void slot01() = 0;
	virtual void slot02() = 0;
	virtual void slot03() = 0;
	virtual void slot04() = 0;
	virtual void slot05() = 0;
	virtual void slot06() = 0;
	virtual void slot07() = 0;
	virtual void slot08() = 0;
	virtual void slot09() = 0;
	virtual Bool slot10() = 0;
};

enum Relationship { Relationship_Thunk = 0 };
class Object
{
public:
	ExitInterface *getObjectExitInterface() const;
	Relationship getRelationship(const Object *) const;
};

class Rva000CBA20Point { public: Real x; Real y; };
class Rva000CBA20
{
	char m_pad[0x38];
	Real m_x;
	Real m_y;
public:
	Real distSq(const Rva000CBA20Point *);
};

Object *bfmeQueryRallyOverride(Object *object, const Coord3D *position)
{
	if (object == 0)
		return 0;
	if (position == 0)
		return 0;

	Rva0039FF30Filter handle;
	handle.setMasks(
		Rva0021FC80Mask(Rva0021FC80Mask::kInit, 117, 134),
		*(const Rva0021FC80Mask *)&KINDOFMASK_NONE);
	Rva00265150RJFilter filter(&handle, 0, true);
	Object *found = ThePartitionManager->getClosestObject(
		position, 1.0f, 1, &filter);
	if (found)
	{
		Rva002D0A80ContainView *contain =
			*(Rva002D0A80ContainView **)((char *)found + 0x1fc);
		if (contain && contain->slot10() &&
			object->getObjectExitInterface() != 0 &&
			object->getObjectExitInterface()->slot06() &&
			object->getRelationship(found) == (Relationship)2 &&
			((Rva000CBA20 *)found)->distSq(
				(const Rva000CBA20Point *)position) <
			225.0f)
			return found;
	}
	return 0;
}

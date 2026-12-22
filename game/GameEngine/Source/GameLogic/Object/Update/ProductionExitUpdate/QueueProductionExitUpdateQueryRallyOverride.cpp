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

#pragma comment(linker, "/alternatename:??0AttributeHandleStandIn@@QAE@XZ=?j_0003747a@@YAXXZ")

class AttributeHandleStandIn
{
public:
	// The unit did not link on this TU-local stand-in's constructor: the row
	// calls it out of line at +0x38 through `lea ecx,[esp+0x10]`, and nothing
	// defined it. Retail's own body is the row's call target 0x0003747A, the
	// rowed thunk ?j_0003747a onto 0x003A0410, so the declaration stays and the
	// name is aliased below -- no body is invented here.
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

extern "C" void * const __identifier("??_7PartitionFilter@@6B@");
extern "C" void * const __identifier("??_7Rva00265150RJFilter@@6B@");

class Object;
class PartitionFilter
{
public:
	PartitionFilter() : m_next(0) {}
	PartitionFilter(void *vptr) { m_next = 0; m_vptr = vptr; }
	inline ~PartitionFilter()
	{
		m_vptr = const_cast<void *>(static_cast<const void *>(&__identifier("??_7PartitionFilter@@6B@")));
	}
	Bool allow(Object *);
	Int getPlayerMask();
	void *m_vptr;
	PartitionFilter *m_next;
};

class Rva00265150RJFilter : public PartitionFilter
{
public:
	Rva00265150RJFilter(void *subobject, void *extra, Bool match)
		: PartitionFilter(const_cast<void *>(static_cast<const void *>(&__identifier("??_7Rva00265150RJFilter@@6B@")))), m_subobject(subobject), m_extra(extra), m_match(match)
	{
	}
	~Rva00265150RJFilter() {}
	Bool allow(Object *);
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

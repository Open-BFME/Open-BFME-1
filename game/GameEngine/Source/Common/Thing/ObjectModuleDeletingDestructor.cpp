// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME: ObjectModule scalar-deleting destructor at retail RVA 0x00113F20
// (30 bytes). The exact constructor at 0x00113C60 installs vtable 0x01089774,
// whose slot zero routes through ILT 0x00002C9D to this wrapper. The many named
// derived module constructors corroborate identity; the wrapper calls the
// already pinned ObjectModule destructor through ILT 0x00047C53.

#include "../../../Include/Common/bfme_behavior_module_slots.h"

// Match retail 0x01089774 (10 slots).
struct ObjectModuleViewTag {};

class ObjectModule
{
public:
	__forceinline ObjectModule(ObjectModuleViewTag) {}
	virtual ~ObjectModule();
	BFME_OBJECT_MODULE_SLOTS
};

struct ObjectModuleForcer : public ObjectModule
{
	__forceinline ObjectModuleForcer(ObjectModuleViewTag tag) : ObjectModule(tag) {}
	virtual void moduleSlot04() {}
};

void forceObjectModuleDeletingDestructor(ObjectModuleViewTag tag)
{
	ObjectModuleForcer value(tag);
}

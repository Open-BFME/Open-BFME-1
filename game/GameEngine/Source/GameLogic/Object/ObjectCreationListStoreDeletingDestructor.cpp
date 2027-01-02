// cl: /DNDEBUG /MD /EHsc
// Retail RVA 0x001DADE0: scalar-deleting destructor. The wrapper calls the class
// destructor via ILT, routing to the matched ObjectCreationListStore destructor at 0x001DA720.

#include "../../../Include/Common/ScalarTypes/Bool.h"
#include "../../../../Libraries/Source/subsystem/SubsystemInterface.h"

class ObjectCreationListStore : public SubsystemInterface
{
	friend void forceObjectCreationListStoreDeletingDestructorCopy(const ObjectCreationListStore &that);
public:
	virtual ~ObjectCreationListStore();
	virtual void init();
	virtual void reset();
	virtual void update();
};


void Force_ObjectCreationListStore_Deleting_Destructor(ObjectCreationListStore *p)
{
	delete p;
}

// ~ObjectCreationListStore is matched out of line (ObjectCreationListStoreDestructorThunk.cpp). The implicit copy constructor (no
// retail twin) emits the vftable and with it ??_G without a second destructor body.
void forceObjectCreationListStoreDeletingDestructorCopy(const ObjectCreationListStore &that)
{
	ObjectCreationListStore value(that);
}

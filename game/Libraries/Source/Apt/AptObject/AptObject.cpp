// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
#include "AptObject.h"

class Rva0089CC10Object { public: int get() const; };

int AptObject::slotAt0C()
{
	return ((Rva0089CC10Object *)&m_members)->get() + m_interfaceCount;
}

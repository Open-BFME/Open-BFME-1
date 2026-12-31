// The tracker pointer is stored at VA 013377F8. Its constructor and its sized
// delete keep their existing address-derived owner.
#include "BfmeTracker4310.h"

class Rva008947A0Owner
{
public:
	Rva008947A0Owner();

	BfmeListVOH m_head;
	BfmeDropObjectAVector m_pending;
};

Rva008947A0Owner::Rva008947A0Owner()
{
}

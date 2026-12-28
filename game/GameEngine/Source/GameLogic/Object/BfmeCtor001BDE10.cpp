// cl: /O2 /Ob1 /DNDEBUG /MD
// BFME retail 0x001BDE10: virtual-base constructor shape.

#include "../../../Include/Common/bfme_table_slot.h"

class BfmeCtorFirstBase001BDE10
{
public:
	virtual void slot();
};

class BfmeCtorVirtualBase001BDE10
{
public:
	virtual void slot();
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	virtual void tableSlot02() = 0;
	virtual void tableSlot03() = 0;
	virtual void tableSlot04() = 0;
};

class BfmeCtor001BDE10 : public BfmeCtorFirstBase001BDE10,
	public virtual BfmeCtorVirtualBase001BDE10
{
public:
	BfmeCtor001BDE10();
};

BfmeCtor001BDE10::BfmeCtor001BDE10()
{
}

// cl: /DNDEBUG /MD /EHsc
//
// OrCondition's scalar deleting destructor, retail 0x00350DD0. Constructor
// 0x0034F890 installs vtable 0x010E84D8; its slot zero routes through ILT
// 0x0002A1DF here, and the destructor route is ILT 0x00030959 -> 0x0034FC90.
// The complete destructor lives in Common/BfmeDeletingChainCleanup.cpp.

class OrCondition
{
public:
	virtual ~OrCondition();
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceOrConditionDeletingDestructor(const OrCondition &that)
{
	OrCondition value(that);
}

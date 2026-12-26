// Rva009F5970StateCtor.cpp calls 0x009F59D0 with one unsigned argument, and retail ends with ret 4.
// The caller does not prove the owning class, so this source keeps the retail address in its class name.
// Retail builds a temporary vector and assigns it to a vector<ICoord2D>, so the temporary's element is
// ICoord2D as well; its _Vector_base constructor is 0x009F51F0.
// Retail reads each node link at +0x0C, then passes that node to the matched _InsertObjectIntoTree method.
// cl: /O2 /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Igame/GameEngine/Include/Precompiled /Igame/Libraries/Source/WWVegas/WWMath
// stlport

#include "coord.h"
#include <vector>

// The temporary vector<ICoord2D>, spelled over its base: Coord2DVectorDestructorThunk.cpp
// defines ~vector<ICoord2D> as retail's jump at 0x0001642D, while retail inlines the
// destructor here.
// ??0Rva009F59D0Cells@@QAE@IABUICoord2D@@@Z absent-from-retail
// ??1Rva009F59D0Cells@@QAE@XZ absent-from-retail
class Rva009F59D0Cells : public _STL::_Vector_base<ICoord2D, _STL::allocator<ICoord2D> >
{
	typedef _STL::_Vector_base<ICoord2D, _STL::allocator<ICoord2D> > Base;
public:
	__forceinline Rva009F59D0Cells(unsigned count, const ICoord2D &value)
		: Base(count, _STL::allocator<ICoord2D>())
	{
		_M_finish = _STL::uninitialized_fill_n(_M_start, count, value);
	}
};

struct Rva009F59D0Node
{
	char m_pad00[0x0c];
	Rva009F59D0Node *m_next;
};

struct Gen009F5040Node;

class PartitionManagerImpl
{
public:
	void SetTreeDepth(unsigned level);
	void RemoveAllObjects();
	void _InsertObjectIntoTree(Gen009F5040Node *node);

	Int m_0000[6];
	_STL::vector<ICoord2D> m_0018[17];
	Rva009F59D0Node *m_00E4;
	char m_00E8[4];
	Int m_00EC;
	char m_00F0[4];
};

void PartitionManagerImpl::SetTreeDepth(unsigned level)
{
	if (level > 11)
		return;

	int mask = 1 << level;
	if (mask == m_00EC)
		return;
	m_00EC = mask;

	unsigned count = 1;
	while (level != 0) {
		--level;
		count = count * 4 + 1;
	}

	RemoveAllObjects();

	for (int i = 0; i < 17; ++i) {
		ICoord2D fillValue = {0, 0};
		Rva009F59D0Cells fresh(count, fillValue);
		m_0018[i] = reinterpret_cast<const _STL::vector<ICoord2D> &>(fresh);
	}

	Rva009F59D0Node *node = m_00E4;
	while (node != 0) {
		_InsertObjectIntoTree(reinterpret_cast<Gen009F5040Node *>(node));
		node = node->m_next;
	}
}

// Retail 0x009F51C0 (37 B): the allocator-only constructor of the same base. It calls the same
// end-of-storage proxy, 0x009F4AA0, as the size constructor at 0x009F51F0.
template _STL::_Vector_base<ICoord2D, _STL::allocator<ICoord2D> >::_Vector_base(
	const _STL::allocator<ICoord2D> &);

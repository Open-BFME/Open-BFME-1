// cl: /O2 /G6 /MD /EHsc /DNDEBUG /D_STLP_USE_STATIC_LIB /D_CRTIMP= /D_STLP_NO_EXCEPTIONS /Igame/GameEngine/Include/Precompiled /Igame/Libraries/Source/WWVegas/WWMath
// stlport

#include "coord.h"
#include <vector>
#include <algorithm>

// The matched caller of the same base constructor, 0x009F59D0, assigns the
// vector to a vector<ICoord2D>.
namespace _STL {
template<> _Vector_base<ICoord2D,allocator<ICoord2D> >::_Vector_base(unsigned int,const allocator<ICoord2D>&);
}

struct Rva009F54E0Words
{
    unsigned word0;
    unsigned word1;
    // ??0Rva009F54E0Words@@QAE@XZ absent-from-retail
    Rva009F54E0Words() : word0(0), word1(0) {}
};

class Rva009F54E0TreeVector : public _STL::_Vector_base<ICoord2D,_STL::allocator<ICoord2D> >
{
    typedef _STL::_Vector_base<ICoord2D,_STL::allocator<ICoord2D> > Base;
public:
    Rva009F54E0TreeVector(unsigned n);
};

// ??0Rva009F54E0TreeVector@@QAE@I@Z
// Open BFME 2: Code/Libraries/Source/partitionmanager/partitionmanager_impl.cpp
Rva009F54E0TreeVector::Rva009F54E0TreeVector(unsigned n)
    : Base(n,_STL::allocator<ICoord2D>())
{
    _M_finish = reinterpret_cast<ICoord2D *>(_STL::uninitialized_fill_n(
        reinterpret_cast<Rva009F54E0Words *>(_M_start),n,Rva009F54E0Words()));
}

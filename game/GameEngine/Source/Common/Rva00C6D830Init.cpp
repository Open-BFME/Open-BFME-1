// cl: /O2 /MD
// Retail emitted two independent startup bodies at 0x00C6D830 and 0x00C6D850.
class Gen_0081c9c0
{
public:
    void *m(int unusedAllocator);
};

// The video table: begin, end and end of storage (12 bytes, zero-filled in retail
// .data). This view declares no constructor, because the startup body below is
// the retail one.
struct Video;
namespace _STL
{
template <class T> class allocator;
template <class T, class Alloc> class vector
{
public:
    T *m_start;
    T *m_finish;
    T *m_endOfStorage;
};
}
_STL::vector<Video, _STL::allocator<Video> > Rva0130B19CVideoTable;
void bfmeForward_00C70C70();
extern "C" int __cdecl atexit(void (__cdecl *callback)());

void bfmeRva00C6D830Initialize()
{
    unsigned char allocator;
    ((Gen_0081c9c0 *)&Rva0130B19CVideoTable)->m((int)&allocator);
    atexit(bfmeForward_00C70C70);
}

void bfmeAssignSlotsVA();
void *bfmeTwoTB();
extern "C" int __identifier("?_Bfme_classic_locale_refs@_STL@@3HA");
#define g_bfmeCountWE __identifier("?_Bfme_classic_locale_refs@_STL@@3HA")
namespace _STL
{
class _Locale_impl;
extern _Locale_impl *_Bfme_classic_locale;
void rva00C70CA0Release();
}

void bfmeRva00C6D850InitializeLocale()
{
    bfmeAssignSlotsVA();
    _STL::_Bfme_classic_locale = (_STL::_Locale_impl *)bfmeTwoTB();
    ++g_bfmeCountWE;
    atexit(_STL::rva00C70CA0Release);
}

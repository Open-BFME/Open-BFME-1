// cl: /DNDEBUG /MD /EHsc
// stlport
// _STLP_USE_STATIC_LIB as in vector_uchar_insert_overflow.cpp: without it the
// vector<unsigned char>::_M_insert_overflow COMDAT emitted here is not
// retail's 263-byte 0x0074D6F0 body.
#define _STLP_USE_STATIC_LIB 1
#include <vector>

// Suppress this TU's implicit copy of the uchar _M_insert_overflow: the kept
// retail 0x0074D6F0 body lives in vector_uchar_insert_overflow.cpp and serves
// the link. Plain declaration-only form (no __imp_), as in BFME 2's
// stlport_pod_vector_bodies.cpp.
namespace _STL {
template <> void vector<unsigned char, allocator<unsigned char> >::_M_insert_overflow(
    unsigned char *, unsigned char const &, __true_type const &, unsigned int, bool);

// Same suppression for the member insert() reaches: this TU's
// _M_fill_insert COMDAT is not retail's body either, and the ledger's
// partition-manager copy (PartitionManager.cpp) is.
template <> void vector<unsigned char, allocator<unsigned char> >::_M_fill_insert(
    unsigned char *, unsigned int, unsigned char const &);
}

// Address-derived view: retail passes the fill byte by value, unlike the
// previously claimed const-reference overload. See identity_evidence/
// 0074e620-value-argument.md for caller and complete-boundary evidence.
class Rva0074E620 : public std::vector<unsigned char> {
public:
    void method(unsigned int count, unsigned char value);
};
void Rva0074E620::method(unsigned int count, unsigned char value)
{
    if (count < size())
        erase(begin() + count, end());
    else
        insert(end(), count - size(), value);
}

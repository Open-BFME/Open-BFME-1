// cl: /DNDEBUG /MD /EHsc
// An unreferenced nine-byte cdecl body:
//
//     mov ecx,[esp+4] / jmp <pair destructor>
//
// Each destroys the map node payload (`_STL::pair<const K, V>`) its single
// argument points at by tail-jumping to that pair's destructor, the shape of
// STLport's `_Destroy(T *)` once the destructor is out of line. Each sits alone
// in an int3-padded .text gap no ledger row covered, and no call, ILT stub,
// table slot or dir32 name reaches it.
//
//   0x0094C630 -> 0x0094BFD0, pinned as the int/p16cd pair destructor
//
// IDENTITY IS NOT RECOVERED: the wrappers keep address-derived names, and the
// pair types are the generated payload stand-ins the destructor rows already
// use. No STLport header is included: only the destructor declarations are
// needed, so the pair is declared, not defined.

struct Gen_t_0094c740_p16cd;

namespace _STL
{
template <class _T1, class _T2> struct pair
{
	~pair();
};
}

typedef _STL::pair<const int, Gen_t_0094c740_p16cd> Rva0094C630Pair;

void Rva0094C630Destroy(Rva0094C630Pair *pointer)
{
	pointer->~Rva0094C630Pair();
}

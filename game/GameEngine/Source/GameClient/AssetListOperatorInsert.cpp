// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Igame/Libraries/Source/WWVegas/WWLib
// stlport

// Open-BFME5: AssetList prototype insertion, retail 0x00141D00, 77 bytes.
// The list owns a pointer set and marks itself changed only when the prototype
// resolved from the supplied asset name was not already present.

#define _BFME_RETAIL_TREE_INSERT_LAYOUT
#include <set>

#include "ascii_string.h"

struct Rva001408C0Target;

typedef Rva001408C0Target *Rva001408C0Key;
typedef _STL::set<Rva001408C0Key, _STL::less<Rva001408C0Key>,
	_STL::allocator<Rva001408C0Key> > Rva001408C0Set;

// The cast supplies the recovered ABI for the prototype lookup body at
// 0x009EC0B0. Its byte-true placeholder has since been converted, so name the
// identity that now holds the address rather than the retired dump symbol.
void *bfmeGoEMEb(void *);
typedef Rva001408C0Target *(__cdecl *FindPrototypeFn)(const char *name);

class AssetList
{
public:
	AssetList &operator <<(const AssetList &other);
	AssetList &operator <<(const AsciiString &name);

private:
	Rva001408C0Set m_prototypes;
	unsigned int m_treeLayoutPad;
	bool m_changed;
};

// ??6AssetList@@QAEAAV0@ABVAsciiString@@@Z
// Select-any COMDAT: a strong definition would collide in the link with the
// inline copy in Rva007710F0AssetListCollect.cpp.
inline __declspec(noinline) AssetList &AssetList::operator <<(const AsciiString &name)
{
	if (m_prototypes.insert(
		((FindPrototypeFn)bfmeGoEMEb)(name.str())).second)
	{
		m_changed = true;
	}
	return *this;
}

// ??6AssetList@@QAEAAV0@ABV0@@Z
// Select-any COMDAT: a strong definition would collide in the link with the
// inline copies in Rva007710F0AssetListCollect.cpp,
// ThingTemplateGetAssetList.cpp.
inline __declspec(noinline) AssetList &AssetList::operator <<(const AssetList &other)
{
	m_prototypes.insert(other.m_prototypes.begin(),
		other.m_prototypes.end());
	m_changed = true;
	return *this;
}

// ?forceAssetListInsert@@YAPAXXZ absent-from-retail
void *forceAssetListInsert()
{
	AssetList & (AssetList::*function)(const AsciiString &name) = &AssetList::operator<<;
	return *(void **)&function;
}

// ?forceAssetListInsert2@@YAPAXXZ absent-from-retail
void *forceAssetListInsert2()
{
	AssetList & (AssetList::*function)(const AssetList &other) = &AssetList::operator<<;
	return *(void **)&function;
}

// cl: /O2 /Ob1 /EHs-c-
// stlport
#define _STLP_NO_EXCEPTIONS 1
#include <cstring>
// The static-CRT header declares memmove without dllimport. Retail calls the
// native IAT cell instead; C linkage adds the leading underscore to this name.
extern "C" void *(__cdecl *_imp__memmove)(void *dst, const void *src, unsigned int count);
#define bfme_memmove_ptr _imp__memmove
#define memmove (*bfme_memmove_ptr)
#include <algorithm>
#include <vector>
#undef memmove

// Retail reaches the insert overflow body 0x000BBE70 through ILT 0x0003B075; the
// pointer spelling of that member belongs to other bodies, so the
// four-byte element uses the name that owns this one (as Rva0039C8C0UniqueInteger.cpp).
struct Gen_t_000bbe70_m4pod { int a[1]; };
bool operator==(const Gen_t_000bbe70_m4pod &, const Gen_t_000bbe70_m4pod &);
bool operator<(const Gen_t_000bbe70_m4pod &, const Gen_t_000bbe70_m4pod &);

namespace _STL
{
template <> struct __type_traits<Gen_t_000bbe70_m4pod> : __type_traits_aux<1> {};
}

class BfmeNodeAK
{
public:
	BfmeNodeAK(void *key);

	_STL::vector<Gen_t_000bbe70_m4pod> m_bfmeValuesAK;
	void *m_bfmeKeyAK;
	BfmeNodeAK *m_bfmeNextAK;
};

struct BfmeVectorRawAK
{
	void **m_bfmeBeginAK;
	void **m_bfmeEndAK;
	void **m_bfmeCapAK;
};

class BfmeNodeAKInline
{
public:
	__forceinline BfmeNodeAKInline(void *key)
		: m_bfmeValuesAK()
	{
		m_bfmeKeyAK = key;
		((_STL::vector<void *> &)m_bfmeValuesAK).clear();
		m_bfmeNextAK = 0;
	}

	_STL::vector<Gen_t_000bbe70_m4pod> m_bfmeValuesAK;
	void *m_bfmeKeyAK;
	BfmeNodeAKInline *m_bfmeNextAK;
};

class BfmeListAK
{
public:
	void bfmeAddAK(void *key, void *value);
	int bfmeDropAK(void *key, void *value);

	BfmeNodeAK *m_bfmeHeadAK;
	BfmeNodeAK *m_bfmeRootAK;
};

void BfmeListAK::bfmeAddAK(void *key, void *value)
{
	BfmeNodeAK **root = &m_bfmeRootAK;
	BfmeNodeAK *n = *root;

	m_bfmeHeadAK = n;
	while (n != 0)
	{
		if (n->m_bfmeKeyAK == key)
			break;
		n = n->m_bfmeNextAK;
	}
	if (n != 0)
	{
		for (unsigned int i = 0; i < n->m_bfmeValuesAK.size(); ++i)
		{
			if (n->m_bfmeValuesAK.begin()[i].a[0] == (int)value)
				return;
		}
		n->m_bfmeValuesAK.push_back(*(Gen_t_000bbe70_m4pod *)&value);
		return;
	}
	n = (BfmeNodeAK *)new BfmeNodeAKInline(key);
	n->m_bfmeValuesAK.push_back(*(Gen_t_000bbe70_m4pod *)&value);
	if (*root != 0)
		n->m_bfmeNextAK = *root;
	*root = n;
}

BfmeNodeAK::BfmeNodeAK(void *key)
	: m_bfmeValuesAK()
{
	m_bfmeKeyAK = key;
	((_STL::vector<void *> &)m_bfmeValuesAK).clear();
	m_bfmeNextAK = 0;
}

int BfmeListAK::bfmeDropAK(void *key, void *value)
{
	BfmeNodeAK *n = m_bfmeRootAK;

	m_bfmeHeadAK = n;

	while (n != 0)
	{
		if (n->m_bfmeKeyAK == key)
		{
			for (Gen_t_000bbe70_m4pod *p = n->m_bfmeValuesAK.begin(); p != n->m_bfmeValuesAK.end(); p++)
			{
				if (p->a[0] == (int)value)
				{
					Gen_t_000bbe70_m4pod *next = p + 1;

					if (n->m_bfmeValuesAK.end() != next)
						_imp__memmove(p, next, (char *)n->m_bfmeValuesAK.end() - (char *)next);

					((BfmeVectorRawAK *)&n->m_bfmeValuesAK)->m_bfmeEndAK--;
					return 1;
				}
			}
		}

		n = n->m_bfmeNextAK;
	}

	return 0;
}

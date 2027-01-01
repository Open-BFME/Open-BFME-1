// Drop a hashed node's last hold and unlink it from its bucket.

class BfmeNode3AF0
{
public:
	virtual void destroy(void);
	virtual void release(void);

	unsigned int m_bfmeFlags;				// +0x04
	unsigned char *m_bfmeKey;				// +0x08
	BfmeNode3AF0 *m_bfmeNext;				// +0x0C
};

extern int g_bfmeHashCount3AF0;					// retail 0x01338474
extern BfmeNode3AF0 **g_bfmeHashArr3AF0;			// retail 0x01338470

// ?bfmeUnlink3AF0@@YAXPAVBfmeNode3AF0@@@Z
void __cdecl bfmeUnlink3AF0(BfmeNode3AF0 *node)
{
	unsigned int flags = node->m_bfmeFlags;
	unsigned int hold = (flags >> 6) & 0xFF;

	if (hold == 0xFF)
		return;

	node->m_bfmeFlags = flags - 0x40;

	if (hold != 1)
		return;

	unsigned short key = *(unsigned short *)(node->m_bfmeKey + 6);
	unsigned short bucket = (unsigned short)((int)key % g_bfmeHashCount3AF0);

	BfmeNode3AF0 **slot = &g_bfmeHashArr3AF0[bucket];
	BfmeNode3AF0 *head = *slot;

	if (head == node)
	{
		*slot = node->m_bfmeNext;
		node->release();
		return;
	}

	while (head->m_bfmeNext != node)
		head = head->m_bfmeNext;

	head->m_bfmeNext = node->m_bfmeNext;
	node->release();
}

class BfmeG1211
{
public:
	void bfmeStep1211C(void);
};

// Retail 0x01337810: use the existing data owner; retain the local pointee view.
extern struct Rva00899560Pool *g_rva01337810GcRoots;
extern void (__cdecl *g_bfmeFreeDWF)(void *);

struct BfmeStringData3AF0
{
	unsigned short m_refCount;
};

struct BfmeStringPool3AF0
{
	void *m_unused;
	void (__cdecl *free)(void *storage);
};

// The shared empty EA string block at 0x012D5298 is defined once, with its
// proven type, in game/GameEngine/Source/Common/Data/Rva012D5298.cpp.  It is
// named here through a file-local view cast at each use so the DIR32 target is
// the one retail address.
class EAStringC
{
public:
	class StringDataC;
};

extern EAStringC::StringDataC g_rva012D5298Empty;

static inline BfmeStringData3AF0 *rva012D5298Block()
{
	return (BfmeStringData3AF0 *)&g_rva012D5298Empty;
}
extern BfmeStringPool3AF0 *g_rva01337A30AllocPair;
extern "C" BfmeStringData3AF0 * __identifier("bfmeObjDAE")[];
#define g_bfmeRouteKeys1282 __identifier("bfmeObjDAE")
// 0x01338748: the Apt stack depth global, defined in Rva00C6DCC0StaticInit.cpp.
struct Rva008AE770Stack { int m_count; };
extern Rva008AE770Stack Rva008AE770TheStack;

// ?bfmeClearHash3AF0@@YAXXZ
void __cdecl bfmeClearHash3AF0(void)
{
	int count = g_bfmeHashCount3AF0;
	int index = 0;

	if (count > 0)
	{
		do
		{
			BfmeNode3AF0 *node = g_bfmeHashArr3AF0[index];

			if (node != 0)
			{
				do
				{
					BfmeNode3AF0 *next = node->m_bfmeNext;

					node->release();
					node = next;
				} while (node != 0);

				reinterpret_cast<BfmeG1211 *>(g_rva01337810GcRoots)->bfmeStep1211C();
			}

			count = g_bfmeHashCount3AF0;
			++index;
		} while (index < count);
	}

	g_bfmeFreeDWF(g_bfmeHashArr3AF0);
	g_bfmeHashArr3AF0 = 0;
	g_bfmeHashCount3AF0 = 0;

	BfmeStringData3AF0 **slot = g_bfmeRouteKeys1282;

	do
	{
		BfmeStringData3AF0 *data = *slot;

		if (--data->m_refCount == 0)
			g_rva01337A30AllocPair->free(data);

		++rva012D5298Block()->m_refCount;
		*slot = rva012D5298Block();
		++slot;
	} while ((int)slot < (int)(void *)&Rva008AE770TheStack);
}

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:?bfmeStep1211C@BfmeG1211@@QAEXXZ=?rva008A30C0@Rva00899560Pool@@QAEXXZ")

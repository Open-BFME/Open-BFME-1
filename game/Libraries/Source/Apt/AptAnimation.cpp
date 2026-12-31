#include "AptAnimationPoolData.h"
#include <string.h>

void AptAnimationPoolData::bfmeClearHH(void)
{
	for (int i = 0; i < m_vectorCount; ++i)
		m_vector[i].m_value->release();

	m_vectorCount = 0;
}

void AptAnimationPoolData::removeFromBIL(BfmeItemHH *item)
{
	int i = 0;
	if (m_vectorCount - 1 < 0)
		return;

	do
	{
		if (item == m_vector[i].m_value)
		{
			item->release();
			memmove(&m_vector[i], &m_vector[i + 1],
				(m_vectorCount - i) * sizeof(BfmeSlotHH));
			--m_vectorCount;
		}
		++i;
	} while (i <= m_vectorCount - 1);
}

class Gen_008A0690
{
public:
	int bfmeIndexOf(void *key) const;

private:
	int m_bfmeHead[3];					// +0x00
	int m_bfmeCount;					// +0x0C
	void **m_bfmeEntries;					// +0x10
};

// ?bfmeIndexOf@Gen_008A0690@@QBEHPAX@Z
int Gen_008A0690::bfmeIndexOf(void *key) const
{
	int count = m_bfmeCount;

	int index = 0;

	if (index < count)
	{
		void **entry = m_bfmeEntries;

		do
		{
			if (*entry == key)
				return index;

			++index;
			++entry;
		}
		while (index < count);
	}

	return -1;
}

class BfmeHeldLN
{
public:
	virtual void bfmeSpare000LN(void) = 0;
	virtual void bfmeDropLN(void) = 0;
};

struct BfmeRecLN
{
	int m_bfmeKind;				// 0x00
	unsigned char m_bfmeGap[4];		// 0x04
	BfmeHeldLN *m_bfmeFirst;		// 0x08
	BfmeHeldLN *m_bfmeSecond;		// 0x0c
	BfmeHeldLN *m_bfmeThird;		// 0x10
};

class BfmeThingLN
{
public:
	void bfmeClearLN(void);

private:
	BfmeRecLN *m_bfmeRing;			// 0x0000
	BfmeRecLN *m_bfmeHead;			// 0x0004
	BfmeRecLN *m_bfmeTail;			// 0x0008
	unsigned char m_bfmeGap[0x12a4];	// 0x000c
	int m_bfmeRoom;				// 0x12b0
};

void BfmeThingLN::bfmeClearLN(void)
{
	BfmeRecLN *at = m_bfmeHead;

	while (at != m_bfmeTail)
	{
		if (at->m_bfmeKind == 0)
		{
			at->m_bfmeThird->bfmeDropLN();
		}
		else if (at->m_bfmeKind == 1)
		{
			at->m_bfmeFirst->bfmeDropLN();

			at->m_bfmeSecond->bfmeDropLN();
		}

		++at;

		if (at == m_bfmeRing + m_bfmeRoom)
			at = m_bfmeRing;
	}

	m_bfmeTail = m_bfmeRing;
	m_bfmeHead = m_bfmeRing;
}

// Open-BFME: 20-byte slot ring insert, retail 0x008A0890.

class BfmeRingRef0890
{
public:
	virtual void addRef();
	// Matched ring clear at 0x008A07D0 calls this no-argument slot
	// through the same record +0x10 value pointer. No vtable is emitted here.
	virtual void slot04();

	char m_pad[0x4c];
	unsigned char *m_mid;
};

class BfmeRingSlot0890
{
public:
	int m_zero;
	int m_arg3;
	int m_mid28;
	int m_arg1;
	BfmeRingRef0890 *m_ref;
};

class BfmeRing008A0890
{
public:
	void insert(int arg1, BfmeRingRef0890 *arg2, int arg3);
	void removeRva008A09D0(BfmeRingRef0890 *value);
	BfmeRingSlot0890 *nextSlot(BfmeRingSlot0890 *slot) const;

	BfmeRingSlot0890 *m_begin;
	BfmeRingSlot0890 *m_write;
	BfmeRingSlot0890 *m_read;
	char m_gap[0x12b0 - 0x0c];
	int m_capacity;
};

// ?nextSlot@BfmeRing008A0890@@QBEPAVBfmeRingSlot0890@@PAV2@@Z
// 0x008A0610, the first of two bodies in one 61-byte dump (int3 run at +0x1E):
// steps a slot pointer forward through the same m_begin/m_capacity ring as
// insert(), wrapping to m_begin at the end. The second body, 0x008A0630, is
// the backward step insert() does inline, but retail spells its decrement
// `add eax,-14h` where every C form tried here gives `sub eax,14h`.
BfmeRingSlot0890 *BfmeRing008A0890::nextSlot(BfmeRingSlot0890 *slot) const
{
	++slot;
	if (slot == m_begin + m_capacity)
		slot = m_begin;
	return slot;
}

void BfmeRing008A0890::insert(int arg1, BfmeRingRef0890 *ref, int arg3)
{
	BfmeRing008A0890 *self = this;
	BfmeRingSlot0890 *slot = self->m_write - 1;
	if (slot < self->m_begin)
		slot = self->m_begin + self->m_capacity - 1;
	if (slot == self->m_read)
		return;
	self->m_write = slot;
	slot->m_mid28 = *(int *)(ref->m_mid + 0x28);
	self->m_write->m_zero = 0;
	self->m_write->m_arg1 = arg1;
	self->m_write->m_ref = ref;
	ref->addRef();
	self->m_write->m_arg3 = arg3;
}

class BfmeN1034
{
public:
	virtual void addRef();
};

class BfmeRouteManager1282
{
public:
	void bfmeSubmit1282(void *entry, BfmeN1034 *node, int zero, int encoded);
	void produce(void *entry, BfmeN1034 *node, int zero, int encoded);

	BfmeRingSlot0890 *m_begin;
	BfmeRingSlot0890 *m_write;
	BfmeRingSlot0890 *m_read;
	char m_gap[0x12b0 - 0x0c];
	int m_capacity;
};

void BfmeRouteManager1282::bfmeSubmit1282(void *entry, BfmeN1034 *node, int zero, int encoded)
{
	BfmeRouteManager1282 *self = this;
	BfmeRingSlot0890 *slot = self->m_write - 1;
	if (slot < self->m_begin)
		slot = self->m_begin + self->m_capacity - 1;
	if (slot == self->m_read)
		return;
	self->m_write = slot;
	self->m_write->m_zero = 1;
	self->m_write->m_arg3 = encoded;
	self->m_write->m_mid28 = (int)entry;
	((BfmeN1034 *)self->m_write->m_mid28)->addRef();
	self->m_write->m_arg1 = (int)node;
	((BfmeN1034 *)self->m_write->m_arg1)->addRef();
	self->m_write->m_ref = (BfmeRingRef0890 *)zero;
}

void BfmeRouteManager1282::produce(void *entry, BfmeN1034 *node, int zero, int encoded)
{
	BfmeRouteManager1282 *self = this;
	int capacity = self->m_capacity;
	BfmeRingSlot0890 *cur = self->m_read;
	BfmeRingSlot0890 *begin = self->m_begin;
	BfmeRingSlot0890 *next = cur + 1;
	if (next == begin + capacity)
		next = begin;
	if (next == self->m_write)
		return;
	cur->m_zero = 1;
	self->m_read->m_arg3 = encoded;
	self->m_read->m_mid28 = (int)entry;
	((BfmeN1034 *)self->m_read->m_mid28)->addRef();
	self->m_read->m_arg1 = (int)node;
	((BfmeN1034 *)self->m_read->m_arg1)->addRef();
	self->m_read->m_ref = (BfmeRingRef0890 *)zero;
	self->m_read = next;
}

// Retail [0x008A09D0, 0x008A0AF3): ECX is the same manager loaded from
// 0x013377D8 by the matched insert caller; one value pointer, ret 4.
// Removes the first matching kind-zero record from the 20-byte circular range.
// The first-slot branch only advances the write pointer, as retail does.
// The true member spelling is unproved, so its name retains the address.
void BfmeRing008A0890::removeRva008A09D0(BfmeRingRef0890 *value)
{
    BfmeRingSlot0890 *head = m_write;
    BfmeRingSlot0890 *tail = m_read;
    BfmeRingSlot0890 *slot = m_write;
    while (slot != m_read) {
        if (slot->m_zero == 0 && slot->m_ref == value) {
            if (slot < tail) {
                value->slot04();
                memmove(slot, slot + 1, (m_read - slot - 1) * sizeof(*slot));
                BfmeRingSlot0890 *previous = m_read - 1;
                if (previous < m_begin)
                    previous = m_begin + m_capacity - 1;
                m_read = previous;
                return;
            }
            if (slot > head) {
                value->slot04();
                memmove(m_write + 1, m_write, (slot - m_write) * sizeof(*slot));
                m_write = nextSlot(m_write);
                return;
            }
            if (slot == head) {
                m_write = nextSlot(head);
                return;
            }
        }
        slot = nextSlot(slot);
    }
}

// Open-BFME: loaded-animation pointer fixup, retail 0x008A2130 (1092 B),
// with its existing relative-pointer wrapper at 0x008A2580 (56 B).
// BFME 2 donor: AptAnimation.cpp, 006E5050, revision beed8a16790a.
// These are address-qualified data-format views. BFME 1 offsets and the
// ten-entry dispatch table are independently checked; donor assertions and
// case 12 are not part of this body. Native qualification must verify
// both complete bodies.

typedef unsigned int Word;

class BfmeFixupChunk2580
{
public:
	char m_pad[0x1c];
	int m_rel;
};

// Preserve the canonical callback-cell symbols. Their actual call-site
// contracts are applied locally; no new callback identity is asserted.
extern void (*g_bfmeSlot17VB)();
extern void (*g_bfmeSlot21VB)();
extern void (*g_bfmeSlot24VB)();
typedef Word (__cdecl *Rva008A2130Callback2)(void *, int);
typedef Word (__cdecl *Rva008A2130Callback3)(void *, int, const char *);

struct Rva008D32B0Row;
class Rva0089C860State;
class Rva008D32B0
{
public:
	int m_count;
	Rva008D32B0Row *m_rows;
	Rva0089C860State *m_state;
	void relocate(unsigned base, int arg2, void *arg3);
};

// Retail calls the 5-byte forwarder at 0x008CC560, not its target 0x008CBDF0.
extern "C" void __cdecl __identifier("?rva008CC560@@YAXPAX0H0@Z")(
	void *, void *, BfmeFixupChunk2580 *, int *);

class Rva00894D80Accessor
{
public:
	static unsigned increment(unsigned *);
};
class Rva00894D90Accessor
{
public:
	static unsigned decrement(unsigned *);
};
void bfmeDropA(void *);

class RefHandle008958D0
{
public:
	unsigned *m_value;
	RefHandle008958D0() : m_value(0) {}
	RefHandle008958D0(const RefHandle008958D0 &other)
		: m_value(other.m_value)
	{
		if (m_value)
			Rva00894D80Accessor::increment(m_value);
	}
	~RefHandle008958D0()
	{
		if (m_value && Rva00894D90Accessor::decrement(m_value) == 0)
			bfmeDropA(m_value);
	}
	RefHandle008958D0 &operator=(const RefHandle008958D0 &other)
	{
		if (&other != this)
		{
			if (m_value && Rva00894D90Accessor::decrement(m_value) == 0)
				bfmeDropA(m_value);
			m_value = other.m_value;
			if (m_value)
				Rva00894D80Accessor::increment(m_value);
		}
		return *this;
	}
};

struct BfmeStringPool3AF0;
extern BfmeStringPool3AF0 *g_rva01337A30AllocPair;
struct Rva008A2130Release
{
	void *m_00;
	void (__cdecl *free)(void *);
};
class BfmeStrVKI
{
public:
	unsigned short *m_data;
	BfmeStrVKI(const char *text) { bfmeSetVKI(text); }
	void __declspec(nothrow) bfmeSetVKI(const char *);
	~BfmeStrVKI()
	{
		unsigned short *data = m_data;
		if (--*data == 0)
			(*(Rva008A2130Release **)&g_rva01337A30AllocPair)->free(data);
	}
};
class Rva00893030Manager
{
public:
	RefHandle008958D0 rva00895A00(BfmeStrVKI *);
};
extern Rva00893030Manager *g_rva00893030Manager;

struct Rva008A2130Export
{
	char *m_name;
	int m_index;
};
struct Rva008A2130Import
{
	char *m_file;
	char *m_name;
	int m_unknown08;
	RefHandle008958D0 m_handle;
};
struct Rva008A2130ActionCondition
{
	unsigned m_flags;
	struct { void *m_stream; } m_actions;
};
struct Rva008A2130StaticTextRecord
{
	char m_pad00[0x34];
	void *m_glyphs34;
};
struct Rva008A2130Character
{
	int m_type;
	Rva008A2130Character *m_parent;
	union
	{
		struct { char m_pad08[0x10]; Word m_value18; } m_case1;
		struct { char m_pad08[0x2c]; char *m_pointer34; char *m_pointer38; } m_case2;
		struct { char *m_pointer08; int m_unknown0c; void *m_pointer10; } m_case3;
		struct
		{
			char m_pad08[0x1c];
			void *m_pointer24;
			void *m_pointer28;
			int m_unknown2c;
			void *m_pointer30;
			int m_count34;
			Rva008A2130ActionCondition *m_conditions38;
			void *m_pointer3c;
		} m_case4;
		Rva008D32B0 m_case5;
		struct { Word m_value08; } m_case6;
		struct { Word m_value08; } m_case7;
		Rva008D32B0 m_case9;
		struct
		{
			char m_pad08[0x28];
			int m_count30;
			Rva008A2130StaticTextRecord *m_records34;
		} m_case10;
	};
};

class BfmeFixup2580
{
public:
	void helper(void *pBase, BfmeFixupChunk2580 *pConstantFile, void *pLoadContext);
	void apply(void *a, BfmeFixupChunk2580 *chunk, void *c);

	char m_pad00[0x0c];
	int m_characterCount;
	Rva008A2130Character **m_characters;
	char m_pad14[0x0c];
	int m_importCount;
	Rva008A2130Import *m_imports;
	int m_exportCount;
	Rva008A2130Export *m_exports;
	int m_flag;
};

// Re-evaluate the original field expression, as the nested retail reloads do.
// A reference-taking helper evaluates the field address only once.
#define RVA008A2130_OFFSET(field) if (field) (unsigned &)(field) += (unsigned)pBase

void BfmeFixup2580::helper(void *pBase, BfmeFixupChunk2580 *pConstantFile,
	void *pLoadContext)
{
	RVA008A2130_OFFSET(m_characters);
	RVA008A2130_OFFSET(m_exports);
	int i;
	for (i = 0; i < m_exportCount; ++i)
	{
		RVA008A2130_OFFSET(m_exports[i].m_name);
	}
	for (i = 0; i < m_characterCount; ++i)
	{
		RVA008A2130_OFFSET(m_characters[i]);
		if (m_characters[i])
		{
			m_characters[i]->m_parent = m_characters[0];
			switch (m_characters[i]->m_type)
			{
			case 1:
				m_characters[i]->m_case1.m_value18 =
					reinterpret_cast<Rva008A2130Callback2>(g_bfmeSlot24VB)(pLoadContext, i);
				break;
			case 2:
				RVA008A2130_OFFSET(m_characters[i]->m_case2.m_pointer34);
				RVA008A2130_OFFSET(m_characters[i]->m_case2.m_pointer38);
				break;
			case 3:
				RVA008A2130_OFFSET(m_characters[i]->m_case3.m_pointer08);
				RVA008A2130_OFFSET(m_characters[i]->m_case3.m_pointer10);
				break;
			case 4:
				{
					RVA008A2130_OFFSET(m_characters[i]->m_case4.m_pointer24);
					RVA008A2130_OFFSET(m_characters[i]->m_case4.m_pointer28);
					RVA008A2130_OFFSET(m_characters[i]->m_case4.m_pointer30);
					RVA008A2130_OFFSET(m_characters[i]->m_case4.m_conditions38);
					for (int j = 0; j < m_characters[i]->m_case4.m_count34; ++j)
					{
						RVA008A2130_OFFSET(m_characters[i]->m_case4.m_conditions38[j].m_actions.m_stream);
						__identifier("?rva008CC560@@YAXPAX0H0@Z")(
							m_characters[i]->m_case4.m_conditions38[j].m_actions.m_stream,
							pBase, pConstantFile, &m_flag);
					}
					RVA008A2130_OFFSET(m_characters[i]->m_case4.m_pointer3c);
				}
				break;
			case 5:
				m_characters[i]->m_case5.relocate((unsigned)pBase, (int)pConstantFile, &m_flag);
				break;
			case 6:
				{
					const char *name = 0;
					for (int j = 0; j < m_exportCount; ++j)
						if (m_exports[j].m_index == i)
							name = m_exports[j].m_name;
					m_characters[i]->m_case6.m_value08 =
						reinterpret_cast<Rva008A2130Callback3>(g_bfmeSlot17VB)(pLoadContext, i, name);
				}
				break;
			case 7:
				m_characters[i]->m_case7.m_value08 =
					reinterpret_cast<Rva008A2130Callback2>(g_bfmeSlot21VB)(pLoadContext, i);
				break;
			case 8:
				break;
			case 9:
				m_characters[i]->m_case9.relocate((unsigned)pBase, (int)pConstantFile, &m_flag);
				break;
			case 10:
				RVA008A2130_OFFSET(m_characters[i]->m_case10.m_records34);
				for (int j = 0; j < m_characters[i]->m_case10.m_count30; ++j)
				{
					RVA008A2130_OFFSET(m_characters[i]->m_case10.m_records34[j].m_glyphs34);
				}
				break;
			default:
				break;
			}
		}
	}
	RVA008A2130_OFFSET(m_imports);
	for (i = 0; i < m_importCount; ++i)
	{
		RVA008A2130_OFFSET(m_imports[i].m_file);
		RVA008A2130_OFFSET(m_imports[i].m_name);
		m_imports[i].m_handle = g_rva00893030Manager->rva00895A00(
			&BfmeStrVKI(m_imports[i].m_file));
	}
}

#undef RVA008A2130_OFFSET

void BfmeFixup2580::apply(void *a, BfmeFixupChunk2580 *chunk, void *c)
{
	BfmeFixupChunk2580 *p = chunk;
	if (p->m_rel != 0)
		p->m_rel += (int)p;
	m_flag = 0;
	helper(a, p, c);
	if (p->m_rel != 0)
		p->m_rel -= (int)p;
}

// ??0BfmeThingUEW@@QAE@PAUBfmeThingUEWConfig@@@Z
// BfmeThingUEW constructor at 0x008A2CF0; member types follow the retail unwind map.

extern void *(__cdecl *Rva008C5D70Alloc)(unsigned int bytes);
extern void (__cdecl *g_bfmeFreeDWF)(void *block);

extern "C" void *memset(void *destination, int value, unsigned int bytes);
#pragma intrinsic(memset)

class AptValue;
extern AptValue *g_bfmeFallbackDB;

class Rva008A0DC0Entry;
class Rva008A0E70Entry;

// Unwind states 0 and 3 release these through 0x008A0DC0.
class Rva008A0DC0Owner
{
public:
	Rva008A0DC0Owner()
		: m_liveCount(0)
	{
		memset(m_entries, 0, sizeof(m_entries));
	}
	~Rva008A0DC0Owner();

private:
	int m_liveCount;
	Rva008A0DC0Entry *m_entries[512];
};

// Unwind states 1 and 2 release these through 0x008A0E70.
class Rva008A0E70Owner
{
public:
	Rva008A0E70Owner()
		: m_liveCount(0)
	{
		memset(m_entries, 0, sizeof(m_entries));
	}
	~Rva008A0E70Owner();

private:
	int m_liveCount;
	Rva008A0E70Entry *m_entries[0x40];
};

class Gen_008BE660
{
public:
	Gen_008BE660();
	~Gen_008BE660();

private:
	void *m_value;
};

// Unwind state 5 hands the new[] block to the out-of-line delete[] at 0x008A05B0.
class BfmeVecEVE
{
public:
	BfmeVecEVE();
	~BfmeVecEVE();

	void *operator new[](unsigned int bytes)
	{
		return Rva008C5D70Alloc(bytes);
	}

	void operator delete[](void *block)
	{
		g_bfmeFreeDWF(block);
	}

private:
	unsigned char m_data[0x20];
};

struct FiveDwordElem008A2CF0
{
	void *operator new[](unsigned int bytes)
	{
		return Rva008C5D70Alloc(bytes);
	}

	int m_words[5];
};

struct SevenDwordElem008A2CF0
{
	void *operator new[](unsigned int bytes)
	{
		return Rva008C5D70Alloc(bytes);
	}

	int m_words[7];
};

struct BfmeThingUEWConfig
{
	unsigned char m_pad00[0x0c];
	int m_value0c;
	int m_value10;
	int m_value14;
	int m_value18;
	int m_value1c;
};

class BfmeThingUEW
{
public:
	BfmeThingUEW(BfmeThingUEWConfig *config);

private:
	FiveDwordElem008A2CF0 *m_value00;
	FiveDwordElem008A2CF0 *m_value04;
	FiveDwordElem008A2CF0 *m_value08;
	void *m_value0c;
	int m_value10;
	Rva008A0DC0Owner m_zero18;
	int m_value818;
	SevenDwordElem008A2CF0 *m_value81c;
	Rva008A0E70Owner m_zero824;
	Rva008A0E70Owner m_zero928;
	Rva008A0DC0Owner m_zeroa2c;
	Gen_008BE660 m_owned;
	BfmeVecEVE *m_vectors;
	int m_value1234;
	int m_value1238;
	void *m_value123c;
	void *m_value1240;
	unsigned char m_pad1244[0x18];
	void *m_value125c;
	void *m_value1260;
	unsigned char m_value1264;
	unsigned char m_pad1265[7];
	int m_value126c;
	int m_value1270;
	int m_value1274;
	int m_value1278;
	unsigned char m_pad127c[0x20];
	int m_value129c;
	int m_value12a0;
	int m_value12a4;
	int m_value12a8;
	int m_value12ac;
	int m_value12b0;
};

BfmeThingUEW::BfmeThingUEW(BfmeThingUEWConfig *config)
{
	m_value12a0 = config->m_value18;
	m_value12a4 = config->m_value10;
	m_value12a8 = config->m_value1c;
	m_value12ac = config->m_value14;
	m_value12b0 = config->m_value0c;
	m_value0c = Rva008C5D70Alloc(m_value12a0 * 4);
	m_value00 = new FiveDwordElem008A2CF0[m_value12b0];
	m_value81c = new SevenDwordElem008A2CF0[m_value12ac];
	m_vectors = new BfmeVecEVE[m_value12a4];
	m_value123c = Rva008C5D70Alloc(m_value12a8 * 4);
	m_value08 = m_value00;
	m_value04 = m_value00;
	m_value10 = 0;
	((BfmeThingLN *)this)->bfmeClearLN();
	m_value1238 = 0;
	m_value126c = 0;
	m_value1270 = 0;
	m_value1274 = 0;
	m_value1278 = 0;
	m_value818 = 0;
	m_value1234 = 0;
	m_value129c = 0;
	m_value1240 = g_bfmeFallbackDB;
	m_value125c = g_bfmeFallbackDB;
	m_value1260 = g_bfmeFallbackDB;
	m_value1264 = 0;
}

// ?rva008A12C0@Rva008A25C0Object@@QAEXPAX0@Z
// Opaque reconstruction of the retail object-table fixup method.
// Retail code: RVA008A12C0..008A143C (381 bytes; RET8 at +17A).
// Owned six-entry jump table is at +180, after three alignment bytes.
// Full COFF code/table range agrees with all 408 retail bytes modulo relocations.
// See reverse/identity_evidence/008a12c0-object-table-fixups.md.
// The reference helper preserves the index-to-pointer assignment expression.
// Case 4 must continue to link fixups even after a nonempty entry loop.

struct Rva008A1050Entry;

struct Rva008A1050Table {
    char m_pad00[0x18];
    int *m_values;
    char m_pad1c[0x14];
    int m_count;
    Rva008A1050Entry *m_entries;
};

struct Rva008A1050Owner {
    char m_pad00[0x10];
    Rva008A1050Table *m_table;
    int findNamedSlot(const char *name);
};

struct Rva008A12C0Entry {
    void *m_pad00;
    const char *m_name;
    int m_slot;
    Rva008A1050Owner *m_owner;
};

struct Rva008A12C0RecordEntry {
    int m_pad00;
    int m_slot;
    char m_pad08[0x3c];
};

struct Rva008A12C0Link {
    int m_slot00;
    int m_slot04;
    int m_slot08;
    int m_slot0c;
};

struct Rva008A12C0Record {
    int m_kind;
    int m_pad04;
    int m_slot08;
    int m_count0c;
    int *m_slots10;
    char m_pad14[0x18];
    int m_count2c;
    Rva008A12C0RecordEntry *m_entries30;
    char m_pad34[8];
    Rva008A12C0Link *m_link3c;
};

typedef void (__cdecl *Rva008A12C0Callback)(void *, int, void *);
extern void (__cdecl *g_bfmeSlot23VB)(void);

// ?run@Rva008A25C0Object@@QAEXPAX@Z
//
// Reverse relocation of a loaded Apt animation, retail 0x008A25C0 (1496 B with
// its ten-entry jump table at +0x5B0). BFME 2 donor: AptAnimation.cpp
// rva006E5940. The forward pass is BfmeFixup2580::helper (0x008A2130), which
// turns stored offsets and indices into pointers; this body undoes it.
//
// The names are address-derived. The pinned one is what both matched callers
// use: BfmeDropObjectA::~BfmeDropObjectA and Rva00893030Manager::invoke.
//
//   * +0x0C/+0x10: counted table of entry pointers.
//   * +0x20/+0x24: counted 16-byte import records: two relocatable words, the
//     index of the entry they own, and a reference-counted handle.
//   * +0x28/+0x2C: counted 8-byte export records.
//   * +0x30: word cleared before and after the pass and handed by address to
//     the nested passes.
//   * 0x09876543 marks every live entry's second word before the entry pointer
//     itself becomes an offset again.

__declspec(noinline) void bfmeDropA(void *value);

void rva008CC540ZeroThirdForwarder(void *a, void *b, void *c);

// Canonical callback cells; the call-site contract is applied by cast.
extern void (*g_bfmeSlot18VB)();
extern void (*g_bfmeSlot22VB)();
extern void (*g_bfmeSlot25VB)();
typedef void (__cdecl *AptFreeIdFn)(void *value);

struct Rva008A25C0Import
{
	int m_first;				// +0x00
	int m_second;				// +0x04
	int m_index;				// +0x08
	RefHandle008958D0 m_handle;	// +0x0C
};

struct Rva008A25C0Pair
{
	int m_offset;				// +0x00
	int m_value;				// +0x04
};

struct Rva008A25C0Entry
{
	int m_kind;					// +0x00
	int m_mark;					// +0x04
};

// Nested object at +8 of kinds 5 and 9.
class Rva008D3610Owner
{
public:
	void update(int base, void *flag);
};

struct Rva008A25C0Kind1 : Rva008A25C0Entry
{
	char m_pad08[0x10];
	void *m_resource;			// +0x18
};

struct Rva008A25C0Kind2 : Rva008A25C0Entry
{
	char m_pad08[0x2C];
	int m_offset34;				// +0x34
	int m_offset38;				// +0x38
};

struct Rva008A25C0Kind3 : Rva008A25C0Entry
{
	int m_offset08;				// +0x08
	int m_count;				// +0x0C
	int *m_entries;				// +0x10
};

// Kind 8: two entry references, turned back into entry-table indices.
struct Rva008A25C0Kind8 : Rva008A25C0Entry
{
	int m_first;				// +0x08
	int m_second;				// +0x0C
};

struct Rva008A25C0Kind4Link
{
	void *m_a;					// +0x00
	void *m_b;					// +0x04
	void *m_c;					// +0x08
	void *m_d;					// +0x0C
};

struct Rva008A25C0Kind4Frame
{
	int m_head;					// +0x00
	int m_entry;				// +0x04
	char m_pad08[0x3C];
};

struct Rva008A25C0Kind4 : Rva008A25C0Entry
{
	char m_pad08[0x1C];
	int m_offset24;				// +0x24
	int m_offset28;				// +0x28
	int m_frameCount;			// +0x2C
	Rva008A25C0Kind4Frame *m_frames;	// +0x30
	int m_pairCount;			// +0x34
	Rva008A25C0Pair *m_pairs;	// +0x38
	int m_link;					// +0x3C
};

struct Rva008A25C0Kind5 : Rva008A25C0Entry
{
	Rva008D3610Owner m_object;	// +0x08
};

struct Rva008A25C0Kind6 : Rva008A25C0Entry
{
	void *m_resource;			// +0x08
};

struct Rva008A25C0Kind10Item
{
	char m_pad00[0x34];
	int m_offset;				// +0x34
};

struct Rva008A25C0Kind10 : Rva008A25C0Entry
{
	char m_pad08[0x28];
	int m_count;				// +0x30
	Rva008A25C0Kind10Item *m_items;	// +0x34
};

struct Rva008A25C0Object
{
public:
	void run(void *value);

	int findImport(int index) const
	{
		for (int j = 0; j < m_importCount; ++j)
			if (m_imports[j].m_index == index)
				return j;
		return -1;
	}

	int findEntry(int key) const
	{
		for (int j = 0; j < m_count; ++j)
			if ((int)m_entries[j] == key)
				return j;
		return -1;
	}

    void rva008A12C0(void *, void *);
    __forceinline void rva008A12C0Slot(int &slot) { slot=m_slots[slot]; }

	char m_pad00[0x0C];
	union { int m_count; int m_recordCount; };					// +0x0C
	union { Rva008A25C0Entry **m_entries; int *m_slots; };	// +0x10
	char m_pad14[0x0C];
	union { int m_importCount; int m_namedCount; };				// +0x20
	union { Rva008A25C0Import *m_imports; Rva008A12C0Entry *m_namedEntries; };	// +0x24
	int m_pairCount;				// +0x28
	Rva008A25C0Pair *m_pairs;		// +0x2C
	int m_flag;						// +0x30
};

void Rva008A25C0Object::rva008A12C0(void *unused, void *argument)
{
    for (int i = 0; i < m_namedCount; ++i) {
        Rva008A1050Owner *owner = m_namedEntries[i].m_owner;
        int value = owner->findNamedSlot(m_namedEntries[i].m_name);
        m_slots[m_namedEntries[i].m_slot] = value;
    }

    for (int i = 0; i < m_recordCount; ++i) {
        Rva008A12C0Record *record =
            ((Rva008A12C0Record **)m_slots)[i];
        if (record == 0)
            continue;

        switch (record->m_kind) {
        case 7:
            ((Rva008A12C0Callback)g_bfmeSlot23VB)(
                argument, i, (void *)record->m_slot08);
            break;

        case 8:
            ((Rva008A12C0Record **)m_slots)[i]->m_slot08 =
                m_slots[((Rva008A12C0Record **)m_slots)[i]->m_slot08];
            ((Rva008A12C0Record **)m_slots)[i]->m_count0c =
                m_slots[((Rva008A12C0Record **)m_slots)[i]->m_count0c];
            break;

        case 4:
                for (int j = 0;
                     j < ((Rva008A12C0Record **)m_slots)[i]->m_count2c; ++j) {
                    Rva008A12C0RecordEntry *entry =
                        ((Rva008A12C0Record **)m_slots)[i]->m_entries30 + j;
                    rva008A12C0Slot(entry->m_slot);
                }
            if (((Rva008A12C0Record **)m_slots)[i]->m_link3c != 0) {
                Rva008A12C0Link *link =
                    ((Rva008A12C0Record **)m_slots)[i]->m_link3c;
                if (link->m_slot04 != 0)
                    link->m_slot04 = m_slots[link->m_slot04];
                if (link->m_slot0c != 0)
                    link->m_slot0c = m_slots[link->m_slot0c];
                if (link->m_slot00 != 0)
                    link->m_slot00 = m_slots[link->m_slot00];
                if (link->m_slot08 != 0)
                    link->m_slot08 = m_slots[link->m_slot08];
            }
            break;

        case 5:
        case 6:
            break;

        case 3:
            for (int j = 0;
                 j < ((Rva008A12C0Record **)m_slots)[i]->m_count0c; ++j) {
                int *slots = ((Rva008A12C0Record **)m_slots)[i]->m_slots10;
                rva008A12C0Slot(slots[j]);
            }
            break;
        }
    }

    (void)unused;
}

struct Rva008A1460Bucket
{
	void *m_owner;
	Rva008A1460Releasable *m_value;
	char m_padding[0x0c];
	int m_count;
	char m_padding2[0x04];
	Rva008A1460Releasable **m_values;
};

class BfmeD1046
{
public:
	void bfmeGo1046D(void);
};

// retail 0x013377D8; defining spelling (AptInput.cpp), declared
// incomplete here because only the physical field at +0x12a4 is read.
struct BfmePickWorld1284;
extern BfmePickWorld1284 *g_bfmeHolderBU;

struct Rva008A1940Holder
{
	char gap00[0x12a4];
	int timerCapacity;
};

void AptAnimationPoolData::PreDestroy(void)
{
	register AptAnimationPoolData *owner = this;
	int counts[2];
	counts[0] = owner->m_owner.m_count;
	register int index = 0;
	int bucketOffset = 0;
	for (; index < 0x200; ++index)
	{
		if (owner->m_owner.m_entries[index] != 0)
		{
			owner->m_owner.remove(owner->m_owner.m_entries[index]);
			--counts[0];
			if (counts[0] == 0)
				break;
		}
	}

	bucketOffset = 0;
	counts[1] = 0;
	for (; counts[1] < reinterpret_cast<Rva008A1940Holder *>(g_bfmeHolderBU)->timerCapacity;
		++counts[1], bucketOffset += 0x20)
	{
		if (reinterpret_cast<Rva008A1460Bucket *>(
			reinterpret_cast<char *>(owner->m_tail.m_buckets) + bucketOffset)->m_owner != 0)
		{
			reinterpret_cast<Rva008A1460Bucket *>(
				reinterpret_cast<char *>(owner->m_tail.m_buckets) + bucketOffset)->m_value->release();
			counts[0] = 0;
			for (; counts[0] < reinterpret_cast<Rva008A1460Bucket *>(
					reinterpret_cast<char *>(owner->m_tail.m_buckets) + bucketOffset)->m_count; ++counts[0])
			{
				Rva008A1460Bucket *bucket = reinterpret_cast<Rva008A1460Bucket *>(
					reinterpret_cast<char *>(owner->m_tail.m_buckets) + bucketOffset);
				int remaining = bucket->m_count;
				if (remaining > 0)
				{
					for (; remaining > 0; --remaining)
					{
						bucket->m_values[bucket->m_count - 1]->release();
						--bucket->m_count;
					}
				}
			}
			reinterpret_cast<Rva008A1460Bucket *>(
				reinterpret_cast<char *>(owner->m_tail.m_buckets) + bucketOffset)->m_owner = 0;
			--owner->m_tail.m_count;
		}
	}

	for (index = 0; index < 0x40; ++index)
	{
		if (owner->m_values[index] != 0)
		{
			owner->m_values[index]->release();
			owner->m_values[index] = 0;
		}
	}
	for (index = 0; index < 0x40; ++index)
	{
		if (owner->m_moreValues[index] != 0)
		{
			owner->m_moreValues[index]->release();
			owner->m_moreValues[index] = 0;
		}
	}

	for (index = 0; index < owner->m_vectorCount; ++index)
		owner->m_vector[index].m_value->release();
	owner->m_vectorCount = 0;

	reinterpret_cast<BfmeD1046 *>(&owner->m_tail)->bfmeGo1046D();
}

// ?tickIntervalTimers@AptAnimationPoolData@@QAEXH@Z
// Retail 0x008A15F0 (718 bytes): counts every script interval timer down by the
// elapsed time and calls the ones that ran out.  Arguments are pushed last to
// first.  A script function whose receiver is the fallback value is called on
// its own movie clip instead; if that clip is gone, the timer is dropped.
// Evidence: targets/game/reverse/identity_evidence/008a15f0-timer-abi.md

class AptValue
{
public:
	virtual void retain();
	virtual void release();

	volatile unsigned m_flags;
	char gap08[0x20];
	AptValue *m_indirectValue;
	char gap2c[4];
	void *m_field30;

	bool permanent() const { return ((m_flags >> 30) & 1) != 0; }
	bool invalid() const { return ((unsigned char)~(m_flags >> 15) & 1) != 0; }
	bool isKind(unsigned kind) const
	{
		unsigned f = m_flags;
		return (f & 0x3f) == kind && ((unsigned char)~(f >> 15) & 1) == 0;
	}
};

struct Rva008A15F0Stack
{
	int count, unused;
	AptValue **values;

	__forceinline void push(AptValue *v)
	{
		values[count++] = v;
		if (!v->permanent())
			v->retain();
	}
	AptValue *top() { return values[count - 1]; }
	void pushAlways(AptValue *v) { values[count++] = v; v->retain(); }
	void popAlways() { top()->release(); --count; }
	void pop()
	{
		AptValue *v = top();
		if (!v->permanent())
			v->release();
		--count;
	}
};

struct Rva008A1940Interpreter
{
	Rva008A15F0Stack primary;
	char gap0c[0x24];
	Rva008A15F0Stack retained;
};
// VA 0x01338748 is the script stack that Rva00C6DCC0StaticInit.cpp defines.
extern "C" Rva008A1940Interpreter __identifier("?Rva008AE770TheStack@@3URva008AE770Stack@@A");
#define Rva01338748State __identifier("?Rva008AE770TheStack@@3URva008AE770Stack@@A")

class Rva008CF740Value;
class Rva008CF740 { public: void run(Rva008CF740Value *, Rva008CF740Value *, int); };
class BfmeR1226 { public: void bfmeLine1226(char *); };
class BfmeA1232 { public: void bfmePop1232(int); };

class Rva008A0F20Header
{
public:
	int m_unreconstructed_00;
	unsigned m_bits04;

	// The body of 0x008A0F20, which Rva008A0F20KindPredicates.cpp owns.  It has
	// to be visible: retail keeps the timer address and its argument count
	// across this call, so the compiler knew that the call changes nothing.
	__declspec(noinline) int isKind13() const
	{
		unsigned bits = m_bits04;
		return (bits & 0x3f) == 0x13 && !((unsigned char)~(bits >> 15) & 1);
	}
};
class Rva008A0FF0ValueStack { public: void releaseAll(); };

struct Rva008A15F0Arguments
{
	int m_argumentCount;
	int m_capacity;
	AptValue **m_arguments;

	// Counted from the last argument.
	__forceinline AptValue *at(int index) const { return m_arguments[m_argumentCount - index - 1]; }
};

struct Rva008A15F0Timer
{
	AptValue *m_active;
	// Read again for the release at the end of a dropped timer.
	AptValue *volatile m_function;
	float m_period;
	float m_remaining;
	AptValue *m_receiver;
	Rva008A15F0Arguments m_args;
};

inline Rva008A15F0Timer &AptAnimationPoolData::recordAt(int i)
{
	return *((Rva008A15F0Timer *)(i * sizeof(Rva008A15F0Timer) + (unsigned)m_tail.m_buckets));
}

void AptAnimationPoolData::tickIntervalTimers(int elapsed)
{
	Rva008CF740 *interpreter = (Rva008CF740 *)&Rva01338748State;
	int left = m_tail.m_count;
	for (int i = 0; i < reinterpret_cast<Rva008A1940Holder *>(g_bfmeHolderBU)->timerCapacity; ++i)
	{
		if (!recordAt(i).m_active)
			continue;
		recordAt(i).m_remaining -= elapsed;
		if (recordAt(i).m_remaining < 0.0f)
		{
			AptValue *function = recordAt(i).m_function;
			if (function->isKind(9))
			{
				if (recordAt(i).m_args.m_argumentCount > 0)
				{
					for (int j = 0; j < recordAt(i).m_args.m_argumentCount; ++j)
						Rva01338748State.primary.push(recordAt(i).m_args.at(j));
					interpreter->run((Rva008CF740Value *)recordAt(i).m_receiver,
						(Rva008CF740Value *)function, recordAt(i).m_args.m_argumentCount);
				}
				else
					interpreter->run((Rva008CF740Value *)recordAt(i).m_receiver,
						(Rva008CF740Value *)function, -1);
				Rva01338748State.primary.pop();
				recordAt(i).m_remaining = recordAt(i).m_period + recordAt(i).m_remaining;
			}
			else if (function->isKind(10))
			{
				if (function->m_field30 && !function->m_indirectValue->invalid() &&
					!(unsigned char)((Rva008A0F20Header *)function->m_indirectValue)->isKind13())
				{
					if (recordAt(i).m_args.m_argumentCount > 0)
					{
						for (int j = 0; j < recordAt(i).m_args.m_argumentCount; ++j)
							Rva01338748State.primary.push(recordAt(i).m_args.at(j));
						if (recordAt(i).m_receiver != g_bfmeFallbackDB)
							interpreter->run((Rva008CF740Value *)recordAt(i).m_receiver,
								(Rva008CF740Value *)function, recordAt(i).m_args.m_argumentCount);
						else
							interpreter->run((Rva008CF740Value *)function->m_indirectValue,
								(Rva008CF740Value *)function, recordAt(i).m_args.m_argumentCount);
					}
					else if (recordAt(i).m_receiver != g_bfmeFallbackDB)
						interpreter->run((Rva008CF740Value *)recordAt(i).m_receiver,
							(Rva008CF740Value *)function, 0);
					else
						interpreter->run((Rva008CF740Value *)function->m_indirectValue,
							(Rva008CF740Value *)function, 0);
					((BfmeR1226 *)interpreter)->bfmeLine1226("tickIntervalTimers");
					((BfmeA1232 *)interpreter)->bfmePop1232(Rva01338748State.primary.count);
					recordAt(i).m_remaining = recordAt(i).m_period + recordAt(i).m_remaining;
				}
				else
				{
					recordAt(i).m_function->release();
					((Rva008A0FF0ValueStack *)&recordAt(i))->releaseAll();
					recordAt(i).m_active = 0;
					--m_tail.m_count;
				}
			}
		}
		if (--left == 0)
			return;
	}
}

// ?Rva008A1E80@@YAPAXPAURva008A1E80State@@H@Z
// Retail 0x008A1E80 (483 bytes): the second callback registered at 0x008949CB,
// next to the byte count at 0x008A1DF0, for the state object constructed by
// 0x008A2CF0.  It numbers every reference the state holds and returns the one
// at `offset`, or null: two single values, both words of each slot in the ring,
// the value stack, the fixed arrays, the chain at +0x122C, and last the values
// of each record in use.  Retail exposes no name, so the address stays.

class BfmeSlotLD
{
public:
	int m_words[5];
};

class Gen_008A0C90
{
public:
	// Keep 0x008A0C90 visible so 0x008A1E80 can retain the ring length across the call.
	__declspec(noinline) BfmeSlotLD *bfmeAt(int offset) const
	{
		int index = ((m_bfmeEnd - m_bfmeBegin) + offset) % m_bfmeSlots;
		if (index >= 0)
			return m_bfmeBegin + index;
		return m_bfmeBegin + (index + m_bfmeSlots);
	}
private:
	BfmeSlotLD *m_bfmeBegin;
	BfmeSlotLD *m_bfmeEnd;
	int m_bfmeGap[1194];
	int m_bfmeSlots;
};

class BfmeItemGC;
BfmeItemGC *bfmeCheckGC(BfmeItemGC *item);

struct Rva008BD1B0Node
{
	Rva008BD1B0Node *m_next;
	char m_pad[0x54];
	Rva008BD1B0Node *m_link;
	int count() const;
};

class BfmeNodeDB;
class Gen_008BD1D0
{
public:
	BfmeNodeDB *bfmeAdvance(int count) const;
private:
	BfmeNodeDB *m_bfmeHead;
};

struct Rva008A1E80Values
{
	int m_count14;
	int m_value18;
	BfmeItemGC **m_values1c;

	// Counted from the top of the stack.
	BfmeItemGC *at(int index) const { return m_values1c[m_count14 - 1 - index]; }
};

struct Rva008A1E80Record
{
	int m_value00;
	void *m_value04;
	int m_value08;
	int m_value0c;
	int m_value10;
	Rva008A1E80Values m_values;
};

struct Rva008A1E80Block
{
	void *m_value00;
	char m_gap04[0x18];
};

struct Rva008A1E80State
{
	int m_vptr;
	char *m_begin;
	char *m_end;
	void **m_values0c;
	int m_count10;
	int m_value14;
	void *m_inline18[0x200];
	int m_count818;
	Rva008A1E80Block *m_value81c;
	char m_gap820[4];
	BfmeItemGC *m_values824[0x40];
	char m_gap924[4];
	BfmeItemGC *m_values928[0x40];
	char m_gapA28[4];
	void *m_valuesA2C[0x200];
	void *m_node122C;
	Rva008A1E80Record *m_records1230;
	int m_count1234;
	char m_gap1238[0x34];
	void *m_value126C;
	char m_gap1270[0x2c];
	void *m_value129C;
	int m_count12A0;
	int m_count12A4;
	char m_gap12A8[8];
	int m_count12B0;

	// Number of slots in the ring, which may wrap past its end.
	__forceinline int slotCount() const
	{
		int count = (BfmeSlotLD *)m_end - (BfmeSlotLD *)m_begin;
		return count >= 0 ? count : m_count12B0 + count;
	}
};

void *__cdecl Rva008A1E80(Rva008A1E80State *state, int offset)
{
	if (offset == 0)
		return state->m_value126C;
	if (offset == 1)
		return state->m_value129C;

	int index = offset - 2;
	if (index < 2 * state->slotCount())
	{
		BfmeSlotLD *slot = ((Gen_008A0C90 *)state)->bfmeAt(index / 2);
		if (slot->m_words[0] == 0)
			return (index & 1) ? (void *)slot->m_words[4] : 0;
		if (slot->m_words[0] == 1)
		{
			if ((index & 1) != 0)
				return (void *)slot->m_words[2];
			return bfmeCheckGC((BfmeItemGC *)slot->m_words[3]);
		}
	}
	index = index - 2 * state->slotCount();
	if (index < state->m_count10)
		return state->m_values0c[index];
	index -= state->m_count10;
	if (index < 0x200)
		return state->m_inline18[index];
	index -= 0x200;
	if (index < state->m_count818)
		return state->m_value81c[index].m_value00;
	index -= state->m_count818;
	if (index < 0x40)
		return bfmeCheckGC(state->m_values824[index]);
	index -= 0x40;
	if (index < 0x40)
		return bfmeCheckGC(state->m_values928[index]);
	index -= 0x40;
	if (index < 0x200)
		return state->m_valuesA2C[index];
	index -= 0x200;
	if (index < ((Rva008BD1B0Node *)state->m_node122C)->count())
		return ((Gen_008BD1D0 *)state->m_node122C)->bfmeAdvance(index);
	index -= ((Rva008BD1B0Node *)state->m_node122C)->count();

	int recordsRemaining = state->m_count1234;
	for (int i = 0; i < state->m_count12A4; ++i)
	{
		Rva008A1E80Record *record = &state->m_records1230[i];
		if (record->m_value00 == 0)
			continue;
		if (index == 0)
			return state->m_records1230[i].m_value04;
		--index;
		if (index < record->m_values.m_count14)
			return bfmeCheckGC(state->m_records1230[i].m_values.at(index));
		index -= record->m_values.m_count14;
		if (--recordsRemaining == 0)
			return 0;
	}
	return 0;
}

// Turn a pointer back into an offset from the block base. The do/while is
// load-bearing: it decides where retail keeps the base in a register.
#define SLIDE(p) do { if (p) (int &)(p) -= base; } while (0)
#define KIND(T, i) ((Rva008A25C0##T *)m_entries[i])

void Rva008A25C0Object::run(void *value)
{
	int *flag = &m_flag;
	*flag = 0;

	int base = (int)value;
	int i;

	for (i = 0; i < m_count; ++i)
	{
		if (m_entries[i] && findImport(i) == -1)
		switch (m_entries[i]->m_kind)
		{
		case 8:
			KIND(Kind8, i)->m_first = findEntry(KIND(Kind8, i)->m_first);
			KIND(Kind8, i)->m_second = findEntry(KIND(Kind8, i)->m_second);
			break;

		case 4:
			{
				Rva008A25C0Kind4Link *link = (Rva008A25C0Kind4Link *)KIND(Kind4, i)->m_link;
				if (link)
				{
					if (link->m_b)
						link->m_b = (void *)((Gen_008A0690 *)this)->bfmeIndexOf(link->m_b);
					if (link->m_d)
						link->m_d = (void *)((Gen_008A0690 *)this)->bfmeIndexOf(link->m_d);
					if (link->m_a)
						link->m_a = (void *)((Gen_008A0690 *)this)->bfmeIndexOf(link->m_a);
					if (link->m_c)
						link->m_c = (void *)((Gen_008A0690 *)this)->bfmeIndexOf(link->m_c);
				}
				SLIDE(KIND(Kind4, i)->m_link);
			}
			break;
		}
	}

	{
	for (int i = 0; i < m_count; ++i)
	{
		if (m_entries[i] && findImport(i) == -1)
		switch (m_entries[i]->m_kind)
		{
		case 5:
		case 9:
			KIND(Kind5, i)->m_object.update(base, flag);
			break;

		case 1:
			((AptFreeIdFn)g_bfmeSlot25VB)(KIND(Kind1, i)->m_resource);
			KIND(Kind1, i)->m_resource = (void *)i;
			break;

		case 4:
			{
				SLIDE(KIND(Kind4, i)->m_offset24);
				SLIDE(KIND(Kind4, i)->m_offset28);
				{
					for (int k = 0; k < KIND(Kind4, i)->m_frameCount; ++k)
						KIND(Kind4, i)->m_frames[k].m_entry = findEntry(KIND(Kind4, i)->m_frames[k].m_entry);
				}
				SLIDE(KIND(Kind4, i)->m_frames);
				{
					for (int k = 0; k < KIND(Kind4, i)->m_pairCount; ++k)
					{
						rva008CC540ZeroThirdForwarder((void *)KIND(Kind4, i)->m_pairs[k].m_value, value, flag);
						SLIDE(KIND(Kind4, i)->m_pairs[k].m_value);
					}
				}
				SLIDE(KIND(Kind4, i)->m_pairs);
			}
			break;

		case 3:
			{
				SLIDE(KIND(Kind3, i)->m_offset08);
				for (int k = 0; k < KIND(Kind3, i)->m_count; ++k)
					KIND(Kind3, i)->m_entries[k] = findEntry(KIND(Kind3, i)->m_entries[k]);
				SLIDE(KIND(Kind3, i)->m_entries);
			}
			break;

		case 6:
			((AptFreeIdFn)g_bfmeSlot18VB)(KIND(Kind6, i)->m_resource);
			KIND(Kind6, i)->m_resource = (void *)i;
			break;

		case 2:
			SLIDE(KIND(Kind2, i)->m_offset34);
			SLIDE(KIND(Kind2, i)->m_offset38);
			break;

		case 7:
			((AptFreeIdFn)g_bfmeSlot22VB)(KIND(Kind6, i)->m_resource);
			KIND(Kind6, i)->m_resource = (void *)i;
			break;

		case 10:
			{
				for (int k = 0; k < KIND(Kind10, i)->m_count; ++k)
				{
					SLIDE(KIND(Kind10, i)->m_items[k].m_offset);
				}
				SLIDE(KIND(Kind10, i)->m_items);
			}
			break;
		}
	}
	}

	for (i = 0; i < m_importCount; ++i)
	{
		m_imports[i].m_handle = RefHandle008958D0();
		m_entries[m_imports[i].m_index] = 0;
	}

	for (i = 0; i < m_count; ++i)
	{
		if (m_entries[i])
		{
			m_entries[i]->m_mark = 0x09876543;
			SLIDE(m_entries[i]);
		}
	}

	SLIDE(m_entries);

	for (i = 0; i < m_importCount; ++i)
	{
		SLIDE(m_imports[i].m_first);
		SLIDE(m_imports[i].m_second);
	}

	for (i = 0; i < m_pairCount; ++i)
	{
		SLIDE(m_pairs[i].m_offset);
	}

	SLIDE(m_imports);
	SLIDE(m_pairs);

	*flag = 0;
}

// ?flush@Rva008A1940Queue@@QAEXXZ
// 008A1940: no stack arguments; ECX queue owner; tail calls 008A07D0.
// 20-byte records and S+00/+08/+30/+38 witnessed by the analyst hub and this body.
// docs/analysis/0x008cf740.md proves hub ECX S plus receiver/function/count.
// Queue fields +00 storage +04 begin +08 end +12B0 capacity match the independently
// landed BfmeThingLN::bfmeClearLN, the tail target 008A07D0.
// First path calls 008CCED0 with stream/value/-1; the cursor return is unused.
// Calls 008A18C0 twice: ECX queue, zero stack args, target plain ret+7F.
// Value flags+04 and descriptor pointer+50; descriptor field+18 gates negative codes.
// Volatile accesses preserve the two independently witnessed flag/packed reloads;
// they are code-generation shaping, not a claim about the original declarations.
// Receiver retention is unconditional; primary-stack retention tests bit30.
// Signed pointer-distance adjustment and 20-byte ring wrap follow retail+0217 onward.
struct Rva008A1940Descriptor { char gap00[0x18]; int field18; };
class Rva008A1940Value {
public:
    virtual void retain();
    virtual void release();
    volatile unsigned flags;
    char gap08[0x48];
    Rva008A1940Descriptor *field50;
    bool permanent() const { return ((flags >> 30) & 1) != 0; }
    bool invalid() const { return ((~(flags >> 15)) & 1) != 0; }
    bool kind19() const {
        unsigned f = flags;
        return (f & 0x3f) == 0x13 && ((unsigned char)~(f >> 15) & 1) == 0;
    }
};
struct Rva008A1940Record {
    int type;
    volatile unsigned packed;
    union { int code; Rva008A1940Value *receiver; } field08;
    union { void **stream; Rva008A1940Value *function; } field0c;
    union { int count; Rva008A1940Value *value; } field10;
};

extern unsigned Rva008A5250LastKey;
// retail global 0x013377D8 (defined in AptInput.cpp); this TU sees it
// through the members it touches.
struct BfmePickWorld1284 { char gap00[0x1268]; Rva008A1940Value *field1268; Rva008A1940Value *get() { return field1268; } };
class AptInteger { public: static AptInteger *Create(int); };
// Retail 0x008CCED0 is the matched Rva008CCED0BytecodeRunner::run (Rva008CCED0BytecodeRunner.cpp).
class Rva008CCED0BytecodeRunner { public: unsigned char *run(void *, void *, int); };

class Rva008CF740Value;

class AptValue;
class Rva008A18C0Holder {
public:
    void clear();
    char m_pad00[0x0c];
    AptValue **m_values;
    int m_count;
};
class Rva008A1940Queue {
public:
    Rva008A1940Record *storage, *begin, *end;
    char gap0c[0x12a4];
    int capacity;
    void flush();
};

void Rva008A1940Queue::flush()
{
    Rva008A1940Record *it = begin;
    while (it != end) {
        Rva008A1940Record *oldEnd = end;
        if (it->type == 0) {
            Rva008A5250LastKey = it->packed;
            Rva008A1940Value *value = it->field10.value;
            if (!value->invalid() && !value->kind19() &&
                (it->field08.code >= 0 || -it->field08.code == value->field50->field18)) {
                ((Rva008CCED0BytecodeRunner *)&Rva01338748State)->run(*it->field0c.stream, value, -1);
                ((BfmeR1226 *)&Rva01338748State)->bfmeLine1226("eActionType == AAT_ACTION");
                reinterpret_cast<Rva008A18C0Holder *>(this)->clear();
            }
        } else if (it->type == 1) {
            Rva008A5250LastKey = it->packed;
            Rva01338748State.retained.pushAlways((AptValue *)it->field08.receiver);
            unsigned key = it->packed;
            if (key && (unsigned char)(key & 3) == 1) {
                unsigned packed = it->packed;
                unsigned selector = packed >> 10;
                int number = packed >> 17;
                selector &= 0x7f;
                if (it->field10.count > 0 && (packed & 0x3fc) == 4 && (selector & 7)) {
                    if (it->field10.count > 1) Rva01338748State.primary.push((AptValue *)g_bfmeHolderBU->get());
                    if (selector == 4) number = -number;
                    Rva01338748State.primary.push((AptValue *)AptInteger::Create(number));
                }
            }
            ((Rva008CF740 *)&Rva01338748State)->run((Rva008CF740Value *)it->field08.receiver,
                (Rva008CF740Value *)it->field0c.function, it->field10.count);
            ((BfmeR1226 *)&Rva01338748State)->bfmeLine1226("eActionType == AAT_FUNCTION");
            Rva01338748State.retained.popAlways();
            Rva01338748State.primary.pop();
        }
        if (Rva01338748State.primary.count > 0) Rva01338748State.primary.pop();
        if (oldEnd > end) it -= oldEnd - end;
        ++it;
        if (it == storage + capacity) it = storage;
    }
    reinterpret_cast<Rva008A18C0Holder *>(this)->clear();
    ((BfmeThingLN *)this)->bfmeClearLN();
}

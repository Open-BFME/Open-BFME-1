#include <string.h>

struct R4Word
{
	const char *m_name;
	int m_value;
};

const R4Word *Rva008D48F0(const char *text, unsigned int length);

class Rva008AD000
{
public:
	unsigned char has(int value);
};

class Rva008ACFC0RegisteredObject
{
public:
	virtual void onRegistered(void) = 0;
};

class Rva008ACFC0PointerRegistry
{
public:
	void add(Rva008ACFC0RegisteredObject *value);
};

// retail global 0x013377D8 (defined in AptInput.cpp); this TU sees it
// through the members it touches.
struct BfmePickWorld1284
{
	char m_padding00[0xA28];
	Rva008AD000 m_members;
	void rva008A18C0();
};

extern BfmePickWorld1284 *g_bfmeHolderBU;
// Member-flag masks for word values 0xC8..0xD9 (.rdata 0x01136808, 18
// entries; 0x01136850 starts a float constant). The body indexes from the
// first word value, so retail's operand is the biased base 0x011364E8.
extern const unsigned int g_bfmeHashMasks008AD350[18] = {
	0x100, 0xFFFFFFFF, 0xFFFFFFFF, 0x2, 0x40, 0x80, 0xFFFFFFFF, 0x1, 0x10,
	0x8, 0x20, 0x400, 0x800, 0x1000, 0x4000, 0x2000, 0xFFFFFFFF, 0x4,
};

struct BfmeHeader008AD350
{
	unsigned short m_refs;
	unsigned short m_length;
	char m_padding04[4];
	char m_text[1];
};

struct BfmeString008AD350
{
	BfmeHeader008AD350 *m_header;
};

class BfmeObject008AD350
{
public:
	void setMember(BfmeString008AD350 *key, void *value, int enabled);

private:
	char m_padding00[0x1C];
	int m_bits : 24;
	int m_tail : 8;
};

void BfmeObject008AD350::setMember(BfmeString008AD350 *key, void *value, int enabled)
{
	const BfmeHeader008AD350 *header = key->m_header;
	const R4Word *word = Rva008D48F0(header->m_text, header->m_length);

	if (word != 0 && word->m_value >= 0xC8)
	{
		unsigned mask = g_bfmeHashMasks008AD350[word->m_value - 0xC8];
		if (enabled != 0)
			m_bits &= ~mask;
		else
			m_bits |= mask;

		if (enabled == 0)
		{
			Rva008AD000 *members = (Rva008AD000 *)((char *)g_bfmeHolderBU + 0xA28);
			if (members->has((int)value) == 0)
				((Rva008ACFC0PointerRegistry *)members)->add((Rva008ACFC0RegisteredObject *)value);
		}
	}
}

// Retail calls Gen_008D2C80::bfmePush (0x008D2C80) from the VJU sequence push;
// bfmePushVJU was a stand-in spelling of that same body, so declare the
// defining owner here and call it through the defining name.
class Gen_008D2C80
{
public:
	void bfmePush(void);
};

class BfmeStackVJU;

// Retail 0x008D2E00 and 0x008D2CC0 use these defining owners.
struct BfmeThingDXH
{
	void bfmeGoDXH(void *a);
};

class BfmeA1210
{
public:
	void bfmePop1210();
};

// Callback cell at VA 0x013378A8, defined once as g_bfmeSlot28VB in
// BfmeOneHundredTwentyThree.cpp (data_rows.csv); cast to this call's shape.
extern void (__cdecl *g_bfmeSlot28VB)();

class BfmeThingVJU
{
public:
	void bfmeGoVJU(BfmeStackVJU *s, int v, void *p);
	int m_bfme00;
	char m_bfmePad[0x14];
	void *m_bfme18;
};

void BfmeThingVJU::bfmeGoVJU(BfmeStackVJU *s, int v, void *p)
{
	if (p)
	{
		((Gen_008D2C80 *)s)->bfmePush();
		((BfmeThingDXH *)s)->bfmeGoDXH(p);
	}
	switch (m_bfme00)
	{
	case 1:
		((void (__cdecl *)(void *, int))g_bfmeSlot28VB)(m_bfme18, v);
		break;
	}
	if (p)
		((BfmeA1210 *)s)->bfmePop1210();
}

class BfmeS1238
{
public:
	BfmeS1238 *bfmeAt1238B(int index);
};

struct Rva008AC190Node
{
	int m_kind;
	unsigned m_unused;
	unsigned m_field8;
	union { int m_childCount; Rva008AC190Node *m_second; float m_float0c; };
	union { Rva008AC190Node **m_children; BfmeS1238 *m_index; };
	union { int m_count14; float m_float14; };
	union { Rva008AC190Node **m_children18; float m_float18; };
	union { unsigned m_limit1c; float m_float1c; };
	int m_limit20;
	unsigned m_align24;
	int m_limit28;
	int m_recordCount;
	union { char *m_records; int m_limit30; };
	int m_limit34;
	char m_pad38[4];
	Rva008AC190Node **m_four;
	int m_count40;
	int m_count44;

	int count008AC190() const;
	Rva008AC190Node *select008AC460(int index);
};
class Rva0089CC10Object
{
public:
	int get() const;
};

int Rva008AC190Node::count008AC190() const
{
	int count = 0;
	if ((unsigned)m_children18 < 0xfffff)
		return count;
	switch (m_kind) {
	case 1:
	case 2:
		break;
	case 3:
		if (m_field8 < 0x10000 || (m_field8 & 3) || m_childCount > 0x10000)
			return 0;
		for (int i = 0; i < m_childCount; ++i) {
			Rva008AC190Node *child = m_children[i];
			if ((unsigned)child < 0x10000 || (m_field8 & 3))
				return 0;
			count += child->count008AC190();
		}
		break;
	case 4:
		if (m_float18 > 20000.0f || m_float0c > 20000.0f ||
		    m_float18 > 20000.0f || m_float14 > 20000.0f ||
		    (int)m_limit1c > 0x20000 || m_limit20 < (int)m_limit1c ||
		    (m_align24 & 3) || m_recordCount > 0x10000 || m_limit34 > 0x1000)
			return 0;
		for (int i = 0; i < m_recordCount; ++i) {
			Rva008AC190Node *child = *(Rva008AC190Node **)(m_records + i * 0x44 + 4);
			if (child)
				count += child->count008AC190();
		}
		if (m_four) {
			if (m_four[0])
				count += m_four[0]->count008AC190();
			if (m_four[1])
				count += m_four[1]->count008AC190();
			if (m_four[2])
				count += m_four[2]->count008AC190();
			if (m_four[3])
				count += m_four[3]->count008AC190();
		}
		break;
	case 5:
		if ((int)m_field8 > 0x2000 || (int)m_field8 < 0 ||
		    ((unsigned)m_children & 3) || ((unsigned)m_childCount & 3))
			return 0;
		if (m_children)
			count = ((Rva0089CC10Object *)m_children)->get();
		break;
	case 8:
		if (m_field8 && m_field8 < 0x10000)
			return 0;
		if (m_second && (unsigned)m_second < 0x10000)
			return 0;
		if ((m_field8 & 3) || ((unsigned)m_second & 3))
			return 0;
		if (m_field8)
			count = ((Rva008AC190Node *)m_field8)->count008AC190();
		if (m_second)
			count += m_second->count008AC190();
		break;
	case 9:
		if ((unsigned)m_children18 < 0x10000 || ((unsigned)m_children18 & 3) ||
		    m_count14 > 0x10000 || m_limit28 > 0x1000 ||
		    m_limit30 > 0x1000 || m_limit1c > 0x8000 ||
		    (unsigned)m_limit20 > 0x8000)
			return 0;
		if ((unsigned)m_children18 <= 0xfffff)
			break;
		for (int i = 0; i < m_count14; ++i) {
			Rva008AC190Node *child = m_children18[i];
			if (this == child)
				break;
			count += child->count008AC190();
		}
		break;
	case 6:
	case 7:
	case 10:
	case 11:
	case 12:
		break;
	default:
		return 0;
	}
	return count;
}

Rva008AC190Node *Rva008AC190Node::select008AC460(int initialIndex)
{
	Rva008AC190Node *node = this;
	int index = initialIndex;
	for (;;) {
		switch (node->m_kind) {
		case 3:
			for (int i = 0; i < node->m_childCount; ++i) {
				int n = node->m_children[i]->count008AC190();
				if (index < n) {
					node = node->m_children[i];
					goto next;
				}
				index -= n;
			}
			return 0;
		case 4:
			for (int i = 0; i < node->m_recordCount; ++i) {
				if (*(Rva008AC190Node **)(node->m_records + i * 0x44 + 4)) {
					int n = (*(Rva008AC190Node **)(node->m_records + i * 0x44 + 4))->count008AC190();
					if (index < n) {
						node = *(Rva008AC190Node **)(node->m_records + i * 0x44 + 4);
						goto next;
					}
					index -= n;
				}
			}
			if (node->m_four) {
				if (node->m_four[0]) {
					int n = node->m_four[0]->count008AC190();
					if (index < n) {
						node = node->m_four[0];
						goto next;
					}
					index -= n;
				}
				if (node->m_four[1]) {
					int n = node->m_four[1]->count008AC190();
					if (index < n) {
						node = node->m_four[1];
						goto next;
					}
				}
				if (node->m_four[2]) {
					int n = node->m_four[2]->count008AC190();
					if (index < n) {
						node = node->m_four[2];
						goto next;
					}
				}
				if (node->m_four[3]) {
					int n = node->m_four[3]->count008AC190();
					if (index < n) {
						node = node->m_four[3];
						goto next;
					}
				}
			}
			return 0;
		case 5:
			return (Rva008AC190Node *)node->m_index->bfmeAt1238B(index);
		case 6:
		case 7:
			return 0;
		case 8:
			if (node->m_field8) {
				int n = ((Rva008AC190Node *)node->m_field8)->count008AC190();
				if (index < n) {
					node = (Rva008AC190Node *)node->m_field8;
					goto next;
				}
			}
			index -= ((Rva008AC190Node *)node->m_field8)->count008AC190();
			if (node->m_second) {
				int n = node->m_second->count008AC190();
				if (index < n) {
					node = node->m_second;
					goto next;
				}
			}
			node->m_second->count008AC190();
			return 0;
		case 9:
			for (int i = 0; i < node->m_count14; ++i) {
				if (node == node->m_children18[i])
					return 0;
				int n = node->m_children18[i]->count008AC190();
				if (index < n) {
					node = node->m_children18[i];
					goto next;
				}
				index -= n;
			}
			return 0;
		default:
			return 0;
		}
next:;
	}
}

// Apt render-emit body, retail 0x008ADBD0 (1452 bytes); identity from the matched
// callers bfmeGo1236 and bfmeTransform1236 in BfmeConv1236.cpp.

struct BfmeStringData3AF0
{
	unsigned short m_refCount;
	unsigned short m_length;
	unsigned short m_capacity;
	unsigned short m_flags;
};

struct BfmeStringPool3AF0
{
	void *m_alloc;
	void (__cdecl *free)(void *storage);
};

class EAStringC { public: class StringDataC; };
extern EAStringC::StringDataC g_rva012D5298Empty;	// shared empty string block 0x012D5298
static inline BfmeStringData3AF0 *sharedEmptyString012D5298()
{
	return (BfmeStringData3AF0 *)&g_rva012D5298Empty;
}
extern BfmeStringPool3AF0 *g_rva01337A30AllocPair;

class Rva8CD130String
{
public:
	Rva8CD130String()
	{
		++sharedEmptyString012D5298()->m_refCount;
		m_data = sharedEmptyString012D5298();
	}

	~Rva8CD130String()
	{
		BfmeStringData3AF0 *data = m_data;
		if (--data->m_refCount == 0)
			g_rva01337A30AllocPair->free(data);
	}

	__forceinline Rva8CD130String &operator=(const Rva8CD130String &other)
	{
		++other.m_data->m_refCount;
		BfmeStringData3AF0 *old = m_data;
		if (--old->m_refCount == 0)
			g_rva01337A30AllocPair->free(old);
		m_data = other.m_data;
		return *this;
	}

	const char *text() const { return (const char *)m_data + 8; }

	BfmeStringData3AF0 *m_data;
};

class Fields00898F60
{
public:
	Rva8CD130String underscoreFields00898F60();
};

class Rva00899770
{
public:
	virtual void addRef(void);
	virtual void release(void);
	enum Type { type1 = 1 };
	int type() const { return m_flags & 0x3f; }
	Type etype() const { return (Type)(m_flags & 0x3f); }
	Rva8CD130String &string()
	{
		int type = m_flags & 0x3f;
		return *(Rva8CD130String *)&((type == 1 ? this : m_indirect)->m_string);
	}

	unsigned m_flags;
	BfmeStringData3AF0 *m_string;
	char m_gap0c[0x14];
	Rva00899770 *m_indirect;
};

class BfmeStrVKI;

// Retail's object at 0x01338748 is `struct Rva008AE770Stack` (Rva00C6DCC0StaticInit.cpp
// defines it), and MSVC 7.1 mangles a global's class type 3V for `class` but 3U for
// `struct`, so this must be spelled `struct` to reference ?Rva008AE770TheStack@@3U...
class AptValue;
struct Rva008AE770Stack
{
public:
	int m_count;
	int m_rva0133874C;
	AptValue **m_rva01338750;
	Rva00899770 *createString(void *value, int unused, BfmeStrVKI *name,
		int one, int another, int zero);
};

extern Rva008AE770Stack Rva008AE770TheStack;

// Opaque Apt emit keys at retail VAs 0x013384C0/0x013384C8: used only by
// address (see targets/game/reverse/identity_evidence/013384c0-key.md and
// 013384c8-key.md), and retail .data holds 0 at both (zero-filled virtual
// tail past raw_end 0x012EE000).
int key013384C0;
int key013384C8;

class BfmeTab1024
{
public:
	int bfmeFind1024(int key);
};

class BfmeSubF1038
{
public:
	void *m_owner;
	void bfmeAdd1038(int a, int b);
};

struct BfmeQ1206
{
	int m_bfme00;
	int m_bfme04;
	int m_bfme08;
	int m_bfme0c;
	int m_bfme10;
	int m_bfme14;
};

extern "C" BfmeQ1206 g_bfmeD1206;

class BfmeA1206
{
public:
	void bfmeGet1206(BfmeQ1206 *out);
};

struct BfmeDataLI
{
	int m_bfmeWords[6];
};

class BfmeItemLI
{
public:
	virtual void bfmeDoLI(void) = 0;
};

class BfmeThingLI
{
public:
	void bfmeAddLI(BfmeItemLI *item, const BfmeDataLI *data);
};

// retail 0x013377D8; defining spelling (AptInput.cpp), declared
// incomplete here because only the pointer value is cast and passed on.
struct BfmePickWorld1284;

class Gen_008D2B50 { public: void bfmePush(void); };
class Gen_008D2B80 { public: void bfmePop(void); };

struct BfmeS1209
{
	float m_bfme00[8];
};

class BfmeA1209 { public: void bfmeOp1209(const BfmeS1209 *a); };

class Rva008A0F20Header
{
public:
	int isKind0C(void) const;
	int isKind11(void) const;
};

extern void (*g_bfmeSlot27VB)(void);
extern void (*g_bfmeSlot28VB)(void);
typedef void (__cdecl *RvaEmitAlpha1236)(void *);
typedef void (__cdecl *RvaEmitRender1236)(void *, void *);

extern void (*g_bfmeSlot16VB)(void);
extern void (*g_bfmeSlot29VB)(void);
// VA 0x012D5598: the Apt text-handle sentinel. Each retail absolute reference
// (0x008AD922, 0x008AD951, 0x008ADBA2, 0x008ADE6A, 0x008BE4DA) compares a
// handle with its address or stores the address; none reads it. Retail .data
// holds 0xFF there. Open BFME 2 defines its twin as char g_00DDC2E0 = -1.
char g_bfmeSpecialBlock1286 = -1;

struct RvaEmitShape1236
{
	int m_kind;
	char m_gap04[0x14];
	void *m_value;
};

static __forceinline void renderShape(RvaEmitShape1236 *shape, void *c)
{
	switch (shape->m_kind)
	{
	case 1:
		((RvaEmitRender1236)g_bfmeSlot28VB)(shape->m_value, c);
		break;
	}
}

struct RvaEmitFont1236
{
	char m_gap00[0x10];
	RvaEmitShape1236 **m_shapes;
};

struct RvaEmitFontTable1236
{
	char m_gap00[0x18];
	RvaEmitFont1236 **m_fonts;
};

struct RvaEmitGlyph1236
{
	short m_index;
	short m_advance;
};

struct RvaEmitRecord1236
{
	int m_font;
	BfmeS1209 m_color;
	float m_x;
	float m_y;
	float m_scale;
	int m_count;
	RvaEmitGlyph1236 *m_glyphs;
};

struct RvaEmitSequence1236
{
	char m_gap00[4];
	RvaEmitFontTable1236 *m_fontTable;
	RvaEmitShape1236 *m_ref08;
	RvaEmitShape1236 *m_ref0c;
	char m_gap10[8];
	BfmeQ1206 m_matrix;
	int m_count;
	RvaEmitRecord1236 *m_records;
};

struct RvaEmitTail1236
{
	char m_gap00[0x0c];
	RvaEmitShape1236 *m_ref0c;
};

struct RvaEmitContext1236
{
	char m_gap00[0x50];
	RvaEmitTail1236 *m_tail;
};

struct RvaEmitOwnerTable1236
{
	char m_gap00[0x58];
	RvaEmitContext1236 *m_context;
};

struct RvaEmitState1236
{
	char m_gap00[0x0c];
	RvaEmitSequence1236 *m_sequence;
	BfmeTab1024 *m_table;
	int m_bfme14;
	float m_alpha;
	unsigned m_bits;
	BfmeSubF1038 m_bfme20;
	BfmeSubF1038 m_bfme24;

	Rva00899770 *getValue(void)
	{
		return m_table != 0 ? (Rva00899770 *)m_table->bfmeFind1024((int)&key013384C8) : 0;
	}
};

struct RvaEmitLerp1236
{
	char m_gap00[0x2c];
	float m_factor;
};

class BfmeB1236 : public Rva00899770
{
public:
	void bfmeEmit1236(void *a, int unused, void *c);

	char m_gap24[0x24];
	RvaEmitLerp1236 *m_bfme48;
	void *m_bfme4c;
	RvaEmitState1236 *m_bfme50;
};

typedef void (__cdecl *RvaEmitSink1236)(const char *, const char *, void *, const char *);
typedef void (__cdecl *RvaEmitNotify1236)(void *, void *);

void BfmeB1236::bfmeEmit1236(void *a, int unused, void *c)
{
	RvaEmitLerp1236 *lerp = m_bfme48;
	if (lerp != 0 && lerp->m_factor < 0.5f)
		return;

	if (((m_flags & 0x3f) == 0x0d && !((unsigned char)~(m_flags >> 15) & 1)) ||
		((m_flags & 0x3f) == 0x12 && !((unsigned char)~(m_flags >> 15) & 1)))
	{
		RvaEmitState1236 *state = m_bfme50;
		if ((state->m_bits & 0x0c000000) == 0)
		{
			if (state->getValue() != 0)
				state->m_bits = (state->m_bits & 0xf7ffffff) | 0x04000000;
			else
				state->m_bits = (state->m_bits & 0xfbffffff) | 0x08000000;
		}
		if ((state->m_bits & 0x0c000000) == 0x04000000)
		{
			Rva00899770 *found = state->getValue();
			RvaEmitContext1236 *context =
				((RvaEmitOwnerTable1236 *)*(void **)state->m_bfme24.m_owner)->m_context;
			if (context == 0)
				return;
			Rva00899770 *created = Rva008AE770TheStack.createString(
				this, 0, (BfmeStrVKI *)&key013384C0, 1, 1, 0);
			created->addRef();
			Rva8CD130String name;
			name = ((Fields00898F60 *)this)->underscoreFields00898F60();
			RvaEmitTail1236 *tail = context->m_tail;
			((RvaEmitSink1236)g_bfmeSlot29VB)(found->string().text(), created->string().text(),
				tail->m_ref0c->m_value, name.text());
			created->release();
		}
		else
			state->m_bfme24.bfmeAdd1038((int)a, (int)c);
		return;
	}

	if ((m_flags & 0x3f) == 0x0e && !((unsigned char)~(m_flags >> 15) & 1))
	{
		BfmeQ1206 data;
		((BfmeA1206 *)a)->bfmeGet1206(&data);
		((BfmeThingLI *)(void *)g_bfmeHolderBU)->bfmeAddLI((BfmeItemLI *)this, (const BfmeDataLI *)&data);
		m_bfme50->m_bfme20.bfmeAdd1038((int)a, (int)c);
		return;
	}

	if ((m_flags & 0x3f) == 0x0f && !((unsigned char)~(m_flags >> 15) & 1))
	{
		RvaEmitState1236 *state = m_bfme50;
		if (state->m_bfme20.m_owner != 0 && state->m_bfme20.m_owner != &g_bfmeSpecialBlock1286)
			((RvaEmitNotify1236)g_bfmeSlot16VB)(state->m_bfme20.m_owner, c);
		return;
	}

	if ((m_flags & 0x3f) == 0x10 && !((unsigned char)~(m_flags >> 15) & 1))
	{
		RvaEmitState1236 *state = m_bfme50;
		((Gen_008D2C80 *)a)->bfmePush();
		((BfmeThingDXH *)a)->bfmeGoDXH(&state->m_sequence->m_matrix);
		BfmeQ1206 matrix = g_bfmeD1206;
		float lastX = -100000000.0f;
		float lastY = -100000000.0f;
		float advance = 0.0f;
		for (int i = 0; i < state->m_sequence->m_count; ++i)
		{
			((Gen_008D2B50 *)a)->bfmePush();
			((BfmeA1209 *)a)->bfmeOp1209(&state->m_sequence->m_records[i].m_color);
			RvaEmitFont1236 *font =
				state->m_sequence->m_fontTable->m_fonts[state->m_sequence->m_records[i].m_font];
			if (lastX != state->m_sequence->m_records[i].m_x ||
				lastY != state->m_sequence->m_records[i].m_y)
				advance = 0.0f;
			lastX = state->m_sequence->m_records[i].m_x;
			lastY = state->m_sequence->m_records[i].m_y;
			float scale = state->m_sequence->m_records[i].m_scale;
			for (int j = 0; j < state->m_sequence->m_records[i].m_count; ++j)
			{
				*(float *)&matrix.m_bfme10 = advance + lastX;
				*(float *)&matrix.m_bfme14 = lastY;
				*(float *)&matrix.m_bfme00 = scale;
				*(float *)&matrix.m_bfme0c = scale;
				RvaEmitGlyph1236 *glyph = &state->m_sequence->m_records[i].m_glyphs[j];
				RvaEmitShape1236 *shape = font->m_shapes[glyph->m_index];
				((Gen_008D2C80 *)a)->bfmePush();
				((BfmeThingDXH *)a)->bfmeGoDXH(&matrix);
				renderShape(shape, c);
				((BfmeA1210 *)a)->bfmePop1210();
				advance += (float)glyph->m_advance * 0.05f;
			}
			((Gen_008D2B80 *)a)->bfmePop();
		}
		((BfmeA1210 *)a)->bfmePop1210();
		return;
	}

	if ((unsigned char)((Rva008A0F20Header *)this)->isKind11())
	{
		RvaEmitState1236 *state = m_bfme50;
		((Gen_008D2B50 *)a)->bfmePush();
		*(float *)a = 1.0f - state->m_alpha;
		((RvaEmitAlpha1236)g_bfmeSlot27VB)(a);
		RvaEmitShape1236 *first = state->m_sequence->m_ref08;
		renderShape(first, c);
		*(float *)a = state->m_alpha;
		((RvaEmitAlpha1236)g_bfmeSlot27VB)(a);
		RvaEmitShape1236 *second = state->m_sequence->m_ref0c;
		renderShape(second, c);
		((Gen_008D2B80 *)a)->bfmePop();
		return;
	}

	if ((unsigned char)((Rva008A0F20Header *)this)->isKind0C())
	{
		RvaEmitShape1236 *shape = (RvaEmitShape1236 *)m_bfme50->m_sequence;
		renderShape(shape, c);
	}
}

// Retail calls Gen_008D2C80::bfmePush (0x008D2C80) here; bfmePushXS was a
// stand-in spelling of that body, so declare the defining owner and use it.

class AssetManagerImpl
{
public:
	void bfmeApplyXS(void *what, void *sub);
};

class BfmeOwnerXS
{
public:
	void bfmeRunXS(AssetManagerImpl *thing, void *what, void *flag);

	int m_bfmeModeXS;
	unsigned char m_bfmePadXS[4];
	unsigned char m_bfmeSubXS[4];
};

void BfmeOwnerXS::bfmeRunXS(AssetManagerImpl *thing, void *what, void *flag)
{
	if (flag != 0)
	{
		((Gen_008D2C80 *)thing)->bfmePush();
		((BfmeThingDXH *)thing)->bfmeGoDXH(flag);
	}

	switch (m_bfmeModeXS)
	{
	case 1:
		thing->bfmeApplyXS(what, m_bfmeSubXS);
		break;
	case 10:
		thing->bfmeApplyXS(what, m_bfmeSubXS);
		break;
	}

	if (flag != 0)
		((BfmeA1210 *)thing)->bfmePop1210();
}

struct Rva8BB1A0Bounds
{
	float left;
	float top;
	float right;
	float bottom;
};

class BfmeQ1235;
class BfmeN1235
{
public:
	void bfmeInitEmpty1235(Rva8BB1A0Bounds *bounds);
	void bfmeDo1235(void *a, void *b);
	unsigned m_bfme00;
	unsigned m_bfme04;
	char m_bfmePad08[0x50 - 0x08];
	BfmeQ1235 *m_bfme50;
	char m_bfmePad54[4];
	BfmeN1235 *m_bfme58;
};

extern int g_bfmeB1038;

void BfmeN1235::bfmeInitEmpty1235(Rva8BB1A0Bounds *bounds)
{
	unsigned *u = (unsigned *)bounds;
	unsigned neg = 0xCE6E6B28u;
	u[0] = 0x4E6E6B28u;
	u[2] = neg;
	u[3] = neg;
	u[1] = 0x4E6E6B28u;
	void *arg = (void *)g_bfmeB1038;
	bfmeDo1235(arg, bounds);
}

// ?method@Rva008AD8F0@@QAEXPAX@Z
// Retail 008AD8F0: complete 603-byte ECX receiver plus one pointer argument; RET4 at +258.
// RVA 008AD8F0 (603 B): lays out an Apt text binding through an inline binding method
// that takes the character and binding source as parameters and fills the 0x70-byte
// host layout request, and re-anchors the character for centred and right alignment.

// Retail 0x012D5298 is ?g_rva012D5298Empty@@3VStringDataC@EAStringC@@A
// (data_rows.csv, Common/Data/Rva012D5298.cpp); g_bfmeDefaultString1284 was only a pin.

extern EAStringC::StringDataC g_rva012D5298Empty;
#define g_bfmeDefaultString1284 ( *(BfmeStringData3AF0 *)&g_rva012D5298Empty )

class BfmeStrVKI {
public:
    __forceinline BfmeStrVKI() : m_data(sharedEmptyString012D5298()) { ++sharedEmptyString012D5298()->m_refCount; }
    __forceinline ~BfmeStrVKI() {
        BfmeStringData3AF0 *old = m_data;
        if (--old->m_refCount == 0) g_rva01337A30AllocPair->free(old);
    }
    __forceinline BfmeStrVKI &operator=(const BfmeStrVKI &source) {
        ++source.m_data->m_refCount;
        BfmeStringData3AF0 *old = m_data;
        if (--old->m_refCount == 0) g_rva01337A30AllocPair->free(old);
        m_data = source.m_data;
        return *this;
    }
    __forceinline bool operator==(const BfmeStrVKI &other) const {
        unsigned length = m_data->m_length;
        return length == other.m_data->m_length &&
            (m_data == other.m_data || memcmp(text(), other.text(), length) == 0);
    }
    __forceinline const char *text() const { return (const char *)m_data + 8; }
    BfmeStringData3AF0 *m_data;
};

class Rva8CD130Value;

struct Rva008AD8F0Source {
    char m_gap00[0x18];
    int m_index18;
    char m_gap1c[0x2c - 0x1c];
    int m_2c;
    int m_30;
};

struct Rva008AD8F0Owner {
    BfmeStrVKI m_string00;
    char m_gap04[4];
    int m_08;
    char m_gap0c[4];
    int m_rect[4];
};

struct Rva008AD8F0Handle;
extern char g_bfmeSpecialBlock1286;

class Rva008AD750StringBinding {
public:
    void refresh(Rva8CD130Value *scope);
    bool layout(class Rva008AD8F0 *character, Rva008AD8F0Source *source, void *a);
    char m_gap00[0x0c];
    Rva008AD8F0Source *m_source0c;
    char m_gap10[8];
    BfmeStrVKI m_string18;
    BfmeStrVKI m_string1c;
    Rva008AD8F0Handle *m_handle20;
    int m_fallback24;
    int m_28;
    int m_2c;
    int m_30;
    int m_34;
    int m_mode38;
    int m_3c;
    char m_gap40[4];
    int m_44;
    int m_48;
    int m_4c;
    float m_left50, m_top54, m_right58, m_bottom5c;
    int m_60;
    int m_index64;
    Rva008AD8F0Owner *m_owner68;
    unsigned m_flags6c;
    char m_gap70[4];
    unsigned m_flags74;
};

// The request the host layout callback fills in.
struct BfmeApplyRecord1236 {
    const char *m_text;
    float m_left, m_top, m_right, m_bottom;
    int m_14;
    int m_mode;
    int m_1c;
    int m_20;
    int m_sourceA;
    int m_sourceB;
    int m_2c;
    int m_30;
    int m_34;
    int m_flagBit2;
    int m_flagBit1;
    int m_40;
    int m_44;
    int m_60;
    int m_2cCopy;
    int m_50;
    const char *m_string;
    unsigned m_flags;
    Rva008AD8F0Handle *m_handle;
    int m_ownerRect[4];
};

// VA 0x01337874 is the handler slot g_bfmeSlot15VB that bfmeInstallHandlersVB
// fills (data_rows.csv); retail calls it here as free(handle, flags).
extern void (*g_bfmeSlot15VB)(void);
extern void (*g_bfmeSlot14VB)(void);
typedef Rva008AD8F0Handle *(__cdecl *Rva008AD8F0LayoutCallback)(BfmeApplyRecord1236 *request);

struct Rva008AD8F0Entry { char m_gap00[8]; const char *m_text08; };
struct Rva008AD8F0Table { char m_gap00[0x10]; Rva008AD8F0Entry **m_entries; };
struct BfmeApplyMap1236 { char m_gap00[4]; char *m_base04; };
struct BfmeApplyNode1236 { char m_gap00[0x0c]; BfmeApplyMap1236 *m_movie; };
struct BfmeApplyArgument1236 { char m_gap00[0x50]; BfmeApplyNode1236 *m_node; };

class BfmeSlotState1289 {
public:
    void bfmeSetAxis1289(int axis, float value, int enabled);
};

class Rva008AD8F0 {
public:
    void method(void *a);
    char m_gap00[0x20];
    float m_position20;
    char m_gap24[0x50 - 0x24];
    Rva008AD750StringBinding *m_binding50;
};

// ?layout@Rva008AD750StringBinding@@QAEXPAVRva008AD8F0@@PAURva008AD8F0Source@@PAX@Z absent-from-retail
__forceinline bool Rva008AD750StringBinding::layout(Rva008AD8F0 *character, Rva008AD8F0Source *source, void *a)
{
    refresh((Rva8CD130Value *)a);
    if (m_flags6c & 1)
        return false;
    if (m_handle20 && m_handle20 != reinterpret_cast<Rva008AD8F0Handle *>(&g_bfmeSpecialBlock1286))
        ((void (__cdecl *)(void *, int))g_bfmeSlot15VB)(m_handle20, m_flags6c);

    char *movieText = ((BfmeApplyArgument1236 *)a)->m_node->m_movie->m_base04 + 8;
    BfmeStringData3AF0 *string = m_string18.m_data;
    if (string == &g_bfmeDefaultString1284) {
        m_handle20 = reinterpret_cast<Rva008AD8F0Handle *>(&g_bfmeSpecialBlock1286);
        if (m_mode38 != 3) {
            m_right58 = m_left50 + 4.0f;
            m_bottom5c = m_top54 + 4.0f;
        }
        m_44 = 0;
        m_48 = 0;
        return true;
    }

    BfmeApplyRecord1236 request;
    request.m_sourceA = source->m_2c;
    request.m_sourceB = source->m_30;
    request.m_14 = m_3c;
    request.m_mode = m_mode38;
    Rva008AD8F0Owner *owner = m_owner68;
    request.m_60 = m_60;
    if (owner && owner->m_08 != -1)
        request.m_2c = owner->m_08;
    else
        request.m_2c = m_fallback24;
    request.m_2cCopy = m_2c;
    if (owner && owner->m_string00.m_data != &g_bfmeDefaultString1284)
        request.m_text = owner->m_string00.text();
    else if (source->m_index18 >= 0)
        request.m_text = ((Rva008AD8F0Table *)movieText)->m_entries[m_index64]->m_text08;
    else
        request.m_text = 0;
    request.m_left = m_left50;
    request.m_right = m_right58;
    request.m_top = m_top54;
    request.m_bottom = m_bottom5c;
    request.m_30 = m_30;
    request.m_34 = m_34;
    request.m_string = (const char *)(string + 1);
    unsigned styleFlags = m_flags74;
    request.m_flagBit2 = (styleFlags >> 2) & 1;
    request.m_flagBit1 = (styleFlags >> 1) & 1;
    request.m_flags = m_flags6c;
    request.m_handle = m_handle20;
    if (!owner) {
        request.m_ownerRect[0] = 0;
        request.m_ownerRect[1] = -1;
        request.m_ownerRect[2] = -1;
        request.m_ownerRect[3] = -1;
    } else {
        request.m_ownerRect[0] = owner->m_rect[0];
        request.m_ownerRect[1] = owner->m_rect[1];
        request.m_ownerRect[2] = owner->m_rect[2];
        request.m_ownerRect[3] = owner->m_rect[3];
    }
    m_handle20 = ((Rva008AD8F0LayoutCallback)g_bfmeSlot14VB)(&request);

    int mode = m_mode38;
    if (mode != 3) {
        float oldWidth = m_right58 - m_left50;
        float newWidth = request.m_right - request.m_left;
        if (mode == 2)
            ((BfmeSlotState1289 *)character)->bfmeSetAxis1289(0, character->m_position20 - (newWidth - oldWidth) * 0.5f, 1);
        else if (mode == 1)
            ((BfmeSlotState1289 *)character)->bfmeSetAxis1289(0, oldWidth + character->m_position20 - newWidth, 1);
    }
    m_left50 = request.m_left;
    m_right58 = request.m_right;
    m_top54 = request.m_top;
    m_bottom5c = request.m_bottom;
    int lines = request.m_1c;
    m_28 = lines;
    if (m_2c > lines)
        m_2c = lines;
    m_44 = request.m_40;
    m_48 = request.m_44;
    m_4c = request.m_20;
    return true;
}

// ?method@Rva008AD8F0@@QAEXPAX@Z
void Rva008AD8F0::method(void *a)
{
    Rva008AD750StringBinding *binding = m_binding50;
    // Keep the dirty-flag store at the caller join; early clean returns preserve all flag bits.
    if (binding->layout(this, binding->m_source0c, a))
        binding->m_flags6c = 1;
}

struct BfmeM1208
{
	float m_bfme00;
	float m_bfme04;
	float m_bfme08;
	float m_bfme0c;
	float m_bfme10;
	float m_bfme14;
};

void bfmeMul1208(const BfmeM1208 *a, const BfmeM1208 *b, BfmeM1208 *out);

struct BfmeNode008AE2E0
{
	char m_padding00[0x10];
	char m_transform[0x18];
	char m_padding28[0x24];
	BfmeNode008AE2E0 *m_next;
};

// Retail calls Gen_008D2C80::bfmePush (0x008D2C80) on this stack; the mark
// step was a stand-in spelling of that same body.

struct BfmeQ1210
{
	int m_bfme00, m_bfme04, m_bfme08, m_bfme0c, m_bfme10, m_bfme14;
};

class BfmeSubDXH
{
	unsigned char m_bfmeHead[4];
};

class BfmeA1236
{
public:
	void bfmeSet1236(void *value);
	void bfmePop1236(void);
};

class Rva8BB1A0BoundsSource
{
public:
	void getBounds(Rva8BB1A0Bounds *bounds);

private:
	char m_padding00[0x4C];
	BfmeNode008AE2E0 *m_node;
};

// Retail 0x01337A04: use the existing data owner; retain the local pointee view.

void Rva8BB1A0BoundsSource::getBounds(Rva8BB1A0Bounds *bounds)
{
	int v00 = g_bfmeD1206.m_bfme00;
	int v08 = g_bfmeD1206.m_bfme08;
	int v04 = g_bfmeD1206.m_bfme04;
	BfmeQ1206 local;
	int v0c = g_bfmeD1206.m_bfme0c;
	int v10 = g_bfmeD1206.m_bfme10;
	int v14 = g_bfmeD1206.m_bfme14;
	local.m_bfme00 = v00;
	local.m_bfme04 = v04;
	local.m_bfme08 = v08;
	local.m_bfme0c = v0c;
	local.m_bfme10 = v10;
	local.m_bfme14 = v14;

	for (BfmeNode008AE2E0 *node = m_node; node; node = node->m_next)
		bfmeMul1208((BfmeM1208 *)&local, (BfmeM1208 *)&node->m_transform, (BfmeM1208 *)&local);

	((Gen_008D2C80 *)reinterpret_cast<BfmeA1236 *>(g_bfmeB1038))->bfmePush();
	reinterpret_cast<BfmeThingDXH *>(g_bfmeB1038)->bfmeGoDXH(&local);

	unsigned *u = (unsigned *)bounds;
	u[2] = 0xCE6E6B28;
	u[3] = 0xCE6E6B28;
	u[0] = 0x4E6E6B28;
	u[1] = 0x4E6E6B28;

	((BfmeN1235 *)this)->bfmeDo1235((void *)g_bfmeB1038, bounds);
	reinterpret_cast<BfmeA1210 *>(g_bfmeB1038)->bfmePop1210();
}

class AptValue
{
public:
	float toNumber();
	int toInteger() const;

	void *m_vtable;
	unsigned int m_flags;
};

class Rva8CD130Value : public AptValue {
public:
    void getName(Rva8CD130String *output);
    __forceinline bool undefined() const { return (~(m_flags >> 15) & 1) != 0; }
    __forceinline bool isType(unsigned type) const { return (m_flags & 0x3f) == type && !undefined(); }

    char m_gap08[8];
    float m_unknown10;
    char m_gap14[8];
    float m_unknown1c;
    char m_gap20[0x2c];
    Rva8CD130Value *m_unknown4c;
};

class BfmeSubmitter1283
{
	public:
	void bfmeSubmit1283(int a1, int a2, int a3, int a4, int a5, int a6, int a7,
		float *colors, int a9, int a10, int a11, int zero);
};

struct Rva008AE490SubmitContainer
{
	char m_padding00[0x24];
	BfmeSubmitter1283 m_submitter;
};

struct Rva008AE490Context
{
	char m_padding00[0x50];
	Rva008AE490SubmitContainer *m_submitContainer;
};

class BfmeNode1220
{
public:
	int bfmeTest1220(int *value, int zero);
};

// retail global 0x013377D8 (defined in AptInput.cpp); this TU sees it
// through the members it touches.

struct BfmeLookupString008ACCF0;
struct BfmeLookupObject008ACCF0;
// Root scratch: typed calls through existing generated ILT/body rows; no
// helper identity or new pin is claimed.
// Retail 0x008ACCF0 (BfmeLookup008ACCF0.cpp), called directly.
int bfmeLookup008ACCF0(BfmeLookupObject008ACCF0 *object, BfmeLookupString008ACCF0 *key, unsigned char include);
extern void d_008a18c0(void);

extern AptValue *g_bfmeFallbackDB;

int rva008AE490(void *context, int value)
{
	Rva8CD130Value *top = (Rva8CD130Value *)Rva008AE770TheStack.m_rva01338750[Rva008AE770TheStack.m_count - 1];
	Rva8CD130Value *third = (Rva8CD130Value *)Rva008AE770TheStack.m_rva01338750[Rva008AE770TheStack.m_count - 3];
	Rva8CD130Value *fourth;
	Rva8CD130Value *second = (Rva8CD130Value *)Rva008AE770TheStack.m_rva01338750[Rva008AE770TheStack.m_count - 2];
	if (value >= 4)
		fourth = (Rva8CD130Value *)Rva008AE770TheStack.m_rva01338750[Rva008AE770TheStack.m_count - 4];
	else
		fourth = 0;
	Rva8CD130String name;
	top->getName(&name);
	int lookup;
	lookup = bfmeLookup008ACCF0((BfmeLookupObject008ACCF0 *)context,
		(BfmeLookupString008ACCF0 *)&name, 1);
	if (lookup != 0)
	{
		Rva8CD130String secondName;
		second->getName(&secondName);
		Rva008AE490SubmitContainer *submitContainer =
			reinterpret_cast<Rva008AE490Context *>(context)->m_submitContainer;
		submitContainer->m_submitter.bfmeSubmit1283(
			0, third->toInteger() + 0x4000, lookup,
			reinterpret_cast<int>(&secondName), reinterpret_cast<int>(context), 1, -1,
			0, 0, 0, 0, reinterpret_cast<int>(fourth));
		{
			typedef void (BfmePickWorld1284::*HolderThunk)();
			union
			{
				void (*raw)(void);
				HolderThunk member;
			} thunk;
			thunk.raw = d_008a18c0;
			(g_bfmeHolderBU->*thunk.member)();
		}
		int result = reinterpret_cast<BfmeNode1220 *>(context)->bfmeTest1220(
			reinterpret_cast<int *>(&secondName), 0);
		return result;
	}
	return reinterpret_cast<int>(g_bfmeFallbackDB);
}

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:?d_008a18c0@@YAXXZ=?clear@Rva008A18C0Holder@@QAEXXZ")

class BfmeQuery1279 { public: void bfmeQuery1279(void*,int,void**,void**); };

class BfmeRef008A4B20;
class BfmePtrTable64_008A4B20 { public: void add(BfmeRef008A4B20*); };
class Rva008ACFC0RegisteredObject;

struct BfmePickWorld1284;			// retail 0x013377D8 global, defined in AptInput.cpp
extern unsigned char g_bfmeDispatchEnabled1281;
extern unsigned char flag0133781D;
struct Item008AE7C0 { int m_f0; };
struct Array008AE7C0 { int m_f0,m_f4,m_f8,m_fC; Item008AE7C0 **m_f10; };
struct Data008AE7C0 { int m_f0,m_f4; Array008AE7C0 m_f8; Array008AE7C0 *array() { return &m_f8; } };
struct Link008AE7C0 { int m_f0; Data008AE7C0 *m_f4; };
struct State008AE7C0 {
 int m_f0,m_f4,m_f8; Link008AE7C0 *m_fC;
 int m_f10,m_f14,m_f18,m_f1C,m_f20; BfmeQuery1279 *m_f24;
 int m_f28,m_f2C,m_f30,m_f34,m_f38,m_f3C,m_f40,m_f44,m_f48,m_f4C;
 float m_f50,m_f54,m_f58,m_f5C,m_f60;
 int m_f64,m_f68,m_f6C,m_f70,m_f74;
};
struct Owner008AE7C0 {
 State008AE7C0 *state() { return m_f50; }
 int m_f0; union { unsigned m_flags; struct { unsigned m_type:6; unsigned rest:26; }; };
 char pad08[0x48]; State008AE7C0 *m_f50;
};
struct Node008AE7C0 {
 int m_f0; Data008AE7C0 *m_f4; float m_f8,m_fC,m_f10,m_f14;
 int m_f18,m_f1C,m_f20; float m_f24; int m_f28,m_f2C,m_f30;
 char *m_f34,*m_f38; int m_f3C;
};

extern void *(__cdecl *Rva008C5D70Alloc)(unsigned);
AptValue *aptCreateChannels008AE7C0(Owner008AE7C0 *self,int argc) {
 if(argc!=6) return g_bfmeFallbackDB;
 Rva8CD130Value *v=(Rva8CD130Value*)Rva008AE770TheStack.m_rva01338750[Rva008AE770TheStack.m_count-1];
 AptValue *v2=Rva008AE770TheStack.m_rva01338750[Rva008AE770TheStack.m_count-2];
 AptValue *v3=Rva008AE770TheStack.m_rva01338750[Rva008AE770TheStack.m_count-3];
 AptValue *v4=Rva008AE770TheStack.m_rva01338750[Rva008AE770TheStack.m_count-4];
 AptValue *v5=Rva008AE770TheStack.m_rva01338750[Rva008AE770TheStack.m_count-5];
 AptValue *v6=Rva008AE770TheStack.m_rva01338750[Rva008AE770TheStack.m_count-6];
 int key=v2->toInteger();
 float x=v3->toNumber(); float y=v4->toNumber();
 float width=v5->toNumber(); float height=v6->toNumber();
 Rva8CD130String text; v->getName(&text);
 Node008AE7C0 *node=(Node008AE7C0*)Rva008C5D70Alloc(0x40);
 node->m_f0=2; node->m_f8=0; node->m_fC=0;
 node->m_f10=width; node->m_f14=height;
 node->m_f1C=0; node->m_f20=0; node->m_f24=12.0f;
 node->m_f28=0; node->m_f2C=0; node->m_f30=0;
 node->m_f34=(char*)Rva008C5D70Alloc(1); node->m_f38=(char*)Rva008C5D70Alloc(1);
 *node->m_f34=0; *node->m_f38=0; node->m_f18=-1;
 { Link008AE7C0 *link=self->m_f50->m_fC;
 node->m_f4=link->m_f4; }
 State008AE7C0 *loopState=self->m_f50;
 Array008AE7C0 *array=loopState->m_fC->m_f4->array();
 for(int i=0;i<array->m_fC;++i) { if(array->m_f10[i]->m_f0==3) { node->m_f18=i; break; } }
 int index=key+0x4000;
 ((BfmeSubmitter1283*)&self->state()->m_f24)->bfmeSubmit1283(0,index,(int)node,(int)&text,(int)self,1,-1,0,0,0,0,0);
 Owner008AE7C0 *result=0; void *previous=0;
 State008AE7C0 *state=self->m_f50;
 state->m_f24->bfmeQuery1279((void*)index,(int)&text,&previous,(void**)&result);
 if(result->m_type==0xf && !((unsigned char)~(result->m_flags>>15)&1)) {
  State008AE7C0 *s=result->m_f50;
  s->m_f74=(s->m_f74&~6)|1;
  s->m_f34=0xff000000; s->m_f30=-1;
  s->m_f5C=node->m_f14; s->m_f50=node->m_f8; s->m_f58=node->m_f10; s->m_f54=node->m_fC;
  s->m_f44=0; s->m_f48=0; s->m_f24=0; s->m_f60=12.0f;
  s->m_f3C=node->m_f1C; s->m_f64=node->m_f18; s->m_f6C=6;
  ((BfmeSlotState1289*)result)->bfmeSetAxis1289(0,x,0);
  ((BfmeSlotState1289*)result)->bfmeSetAxis1289(1,y,0);
  if(g_bfmeDispatchEnabled1281 && flag0133781D) {
   ((BfmePtrTable64_008A4B20*)((char *)g_bfmeHolderBU+0x924))->add((BfmeRef008A4B20*)result);
   ((Rva008ACFC0PointerRegistry*)((char *)g_bfmeHolderBU+0xa28))->add((Rva008ACFC0RegisteredObject*)result);
  }
 }
 return g_bfmeFallbackDB;
}

class AptInteger : public AptValue
{
public:
	static AptInteger *Create(int value);
};

class BfmeQ1235
{
public:
	int m_bfme00;
	int m_bfme04;
};

typedef void (*BfmeProcVB)(void);
typedef int (__cdecl *Rva008AEEC0PointTest)(float x, float y, BfmeN1235 *owner);

// The array pointer at VA 0x01338750 is offset 8 of the existing stack
// object at VA 0x01338748, also used by the channel creation handler at 008AE7C0.
extern BfmeProcVB g_bfmeSlot30VB;

AptValue *__cdecl Rva008AEEC0(BfmeN1235 *owner, int count)
{
	if (count == 1)
	{
		AptValue *value = (*reinterpret_cast<AptValue **>(4 * (Rva008AE770TheStack.m_count - 1) + reinterpret_cast<unsigned int>(Rva008AE770TheStack.m_rva01338750)));
		int type = value->m_flags & 0x3f;
		if (type >= 0xc && type <= 0x13)
		{
			Rva8BB1A0Bounds mine;
			mine.left = 1.0e9f;
			mine.right = -1.0e9f;
			mine.bottom = -1.0e9f;
			mine.top = 1.0e9f;
			owner->bfmeDo1235((void *)g_bfmeB1038, &mine);

			Rva8BB1A0Bounds other;
			other.left = 1.0e9f;
			other.right = -1.0e9f;
			other.bottom = -1.0e9f;
			other.top = 1.0e9f;
			((BfmeN1235 *)value)->bfmeDo1235((void *)g_bfmeB1038, &other);

			if (other.left <= mine.right && other.right >= mine.left
				&& other.bottom >= mine.top && other.top <= mine.bottom)
				return AptInteger::Create(1);
		}
	}
	else if (count > 1)
	{
		float x = (*reinterpret_cast<AptValue **>(4 * (Rva008AE770TheStack.m_count - 1) + reinterpret_cast<unsigned int>(Rva008AE770TheStack.m_rva01338750)))->toNumber();
		float y = (*reinterpret_cast<AptValue **>(4 * (Rva008AE770TheStack.m_count - 2) + reinterpret_cast<unsigned int>(Rva008AE770TheStack.m_rva01338750)))->toNumber();
		if (count > 2 && (*reinterpret_cast<AptValue **>(4 * (Rva008AE770TheStack.m_count - 3) + reinterpret_cast<unsigned int>(Rva008AE770TheStack.m_rva01338750)))->toInteger() != 0)
			return AptInteger::Create(((Rva008AEEC0PointTest)g_bfmeSlot30VB)(x, y, owner));

		Rva8BB1A0Bounds mine;
		mine.left = 1.0e9f;
		mine.right = -1.0e9f;
		mine.bottom = -1.0e9f;
		mine.top = 1.0e9f;
		owner->bfmeDo1235((void *)g_bfmeB1038, &mine);

		if (x >= mine.left && x <= mine.right && y >= mine.top && y <= mine.bottom)
			return AptInteger::Create(1);
	}

	return AptInteger::Create(0);
}

struct Node008AF0B0 { int m_f0,m_f4,m_f8,m_fC,m_f10; char pad14[0x2c]; };
struct Array008AF0B0 {
 char pad00[0x10]; int *m_f10;
};
struct Data008AF0B0 { char pad00[8]; Array008AF0B0 m_f8;
 Array008AF0B0 *array() { return &m_f8; }
};
struct Link008AF0B0 { int m_f0; Data008AF0B0 *m_f4; };
struct State008AF0B0 { char pad00[0xc]; Link008AF0B0 *m_fC; char pad10[0x14]; BfmeQuery1279 *m_f24; int m_f28,m_f2C; };
struct Owner008AF0B0 {
 State008AF0B0 *state() { return m_f50; } int m_f0; unsigned m_flags; char pad08[0x48]; State008AF0B0 *m_f50; };

AptValue *aptCreateNode008AF0B0(Owner008AF0B0 *self,int argc) {
 if(argc!=2) return g_bfmeFallbackDB;
 Rva8CD130Value *v=(Rva8CD130Value*)Rva008AE770TheStack.m_rva01338750[Rva008AE770TheStack.m_count-1];
 int key=Rva008AE770TheStack.m_rva01338750[Rva008AE770TheStack.m_count-2]->toInteger();
 Node008AF0B0 *node=(Node008AF0B0*)Rva008C5D70Alloc(0x40);
 node->m_f0=5;
 node->m_f8=0; node->m_fC=0; node->m_f10=0;
 Link008AF0B0 *link=self->m_f50->m_fC;
 Array008AF0B0 *array=link->m_f4->array();
 node->m_f4=array->m_f10[0];
 Rva8CD130String text;
 v->getName(&text);
 int index=key+0x4000;
 ((BfmeSubmitter1283*)&self->state()->m_f24)->bfmeSubmit1283(0,index,(int)node,(int)&text,(int)self,1,-1,0,0,0,0,0);
 Owner008AF0B0 *result=0; void *previous=0;
 State008AF0B0 *state=self->m_f50;
 state->m_f24->bfmeQuery1279((void*)index,(int)&text,&previous,(void**)&result);
 unsigned bits=result->m_flags;
 int type=bits&0x3f;
 if(type>=0xc && type<=0x13 && !((unsigned char)~(bits>>15)&1)) { State008AF0B0 *s=result->m_f50; s->m_f2C=1; }
 return g_bfmeFallbackDB;
}

extern void *(__cdecl *Rva008C5D70Alloc)(unsigned int);
extern void (__cdecl *TheBfmeFree)(void *, unsigned int);

class BfmeStrVKK { public: void bfmeTruncVKK(unsigned int length); };

const R4Word *Rva008ABF40(const char *text, unsigned int length);
const R4Word *Rva008D48F0(const char *text, unsigned int length);
extern void ji_009f6fa0();
typedef int (__cdecl *Rva008AF650Compare)(const char *, const char *);

class Rva8CD130String;

class Rva008A9B00 {
public:
    Rva008A9B00();
    static void *operator new(unsigned bytes) { return Rva008C5D70Alloc(bytes); }
    __forceinline static void operator delete(void *memory, unsigned bytes) {
        TheBfmeFree(memory, bytes);
    }
    void *m_unknown00;
    unsigned m_flags;
    BfmeStrVKI m_string;
    Rva008A9B00 *m_next;
};
struct Rva008C3B60Node;
extern Rva008C3B60Node *g_rva01338478NodeHead;
struct Rva00899560Pool {
    int m_capacity, m_count;
    void **m_items;
    __forceinline void add(Rva008A9B00 *node) {
        int index = m_count;
        int *count = &m_count;
        if (index >= m_capacity) node->m_flags &= 0xbfffffff;
        else { m_items[index] = node; ++*count; }
    }
};
extern Rva00899560Pool *g_rva01337810GcRoots;
struct Rva008AE770Stack;
// Retail calls this seven-argument append at the body linked under
// ?d_008cc690@@YAXXZ, so the call is spelled through a member-pointer union
// (as in Rva00893270.cpp): the object references the linked name directly.
extern void d_008cc690();
class Rva008CF3C0State {
};
typedef void (Rva008CF3C0State::*Rva008CF3C0Append)(void *owner, void *scope,
    BfmeStrVKI *name, Rva008A9B00 *node, int a, int b, int c);

struct Rva008AF650TextSource { char m_gap00[0x2c]; int m_unknown2c; int m_unknown30; };
class Rva008AD530StringBinding {
public:
    void resolve(Rva8CD130Value *scope);
    __forceinline void markDirty(unsigned bits) { m_flags6c = (m_flags6c & ~1u) | bits; }
    char m_gap00[0x0c];
    Rva008AF650TextSource *m_unknown0c;
    char m_gap10[8];
    BfmeStrVKI m_string18;
    BfmeStrVKI m_string1c;
    char m_gap20[4];
    int m_color24;
    int m_limit28;
    int m_count2c;
    int m_color30;
    int m_color34;
    int m_align38;
    char m_gap3c[0x14];
    float m_base50;
    float m_base54;
    float m_value58;
    float m_value5c;
    char m_gap60[0x0c];
    unsigned m_flags6c;
    char m_gap70[4];
    unsigned m_bit0 : 1;
    unsigned m_bit1 : 1;
    unsigned m_bit2 : 1;
    unsigned m_bit3 : 1;
};

class BfmeRef008A4B20;

class Rva008A4BD0 { public: unsigned char has(int); };
class Rva008ACFC0RegisteredObject;

struct BfmePickWorld1284;

class Rva008AF650Object : public Rva8CD130Value {
public:
    Rva008AD530StringBinding *m_binding50;
};

bool rva008AF650Implementation(Rva008AF650Object *object, BfmeStrVKI *key, AptValue *value)
{
    if (object->isType(15)) {
        const R4Word *word = Rva008ABF40(key->text(), key->m_data->m_length);
        if (word) {
            Rva008AD530StringBinding *text = object->m_binding50;
            switch (word->m_value) {
            case 1: {
                BfmeStrVKI name;
                ((Rva8CD130Value *)value)->getName((Rva8CD130String *)&name);
                if (text->m_align38 == 3 && (strcmp(name.text(), "false") || strcmp(name.text(), "none")))
                    text->m_flags6c |= 8;
                else
                    text->m_flags6c |= 0x10;
                if (!strcmp(name.text(), "left") || !strcmp(name.text(), "true"))
                    text->m_align38 = 0;
                else if (!strcmp(name.text(), "center"))
                    text->m_align38 = 2;
                else if (!strcmp(name.text(), "right"))
                    text->m_align38 = 1;
                else if (!strcmp(name.text(), "false") || !strcmp(name.text(), "none"))
                    text->m_align38 = 3;
                text->markDirty(4);
                return true;
            }
            case 2:
                text->m_bit2 = value->toInteger();
                text->markDirty(0x20);
                return true;
            case 3:
                text->m_color30 = value->toInteger() | 0xff000000;
                text->markDirty(0x40);
                return true;
            case 4:
                text->m_bit1 = value->toInteger();
                text->markDirty(0x80);
                return true;
            case 5:
                text->m_color34 = value->toInteger() | 0xff000000;
                text->markDirty(0x100);
                return true;
            case 6:
            case 8:
            case 16:
                return true;
            case 10:
                text->m_unknown0c->m_unknown2c = value->toInteger();
                break;
            case 11: {
                int count = value->toInteger();
                int old = text->m_count2c;
                if (text->m_flags6c & 4)
                    ((Rva008AD8F0 *)object)->method(object->m_unknown4c);
                text->m_count2c = count;
                if (count > text->m_limit28)
                    text->m_count2c = text->m_limit28;
                if (text->m_count2c < 1)
                    text->m_count2c = 1;
                if (old != text->m_count2c)
                    text->m_flags6c = 0x204;
                break;
            }
            case 12: {
                BfmeStrVKI name;
                ((Rva8CD130Value *)value)->getName((Rva8CD130String *)&name);
                if (!(text->m_string18 == name)) {
                    text->m_string18 = name;
                    if (text->m_string1c.m_data != sharedEmptyString012D5298()) {
                        Rva8CD130Value *scope = object;
                        while (scope) {
                            if (scope->isType(13) || scope->isType(18)) break;
                            if (!scope->m_unknown4c) break;
                            scope = scope->m_unknown4c;
                        }
                        Rva008A9B00 *node = (Rva008A9B00 *)g_rva01338478NodeHead;
                        if (node) {
                            g_rva01338478NodeHead = (Rva008C3B60Node *)node->m_next;
                            g_rva01337810GcRoots->add(node);
                            if (node->m_string.m_data != sharedEmptyString012D5298())
                                ((BfmeStrVKK *)&node->m_string)->bfmeTruncVKK(0);
                        } else {
                            node = new Rva008A9B00();
                        }
                        node->m_string = name;
                        union { void (*fn)(); Rva008CF3C0Append call; } u = { d_008cc690 };
                        (((Rva008CF3C0State *)&Rva008AE770TheStack)->*u.call)(scope, 0, &text->m_string1c, node, 1, 1, 0);
                    }
                    text->m_flags6c = 0x204;
                }
                return true;
            }
            case 13:
                text->m_color24 = value->toInteger() | 0xff000000;
                text->markDirty(0x400);
                return true;
            case 17: {
                BfmeStrVKI name;
                ((Rva8CD130Value *)value)->getName((Rva8CD130String *)&name);
                if (!(text->m_string1c == name)) {
                    text->m_string1c = name;
                    text->resolve(object);
                    text->markDirty(0x204);
                }
                return true;
            }
            case 18:
                text->m_unknown0c->m_unknown30 = value->toInteger();
                text->markDirty(0x1004);
                return true;
            case 19: {
                float number = value->toNumber();
                if (number < 0.0f) return true;
                text->m_value5c = number + text->m_base54;
                text->markDirty(0x2004);
                return true;
            }
            case 20: {
                float number = value->toNumber();
                if (number < 0.0f) return true;
                text->m_value58 = number + text->m_base50;
                text->markDirty(0x4004);
                return true;
            }
            case 21: {
                int enabled = value->toInteger();
                text->m_bit3 = enabled;
                if (enabled == 1) {
                    Rva008A4BD0 *members = (Rva008A4BD0 *)((*(char **)&g_bfmeHolderBU) + 0x924);
                    if (!members->has((int)object)) {
                        ((BfmePtrTable64_008A4B20 *)members)->add((BfmeRef008A4B20 *)object);
                        ((Rva008ACFC0PointerRegistry *)((*(char **)&g_bfmeHolderBU) + 0xa28))->add((Rva008ACFC0RegisteredObject *)object);
                    }
                }
                break;
            }
            }
        }
    }

    if (!object->isType(13) && !object->isType(18) && !object->isType(14) && !object->isType(15))
        return false;
    const R4Word *word = Rva008D48F0(key->text(), key->m_data->m_length);
    if (word) {
        BfmeSlotState1289 *slots = (BfmeSlotState1289 *)object;
        switch (word->m_value) {
        case 1: {
            if (((Rva8CD130Value *)value)->undefined()) return false;
            float number = value->toNumber();
            slots->bfmeSetAxis1289(0, number, 1);
            break;
        }
        case 2: {
            if (((Rva8CD130Value *)value)->undefined()) return false;
            float number = value->toNumber();
            slots->bfmeSetAxis1289(1, number, 1);
            return true;
        }
        case 11: {
            float rotation = value->toNumber();
            if (rotation > 180.0f) rotation -= 360.0f;
            slots->bfmeSetAxis1289(6, rotation, 1);
            return true;
        }
        case 7: {
            float number = value->toNumber();
            slots->bfmeSetAxis1289(7, number, 1);
            return true;
        }
        case 3: {
            float number = value->toNumber();
            slots->bfmeSetAxis1289(2, number, 1);
            return true;
        }
        case 4: {
            float number = value->toNumber();
            slots->bfmeSetAxis1289(3, number, 1);
            return true;
        }
        case 8: {
            float number = value->toNumber();
            slots->bfmeSetAxis1289(11, number, 0);
            return true;
        }
        case 9: {
            float size = value->toNumber();
            if (size < 0.0f) return true;
            if (size == 0.0f) size = 0.0001f;
            Rva8BB1A0Bounds bounds;
            ((BfmeN1235 *)object)->bfmeInitEmpty1235(&bounds);
            float extent = bounds.right - bounds.left;
            if (extent == 0.0f) return true;
            float scale = size / extent;
            if (scale < 0.0001f) scale = 0.0001f;
            slots->bfmeSetAxis1289(2, scale * object->m_unknown10 * 100.0f, 1);
            return true;
        }
        case 10: {
            float size = value->toNumber();
            if (size < 0.0f) return true;
            if (size == 0.0f) size = 0.0001f;
            Rva8BB1A0Bounds bounds;
            ((BfmeN1235 *)object)->bfmeInitEmpty1235(&bounds);
            float extent = bounds.bottom - bounds.top;
            if (extent == 0.0f) return true;
            float scale = size / extent;
            if (scale < 0.0001f) scale = 0.0001f;
            slots->bfmeSetAxis1289(3, scale * object->m_unknown1c * 100.0f, 1);
            return true;
        }
        default:
            return false;
        }
        return true;
    } else {
        ((Rva008AF650Compare)ji_009f6fa0)(key->text(), "this"); // retail discards the result
    }
    return false;
}

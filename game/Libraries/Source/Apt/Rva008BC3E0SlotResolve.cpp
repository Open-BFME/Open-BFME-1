// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
//
// BfmeSlotDispatcher1281::bfmeResolve1281, retail 0x008BC3E0, 767 bytes.
// Identity: targets/game/reverse/identity_evidence/008bc3e0-slot-resolver.md
//
// Looks up the handler that a focus button group names (up, down, ...) in the
// focused clip, follows a string value to the object it names, runs a function
// value on the Apt interpreter and hands back an object that can take input.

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
	void (__cdecl *m_free)(void *storage);
};

extern BfmeStringData3AF0 g_bfmeDefaultString1284;
extern BfmeStringPool3AF0 *g_bfmeStringPool1284;

// Apt's table of preset strings; the elements are used by address, as BfmeStrVKI.
extern BfmeStringData3AF0 *g_bfmeRouteKeys1282[];

class BfmeStrVKI
{
public:
	BfmeStrVKI()
	{
		m_block = &g_bfmeDefaultString1284;
		++g_bfmeDefaultString1284.m_refCount;
	}
	__forceinline ~BfmeStrVKI()
	{
		BfmeStringData3AF0 *block = m_block;
		if (--block->m_refCount == 0)
			g_bfmeStringPool1284->m_free(block);
	}
	unsigned short length() const { return m_block->m_length; }

	BfmeStringData3AF0 *m_block;
};

struct BfmeNode1285;

// The pinned spelling takes the address of the key string as an int.
class BfmeLookup1285
{
public:
	BfmeNode1285 *bfmeFind1285(int key);
};

struct Rva008BC3E0Scope
{
	char m_unreconstructed_00[0x10];
	BfmeLookup1285 *table() const { return m_table; }

	BfmeLookup1285 *m_table;
};

// An Apt value: the low six bits of m_flags are its type.
class BfmeNode1220
{
public:
	virtual void slot00(); virtual void slot04();
	virtual void slot08(); virtual void slot0C();
	virtual void slot10(); virtual void slot14();
	virtual void slot18(); virtual void slot1C();
	virtual void slot20(); virtual void slot24();
	virtual void slot28(); virtual void slot2C();
	virtual void slot30(); virtual void slot34();
	virtual void slot38(); virtual void slot3C();
	virtual void slot40(); virtual void slot44();
	virtual void slot48(); virtual int slot4C();

	int kind() const { return m_flags & 0x3f; }
	unsigned char invalid() const { return (unsigned char)~(m_flags >> 15) & 1; }
	unsigned char marked() const { return (unsigned char)(m_flags >> 30) & 1; }
	__forceinline bool hasTable() const
	{
		return (kind() == 13 && !invalid()) || (kind() == 18 && !invalid());
	}
	__forceinline bool accepts() const
	{
		return (kind() == 14 && !invalid()) || (kind() == 13 && !invalid())
			|| (kind() == 18 && !invalid());
	}
	unsigned m_flags;
	BfmeStrVKI m_text;
	char m_unreconstructed_0C[0x14];
	BfmeNode1220 *m_target;
	char m_unreconstructed_24[0x28];
	BfmeNode1220 *m_focus;
	Rva008BC3E0Scope *m_scope;
};

// Splits a target path into the object it names and the last name in it.
bool rva008C6320(BfmeNode1220 *scope, BfmeNode1220 *context, const BfmeStrVKI *path,
	BfmeNode1220 **selected, BfmeStrVKI *key);

class Rva008CF740Value;
class Rva008CF740
{
public:
	void run(Rva008CF740Value *context, Rva008CF740Value *function, int argumentCount);
};

class BfmeR1226
{
public:
	void bfmeLine1226(char *name);
};

class BfmeNodeDX;
class Gen_008A0C30
{
public:
	bool bfmeAllows(BfmeNodeDX *) const;
};
extern char *Rva008A5380Holder;

class AptValue;

struct Rva008AE770Stack
{
	__forceinline BfmeNode1220 *top() { return (BfmeNode1220 *)m_items[m_count - 1]; }
	__forceinline void pop()
	{
		BfmeNode1220 *value = top();
		if (!value->marked())
			value->slot04();
		--m_count;
	}

	int m_count;		// 0x01338748
	int m_unknown04;
	AptValue **m_items;		// 0x01338750
};
extern Rva008AE770Stack Rva008AE770TheStack;

class BfmeSlotDispatcher1281
{
public:
	void bfmeResolve1281(int group, int slot, void **result, bool *handled);

private:
	char m_unreconstructed_0000[0x126c];
	BfmeNode1220 *m_root;
};

void BfmeSlotDispatcher1281::bfmeResolve1281(int group, int slot, void **result, bool *handled)
{
	*result = 0;
	*handled = false;
	if (!m_root)
		return;
	if (slot != 0)
		return;

	const void *key;
	switch (group)
	{
	case 14: key = &g_bfmeRouteKeys1282[19]; break;
	case 15: key = &g_bfmeRouteKeys1282[3]; break;
	case 1: key = &g_bfmeRouteKeys1282[10]; break;
	case 2: key = &g_bfmeRouteKeys1282[13]; break;
	default: return;
	}

	BfmeNode1220 *scope = m_root->m_focus;
	Rva008BC3E0Scope *state = scope->m_scope;
	BfmeNode1220 *value = (BfmeNode1220 *)state->table()->bfmeFind1285((int)key);
	if (!value)
		return;

	if ((value->kind() == 1 || value->kind() == 42) && !value->invalid())
	{
		BfmeStrVKI name;
		BfmeNode1220 *resolved;
		int type = value->kind();
		BfmeNode1220 *stringValue = type == 1 ? value : value->m_target;
		rva008C6320(scope, 0, &stringValue->m_text, &resolved, &name);
		if (resolved)
		{
			if (name.length() == 0 && resolved->accepts())
			{
				*result = resolved;
			}
			else if (name.length() > 0 && resolved->hasTable())
			{
				BfmeNode1220 *found = (BfmeNode1220 *)resolved->m_scope->table()->bfmeFind1285((int)&name);
				if (found)
					value = found;
			}
		}
	}

	if (value->kind() == 10 && !value->invalid())
	{
		// Both arms make the same call. Retail has the pushes and the receiver
		// in the order that the compiler gives to two merged tails.
		if (value->slot4C() == 1)
			((Rva008CF740 *)&Rva008AE770TheStack)->run((Rva008CF740Value *)scope,
				(Rva008CF740Value *)value, 0);
		else
			((Rva008CF740 *)&Rva008AE770TheStack)->run((Rva008CF740Value *)scope,
				(Rva008CF740Value *)value, 0);
		((BfmeR1226 *)&Rva008AE770TheStack)->bfmeLine1226("_handleFocusButton");

		value = Rva008AE770TheStack.top();
		if (value->kind() >= 12 && value->kind() <= 19 && !value->invalid())
		{
			value->slot00();
			Rva008AE770TheStack.pop();
		}
		else
		{
			Rva008AE770TheStack.pop();
			*handled = true;
			return;
		}
	}
	else
	{
		value->slot00();
	}

	if (value->accepts() && !((Gen_008A0C30 *)Rva008A5380Holder)->bfmeAllows((BfmeNodeDX *)value))
		*result = value;
	value->slot04();
}

// Same address as the defined array (dir32_addresses.csv).
#pragma comment(linker, "/alternatename:?g_bfmeRouteKeys1282@@3PAPAUBfmeStringData3AF0@@A=_bfmeObjDAE")

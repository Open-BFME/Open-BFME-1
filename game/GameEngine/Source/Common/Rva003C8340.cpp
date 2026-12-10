// cl: /DNDEBUG /MD /EHsc

class Gen003BD8D0Arg
{
};

class Rva003BF540
{
public:
	bool act(Gen003BD8D0Arg *value);
};

class LivingWorldLogic;
extern LivingWorldLogic *TheLivingWorldLogic;

class Rva003C8340Item
{
public:
	char m_pad00[0xa8];
	unsigned char m_enabled;
};

// By-value argument of 0x003C7D20; its real type is unknown. Retail's caller
// pushes the item pointer with no construction code, so the four bytes are the
// item and the copy is trivial. The empty user-declared destructor makes the
// callee-destroyed argument EH state 0 of 0x003C7D20, with a NULL action.
class Rva003C7D20Arg
{
public:
	// ??1Rva003C7D20Arg@@QAE@XZ absent-from-retail (empty, never referenced)
	~Rva003C7D20Arg() {}

	Rva003C8340Item *m_item;
};

class Rva003C8340
{
public:
	void set(Rva003C8340Item *value);
	void notifyHilight(Rva003C8340Item *value, bool enabled);
	void rva003C7D20(Rva003C7D20Arg item);

	char m_pad00[8];
	Rva003C8340Item *m_current;
	char m_pad0c[4];
	unsigned char m_enabled;
};

void Rva003C8340::set(Rva003C8340Item *value)
{
	if (!m_enabled || value == 0 || !value->m_enabled)
	{
		if (m_current != 0)
			notifyHilight(m_current, false);
		m_current = 0;
		return;
	}

	if (m_current != 0 && m_current != value)
		notifyHilight(m_current, false);

	if (!((Rva003BF540 *)TheLivingWorldLogic)->act((Gen003BD8D0Arg *)value))
	{
		m_current = 0;
		return;
	}

	Rva003C7D20Arg item = { value };
	rva003C7D20(item);
	if (m_current == value)
		return;

	notifyHilight(value, true);
	m_current = value;
}

// Destructible local of the deleted code in 0x003C7D20 (see below).
class Rva003C7D20Local
{
public:
	// ??0Rva003C7D20Local@@QAE@XZ absent-from-retail (dead code only)
	Rva003C7D20Local() : m_text(0) {}
	// ??1Rva003C7D20Local@@QAE@XZ absent-from-retail (dead code only)
	~Rva003C7D20Local() { delete[] m_text; }

	char *m_text;
};

// Retail 0x003C7D20, 37 bytes through RET 4, called by set above with this in
// ECX. The body is an EH registration and its restore, nothing else. FuncInfo
// 0x0120F318 holds two nested states ({0: -1}, {1: 0}) with NULL actions and no
// try block, and the prologue is push-first with no frame allocation. State 0
// is the argument. State 1 comes from destructible locals in code that the
// optimizer deleted after EH states were numbered (the null-action row of
// docs/shape_levers.md). The deleted code cannot be recovered from the bytes:
// this dead loop only reproduces its EH footprint, three locals giving one
// state. Measurements are in
// targets/game/reverse/attempt_support/003c7d20-frame-only-eh-stubs-20261101.md.
void Rva003C8340::rva003C7D20(Rva003C7D20Arg item)
{
	for (int i = 0; i < 0; ++i)
	{
		Rva003C7D20Local a;
		Rva003C7D20Local b;
		Rva003C7D20Local c;
	}
}

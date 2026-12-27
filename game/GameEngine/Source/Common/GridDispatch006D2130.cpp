// cl: /DNDEBUG /MD /EHsc
// RVA 0x006D2130: 250-byte budgeted grid dispatch; owner identity remains opaque.
// Retail table at VA 0x00AD222C: case 0 returns; case 1 sets state 3 and
// returns; case 2 sets budget 1 then state 3; case 3 sets budget 2.
// Element stride 0xC4 and both dimensions are witnessed by the loop arithmetic.
// The first element call decrements the budget on AL=true; the second is unconditional.
// Both calls load ECX=element with no stack args; their bodies return with C3.
// All 250 executable bytes plus alignment and four jump-table entries verified.

class Gen_006c87a0
{
public:
	void m();
};

void j_00013de5();

class Rva006D2130Elem
{
public:
	void rva0072EAA0();

	__forceinline bool rva00729180()
    {
        union { void (*thunk)(); bool (Rva006D2130Elem::*method)(); } call;
        call.thunk = &j_00013de5;
        return (this->*call.method)();
    }
	unsigned char extent[0xc4];
};

// An object whose class has an EMPTY user-declared destructor: it becomes
// EH state 0 of 0x0072EAA0 with a NULL unwind action.
class Rva0072EAA0EmptyDtorLocal
{
public:
	// ??1Rva0072EAA0EmptyDtorLocal@@QAE@XZ absent-from-retail (empty, never referenced)
	~Rva0072EAA0EmptyDtorLocal() {}
};

// Destructible local of the deleted code in 0x0072EAA0 (see below).
class Rva0072EAA0DeadLocal
{
public:
	// ??0Rva0072EAA0DeadLocal@@QAE@XZ absent-from-retail (dead code only)
	Rva0072EAA0DeadLocal() : m_text(0) {}
	// ??1Rva0072EAA0DeadLocal@@QAE@XZ absent-from-retail (dead code only)
	~Rva0072EAA0DeadLocal() { delete[] m_text; }

	char *m_text;
};

// Retail 0x0072EAA0, 35 bytes through RET (INT3 padding from +0x23), called by
// dispatch below with the element in ECX and no stack arguments. The body is
// an EH registration and its restore, nothing else: push-first prologue, no
// frame allocation, no state store. FuncInfo (RVA 0x00E3CF1C) holds one state
// {0: -1} with a NULL action and no try block. State 0 is the empty-destructor
// local. Both pieces are needed: the local alone, the local with one dead
// local, or the dead loop alone compile to a bare RET; three dead locals keep
// the 35 bytes but add a nested second NULL state. The deleted code itself
// cannot be recovered from the bytes: this loop only reproduces its EH
// footprint. Same lever as 0x003C7D20 (Rva003C8340.cpp), see the frame-only
// stub row of docs/shape_levers.md.
void Rva006D2130Elem::rva0072EAA0()
{
	Rva0072EAA0EmptyDtorLocal scope;
	for (int i = 0; i < 0; ++i)
	{
		Rva0072EAA0DeadLocal a;
		Rva0072EAA0DeadLocal b;
	}
}

// First byte of the 0x98-byte state object Rva00C6B240AiSuppressInit.cpp defines.
extern "C" bool __identifier("?g012F08A0@@3URva0038C1E0@@A");
#define g_aiTargetDispatchSuppressed __identifier("?g012F08A0@@3URva0038C1E0@@A")

class Rva006D2130
{
public:
	void dispatch();

private:
	unsigned char pad1[0x30d8];
	Rva006D2130Elem *m_arrayBase; // +0x30d8
	unsigned char pad1b[4];       // +0x30dc (untouched by this body)
	int m_outerCount;             // +0x30e0
	int m_innerCount;             // +0x30e4
	unsigned char pad2[0x3104 - 0x30e8];
	bool m_flagA;                 // +0x3104
	unsigned char pad3[0x3178 - 0x3105];
	int m_state;                  // +0x3178
};

void Rva006D2130::dispatch()
{
	if (g_aiTargetDispatchSuppressed)
		return;

	((Gen_006c87a0 *)this)->m();

	int budget = 0;
	switch (m_state)
	{
	case 0:
		return;
	case 1:
		m_state = 3;
		return;
	case 2:
		budget = 1;
		m_state = 3;
		break;
	case 3:
		budget = 2;
		break;
	default:
		break;
	}

	if (m_flagA)
	{
		budget = 0x63;
	}
	else if (budget <= 0)
	{
		goto clearFlag;
	}

	for (int ob = 0; ob < m_outerCount; ++ob)
	{
		int ib = 0;
		if (m_innerCount > 0)
		{
			do
			{
				if (budget < 1)
					break;

				Rva006D2130Elem *elem = m_arrayBase + (m_outerCount * ib + ob);
				if (elem->rva00729180())
				{
					--budget;
				}
				elem->rva0072EAA0();

				++ib;
			} while (ib < m_innerCount);
		}
	}

	if (budget >= 1)
		m_state = 0;
clearFlag:
	m_flagA = false;
}

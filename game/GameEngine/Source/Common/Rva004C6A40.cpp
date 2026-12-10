// cl: /DNDEBUG /MD /EHsc
// The callback globals are address-derived; the second call passes two stack slots.
extern int g_012F3934;
extern int g_012F3930;

void j_00042a50(void);
void j_0002fcb1(void);

// callees.py infers ILT 0x2FCB1 as __cdecl with two stack slots and an unused
// result; the ledger's thunk name is untyped, so the call goes through that
// inferred signature.
typedef void (__cdecl *Rva004C6A40Register)(int first, int second);

void dup_004c6a40()
{
	j_00042a50();
	((Rva004C6A40Register)j_0002fcb1)(g_012F3930, g_012F3934);
}

// Objects of the deleted code in 0x004C6A70 (see below); their real types are
// unknown.
class Rva004C6A70Object
{
public:
	// ??1Rva004C6A70Object@@QAE@XZ absent-from-retail (empty, never referenced)
	~Rva004C6A70Object() {}

	char *m_text;
};

class Rva004C6A70Local
{
public:
	// ??0Rva004C6A70Local@@QAE@XZ absent-from-retail (dead code only)
	Rva004C6A70Local() : m_text(0) {}
	// ??1Rva004C6A70Local@@QAE@XZ absent-from-retail (dead code only)
	~Rva004C6A70Local() { delete[] m_text; }

	char *m_text;
};

// Retail 0x004C6A70, 37 bytes through RET, then int3 padding. The body is an EH
// registration, MOV AL,1 and the restore. FuncInfo 0x00E19A68 holds two nested
// states ({0: -1}, {1: 0}) with NULL actions and no try block, and the prologue
// is push-first with no frame allocation. Neither the body nor its ILT thunk
// 0x0004063D has a caller, so the calling convention and the owner are unproven
// (no stack argument is popped). As in 0x003C7D20 (Rva003C8340.cpp), state 0 is
// an object whose destructor is empty and state 1 comes from destructible locals
// in code the optimizer deleted after EH states were numbered (the null-action
// row of docs/shape_levers.md). The deleted code cannot be recovered from the
// bytes: this dead loop only reproduces its EH footprint.
bool rva004C6A70()
{
	Rva004C6A70Object object;
	for (int i = 0; i < 0; ++i)
	{
		Rva004C6A70Local a;
		Rva004C6A70Local b;
		Rva004C6A70Local c;
	}
	return true;
}

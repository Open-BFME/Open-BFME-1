#include "Rva00899560Pool.h"
// RVA 008A30C0: drain of the value registry that AptValue.cpp's slot-1
// release fills (g_rva01337810GcRoots: capacity +0, count +4, items +8).
// brief.py reports Libraries/Source/Apt/AptValue/AptValueVector.cpp as the
// EA source file. The caller ABI (registry pointer in ECX, no stack
// arguments, plain ret) comes from the matched callers in
// AptShutdown00894A90.cpp, AptGC.cpp and Rva008D19C0PopAfterStep.cpp.
//
// Every registered entry is popped. One whose twelve-bit reference count
// (bits 16..27) is non-zero again only loses its bit-30 "registered" mark;
// one still at zero is handed to vtable slot 2. The drain repeats until a
// pass finds the registry empty (presumably because slot-2 calls can
// register further values; that purpose is an inference).
//
// Retail keeps the outer pass loop unrotated (header test at +4, JMP back at
// +0x39) and loads the count into EAX before copying it to the pass counter.
// A while loop over an inlined pass that returns whether it found anything
// reproduces both; a plain nested while/do loop is rotated by the compiler.

class Rva00899560Value
{
public:
	virtual void addRef();
	virtual void release();
	virtual void idle();

	unsigned int m_flags;
};

// ?drainPass@Rva00899560Pool@@QAE_NXZ present-unmatched (inlined at 008A30C0, no separate address established)
__forceinline bool Rva00899560Pool::drainPass()
{
	int count = m_count;
	if (count == 0)
		return false;
	for (int n = count; n; --n)
	{
		Rva00899560Value *value = (Rva00899560Value *)m_items[--m_count];
		unsigned int flags = value->m_flags;
		if ((flags & 0x0FFF0000) > 0)
			value->m_flags = flags & 0xBFFFFFFF;
		else
			value->idle();
	}
	return true;
}

void Rva00899560Pool::rva008A30C0()
{
	while (drainPass())
		;
}

// A constructor that remembers how many elements it was asked for, starts
// empty and takes a block of that many words.

extern void * (*Rva008C5D70Alloc)(unsigned int bytes);

class Gen_008A3070
{
public:
	Gen_008A3070(int count);

private:
	int m_bfmeCount;					// +0x00
	int m_bfmeUsed;						// +0x04
	void *m_bfmeBlock;					// +0x08
};

// ??0Gen_008A3070@@QAE@H@Z
Gen_008A3070::Gen_008A3070(int count)
{
	m_bfmeCount = count;

	m_bfmeUsed = 0;

	m_bfmeBlock = Rva008C5D70Alloc(count * 4);
}

// Open-BFME5: release the owned pointer at this+8 and clear the field,
// reconstructed from retail RVA 0x008A30A0.

// The retail call is through a global function-pointer slot at 0x0133782C.
// The DIR32 operand is copied from retail by the reconstruction gate.
extern void (*g_bfmeFreeDWF)( void * );

class Rva008A30A0Object
{
public:
	void clear();

	char m_lead[8];
	void *m_owned;
};

void Rva008A30A0Object::clear()
{
	g_bfmeFreeDWF( m_owned );
	m_owned = 0;
}

// Apt stack wrappers at 0x008D19C0 and 0x008D1A50.
// cl: /DNDEBUG /MD /EHsc
struct Rva008D19C0Value { virtual void s0(); virtual void release(); unsigned int m_bits; };
struct Rva008D19C0Stack { int m_count; int m_4; Rva008D19C0Value** m_values; };
#include "AptValue/Rva00899560Pool.h"

// Each step receives two cdecl arguments. The registry drain uses ECX.
class Rva8D0B00State;
struct Rva8D0B00Context;
void rva8D0B00RouteAction(Rva8D0B00State *state, Rva8D0B00Context *context);	// Apt opcode 0x3D, 0x008D0B00
class Rva008AE770Stack;
struct Rva008D0F10Context;
extern void rva008D0F10InvokeNamedMember(Rva008AE770Stack *, Rva008D0F10Context *);
typedef void (__cdecl *Rva008D19C0Step)(Rva008D19C0Stack*, int);

void aptPopAfter008D19C0(Rva008D19C0Stack* stack, int arg)
{
	(reinterpret_cast<Rva008D19C0Step>(rva8D0B00RouteAction))(stack, arg);
	Rva008D19C0Value* top = stack->m_values[stack->m_count - 1];
	unsigned char flags = (unsigned char)(top->m_bits >> 30);
	if (!(flags & 1))
		top->release();
	stack->m_count--;
	if (g_rva01337810GcRoots->m_count && stack->m_count == 0)
		g_rva01337810GcRoots->rva008A30C0();
}

void aptPopAfter008D1A50(Rva008D19C0Stack* stack, int arg)
{
	(reinterpret_cast<Rva008D19C0Step>(rva008D0F10InvokeNamedMember))(stack, arg);
	Rva008D19C0Value* top = stack->m_values[stack->m_count - 1];
	unsigned char flags = (unsigned char)(top->m_bits >> 30);
	if (!(flags & 1))
		top->release();
	stack->m_count--;
	if (g_rva01337810GcRoots->m_count && stack->m_count == 0)
		g_rva01337810GcRoots->rva008A30C0();
}

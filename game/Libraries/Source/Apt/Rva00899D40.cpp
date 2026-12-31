// cl: /O2 /MD
// Retail VA011360E8 slot6; constructor 899CB0 installs it at 899CEA.
// Complete 4B LEA EAX,[ECX+8]; RET; followed by INT3. Ghidra agrees.
// Constructor evidence establishes this opaque owner; the method keeps its RVA.
#include "Rva89ACB0Holder.h"

void * Rva89ACB0Holder::rva00899D40()
{
    return &m_state;
}

// VA 011360E8 slot 5. The constant return is proven, its meaning is unknown.
bool Rva89ACB0Holder::rva00899D60()
{
    return true;
}

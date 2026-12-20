// ?forward@Rva006925D0Wrapper@@QAEPAXPAX@Z
// The carved boundary proves a thiscall wrapper with one pointer argument.
// The wrapper calls the adjacent callee and returns that same pointer.
// No caller proves a semantic owner, so the class name preserves the address.
// cl: /O2 /Oy /DNDEBUG /MD

typedef void *Pointer;

// ILT 0x0002D9F7 selects the 0x006922E0 copy.
extern void j_0002d9f7();

class Rva006925D0Wrapper
{
public:
	Pointer forward(Pointer output);
};

Pointer Rva006925D0Wrapper::forward(Pointer output)
{
	typedef void (Rva006925D0Wrapper::*Begin)(Pointer);
	union { void (*fn)(); Begin call; } begin = { j_0002d9f7 };
	(this->*begin.call)(output);
	return output;
}

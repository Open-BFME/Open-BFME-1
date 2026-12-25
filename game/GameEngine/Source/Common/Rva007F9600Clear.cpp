// cl: /O1 /MD
// Retail RVA 0x007F9600, 13 bytes: `mov eax,ecx / xor ecx,ecx`, three dword
// stores and `ret`. The start is 16-byte aligned after int3 padding. No call,
// jump table entry or vtable slot reaches it, so the name is address-derived.
// The ledger used to begin this body two bytes later, at `xor ecx,ecx`.

class Rva007F9600Record
{
public:
	Rva007F9600Record *clear();

private:
	int first;
	int second;
	int third;
};

Rva007F9600Record *Rva007F9600Record::clear()
{
	second = 0;
	first = 0;
	third = 0;
	return this;
}

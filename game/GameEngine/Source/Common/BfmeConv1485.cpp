// cl: /Od

class BfmeStrV43
{
public:
	void bfmeLenErrV43();
	void bfmeImplV43(char *a, char *b, char *c, char *d);

	char *b;
	char *e;
};

// The range-check helper retail reaches through the 0x000132CD thunk, whose
// body is the one-byte function at 0x006434C0; that body is the
// ?m@Gen_006434c0@@QAEXXZ gen-shim in game/gen_small/fun_004.cpp, so the call
// has to name that class, not a private stand-in.
struct Gen_006434c0 { void m(); };

void __stdcall bfmeInsertRangeV43(int pos, BfmeStrV43 *other, int opos, int n)
{
	void *at;
	char pad[172];

	__asm
	{
		mov dword ptr [ebp-0xB0], ecx
		mov eax, dword ptr [ebp-0xB0]
		mov ecx, dword ptr [ebp-0xB0]
		mov edx, dword ptr [eax+4]
		sub edx, dword ptr [ecx]
		cmp dword ptr [ebp+8], edx
		ja grow
		mov eax, dword ptr [ebp+0x0C]
		mov ecx, dword ptr [ebp+0x0C]
		mov edx, dword ptr [eax+4]
		sub edx, dword ptr [ecx]
		cmp dword ptr [ebp+0x10], edx
		jbe skip_throw
	grow:
		mov ecx, dword ptr [ebp-0xB0]
		call Gen_006434c0::m
	skip_throw:
		mov eax, dword ptr [ebp+0x0C]
		mov ecx, dword ptr [ebp+0x0C]
		mov edx, dword ptr [eax+4]
		sub edx, dword ptr [ecx]
		sub edx, dword ptr [ebp+0x10]
		mov dword ptr [ebp-8], edx
		mov eax, dword ptr [ebp-8]
		cmp eax, dword ptr [ebp+0x14]
		jnb use_n
		lea ecx, dword ptr [ebp-8]
		mov dword ptr [ebp-0xB4], ecx
		jmp got_n
	use_n:
		lea edx, dword ptr [ebp+0x14]
		mov dword ptr [ebp-0xB4], edx
	got_n:
		mov eax, dword ptr [ebp-0xB4]
		mov dword ptr [ebp-0x0C], eax
		mov ecx, dword ptr [ebp-0x0C]
		mov edx, dword ptr [ecx]
		mov dword ptr [ebp-4], edx
		mov eax, dword ptr [ebp-0xB0]
		mov ecx, dword ptr [ebp-0xB0]
		mov edx, dword ptr [eax+4]
		sub edx, dword ptr [ecx]
		mov eax, 0xFFFFFFFE
		sub eax, dword ptr [ebp-4]
		cmp edx, eax
		jbe do_ins
		mov ecx, dword ptr [ebp-0xB0]
		call BfmeStrV43::bfmeLenErrV43
	do_ins:
		mov ecx, dword ptr [ebp-0xB0]
		mov edx, dword ptr [ecx]
		mov dword ptr [ebp-0x10], edx
		mov eax, dword ptr [ebp+0x0C]
		mov ecx, dword ptr [eax]
		add ecx, dword ptr [ebp+0x10]
		add ecx, dword ptr [ebp-4]
		mov dword ptr [ebp-0xA8], ecx
		mov edx, dword ptr [ebp+0x0C]
		mov eax, dword ptr [edx]
		add eax, dword ptr [ebp+0x10]
		mov dword ptr [ebp-0xAC], eax
		xor ecx, ecx
		mov byte ptr [ebp-0x11], cl
		lea edx, dword ptr [ebp-0x12]
		push edx
		mov eax, dword ptr [ebp-0xA8]
		push eax
		mov ecx, dword ptr [ebp-0xAC]
		push ecx
		mov edx, dword ptr [ebp-0x10]
		add edx, dword ptr [ebp+8]
		push edx
		mov ecx, dword ptr [ebp-0xB0]
		call BfmeStrV43::bfmeImplV43
		mov eax, dword ptr [ebp-0xB0]
	}
}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:?bfmeImplV43@BfmeStrV43@@QAEXPAD000@Z=?bfmeInsertRangeV50@@YGXPAD000@Z")
#pragma comment(linker, "/alternatename:?bfmeLenErrV43@BfmeStrV43@@QAEXXZ=?m@Gen_000a34e0@@QAEXXZ")

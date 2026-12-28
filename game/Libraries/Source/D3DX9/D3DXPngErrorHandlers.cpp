// cl: /O1 /MD
// png error callbacks of cimage.obj and pngerror.obj in the Summer 2003 D3DX.
// Archive symbols, sections and boundaries:
// identity_evidence/d3dx9-unclaimed-comdats.md. longjmp never returns, so each
// caller ends in the int3 the compiler puts after a noreturn call.

extern "C" __declspec(noreturn) void __cdecl longjmp(int *environment, int value);

namespace D3DX
{
	struct png_struct_def
	{
		int jmpbuf[16];					// +0x00
	};
}

// D3DXTex::d3dx_png_read_error_fn
void __cdecl Rva00A29B52PngReadError(D3DX::png_struct_def *png_ptr, const char *)
{
	longjmp(png_ptr->jmpbuf, 1);
}

// D3DXTex::d3dx_png_write_error_fn
void __cdecl Rva00A29B5FPngWriteError(D3DX::png_struct_def *png_ptr, const char *)
{
	longjmp(png_ptr->jmpbuf, 1);
}

// D3DX::png_default_error
void __stdcall Rva00A62C09PngDefaultError(D3DX::png_struct_def *png_ptr, const char *)
{
	longjmp(png_ptr->jmpbuf, 1);
}

// D3DX::png_default_warning
void __stdcall Rva00A62C15PngDefaultWarning(D3DX::png_struct_def *, const char *)
{
}

// cl: /O2 /MD
// Leaf bodies of the libjpeg, libpng and zlib objects inside the Summer 2003
// D3DX. Archive symbols, sections and boundaries:
// identity_evidence/d3dx9-unclaimed-comdats.md. The library builds these with
// __stdcall; the padding to 16 bytes belongs to the archive section, not to
// the body.

namespace D3DX
{
	struct jpeg_compress_struct;
	struct jpeg_decompress_struct;
}

// jcmarker.c emit_dac: arithmetic coding is not compiled in.
void __stdcall Rva00AAAFB0EmitDac(D3DX::jpeg_compress_struct *)
{
}

// jdcoefct.c dummy_consume_data: always JPEG_SUSPENDED.
int __stdcall Rva00AC2120DummyConsumeData(D3DX::jpeg_decompress_struct *)
{
	return 0;
}

// jdcolor.c start_pass_dcolor
void __stdcall Rva00AC7250StartPassDcolor(D3DX::jpeg_decompress_struct *)
{
}

// jcsample.c start_pass_downsample
void __stdcall Rva00ACBE50StartPassDownsample(D3DX::jpeg_compress_struct *)
{
}

// jccolor.c null_method
void __stdcall Rva00ACD150NullMethod(D3DX::jpeg_compress_struct *)
{
}

// trees.c tr_static_init: the static tables are precompiled.
void __stdcall Rva00ACDECBStaticInit()
{
}

// zutil.c zlibVersion
const char *__stdcall Rva00ACF648ZlibVersion()
{
	return "1.1.4";
}

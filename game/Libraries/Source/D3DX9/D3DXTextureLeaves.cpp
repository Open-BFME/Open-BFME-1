// cl: /O1 /MD
// Leaf COMDATs of cimage.obj, cblt.obj, d3dx9tex.obj and d3dxmath.obj in the
// Summer 2003 D3DX. Archive symbols, sections and boundaries:
// identity_evidence/d3dx9-unclaimed-comdats.md. Address-qualified names keep
// these definitions apart from d3dx9.lib's own.
void operator delete(void *memory);

namespace D3DX
{
	struct jpeg_common_struct;
	struct jpeg_decompress_struct;
	struct png_struct_def;
}

// Empty jpeg and png callbacks that cimage.obj installs.
void __stdcall Rva00A28E06JpegIgnoreMessage(D3DX::jpeg_common_struct *)
{
}

void __stdcall Rva00A28E26JpegInitSource(D3DX::jpeg_decompress_struct *)
{
}

void __stdcall Rva00A28E54JpegTermSource(D3DX::jpeg_decompress_struct *)
{
}

void __cdecl Rva00A29B5EPngReadWarning(D3DX::png_struct_def *, const char *)
{
}

void __cdecl Rva00A29B6BPngWriteWarning(D3DX::png_struct_def *, const char *)
{
}

void __cdecl Rva00A29B8FFlushPngData(D3DX::png_struct_def *)
{
}

// D3DXTex::TF_Row::~TF_Row
struct Rva00A2C01DFilterRow
{
	~Rva00A2C01DFilterRow();

	unsigned int *m_data;				// +0x00
};

Rva00A2C01DFilterRow::~Rva00A2C01DFilterRow()
{
	delete m_data;
}

// Box filters CBlt does not implement: E_NOTIMPL.
namespace D3DXTex
{
	class CBlt
	{
	public:
		long rva00A2C42BBoxFilterR8G8B8();
		long rva00A2D163BoxFilterA8P8();
		long rva00A2D169BoxFilterP8();
	};

	long CBlt::rva00A2C42BBoxFilterR8G8B8()
	{
		return static_cast<long>(0x80004001);
	}

	long CBlt::rva00A2D163BoxFilterA8P8()
	{
		return static_cast<long>(0x80004001);
	}

	long CBlt::rva00A2D169BoxFilterP8()
	{
		return static_cast<long>(0x80004001);
	}
}

// Empty math-type constructors. Several identical archive sections fit each
// position (vector, matrix and plane types), so the type is not claimed.
#define D3DX_EMPTY_MATH_CONSTRUCTOR( NAME ) \
	struct NAME \
	{ \
		NAME(); \
	}; \
	NAME::NAME() \
	{ \
	}

D3DX_EMPTY_MATH_CONSTRUCTOR( Rva009F9FFBMathType )
D3DX_EMPTY_MATH_CONSTRUCTOR( Rva009FA011MathType )
D3DX_EMPTY_MATH_CONSTRUCTOR( Rva009FA014MathType )
D3DX_EMPTY_MATH_CONSTRUCTOR( Rva009FF5F6MathType )

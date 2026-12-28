// cl: /O2 /MD
// Four of the dispatch bodies between init_D3DXVec4Transform (0x009FAA3B) and
// init_D3DXMatrixMultiply (0x009FACA0) in the statically linked Summer 2003 D3DX.
// d3dxmath.obj keeps one function pointer per operation in g_D3DXFastTable
// (0x012DBDF8). The public entry jumps through its slot; the slot first holds an
// initializer that detects the CPU, which refills the table, and jumps again.
//
// The names carry the address because the archive member that holds the plain C
// bodies defines the SDK names itself. Evidence:
// targets/game/reverse/identity_evidence/d3dx9-vec4-transform-split.md
struct D3DXVECTOR4;
struct D3DXMATRIX;

struct D3DXFASTTABLE
{
	void *slots00[2];
	D3DXVECTOR4 *(__stdcall *vec4Transform)(D3DXVECTOR4 *, const D3DXVECTOR4 *, const D3DXMATRIX *);
	void *slots0C[8];
	float (__stdcall *matrixDeterminant)(const D3DXMATRIX *);
	void *slots30[53];
	D3DXVECTOR4 *(__stdcall *vec4TransformArray)(D3DXVECTOR4 *, unsigned int, const D3DXVECTOR4 *,
		unsigned int, const D3DXMATRIX *, unsigned int);
};

extern D3DXFASTTABLE g_D3DXFastTable;
extern "C" void __stdcall D3DXCpuOptimizations(int enable);

// _D3DXVec4Transform@12: slot +0x08.
extern "C" D3DXVECTOR4 *__stdcall Rva009FAA48Vec4Transform(D3DXVECTOR4 *out, const D3DXVECTOR4 *vector,
	const D3DXMATRIX *matrix)
{
	return g_D3DXFastTable.vec4Transform(out, vector, matrix);
}

// _D3DXVec4TransformArray@24: slot +0x104.
D3DXVECTOR4 *__stdcall Rva009FAAFEVec4TransformArray(D3DXVECTOR4 *out, unsigned int outStride,
	const D3DXVECTOR4 *vectors, unsigned int stride, const D3DXMATRIX *matrix, unsigned int count)
{
	return g_D3DXFastTable.vec4TransformArray(out, outStride, vectors, stride, matrix, count);
}

// init_D3DXMatrixDeterminant, the first value of slot +0x2C.
float __stdcall Rva009FABC3InitMatrixDeterminant(const D3DXMATRIX *matrix)
{
	D3DXCpuOptimizations(1);
	return g_D3DXFastTable.matrixDeterminant(matrix);
}

// _D3DXMatrixDeterminant@4: slot +0x2C.
float __stdcall Rva009FABD0MatrixDeterminant(const D3DXMATRIX *matrix)
{
	return g_D3DXFastTable.matrixDeterminant(matrix);
}

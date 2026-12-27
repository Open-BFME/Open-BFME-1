// cl: /DNDEBUG /MD /EHsc
// Twelve d3dxmath.obj initializers of the Summer 2003 D3DX dispatch table.
// Each table cell first holds its init_ body: the body runs the CPU detection
// that refills the table, then tail-dispatches through its own cell.
// Identity and boundaries: identity_evidence/d3dx9-unclaimed-comdats.md.
// The archive symbol is init_D3DX<operation>; the address prefix keeps these
// definitions from colliding with d3dxmath.obj when d3dx9.lib is linked.

struct D3DXVECTOR2;
struct D3DXVECTOR3;
struct D3DXVECTOR4;
struct D3DXQUATERNION;
struct D3DXPLANE;
struct D3DXMATRIX;

// Only the cells used here are typed; the byte offsets are the DIR32 addends
// of the original COMDATs.
struct D3DXFASTTABLE
{
	unsigned int reserved00[4];
	D3DXMATRIX *(__stdcall *matrixMultiplyTranspose)(D3DXMATRIX *,
		const D3DXMATRIX *, const D3DXMATRIX *);			// +0x10
	unsigned int reserved14[3];
	D3DXVECTOR4 *(__stdcall *vec4Normalize)(D3DXVECTOR4 *,
		const D3DXVECTOR4 *);						// +0x20
	unsigned int reserved24[4];
	D3DXPLANE *(__stdcall *planeFromPoints)(D3DXPLANE *,
		const D3DXVECTOR3 *, const D3DXVECTOR3 *, const D3DXVECTOR3 *);	// +0x34
	unsigned int reserved38[2];
	D3DXVECTOR4 *(__stdcall *vec4Cross)(D3DXVECTOR4 *,
		const D3DXVECTOR4 *, const D3DXVECTOR4 *, const D3DXVECTOR4 *);	// +0x40
	unsigned int reserved44[3];
	D3DXQUATERNION *(__stdcall *quaternionNormalize)(D3DXQUATERNION *,
		const D3DXQUATERNION *);					// +0x50
	unsigned int reserved54[1];
	D3DXVECTOR3 *(__stdcall *planeIntersectLine)(D3DXVECTOR3 *,
		const D3DXPLANE *, const D3DXVECTOR3 *, const D3DXVECTOR3 *);	// +0x58
	void (__stdcall *quaternionToAxisAngle)(const D3DXQUATERNION *,
		D3DXVECTOR3 *, float *);					// +0x5C
	D3DXQUATERNION *(__stdcall *quaternionRotationMatrix)(D3DXQUATERNION *,
		const D3DXMATRIX *);						// +0x60
	unsigned int reserved64[2];
	D3DXMATRIX *(__stdcall *matrixShadow)(D3DXMATRIX *,
		const D3DXVECTOR4 *, const D3DXPLANE *);			// +0x6C
	D3DXMATRIX *(__stdcall *matrixReflect)(D3DXMATRIX *,
		const D3DXPLANE *);						// +0x70
	unsigned int reserved74[5];
	D3DXPLANE *(__stdcall *planeTransform)(D3DXPLANE *,
		const D3DXPLANE *, const D3DXMATRIX *);				// +0x88
	unsigned int reserved8C[11];
	D3DXVECTOR2 *(__stdcall *vec2Normalize)(D3DXVECTOR2 *,
		const D3DXVECTOR2 *);						// +0xB8
};

extern D3DXFASTTABLE g_D3DXFastTable;
extern "C" void __stdcall D3DXCpuOptimizations(int optimization);

D3DXVECTOR2 *__stdcall Rva009F9D21InitVec2Normalize(D3DXVECTOR2 *output,
	const D3DXVECTOR2 *input)
{
	D3DXCpuOptimizations(1);
	return g_D3DXFastTable.vec2Normalize(output, input);
}

D3DXVECTOR4 *__stdcall Rva009FA655InitVec4Cross(D3DXVECTOR4 *output,
	const D3DXVECTOR4 *first, const D3DXVECTOR4 *second, const D3DXVECTOR4 *third)
{
	D3DXCpuOptimizations(1);
	return g_D3DXFastTable.vec4Cross(output, first, second, third);
}

D3DXVECTOR4 *__stdcall Rva009FA758InitVec4Normalize(D3DXVECTOR4 *output,
	const D3DXVECTOR4 *input)
{
	D3DXCpuOptimizations(1);
	return g_D3DXFastTable.vec4Normalize(output, input);
}

D3DXMATRIX *__stdcall Rva009FB086InitMatrixMultiplyTranspose(D3DXMATRIX *output,
	const D3DXMATRIX *first, const D3DXMATRIX *second)
{
	D3DXCpuOptimizations(1);
	return g_D3DXFastTable.matrixMultiplyTranspose(output, first, second);
}

D3DXMATRIX *__stdcall Rva009FC8E9InitMatrixShadow(D3DXMATRIX *output,
	const D3DXVECTOR4 *light, const D3DXPLANE *plane)
{
	D3DXCpuOptimizations(1);
	return g_D3DXFastTable.matrixShadow(output, light, plane);
}

D3DXMATRIX *__stdcall Rva009FC8FCInitMatrixReflect(D3DXMATRIX *output,
	const D3DXPLANE *plane)
{
	D3DXCpuOptimizations(1);
	return g_D3DXFastTable.matrixReflect(output, plane);
}

void __stdcall Rva009FC90FInitQuaternionToAxisAngle(const D3DXQUATERNION *input,
	D3DXVECTOR3 *axis, float *angle)
{
	D3DXCpuOptimizations(1);
	g_D3DXFastTable.quaternionToAxisAngle(input, axis, angle);
}

D3DXQUATERNION *__stdcall Rva009FC957InitQuaternionRotationMatrix(
	D3DXQUATERNION *output, const D3DXMATRIX *matrix)
{
	D3DXCpuOptimizations(1);
	return g_D3DXFastTable.quaternionRotationMatrix(output, matrix);
}

D3DXQUATERNION *__stdcall Rva009FCCD6InitQuaternionNormalize(D3DXQUATERNION *output,
	const D3DXQUATERNION *input)
{
	D3DXCpuOptimizations(1);
	return g_D3DXFastTable.quaternionNormalize(output, input);
}

D3DXVECTOR3 *__stdcall Rva009FD2B8InitPlaneIntersectLine(D3DXVECTOR3 *output,
	const D3DXPLANE *plane, const D3DXVECTOR3 *first, const D3DXVECTOR3 *second)
{
	D3DXCpuOptimizations(1);
	return g_D3DXFastTable.planeIntersectLine(output, plane, first, second);
}

D3DXPLANE *__stdcall Rva009FD3B8InitPlaneFromPoints(D3DXPLANE *output,
	const D3DXVECTOR3 *first, const D3DXVECTOR3 *second, const D3DXVECTOR3 *third)
{
	D3DXCpuOptimizations(1);
	return g_D3DXFastTable.planeFromPoints(output, first, second, third);
}

D3DXPLANE *__stdcall Rva009FD46DInitPlaneTransform(D3DXPLANE *output,
	const D3DXPLANE *plane, const D3DXMATRIX *matrix)
{
	D3DXCpuOptimizations(1);
	return g_D3DXFastTable.planeTransform(output, plane, matrix);
}

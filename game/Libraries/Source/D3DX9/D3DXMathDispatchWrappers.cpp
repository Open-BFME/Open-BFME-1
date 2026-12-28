// cl: /DNDEBUG /MD /EHsc
// Unclaimed 6-byte dispatch wrappers of the Summer 2003 D3DX fast table
// (inputs/vendor/d3dx9/d3dx9.lib, member obj\i386\d3dxmath.obj).
// Each public entry tail-dispatches through its cell of g_D3DXFastTable, which
// initially holds the matching init_D3DX* initializer.
// Identity, archive sections, and boundaries:
// targets/game/reverse/identity_evidence/d3dx9-unclaimed-comdats.md.
// Address-qualified names keep these definitions from colliding with d3dx9.lib
// when linking, matching D3DXMathDispatchInits.cpp.

struct D3DXVECTOR2;
struct D3DXVECTOR3;
struct D3DXVECTOR4;
struct D3DXQUATERNION;
struct D3DXPLANE;
struct D3DXMATRIX;
struct _D3DVIEWPORT9;

// Byte offsets match the DIR32 addends of obj\i386\d3dxmath.obj's COMDATs.
struct D3DXFASTTABLE
{
	unsigned int reserved00[4];
	D3DXMATRIX *(__stdcall *matrixMultiplyTranspose)(D3DXMATRIX *,
		const D3DXMATRIX *, const D3DXMATRIX *);			// +0x010
	unsigned int reserved14[3];
	D3DXVECTOR4 *(__stdcall *vec4Normalize)(D3DXVECTOR4 *,
		const D3DXVECTOR4 *);						// +0x020
	unsigned int reserved24[4];
	D3DXPLANE *(__stdcall *planeFromPoints)(D3DXPLANE *,
		const D3DXVECTOR3 *, const D3DXVECTOR3 *, const D3DXVECTOR3 *);	// +0x034
	D3DXVECTOR3 *(__stdcall *vec3Project)(D3DXVECTOR3 *,
		const D3DXVECTOR3 *, const _D3DVIEWPORT9 *, const D3DXMATRIX *,
		const D3DXMATRIX *, const D3DXMATRIX *);			// +0x038
	D3DXVECTOR3 *(__stdcall *vec3Unproject)(D3DXVECTOR3 *,
		const D3DXVECTOR3 *, const _D3DVIEWPORT9 *, const D3DXMATRIX *,
		const D3DXMATRIX *, const D3DXMATRIX *);			// +0x03C
	D3DXVECTOR4 *(__stdcall *vec4Cross)(D3DXVECTOR4 *,
		const D3DXVECTOR4 *, const D3DXVECTOR4 *, const D3DXVECTOR4 *);	// +0x040
	D3DXVECTOR2 *(__stdcall *vec2Hermite)(D3DXVECTOR2 *,
		const D3DXVECTOR2 *, const D3DXVECTOR2 *, const D3DXVECTOR2 *,
		const D3DXVECTOR2 *, float);					// +0x044
	unsigned int reserved48[2];
	D3DXQUATERNION *(__stdcall *quaternionNormalize)(D3DXQUATERNION *,
		const D3DXQUATERNION *);					// +0x050
	unsigned int reserved54[1];
	D3DXVECTOR3 *(__stdcall *planeIntersectLine)(D3DXVECTOR3 *,
		const D3DXPLANE *, const D3DXVECTOR3 *, const D3DXVECTOR3 *);	// +0x058
	void (__stdcall *quaternionToAxisAngle)(const D3DXQUATERNION *,
		D3DXVECTOR3 *, float *);					// +0x05C
	D3DXQUATERNION *(__stdcall *quaternionRotationMatrix)(D3DXQUATERNION *,
		const D3DXMATRIX *);						// +0x060
	unsigned int reserved64[2];
	D3DXMATRIX *(__stdcall *matrixShadow)(D3DXMATRIX *,
		const D3DXVECTOR4 *, const D3DXPLANE *);			// +0x06C
	D3DXMATRIX *(__stdcall *matrixReflect)(D3DXMATRIX *,
		const D3DXPLANE *);						// +0x070
	D3DXQUATERNION *(__stdcall *quaternionRotationAxis)(D3DXQUATERNION *,
		const D3DXVECTOR3 *, float);					// +0x074
	unsigned int reserved78[4];
	D3DXPLANE *(__stdcall *planeTransform)(D3DXPLANE *,
		const D3DXPLANE *, const D3DXMATRIX *);				// +0x088
	unsigned int reserved8C[1];
	D3DXQUATERNION *(__stdcall *quaternionBaryCentric)(D3DXQUATERNION *,
		const D3DXQUATERNION *, const D3DXQUATERNION *,
		const D3DXQUATERNION *, float, float);				// +0x090
	unsigned int reserved94[2];
	D3DXMATRIX *(__stdcall *matrixTransformation)(D3DXMATRIX *,
		const D3DXVECTOR3 *, const D3DXQUATERNION *,
		const D3DXVECTOR3 *, const D3DXVECTOR3 *,
		const D3DXQUATERNION *, const D3DXVECTOR3 *);			// +0x09C
	D3DXMATRIX *(__stdcall *matrixRotationYawPitchRoll)(D3DXMATRIX *,
		float, float, float);						// +0x0A0
	D3DXMATRIX *(__stdcall *matrixAffineTransformation)(D3DXMATRIX *,
		float, const D3DXVECTOR3 *, const D3DXQUATERNION *,
		const D3DXVECTOR3 *);						// +0x0A4
	unsigned int reservedA8[1];
	D3DXQUATERNION *(__stdcall *quaternionSquad)(D3DXQUATERNION *,
		const D3DXQUATERNION *, const D3DXQUATERNION *,
		const D3DXQUATERNION *, const D3DXQUATERNION *, float);		// +0x0AC
	unsigned int reservedB0[1];
	void (__stdcall *quaternionSquadSetup)(D3DXQUATERNION *,
		D3DXQUATERNION *, D3DXQUATERNION *, const D3DXQUATERNION *,
		const D3DXQUATERNION *, const D3DXQUATERNION *,
		const D3DXQUATERNION *);					// +0x0B4
	D3DXVECTOR2 *(__stdcall *vec2Normalize)(D3DXVECTOR2 *,
		const D3DXVECTOR2 *);						// +0x0B8
	D3DXVECTOR2 *(__stdcall *vec2CatmullRom)(D3DXVECTOR2 *,
		const D3DXVECTOR2 *, const D3DXVECTOR2 *, const D3DXVECTOR2 *,
		const D3DXVECTOR2 *, float);					// +0x0BC
	D3DXVECTOR2 *(__stdcall *vec2BaryCentric)(D3DXVECTOR2 *,
		const D3DXVECTOR2 *, const D3DXVECTOR2 *, const D3DXVECTOR2 *,
		float, float);							// +0x0C0
	D3DXVECTOR3 *(__stdcall *vec3Hermite)(D3DXVECTOR3 *,
		const D3DXVECTOR3 *, const D3DXVECTOR3 *, const D3DXVECTOR3 *,
		const D3DXVECTOR3 *, float);					// +0x0C4
	unsigned int reservedC8[2];
	D3DXVECTOR4 *(__stdcall *vec4Hermite)(D3DXVECTOR4 *,
		const D3DXVECTOR4 *, const D3DXVECTOR4 *, const D3DXVECTOR4 *,
		const D3DXVECTOR4 *, float);					// +0x0D0
	D3DXVECTOR4 *(__stdcall *vec4CatmullRom)(D3DXVECTOR4 *,
		const D3DXVECTOR4 *, const D3DXVECTOR4 *, const D3DXVECTOR4 *,
		const D3DXVECTOR4 *, float);					// +0x0D4
	unsigned int reservedD8[5];
	D3DXVECTOR4 *(__stdcall *vec2TransformArray)(D3DXVECTOR4 *,
		unsigned int, const D3DXVECTOR2 *, unsigned int,
		const D3DXMATRIX *, unsigned int);				// +0x0EC
	D3DXVECTOR2 *(__stdcall *vec2TransformCoordArray)(D3DXVECTOR2 *,
		unsigned int, const D3DXVECTOR2 *, unsigned int,
		const D3DXMATRIX *, unsigned int);				// +0x0F0
	D3DXVECTOR2 *(__stdcall *vec2TransformNormalArray)(D3DXVECTOR2 *,
		unsigned int, const D3DXVECTOR2 *, unsigned int,
		const D3DXMATRIX *, unsigned int);				// +0x0F4
	D3DXVECTOR4 *(__stdcall *vec3TransformArray)(D3DXVECTOR4 *,
		unsigned int, const D3DXVECTOR3 *, unsigned int,
		const D3DXMATRIX *, unsigned int);				// +0x0F8
	unsigned int reservedFC[1];
	D3DXVECTOR3 *(__stdcall *vec3TransformNormalArray)(D3DXVECTOR3 *,
		unsigned int, const D3DXVECTOR3 *, unsigned int,
		const D3DXMATRIX *, unsigned int);				// +0x100
	unsigned int reserved104[1];
	D3DXVECTOR3 *(__stdcall *vec3ProjectArray)(D3DXVECTOR3 *,
		unsigned int, const D3DXVECTOR3 *, unsigned int,
		const _D3DVIEWPORT9 *, const D3DXMATRIX *, const D3DXMATRIX *,
		const D3DXMATRIX *, unsigned int);				// +0x108
	D3DXVECTOR3 *(__stdcall *vec3UnprojectArray)(D3DXVECTOR3 *,
		unsigned int, const D3DXVECTOR3 *, unsigned int,
		const _D3DVIEWPORT9 *, const D3DXMATRIX *, const D3DXMATRIX *,
		const D3DXMATRIX *, unsigned int);				// +0x10C
	D3DXPLANE *(__stdcall *planeTransformArray)(D3DXPLANE *,
		unsigned int, const D3DXPLANE *, unsigned int,
		const D3DXMATRIX *, unsigned int);				// +0x110
	unsigned int reserved114[1];
	void (__stdcall *psgpTessellateNPatch)(D3DXVECTOR3 *, D3DXVECTOR2 *,
		unsigned long, float *, float *, float *, float *,
		unsigned long);							// +0x118
	D3DXMATRIX *(__stdcall *matrixTransformation2D)(D3DXMATRIX *,
		const D3DXVECTOR2 *, float, const D3DXVECTOR2 *,
		const D3DXVECTOR2 *, float, const D3DXVECTOR2 *);		// +0x11C
	D3DXMATRIX *(__stdcall *matrixAffineTransformation2D)(D3DXMATRIX *,
		float, const D3DXVECTOR2 *, float, const D3DXVECTOR2 *);	// +0x120
};

extern D3DXFASTTABLE g_D3DXFastTable;

D3DXVECTOR2 *__stdcall Rva009F9D2EVec2Normalize(D3DXVECTOR2 *output,
	const D3DXVECTOR2 *input)
{
	return g_D3DXFastTable.vec2Normalize(output, input);
}

D3DXVECTOR2 *__stdcall Rva009F9D5EVec2Hermite(D3DXVECTOR2 *output,
	const D3DXVECTOR2 *v1, const D3DXVECTOR2 *t1, const D3DXVECTOR2 *v2,
	const D3DXVECTOR2 *t2, float s)
{
	return g_D3DXFastTable.vec2Hermite(output, v1, t1, v2, t2, s);
}

D3DXVECTOR2 *__stdcall Rva009F9E1CVec2CatmullRom(D3DXVECTOR2 *output,
	const D3DXVECTOR2 *v0, const D3DXVECTOR2 *v1, const D3DXVECTOR2 *v2,
	const D3DXVECTOR2 *v3, float s)
{
	return g_D3DXFastTable.vec2CatmullRom(output, v0, v1, v2, v3, s);
}

D3DXVECTOR2 *__stdcall Rva009F9F00Vec2BaryCentric(D3DXVECTOR2 *output,
	const D3DXVECTOR2 *v1, const D3DXVECTOR2 *v2, const D3DXVECTOR2 *v3,
	float f, float g)
{
	return g_D3DXFastTable.vec2BaryCentric(output, v1, v2, v3, f, g);
}

D3DXVECTOR4 *__stdcall Rva009F9F6DVec2TransformArray(D3DXVECTOR4 *output,
	unsigned int outStride, const D3DXVECTOR2 *input, unsigned int inStride,
	const D3DXMATRIX *matrix, unsigned int count)
{
	return g_D3DXFastTable.vec2TransformArray(output, outStride, input,
		inStride, matrix, count);
}

D3DXVECTOR2 *__stdcall Rva009F9FB0Vec2TransformCoordArray(D3DXVECTOR2 *output,
	unsigned int outStride, const D3DXVECTOR2 *input, unsigned int inStride,
	const D3DXMATRIX *matrix, unsigned int count)
{
	return g_D3DXFastTable.vec2TransformCoordArray(output, outStride, input,
		inStride, matrix, count);
}

D3DXVECTOR2 *__stdcall Rva009F9FF5Vec2TransformNormalArray(D3DXVECTOR2 *output,
	unsigned int outStride, const D3DXVECTOR2 *input, unsigned int inStride,
	const D3DXMATRIX *matrix, unsigned int count)
{
	return g_D3DXFastTable.vec2TransformNormalArray(output, outStride, input,
		inStride, matrix, count);
}

D3DXVECTOR3 *__stdcall Rva009FA041Vec3Hermite(D3DXVECTOR3 *output,
	const D3DXVECTOR3 *v1, const D3DXVECTOR3 *t1, const D3DXVECTOR3 *v2,
	const D3DXVECTOR3 *t2, float s)
{
	return g_D3DXFastTable.vec3Hermite(output, v1, t1, v2, t2, s);
}

D3DXVECTOR4 *__stdcall Rva009FA37DVec3TransformArray(D3DXVECTOR4 *output,
	unsigned int outStride, const D3DXVECTOR3 *input, unsigned int inStride,
	const D3DXMATRIX *matrix, unsigned int count)
{
	return g_D3DXFastTable.vec3TransformArray(output, outStride, input,
		inStride, matrix, count);
}

D3DXVECTOR3 *__stdcall Rva009FA548Vec3TransformNormalArray(D3DXVECTOR3 *output,
	unsigned int outStride, const D3DXVECTOR3 *input, unsigned int inStride,
	const D3DXMATRIX *matrix, unsigned int count)
{
	return g_D3DXFastTable.vec3TransformNormalArray(output, outStride, input,
		inStride, matrix, count);
}

D3DXVECTOR3 *__stdcall Rva009FA5DDVec3Project(D3DXVECTOR3 *output,
	const D3DXVECTOR3 *input, const _D3DVIEWPORT9 *viewport,
	const D3DXMATRIX *projection, const D3DXMATRIX *view,
	const D3DXMATRIX *world)
{
	return g_D3DXFastTable.vec3Project(output, input, viewport, projection,
		view, world);
}

D3DXVECTOR3 *__stdcall Rva009FA5F4Vec3ProjectArray(D3DXVECTOR3 *output,
	unsigned int outStride, const D3DXVECTOR3 *input, unsigned int inStride,
	const _D3DVIEWPORT9 *viewport, const D3DXMATRIX *projection,
	const D3DXMATRIX *view, const D3DXMATRIX *world, unsigned int count)
{
	return g_D3DXFastTable.vec3ProjectArray(output, outStride, input,
		inStride, viewport, projection, view, world, count);
}

D3DXVECTOR3 *__stdcall Rva009FA60BVec3Unproject(D3DXVECTOR3 *output,
	const D3DXVECTOR3 *input, const _D3DVIEWPORT9 *viewport,
	const D3DXMATRIX *projection, const D3DXMATRIX *view,
	const D3DXMATRIX *world)
{
	return g_D3DXFastTable.vec3Unproject(output, input, viewport, projection,
		view, world);
}

D3DXVECTOR3 *__stdcall Rva009FA64FVec3UnprojectArray(D3DXVECTOR3 *output,
	unsigned int outStride, const D3DXVECTOR3 *input, unsigned int inStride,
	const _D3DVIEWPORT9 *viewport, const D3DXMATRIX *projection,
	const D3DXMATRIX *view, const D3DXMATRIX *world, unsigned int count)
{
	return g_D3DXFastTable.vec3UnprojectArray(output, outStride, input,
		inStride, viewport, projection, view, world, count);
}

D3DXVECTOR4 *__stdcall Rva009FA662Vec4Cross(D3DXVECTOR4 *output,
	const D3DXVECTOR4 *v1, const D3DXVECTOR4 *v2, const D3DXVECTOR4 *v3)
{
	return g_D3DXFastTable.vec4Cross(output, v1, v2, v3);
}

D3DXVECTOR4 *__stdcall Rva009FA765Vec4Normalize(D3DXVECTOR4 *output,
	const D3DXVECTOR4 *input)
{
	return g_D3DXFastTable.vec4Normalize(output, input);
}

D3DXVECTOR4 *__stdcall Rva009FA795Vec4Hermite(D3DXVECTOR4 *output,
	const D3DXVECTOR4 *v1, const D3DXVECTOR4 *t1, const D3DXVECTOR4 *v2,
	const D3DXVECTOR4 *t2, float s)
{
	return g_D3DXFastTable.vec4Hermite(output, v1, t1, v2, t2, s);
}

D3DXVECTOR4 *__stdcall Rva009FA896Vec4CatmullRom(D3DXVECTOR4 *output,
	const D3DXVECTOR4 *v0, const D3DXVECTOR4 *v1, const D3DXVECTOR4 *v2,
	const D3DXVECTOR4 *v3, float s)
{
	return g_D3DXFastTable.vec4CatmullRom(output, v0, v1, v2, v3, s);
}

D3DXMATRIX *__stdcall Rva009FB093MatrixMultiplyTranspose(D3DXMATRIX *output,
	const D3DXMATRIX *first, const D3DXMATRIX *second)
{
	return g_D3DXFastTable.matrixMultiplyTranspose(output, first, second);
}

D3DXMATRIX *__stdcall Rva009FBCDBMatrixRotationYawPitchRoll(D3DXMATRIX *output,
	float yaw, float pitch, float roll)
{
	return g_D3DXFastTable.matrixRotationYawPitchRoll(output, yaw, pitch, roll);
}

D3DXMATRIX *__stdcall Rva009FBCF2MatrixTransformation(D3DXMATRIX *output,
	const D3DXVECTOR3 *scalingCenter, const D3DXQUATERNION *scalingRotation,
	const D3DXVECTOR3 *scaling, const D3DXVECTOR3 *rotationCenter,
	const D3DXQUATERNION *rotation, const D3DXVECTOR3 *translation)
{
	return g_D3DXFastTable.matrixTransformation(output, scalingCenter,
		scalingRotation, scaling, rotationCenter, rotation, translation);
}

D3DXMATRIX *__stdcall Rva009FBD92MatrixTransformation2D(D3DXMATRIX *output,
	const D3DXVECTOR2 *scalingCenter, float scalingRotation,
	const D3DXVECTOR2 *scaling, const D3DXVECTOR2 *rotationCenter,
	float rotation, const D3DXVECTOR2 *translation)
{
	return g_D3DXFastTable.matrixTransformation2D(output, scalingCenter,
		scalingRotation, scaling, rotationCenter, rotation, translation);
}

D3DXMATRIX *__stdcall Rva009FBE6CMatrixAffineTransformation(D3DXMATRIX *output,
	float scaling, const D3DXVECTOR3 *rotationCenter,
	const D3DXQUATERNION *rotation, const D3DXVECTOR3 *translation)
{
	return g_D3DXFastTable.matrixAffineTransformation(output, scaling,
		rotationCenter, rotation, translation);
}

D3DXMATRIX *__stdcall Rva009FC012MatrixAffineTransformation2D(D3DXMATRIX *output,
	float scaling, const D3DXVECTOR2 *rotationCenter, float rotation,
	const D3DXVECTOR2 *translation)
{
	return g_D3DXFastTable.matrixAffineTransformation2D(output, scaling,
		rotationCenter, rotation, translation);
}

D3DXMATRIX *__stdcall Rva009FC8F6MatrixShadow(D3DXMATRIX *output,
	const D3DXVECTOR4 *light, const D3DXPLANE *plane)
{
	return g_D3DXFastTable.matrixShadow(output, light, plane);
}

D3DXMATRIX *__stdcall Rva009FC909MatrixReflect(D3DXMATRIX *output,
	const D3DXPLANE *plane)
{
	return g_D3DXFastTable.matrixReflect(output, plane);
}

void __stdcall Rva009FC91CQuaternionToAxisAngle(const D3DXQUATERNION *input,
	D3DXVECTOR3 *axis, float *angle)
{
	g_D3DXFastTable.quaternionToAxisAngle(input, axis, angle);
}

D3DXQUATERNION *__stdcall Rva009FC964QuaternionRotationMatrix(
	D3DXQUATERNION *output, const D3DXMATRIX *matrix)
{
	return g_D3DXFastTable.quaternionRotationMatrix(output, matrix);
}

D3DXQUATERNION *__stdcall Rva009FCABEQuaternionRotationAxis(
	D3DXQUATERNION *output, const D3DXVECTOR3 *axis, float angle)
{
	return g_D3DXFastTable.quaternionRotationAxis(output, axis, angle);
}

D3DXQUATERNION *__stdcall Rva009FCCE3QuaternionNormalize(D3DXQUATERNION *output,
	const D3DXQUATERNION *input)
{
	return g_D3DXFastTable.quaternionNormalize(output, input);
}

D3DXQUATERNION *__stdcall Rva009FD0D3QuaternionSquad(D3DXQUATERNION *output,
	const D3DXQUATERNION *q1, const D3DXQUATERNION *a,
	const D3DXQUATERNION *b, const D3DXQUATERNION *c, float t)
{
	return g_D3DXFastTable.quaternionSquad(output, q1, a, b, c, t);
}

void __stdcall Rva009FD141QuaternionSquadSetup(D3DXQUATERNION *aOut,
	D3DXQUATERNION *bOut, D3DXQUATERNION *cOut, const D3DXQUATERNION *q0,
	const D3DXQUATERNION *q1, const D3DXQUATERNION *q2,
	const D3DXQUATERNION *q3)
{
	g_D3DXFastTable.quaternionSquadSetup(aOut, bOut, cOut, q0, q1, q2, q3);
}

D3DXQUATERNION *__stdcall Rva009FD176QuaternionBaryCentric(
	D3DXQUATERNION *output, const D3DXQUATERNION *q1,
	const D3DXQUATERNION *q2, const D3DXQUATERNION *q3, float f, float g)
{
	return g_D3DXFastTable.quaternionBaryCentric(output, q1, q2, q3, f, g);
}

D3DXVECTOR3 *__stdcall Rva009FD2C5PlaneIntersectLine(D3DXVECTOR3 *output,
	const D3DXPLANE *plane, const D3DXVECTOR3 *v1, const D3DXVECTOR3 *v2)
{
	return g_D3DXFastTable.planeIntersectLine(output, plane, v1, v2);
}

D3DXPLANE *__stdcall Rva009FD3C5PlaneFromPoints(D3DXPLANE *output,
	const D3DXVECTOR3 *v1, const D3DXVECTOR3 *v2, const D3DXVECTOR3 *v3)
{
	return g_D3DXFastTable.planeFromPoints(output, v1, v2, v3);
}

D3DXPLANE *__stdcall Rva009FD47APlaneTransform(D3DXPLANE *output,
	const D3DXPLANE *plane, const D3DXMATRIX *matrix)
{
	return g_D3DXFastTable.planeTransform(output, plane, matrix);
}

D3DXPLANE *__stdcall Rva009FD530PlaneTransformArray(D3DXPLANE *output,
	unsigned int outStride, const D3DXPLANE *input, unsigned int inStride,
	const D3DXMATRIX *matrix, unsigned int count)
{
	return g_D3DXFastTable.planeTransformArray(output, outStride, input,
		inStride, matrix, count);
}

void __stdcall Rva009FD9BBPsgpTessellateNPatch(D3DXVECTOR3 *dest,
	D3DXVECTOR2 *uv, unsigned long count, float *b0, float *b1, float *b2,
	float *b3, unsigned long stride)
{
	g_D3DXFastTable.psgpTessellateNPatch(dest, uv, count, b0, b1, b2, b3,
		stride);
}

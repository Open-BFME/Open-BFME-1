// cl: /DNDEBUG /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/shims/sweep
// MeshGeometryClass::get_deformed_vertices, the overload that writes positions
// and normals (retail 0x00925D10). The mesh has one or two bind-pose streams
// with planar bone and percent-weight arrays and a precomputed list of runs.
// BFME 2's version of the function guided the shape.

#include "matrix3d.h"
#include "sharebuf.h"

extern const float g_01076C24;
void rva009371E0Inc();

struct Rva00925D10Pivot
{
	char m_pad0[0x44];
	Matrix3D m_tm;
	char m_pad1[0x40];
};

class HTreeClass
{
public:
	char m_pad0[0x14];
	Rva00925D10Pivot *Pivot;
};

struct Matrix3DBlend : public Matrix3D
{
	__forceinline void blendPositions(const Vector3 *in, const Matrix3DBlend &t2, const Vector3 *in2, Vector3 *out, int count) const
	{
		while (count--) {
			out->X = Row[0].X * in->X + Row[0].Y * in->Y + Row[0].Z * in->Z + Row[0].W
				+ t2.Row[0].X * in2->X + t2.Row[0].Y * in2->Y + t2.Row[0].Z * in2->Z + t2.Row[0].W;
			out->Y = Row[1].X * in->X + Row[1].Y * in->Y + Row[1].Z * in->Z + Row[1].W
				+ t2.Row[1].X * in2->X + t2.Row[1].Y * in2->Y + t2.Row[1].Z * in2->Z + t2.Row[1].W;
			out->Z = Row[2].X * in->X + Row[2].Y * in->Y + Row[2].Z * in->Z + Row[2].W
				+ t2.Row[2].X * in2->X + t2.Row[2].Y * in2->Y + t2.Row[2].Z * in2->Z + t2.Row[2].W;
			++in;
			++in2;
			++out;
		}
	}
	__forceinline void blendNormals(const Vector3 *in, const Matrix3DBlend &t2, const Vector3 *in2, Vector3 *out, int count) const
	{
		while (count--) {
			out->X = Row[0].X * in->X + Row[0].Y * in->Y + Row[0].Z * in->Z
				+ t2.Row[0].X * in2->X + t2.Row[0].Y * in2->Y + t2.Row[0].Z * in2->Z;
			out->Y = Row[1].X * in->X + Row[1].Y * in->Y + Row[1].Z * in->Z
				+ t2.Row[1].X * in2->X + t2.Row[1].Y * in2->Y + t2.Row[1].Z * in2->Z;
			out->Z = Row[2].X * in->X + Row[2].Y * in->Y + Row[2].Z * in->Z
				+ t2.Row[2].X * in2->X + t2.Row[2].Y * in2->Y + t2.Row[2].Z * in2->Z;
			++in;
			++in2;
			++out;
		}
	}
	__forceinline void transformPositions(const Vector3 *in, Vector3 *out, int count) const
	{
		while (count--) {
			out->X = (Row[0][0] * (*in)[0] + Row[0][1] * (*in)[1] + Row[0][2] * (*in)[2] + Row[0].W);
			out->Y = (Row[1][0] * (*in)[0] + Row[1][1] * (*in)[1] + Row[1][2] * (*in)[2] + Row[1].W);
			out->Z = (Row[2][0] * (*in)[0] + Row[2][1] * (*in)[1] + Row[2][2] * (*in)[2] + Row[2].W);
			++in;
			++out;
		}
	}
	__forceinline void rotateNormals(const Vector3 *in, Vector3 *out, int count) const
	{
		while (count--) {
			out->X = (Row[0][0] * (*in)[0]) + (Row[0][1] * (*in)[1]) + (Row[0][2] * (*in)[2]);
			out->Y = (Row[1][0] * (*in)[0] + Row[1][1] * (*in)[1] + Row[1][2] * (*in)[2]);
			out->Z = (Row[2][0] * (*in)[0]) + (Row[2][1] * (*in)[1]) + (Row[2][2] * (*in)[2]);
			++in;
			++out;
		}
	}
};

class MeshGeometryClass
{
protected:
	void get_deformed_vertices(Vector3 *dst_vert, Vector3 *dst_norm, const HTreeClass *htree);

	char m_pad0[0x28];
	int VertexCount;
	char m_pad1[4];
	ShareBufferClass<Vector3> *Vertex[2];
	char m_pad2[8];
	ShareBufferClass<Vector3> *VertexNorm[2];
	char m_pad3[0x10];
	ShareBufferClass<unsigned short> *VertexBoneLink;
	ShareBufferClass<unsigned short> *VertexBoneRun;
};

void MeshGeometryClass::get_deformed_vertices(Vector3 *dst_vert, Vector3 *dst_norm, const HTreeClass *htree)
{
	if (VertexBoneRun == 0 || VertexBoneLink == 0 || htree == 0)
		return;

	int streams = 1;
	if (Vertex[1] != 0)
		streams = 2;

	Vector3 *srcV[2];
	Vector3 *srcN[2];
	int i;
	for (i = 0; i < streams; i++) {
		if (Vertex[i] != 0)
			srcV[i] = (Vector3 *)Vertex[i]->Get_Array();
		else
			srcV[i] = 0;
		if (VertexNorm[i] != 0)
			srcN[i] = (Vector3 *)VertexNorm[i]->Get_Array();
		else
			srcN[i] = 0;
	}

	unsigned short *runs = (unsigned short *)VertexBoneRun->Get_Array();
	unsigned short *links = (unsigned short *)VertexBoneLink->Get_Array();

	rva009371E0Inc();

	int count = VertexCount;
	int left = count;
	while (left > 0) {
		int n = runs[1];
		runs += 2;
		left -= n;
		int b0 = links[0];
		int b1 = links[count];
		if (streams == 2 && b1 != 0) {
			const Matrix3D *t0 = 0;
			const Matrix3D *t1 = 0;
			float w0 = (float)links[count * 2];
			float w1 = (float)links[count * 3];
			w0 *= g_01076C24;
			w1 *= g_01076C24;
			t0 = &htree->Pivot[b0].m_tm;
			Matrix3D m0 = *t0;
			t1 = &htree->Pivot[b1].m_tm;
			Matrix3D m1 = *t1;
			for (int r3 = 0; r3 < 3; r3++) {
				m0[r3] *= w0;
				m1[r3] *= w1;
			}
			((const Matrix3DBlend &)m0).blendPositions(srcV[0], (const Matrix3DBlend &)m1, srcV[1], dst_vert, n);
			((const Matrix3DBlend &)m0).blendNormals(srcN[0], (const Matrix3DBlend &)m1, srcN[1], dst_norm, n);
		} else {
			const Matrix3DBlend &tm =
				(const Matrix3DBlend &)htree->Pivot[b0].m_tm;
			tm.transformPositions(srcV[0], dst_vert, n);
			tm.rotateNormals(srcN[0], dst_norm, n);
		}
		links += n;
		for (i = 0; i < streams; i++) {
			srcV[i] += n;
			srcN[i] += n;
		}
		dst_vert += n;
		dst_norm += n;
	}
}

// cl: /DNDEBUG /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/shims/sweep
// MeshGeometryClass::get_deformed_vertices, the overload that writes positions
// only (retail 0x00925860). MeshGeometryDeformedVertices.cpp has the one with
// normals; both follow BFME 2's version of the function.

#include "matrix3d.h"
#include "sharebuf.h"

extern float g_01076C24;
void rva009371E0Inc();

struct Rva00925860Pivot
{
	char m_pad0[0x44];
	Matrix3D m_tm;
	char m_pad1[0x40];
};

class HTreeClass
{
public:
	char m_pad0[0x14];
	Rva00925860Pivot *Pivot;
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
};

class MeshGeometryClass
{
protected:
	void get_deformed_vertices(Vector3 *dst_vert, const HTreeClass *htree);

	char pad_00[0x28];
	int VertexCount;
	char pad_2c[4];
	ShareBufferClass<Vector3> *Vertex[2];
	char pad_38[0x20];
	ShareBufferClass<unsigned short> *VertexBoneLink;
	ShareBufferClass<unsigned short> *VertexBoneRun;
};

void MeshGeometryClass::get_deformed_vertices(Vector3 *dst_vert, const HTreeClass *htree)
{
	if (VertexBoneRun == 0 || VertexBoneLink == 0 || htree == 0)
		return;

	int streams = 1;
	if (Vertex[1] != 0)
		streams = 2;

	Vector3 *srcV[2];
	int i;
	for (i = 0; i < streams; i++) {
		if (Vertex[i] != 0)
			srcV[i] = (Vector3 *)Vertex[i]->Get_Array();
		else
			srcV[i] = 0;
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
		} else {
			const Matrix3D &tm = htree->Pivot[b0].m_tm;
			tm.mulVector3Array(srcV[0], dst_vert, n);
		}
		links += n;
		for (i = 0; i < streams; i++) {
			srcV[i] += n;
		}
		dst_vert += n;
	}
}

// Link-Census: the name below has a byte-matched retail definition under another name.
#pragma comment(linker, "/alternatename:?g_01076C24@@3MA=?g_01076C24@@3MB")

// ?rva007C05E0@BfmeShadowBufferEntry@@QAEIPAVVector3@@GPAGABV2@@Z
// Writes the sides of a shadow volume. When the mesh has fewer vertices than
// four per edge, every vertex goes in once at the mesh and once moved by the
// offset, and the edges index into those; otherwise each edge gets a quad of
// its own. Returns the number of vertices written.
// Sibling of BfmeVolumetricShadowBufferEntryRender.cpp; the caller in
// W3DVolumetricShadowV2.cpp reaches this body through ILT 0x0000553D.
// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHs-c- /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWDebug

#include "vector3.h"

struct BfmeShadowMeshModel
{
	unsigned char m_beforeVertexCount[0x28];
	int m_vertexCount;
};

struct BfmeShadowMesh
{
	unsigned char m_beforeModel[0xc8];
	BfmeShadowMeshModel *m_model;
};

struct BfmeShadowEdge
{
	int m_vertex0;
	int m_vertex1;
};

struct BfmeShadowBufferEntry
{
	BfmeShadowMesh *m_mesh;
	Vector3 *m_allocation0;
	unsigned char *m_allocation1;
	BfmeShadowEdge *m_allocation2;
	unsigned int m_reserved10;
	unsigned char m_reserved14;

	unsigned int rva007C05E0(Vector3 *vertex, unsigned short vertexBase,
		unsigned short *index, const Vector3 &offset);
};

unsigned int BfmeShadowBufferEntry::rva007C05E0(Vector3 *vertex,
	unsigned short vertexBase, unsigned short *index, const Vector3 &offset)
{
	int count = m_mesh->m_model->m_vertexCount;
	int quadVertices = m_reserved10 * 4;
	int sharedVertices = count * 2;

	if (sharedVertices < quadVertices)
	{
		int i, j;
		for (i = 0; i < count; ++i)
			*vertex++ = m_allocation0[i];
		for (j = 0; j < count; ++j)
			*vertex++ = m_allocation0[j] + offset;

		BfmeShadowEdge *edge = m_allocation2;
		for (int e = m_reserved10; e > 0; --e, ++edge, index += 6)
		{
			index[0] = (unsigned short)(edge->m_vertex0 + count) + vertexBase;
			index[1] = edge->m_vertex1 + vertexBase;
			index[2] = edge->m_vertex0 + vertexBase;
			index[3] = edge->m_vertex1 + vertexBase;
			index[4] = (unsigned short)(edge->m_vertex0 + count) + vertexBase;
			index[5] = (unsigned short)(edge->m_vertex1 + count) + vertexBase;
		}
		return count * 2;
	}

	BfmeShadowEdge *edge = m_allocation2;
	for (int e = m_reserved10; e > 0; --e, ++edge, vertex += 4)
	{
		vertex[0] = m_allocation0[edge->m_vertex0];
		vertex[1] = m_allocation0[edge->m_vertex1];
		vertex[2] = m_allocation0[edge->m_vertex0] + offset;
		vertex[3] = m_allocation0[edge->m_vertex1] + offset;
	}

	// Two 16-bit indices per store: quad (0, 1, 2, 3) as 2 1 0 1 2 3.
	unsigned int base = vertexBase | (vertexBase << 16);
	unsigned int *pairs = (unsigned int *)index;
	for (int q = m_reserved10; q > 0; --q, pairs += 3, base += 0x40004)
	{
		pairs[0] = base + 0x10002;
		pairs[1] = base + 0x10000;
		pairs[2] = base + 0x30002;
	}
	return m_reserved10 * 4;
}

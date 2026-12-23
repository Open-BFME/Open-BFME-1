// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc

// BaseHeightMapRenderObjClass::rva006C96B0 (1587 bytes): rebuilds the vertex and
// index buffers of the tree ground projections. The statements follow the BFME 2
// version of the method; the class views below model only what the body reads.

#include "../../../../GameEngine/Include/Common/ScalarTypes.h"

struct Coord3D;
struct Rva00733E30Coord3 { Real x, y, z; };
struct Rva00733E30Coord2 { Real x, y; };

class W3DTreeBuffer
{
public:
	bool query(Int index, Rva00733E30Coord3 *position, Real *radius, Rva00733E30Coord2 *scale, Rva00733E30Coord2 *offset);

	unsigned char m_unmodelled000000[0x2A7CB0];
	Int m_numTrees;
};

class IndexBufferClass
{
public:
	class WriteLockClass
	{
	public:
		WriteLockClass(IndexBufferClass *indexBuffer, int flags);
		~WriteLockClass();
		unsigned short *Get_Index_Array() { return indices; }
	private:
		IndexBufferClass *index_buffer;
		unsigned short *indices;
	};
};

class VertexBufferClass
{
public:
	class WriteLockClass
	{
	public:
		WriteLockClass(VertexBufferClass *vertexBuffer, int flags);
		~WriteLockClass();
		void *Get_Vertex_Array() { return Vertices; }
	private:
		VertexBufferClass *VertexBuffer;
		void *Vertices;
	};
};

// The projection vertex format: position, diffuse and one texture coordinate.
struct VertexFormatXYZDUV1
{
	Real x, y, z;
	UnsignedInt diffuse;
	Real u1, v1;
};

class Gen_0074B410
{
public:
	bool bfmeBitA(Int x, Int y) const;
};

struct Rva006C96B0Map
{
	unsigned char m_beforeWidth[8];
	Int m_width;
	Int m_height;
	Int m_borderSize;
};

class GlobalData
{
public:
	unsigned char m_beforeTreeFlag[0x65];
	Bool m_useShadowDecals;
};
extern GlobalData *TheWritableGlobalData;

extern "C" __declspec(dllimport) double __cdecl BfmeFloorER(double value);
extern "C" __declspec(dllimport) double __cdecl bfmeMathVE(double value);

static __forceinline Real floorReal(Real value) { return (Real)BfmeFloorER(value); }
static __forceinline Real ceilReal(Real value) { return (Real)bfmeMathVE(value); }

__forceinline long fast_float2long_round(float f)
{
	long i;
	__asm {
		fld [f]
		fistp [i]
	}
	return i;
}

class BaseHeightMapRenderObjClass
{
public:
	virtual void slot000();
	virtual void slot004();
	virtual void slot008();
	virtual void slot00C();
	virtual void slot010();
	virtual void slot014();
	virtual void slot018();
	virtual void slot01C();
	virtual void slot020();
	virtual void slot024();
	virtual void slot028();
	virtual void slot02C();
	virtual void slot030();
	virtual void slot034();
	virtual void slot038();
	virtual void slot03C();
	virtual void slot040();
	virtual void slot044();
	virtual void slot048();
	virtual void slot04C();
	virtual void slot050();
	virtual void slot054();
	virtual void slot058();
	virtual void slot05C();
	virtual void slot060();
	virtual void slot064();
	virtual void slot068();
	virtual void slot06C();
	virtual void slot070();
	virtual void slot074();
	virtual void slot078();
	virtual void slot07C();
	virtual void slot080();
	virtual void slot084();
	virtual void slot088();
	virtual void slot08C();
	virtual void slot090();
	virtual void slot094();
	virtual void slot098();
	virtual void slot09C();
	virtual void slot0A0();
	virtual void slot0A4();
	virtual void slot0A8();
	virtual void slot0AC();
	virtual void slot0B0();
	virtual void slot0B4();
	virtual void slot0B8();
	virtual void slot0BC();
	virtual void slot0C0();
	virtual void slot0C4();
	virtual void slot0C8();
	virtual void slot0CC();
	virtual void slot0D0();
	virtual void slot0D4();
	virtual void slot0D8();
	virtual void slot0DC();
	virtual void slot0E0();
	virtual void slot0E4();
	virtual void slot0E8();
	virtual void slot0EC();
	virtual void slot0F0();
	virtual void slot0F4();
	virtual void slot0F8();
	virtual void slot0FC();
	virtual void slot100();
	virtual void slot104();
	virtual void slot108();
	virtual void slot10C();
	virtual void slot110();
	virtual void slot114();
	virtual void slot118();
	virtual void slot11C();
	virtual void slot120();
	virtual void slot124();
	virtual void slot128();
	virtual void slot12C();
	virtual void slot130();
	virtual void slot134();
	virtual void slot138();
	virtual void slot13C();
	virtual void slot140();
	virtual void slot144();
	virtual void slot148();
	virtual void slot14C();
	virtual void slot150();
	virtual void slot154();
	virtual void slot158();
	virtual void slot15C();
	virtual void slot160();
	virtual void slot164();
	virtual void slot168();
	virtual void slot16C();
	virtual void slot170();
	virtual void slot174();
	virtual void slot178();
	virtual void slot17C();
	virtual void slot180();
	virtual void slot184();
	virtual void slot188();
	virtual void slot18C();
	virtual void slot190();
	virtual void slot194();
	virtual void slot198();
	virtual void slot19C();
	virtual void slot1A0();
	virtual void slot1A4();
	virtual void slot1A8();
	virtual void slot1AC();
	virtual void slot1B0();
	virtual void slot1B4();
	virtual void slot1B8();
	virtual void slot1BC();
	virtual void slot1C0();
	virtual void slot1C4();
	virtual void slot1C8();
	virtual void slot1CC();
	virtual void slot1D0();
	virtual void slot1D4();
	virtual void slot1D8();
	virtual void slot1DC();
	virtual void slot1E0();
	virtual void slot1E4();
	virtual void slot1E8();
	virtual void slot1EC();
	virtual void slot1F0();
	virtual void slot1F4();
	virtual void slot1F8();
	virtual void slot1FC();
	virtual void slot200();
	virtual void slot204();
	virtual void slot208();
	virtual void slot20C();
	virtual void slot210();
	virtual void slot214();
	virtual void slot218();
	virtual void slot21C();
	virtual void slot220();
	virtual void slot224();
	virtual void slot228();
	virtual void slot22C();
	virtual void slot230();
	virtual void slot234();
	virtual void slot238();
	virtual void slot23C();
	virtual void slot240();
	virtual void slot244();
	virtual Real getHeightMapHeight(Real x, Real y, Coord3D *normal) const;
	UnsignedShort getClipHeight(Int x, Int y) const;

protected:
	void rva006C96B0();

private:
	unsigned char m_beforeBuffers[0x2FD8 - 4];
	VertexBufferClass *m_vertexProjection;
	IndexBufferClass *m_indexProjection;
	Int m_numProjections;
	Int m_curNumProjectionVertices;
	Int m_curNumProjectionIndices;
	Int m_maxProjectionVertices;
	Int m_maxProjectionIndices;
	Rva006C96B0Map *m_map;
	unsigned char m_beforeTreeBuffer[0x3094 - 0x2FF8];
	W3DTreeBuffer *m_treeBuffer;
};

void BaseHeightMapRenderObjClass::rva006C96B0()
{
	if (m_treeBuffer == 0)
		return;
	m_numProjections = 0;
	m_curNumProjectionVertices = 0;
	m_curNumProjectionIndices = 0;
	if (!TheWritableGlobalData->m_useShadowDecals)
		return;

	IndexBufferClass::WriteLockClass lockIdxBuffer(m_indexProjection, 0);
	UnsignedShort *curIb = lockIdxBuffer.Get_Index_Array();
	VertexBufferClass::WriteLockClass lockVtxBuffer(m_vertexProjection, 0);
	VertexFormatXYZDUV1 *curVb = (VertexFormatXYZDUV1 *)lockVtxBuffer.Get_Vertex_Array();

	Int borderSize = m_map->m_borderSize;
	Int numTrees = m_treeBuffer->m_numTrees;
	for (Int curTree = 0; curTree < numTrees; curTree++)
	{
		Rva00733E30Coord3 loc;
		Real radius;
		Rva00733E30Coord2 scale;
		Rva00733E30Coord2 offset;
		if (!m_treeBuffer->query(curTree, &loc, &radius, &scale, &offset))
			continue;

		Int minX = fast_float2long_round(floorReal((loc.x - radius) * 0.1f));
		Int minY = fast_float2long_round(floorReal((loc.y - radius) * 0.1f));
		if (minX < -borderSize)
			minX = -borderSize;
		if (minY < -borderSize)
			minY = -borderSize;
		Int maxX = fast_float2long_round(ceilReal((loc.x + radius) * 0.1f)) + 1;
		Int maxY = fast_float2long_round(ceilReal((loc.y + radius) * 0.1f)) + 1;
		if (maxX > m_map->m_width - borderSize)
		{
			Int extent = m_map->m_width;
			maxX = extent - borderSize;
		}
		if (maxY > m_map->m_height - borderSize)
		{
			Int extent = m_map->m_height;
			maxY = extent - borderSize;
		}
		Int startVertex = m_curNumProjectionVertices;
		Int j, i;
		for (j = minY; j < maxY; j++)
		{
			Real Y = j * 10.0f;
			for (i = minX; i < maxX; i++)
			{
				if (m_curNumProjectionVertices >= m_maxProjectionVertices)
				{
					m_curNumProjectionVertices = startVertex;
					return;
				}
				Real X = i * 10.0f;
				Real U = (X - loc.x) / (2 * radius) + 0.5f;
				Real V = (Y - loc.y) / (2 * radius) + 0.5f;
				Real x = X;
				Real y = Y;
				if (!(U < 0.0f || U > 1.0f || V < 0.0f || V > 1.0f))
				{
					U = U * scale.x + offset.x;
					V = V * scale.y + offset.y;
					curVb->z = (Real)getClipHeight(i + borderSize, j + borderSize) * 0.0390625f + 1.0f;
				}
				else
				{
					if (U < 0.0f)
					{
						x -= U * radius * 2;
						U = 0.0f;
					}
					else if (U > 1.0f)
					{
						x -= (U - 1.0f) * radius * 2;
						U = 1.0f;
					}
					if (V < 0.0f)
					{
						y -= V * radius * 2;
						V = 0.0f;
					}
					else if (V > 1.0f)
					{
						y -= (V - 1.0f) * radius * 2;
						V = 1.0f;
					}
					U = U * scale.x + offset.x;
					V = V * scale.y + offset.y;
					curVb->z = getHeightMapHeight(x, y, 0) + 1.0f;
				}
				curVb->u1 = U;
				curVb->v1 = V;
				curVb->x = x;
				curVb->y = y;
				curVb->diffuse = 0xffffffff;
				curVb++;
				m_curNumProjectionVertices++;
			}
		}

		Int yOffset = maxX - minX;
		for (j = 0; j < maxY - minY - 1; j++)
		{
			Int yNdx = j + minY + borderSize;
			for (i = 0; i < maxX - minX - 1; i++)
			{
				if (m_curNumProjectionIndices + 6 > m_maxProjectionIndices)
					return;
				Int xNdx = i + minX + borderSize;
				bool flipState = ((const Gen_0074B410 *)m_map)->bfmeBitA(xNdx, yNdx);
				const Int row = j;
				if (flipState)
				{
					*curIb++ = startVertex + row * yOffset + i + 1;
					*curIb++ = startVertex + (j + 1) * yOffset + i;
					*curIb++ = startVertex + row * yOffset + i;
					*curIb++ = startVertex + row * yOffset + i + 1;
					*curIb++ = startVertex + (j + 1) * yOffset + i + 1;
					*curIb++ = startVertex + (j + 1) * yOffset + i;
				}
				else
				{
					*curIb++ = startVertex + row * yOffset + i;
					*curIb++ = startVertex + (j + 1) * yOffset + i + 1;
					*curIb++ = startVertex + (j + 1) * yOffset + i;
					*curIb++ = startVertex + row * yOffset + i;
					*curIb++ = startVertex + row * yOffset + i + 1;
					*curIb++ = startVertex + (j + 1) * yOffset + i + 1;
				}
				m_curNumProjectionIndices += 6;
			}
		}
		m_numProjections++;
	}
}

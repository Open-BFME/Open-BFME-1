// cl: /DNDEBUG /DWIN32 /MD /EHsc /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad
// stlport

// W3DFloor::getModelVertices, retail 0x006F83F0, 618 bytes.  Transforms a floor
// mesh into the shared vertex buffer, lights every vertex and applies the
// floor's opacity.  Same job as Zero Hour's W3DBridge::getModelVertices.
//
// The name is evidenced by the retail ILT order: tools/ilt_oracle.py confirms
// ?getModelVertices@W3DFloor@@IAE... at 0x006F83F0, ?doLighting@W3DFloor@@IAE...
// at 0x006F7DA0 and ?getModelIndices@W3DFloor@@IAE... at 0x006F8720.
// doLighting never reads `this`, but it is a member: retail keeps the receiver
// in ECX from before the transform until the call.

// BFME's W3D classes use the global new and delete, not pools of their own:
// targets/game/reverse/identity_evidence/w3d-memory-pools.md
#include "always.h"
#undef W3DMPO_GLUE
#define W3DMPO_GLUE(ARGCLASS)
#include "common/GlobalData.h"
#include "W3DDevice/GameClient/HeightMap.h"
#include "WW3D2/Mesh.h"
#include "WW3D2/MeshMdl.h"
#include "WW3D2/matinfo.h"

#define MAX_FLOOR_VERTEX 15000

// The object at W3DFloor+0x28: two opacity factors, multiplied by an inline getter.
class Rva006F83F0OpacitySource
{
public:
	Real getOpacity() const { return m_opacityB0 * m_opacityB4; }

private:
	char padding00[0xb0];
	Real m_opacityB0;
	Real m_opacityB4;
};

class W3DFloor
{
protected:
	Int getModelVertices(VertexFormatXYZNDUV1 *destination_vb, Int curVertex,
		const Matrix3D &mtx, MeshClass *pMesh);
	UnsignedInt doLighting(const GlobalData::TerrainLighting *objectLighting,
		const Vector3 *emissive, UnsignedInt vertDiffuse, Real scale, UnsignedInt alpha);

	char padding00[0x28];
	Rva006F83F0OpacitySource *m_opacitySource;	// +0x28
	Vector3 m_location;			// +0x2C
	char padding38[0x48];
	Real m_opacity;				// +0x80
};

Int W3DFloor::getModelVertices(VertexFormatXYZNDUV1 *destination_vb, Int curVertex,
	const Matrix3D &mtx, MeshClass *pMesh)
{
	if (pMesh == NULL)
		return 0;

	Real opacity;
	if (m_opacitySource && m_opacitySource->getOpacity() != 1.0f)
		opacity = m_opacitySource->getOpacity();
	else
		opacity = m_opacity;
	if (opacity < 0.0f)
		opacity = 0.0f;
	else if (opacity > 1.0f)
		opacity = 1.0f;
	UnsignedInt alpha = (UnsignedInt)(opacity * 255.0);

	// TheGlobalData->m_terrainLighting[TheGlobalData->m_timeOfDay]
	const char *global = (const char *)TheGlobalData;
	const GlobalData::TerrainLighting *objectLighting =
		(const GlobalData::TerrainLighting *)(global + 0x224 + *(const Int *)(global + 0x218) * 0x6c);

	Int numVertex = pMesh->Peek_Model()->Get_Vertex_Count();
	Vector3 *pVert = pMesh->Peek_Model()->Get_Vertex_Array();

	// If we happen to have too many floors, stop.
	if (curVertex + numVertex + 2 >= MAX_FLOOR_VERTEX)
		return 0;

	Vector3 emissive(0, 0, 0);
	MaterialInfoClass *info = pMesh->Get_Material_Info();
	if (info)
	{
		VertexMaterialClass *material = info->Peek_Vertex_Material(0);
		if (material)
			material->Get_Emissive(&emissive);
		info->Release_Ref();
	}

	// BFME's MeshModelClass keeps CurMatDesc at +0x9C.
	const Vector2 *uvs = (*(MeshMatDescClass **)((char *)pMesh->Peek_Model() + 0x9c))->Get_UV_Array_By_Index(0, false);
	VertexFormatXYZNDUV1 *curVb = destination_vb + curVertex;
	UnsignedInt *vertexColors = (*(MeshMatDescClass **)((char *)pMesh->Peek_Model() + 0x9c))->Get_Color_Array(0, false);

	for (Int i = 0; i < numVertex; ++i)
	{
		curVb->u1 = uvs[i].U;
		curVb->v1 = uvs[i].V;
		Vector3 vertex, vLoc;
		Matrix3D::Transform_Vector(mtx, pVert[i], &vertex);
		vLoc = vertex;
		vLoc += m_location;
		curVb->x = vLoc.X;
		curVb->y = vLoc.Y;
		curVb->z = vLoc.Z;
		UnsignedInt color = vertexColors ? vertexColors[i] : 0xffffffff;
		curVb->diffuse = doLighting(objectLighting, &emissive, color, 1.0f, alpha);
		++curVb;
	}
	return numVertex;
}

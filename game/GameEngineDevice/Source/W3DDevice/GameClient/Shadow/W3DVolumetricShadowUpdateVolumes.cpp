// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWMath
// W3DVolumetricShadow::updateVolumes(Real) -- retail 0x007BF3C0, 824 bytes, thiscall, ret 4.
//
// Identity: the matched W3DVolumetricShadow::Update (0x007BF7D0) calls it through ILT
// 0x00039B35 with this in ECX and the extrusion length, where Zero Hour's Update calls
// updateVolumes. Body: Zero Hour's updateVolumes; its deformed-mesh branch follows the
// Open BFME 2 donor W3DVolumetricShadowRenderDynamicMeshVolume.cpp (e2e99959950e).
// BFME 1 facts read from retail: geometry +0x6C, render object +0x70, volumes +0x80,
// static vertex buffer slots +0x300, render tasks +0x800, mesh records of 0x34 bytes at
// geometry +0x14 with their count at +0x2094.

#include "../../../../../GameEngine/Include/Common/ScalarTypes.h"
#include "vector3.h"
#include "matrix3d.h"
#include "aabox.h"
#include "sphere.h"
#include "colmath.h"

class FrustumClass;

extern const FrustumClass *shadowCameraFrustum;

// Retail .data 0x00ED6848: an identity matrix of the shadow unit, not Matrix3D::Identity.
extern Matrix3D Rva00ED6848IdentityMatrix;

class BfmeShadowMesh
{
public:
	void Get_Deformed_Vertices(Vector3 *dst);
};

// Slot numbers as in W3DVolumetricShadowRenderVolume.cpp.
#define RENDOBJ_SLOT(n) virtual void slot##n(void);
class RenderObjClass
{
public:
	enum { CLASSID_MESH = 0 };
	RENDOBJ_SLOT(0) RENDOBJ_SLOT(1) RENDOBJ_SLOT(2)
	virtual int Class_ID(void) const;
	RENDOBJ_SLOT(4)
	virtual BfmeShadowMesh *slot5(void);
	RENDOBJ_SLOT(6) RENDOBJ_SLOT(7) RENDOBJ_SLOT(8) RENDOBJ_SLOT(9) RENDOBJ_SLOT(10) RENDOBJ_SLOT(11)
	RENDOBJ_SLOT(12) RENDOBJ_SLOT(13) RENDOBJ_SLOT(14) RENDOBJ_SLOT(15) RENDOBJ_SLOT(16) RENDOBJ_SLOT(17)
	RENDOBJ_SLOT(18) RENDOBJ_SLOT(19)
	virtual void Validate_Transform(void) const;
	RENDOBJ_SLOT(21) RENDOBJ_SLOT(22) RENDOBJ_SLOT(23) RENDOBJ_SLOT(24) RENDOBJ_SLOT(25) RENDOBJ_SLOT(26)
	RENDOBJ_SLOT(27) RENDOBJ_SLOT(28) RENDOBJ_SLOT(29) RENDOBJ_SLOT(30) RENDOBJ_SLOT(31) RENDOBJ_SLOT(32)
	RENDOBJ_SLOT(33) RENDOBJ_SLOT(34) RENDOBJ_SLOT(35) RENDOBJ_SLOT(36) RENDOBJ_SLOT(37) RENDOBJ_SLOT(38)
	RENDOBJ_SLOT(39) RENDOBJ_SLOT(40) RENDOBJ_SLOT(41) RENDOBJ_SLOT(42) RENDOBJ_SLOT(43) RENDOBJ_SLOT(44)
	RENDOBJ_SLOT(45) RENDOBJ_SLOT(46) RENDOBJ_SLOT(47) RENDOBJ_SLOT(48) RENDOBJ_SLOT(49) RENDOBJ_SLOT(50)
	RENDOBJ_SLOT(51) RENDOBJ_SLOT(52) RENDOBJ_SLOT(53) RENDOBJ_SLOT(54) RENDOBJ_SLOT(55) RENDOBJ_SLOT(56)
	RENDOBJ_SLOT(57) RENDOBJ_SLOT(58) RENDOBJ_SLOT(59) RENDOBJ_SLOT(60) RENDOBJ_SLOT(61) RENDOBJ_SLOT(62)
	RENDOBJ_SLOT(63) RENDOBJ_SLOT(64)
	virtual const AABoxClass &Get_Bounding_Box(void) const;
	RENDOBJ_SLOT(66) RENDOBJ_SLOT(67) RENDOBJ_SLOT(68) RENDOBJ_SLOT(69) RENDOBJ_SLOT(70) RENDOBJ_SLOT(71)
	RENDOBJ_SLOT(72) RENDOBJ_SLOT(73) RENDOBJ_SLOT(74) RENDOBJ_SLOT(75) RENDOBJ_SLOT(76) RENDOBJ_SLOT(77)
	RENDOBJ_SLOT(78) RENDOBJ_SLOT(79) RENDOBJ_SLOT(80) RENDOBJ_SLOT(81) RENDOBJ_SLOT(82) RENDOBJ_SLOT(83)
	RENDOBJ_SLOT(84) RENDOBJ_SLOT(85) RENDOBJ_SLOT(86) RENDOBJ_SLOT(87) RENDOBJ_SLOT(88) RENDOBJ_SLOT(89)
	RENDOBJ_SLOT(90) RENDOBJ_SLOT(91) RENDOBJ_SLOT(92) RENDOBJ_SLOT(93) RENDOBJ_SLOT(94)
	virtual int Is_Really_Visible(void);
	virtual int Is_Not_Hidden_At_All(void);
	RENDOBJ_SLOT(97) RENDOBJ_SLOT(98) RENDOBJ_SLOT(99) RENDOBJ_SLOT(100) RENDOBJ_SLOT(101) RENDOBJ_SLOT(102)
	RENDOBJ_SLOT(103) RENDOBJ_SLOT(104) RENDOBJ_SLOT(105) RENDOBJ_SLOT(106) RENDOBJ_SLOT(107) RENDOBJ_SLOT(108)
	RENDOBJ_SLOT(109) RENDOBJ_SLOT(110) RENDOBJ_SLOT(111) RENDOBJ_SLOT(112) RENDOBJ_SLOT(113) RENDOBJ_SLOT(114)
	RENDOBJ_SLOT(115) RENDOBJ_SLOT(116) RENDOBJ_SLOT(117) RENDOBJ_SLOT(118) RENDOBJ_SLOT(119) RENDOBJ_SLOT(120)
	RENDOBJ_SLOT(121) RENDOBJ_SLOT(122) RENDOBJ_SLOT(123) RENDOBJ_SLOT(124) RENDOBJ_SLOT(125) RENDOBJ_SLOT(126)
	RENDOBJ_SLOT(127) RENDOBJ_SLOT(128) RENDOBJ_SLOT(129) RENDOBJ_SLOT(130) RENDOBJ_SLOT(131) RENDOBJ_SLOT(132)
	RENDOBJ_SLOT(133) RENDOBJ_SLOT(134) RENDOBJ_SLOT(135) RENDOBJ_SLOT(136) RENDOBJ_SLOT(137) RENDOBJ_SLOT(138)
	virtual RenderObjClass *Peek_Lod_Model(int lod, int model) const;

	Vector3 Get_Position(void) const;
	__forceinline const Matrix3D &Get_Transform(void) const { Validate_Transform(); return m_transform; }

	char m_pad4[0x14];
	Matrix3D m_transform;		// +0x18
};
#undef RENDOBJ_SLOT

// The scratch vector for deformed vertices at 0x01306F3C: a WWLib DynamicVectorClass
// (buffer, length, flags, active count, growth step).
struct ShadowPool
{
	char m_prefix[4];
	Vector3 *m_buffer;
	int m_available;
	unsigned char m_flags[4];
	int m_count;
	int m_growthStep;

	// VectorClass::Resize, reached through ILT 0x0003FC7E
	Bool allocate(Int count, Int array);

	// DynamicVectorClass::Resize
	__forceinline Bool resize(Int count)
	{
		if (allocate(count, 0))
		{
			if (m_available < m_count) m_count = m_available;
			return true;
		}
		return false;
	}
};
extern ShadowPool ShadowPoolA;

struct ShadowRenderTask
{
	ShadowRenderTask *m_nextTask;
	void *m_owner;
	int m_meshIndex;
};

struct ShadowVertexBuffer
{
	char m_beforeTaskList[0x18];
	ShadowRenderTask *m_renderTaskList;
};

struct ShadowVertexBufferSlot
{
	char m_beforeVB[8];
	ShadowVertexBuffer *m_VB;
};

struct ShadowMeshRecord
{
	char m_beforeVerts[8];
	Vector3 *m_verts;			// +0x08
	Int m_meshRobjIndex;		// +0x0C
	Int m_numPolyNormals;		// +0x10
	char m_beforePoolSize[4];
	Int m_numVerts;				// +0x18
	char m_afterPoolSize[0x14];
	Bool m_deformed;			// +0x30
};

class W3DShadowGeometry
{
public:
	char m_prefix[0x14];
	ShadowMeshRecord m_meshList[160];
	Int m_meshCount;			// +0x2094
};

class Geometry
{
public:
	enum VisibleState { STATE_UNKNOWN = 8, STATE_VISIBLE = 2, STATE_INVISIBLE = 1 };
	char m_beforeBoundingBox[0x1C];
	AABoxClass m_boundingBox;		// +0x1C
	SphereClass m_boundingSphere;	// +0x34
	Int m_visibleState;				// +0x44
};

class W3DVolumetricShadowManager
{
public:
	void *m_vtable;
	ShadowRenderTask *m_dynamicShadowVolumesToRender;

	__forceinline void addDynamicShadowTask(ShadowRenderTask *task)
	{
		ShadowRenderTask *oldTask = m_dynamicShadowVolumesToRender;
		m_dynamicShadowVolumesToRender = task;
		m_dynamicShadowVolumesToRender->m_nextTask = oldTask;
	}
};
extern W3DVolumetricShadowManager *TheW3DVolumetricShadowManager;

#define MAX_SHADOW_LIGHTS 1
#define MAX_SHADOW_CASTER_MESHES 160

class W3DVolumetricShadow
{
protected:
	void updateVolumes(Real zoffset);
	void updateMeshVolume(Int meshIndex, Int lightIndex, const Matrix3D *meshXform, const AABoxClass &meshBox, Real floorZ);

	void *m_vtable;
	char m_pad4[0x68];
	W3DShadowGeometry *m_geometry;	// +0x6C
	RenderObjClass *m_robj;			// +0x70
	Real m_shadowLengthScale;
	Real m_robjExtent;
	Real m_extraExtrusionPadding;
	Geometry *m_shadowVolume[MAX_SHADOW_LIGHTS][MAX_SHADOW_CASTER_MESHES];					// +0x80
	ShadowVertexBufferSlot *m_shadowVolumeVB[MAX_SHADOW_LIGHTS][MAX_SHADOW_CASTER_MESHES];	// +0x300
	void *m_shadowVolumeIB[MAX_SHADOW_LIGHTS][MAX_SHADOW_CASTER_MESHES];					// +0x580
	ShadowRenderTask m_shadowVolumeRenderTask[MAX_SHADOW_LIGHTS][MAX_SHADOW_CASTER_MESHES];	// +0x800
};

// The offset is taken by value: retail adds it straight into the static sphere.
static __forceinline void translateCenter(Vector3 &center, Vector3 offset)
{
	center.X += offset.X;
	center.Y += offset.Y;
	center.Z += offset.Z;
}

/** Update shadow volumes belonging to all meshes of this shadow caster.
*	Use zoffset to extend shadows below object's base by given amount.
*/
void W3DVolumetricShadow::updateVolumes(Real zoffset)
{
	Int i, j;
	RenderObjClass *hlod = m_robj;
	RenderObjClass *mesh;
	static AABoxClass aaBox;
	static SphereClass sphere;
	Int meshIndex;

	Bool parentVis = m_robj->Is_Really_Visible() != 0;

	for (i = 0; i < MAX_SHADOW_LIGHTS; i++)
	{
		for (j = 0; j < m_geometry->m_meshCount; j++)
		{
			meshIndex = m_geometry->m_meshList[j].m_meshRobjIndex;
			if (meshIndex >= 0)
				mesh = hlod->Peek_Lod_Model(0, meshIndex);
			else
				mesh = m_robj;
			if (mesh)
			{
				if (!mesh->Is_Not_Hidden_At_All())
					continue;

				ShadowMeshRecord *record = &m_geometry->m_meshList[j];
				const Matrix3D *meshXform = &mesh->Get_Transform();
				Real extraZ = 0.0f;
				if (record->m_deformed && mesh->Class_ID() == RenderObjClass::CLASSID_MESH)
				{
					if (ShadowPoolA.m_available < record->m_numVerts)
						ShadowPoolA.resize(record->m_numVerts);
					mesh->slot5()->Get_Deformed_Vertices(ShadowPoolA.m_buffer);
					record->m_verts = ShadowPoolA.m_buffer;
					record->m_numPolyNormals = 0;
					meshXform = &Rva00ED6848IdentityMatrix;
					extraZ = 100.0f;
				}

				//Extend floor of model by 'zoffset' to compensate for flying units.
				updateMeshVolume(j, i, meshXform, mesh->Get_Bounding_Box(), m_robj->Get_Position().Z - (extraZ + zoffset));

				//update visibility if not set yet
				if (m_shadowVolume[i][j])
				{
					if (m_shadowVolume[i][j]->m_visibleState == Geometry::STATE_UNKNOWN)
					{
						//Updating the mesh volume didn't update the visibility, must do it here.
						if (parentVis)
							m_shadowVolume[i][j]->m_visibleState = Geometry::STATE_VISIBLE;
						else
						{
							//First check against bounding sphere
							sphere = m_shadowVolume[i][j]->m_boundingSphere;
							translateCenter(sphere.Center, meshXform->Get_Translation());
							CollisionMath::OverlapType result = CollisionMath::Overlap_Test(*shadowCameraFrustum, sphere);
							if (result == CollisionMath::OVERLAPPED)
							{
								//do a more accurate test against bounding box.
								aaBox = m_shadowVolume[i][j]->m_boundingBox;
								//translate bounding box to world space.
								aaBox.Translate(meshXform->Get_Translation());
								if (CollisionMath::Overlap_Test(*shadowCameraFrustum, aaBox) != CollisionMath::OUTSIDE)
									m_shadowVolume[i][j]->m_visibleState = Geometry::STATE_VISIBLE;
								else
									m_shadowVolume[i][j]->m_visibleState = Geometry::STATE_INVISIBLE;
							}
							else
								m_shadowVolume[i][j]->m_visibleState = result;
						}
					}
					if (m_shadowVolume[i][j]->m_visibleState == Geometry::STATE_VISIBLE)
					{
						//shadow volume is visible. Add it to list of rendertasks.
						ShadowVertexBufferSlot *vbSlot = m_shadowVolumeVB[i][j];
						if (vbSlot)
						{
							//add to static mesh volume list.
							ShadowRenderTask *oldTask = vbSlot->m_VB->m_renderTaskList;
							vbSlot->m_VB->m_renderTaskList = &m_shadowVolumeRenderTask[i][j];
							vbSlot->m_VB->m_renderTaskList->m_nextTask = oldTask;
						}
						else
							TheW3DVolumetricShadowManager->addDynamicShadowTask(&m_shadowVolumeRenderTask[i][j]);
					}
				}
			}
		}	// end for j
	}	// end for i
}

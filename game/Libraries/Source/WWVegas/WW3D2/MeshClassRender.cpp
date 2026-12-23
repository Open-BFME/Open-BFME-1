// ?Render@MeshClass@@UAEXAAVRenderInfoClass@@@Z
// cl: /DNDEBUG /MD /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWDebug /Igame/Libraries/Source/WWVegas/WWSaveLoad /Igame/Libraries/Source/WWVegas/WW3D2 /Igame/Libraries/Source/WWVegas/Wwutil /Igame/Libraries/Source/WWVegas/WWDownload /Igame/Libraries/Source/Compression /Iinputs/reference/shims/sweep
//
// MeshClass::Render, retail 0x0092E4B0 (984 bytes), slot +0x30 of the
// MeshClass vtable at VA 0x0113C390.
//
// Zero Hour's mesh.cpp Render is the structural donor. BFME adds the
// highlight-pass emissive filter, a sort-level override inherited from the
// container, a lazily registered renderer list and the delayed material pass
// list. The BFME 2 body (Open-BFME-2 e2e99959950e,
// Code/Libraries/Source/WWVegas/WW3D2/MeshClassRender.cpp) supplied the form
// of the emissive filter: one draw flag, with the emissive colour declared
// ahead of the material fetch. Its scope is what makes retail test MatInfo in
// ECX and copy it to EAX.
//
// Evidence: targets/game/reverse/identity_evidence/0092e4b0-render-shape.md
#define Matrix4x4 Matrix4
#include "winbase_shim.h"
#include "mesh.h"
#include "matinfo.h"
#include "meshmdl.h"
#include "vertmaterial.h"
#include "shader.h"
#include "ww3d.h"
#include "camera.h"
#include "rinfo.h"
#include "colmath.h"
#include "colmathinlines.h"
#include "frustum.h"
#include "aabox.h"
#include "matpass.h"
#include "dx8polygonrenderer.h"
#include "dx8renderer.h"

extern bool HighlightRendering;

// BFME appends to a second pass list at container +0xD0 here (0x00946740), not
// the rigid container's delayed list at +0xF8 (0x009468A0). That body's ledger
// row is address-derived, so the call names it through a member pointer.
extern void d_00946740(void);

// RenderInfoClass::Additional_Pass_Count under its ledger symbol.
class Gen_00923710
{
public:
	int m();
};

// MeshClass::Set_Lighting_Environment under its ledger symbol.
class Gen_0092E440
{
public:
	void bfmeSet(const char *text);
};

// BFME RenderInfoClass delayed material pass list (count at +0x1B0).
class Rva00923770
{
public:
	void * get(int index);
};

// The inlined form of the matched Rva0092CC40BoxOutsideFrustum: the box is
// outside when, for some plane, its farthest corner against the normal is on
// the positive side.
static __forceinline bool Box_Outside_Frustum(const FrustumClass & frustum, const AABoxClass & box)
{
	for (int i = 0; i < 6; i++) {
		Vector3 negfarpt;
		get_far_extent(frustum.Planes[i].N, box.Extent, &negfarpt);
		Vector3::Subtract(box.Center, negfarpt, &negfarpt);
		if (CollisionMath::Overlap_Test(frustum.Planes[i], negfarpt) == CollisionMath::POS) {
			return true;
		}
	}
	return false;
}

void MeshClass::Render(RenderInfoClass & rinfo)
{
	if (HighlightRendering) {
		bool draw = false;
		if (Model != NULL && Model->MatInfo != NULL) {
			Vector3 emissive;
			VertexMaterialClass * material = Model->MatInfo->Peek_Vertex_Material(0);
			if (material != NULL) {
				material->Get_Emissive(&emissive);
				if (emissive.X > 0.01f || emissive.Y > 0.01f || emissive.Z > 0.01f) {
					draw = true;
				}
			}
		}
		if (!draw) {
			return;
		}
	}

	if (Is_Not_Hidden_At_All() == false) {
		return;
	}

	// BFME: MeshGeometryClass::SortLevel is witnessed at +0x1C (mesh geometry
	// header still places it after UserText).
	unsigned int sort_level = (unsigned int)*(signed char *)((char *)Model + 0x1c);
	int override_level = *(int *)((char *)this + 0xa0);
	if (override_level < 0 && Container != NULL) {
		override_level = *(int *)((char *)Container + 0xa0);
	}
	if (override_level >= 0) {
		sort_level = override_level;
	}

	if (WW3D::Are_Static_Sort_Lists_Enabled() && sort_level != SORT_LEVEL_NONE) {
		reinterpret_cast<Gen_0092E440 *>(this)->bfmeSet((const char *)rinfo.light_environment);
		m_alphaOverride = rinfo.alphaOverride;
		m_materialPassAlphaOverride = rinfo.materialPassAlphaOverride;
		m_materialPassEmissiveOverride = rinfo.materialPassEmissiveOverride;
		WW3D::Add_To_Static_Sort_List(this, sort_level);
		return;
	}

	const FrustumClass & frustum = rinfo.Camera.Get_Frustum();
	if (!Model->Get_Flag(MeshGeometryClass::SKIN) && Box_Outside_Frustum(frustum, Get_Bounding_Box())) {
		return;
	}
	bool rendered_something = false;

	if (Model->PolygonRendererList.Is_Empty()) {
		Model->Register_For_Rendering();
		if (Model->PolygonRendererList.Is_Empty()) {
			return;
		}
	}

	if (sort_level == SORT_LEVEL_NONE) {
		reinterpret_cast<Gen_0092E440 *>(this)->bfmeSet((const char *)rinfo.light_environment);
		m_alphaOverride = rinfo.alphaOverride;
		m_materialPassAlphaOverride = rinfo.materialPassAlphaOverride;
		m_materialPassEmissiveOverride = rinfo.materialPassEmissiveOverride;
	}

	DX8FVFCategoryContainer * fvf_container =
		Model->PolygonRendererList.Peek_Head()->Get_Texture_Category()->Get_Container();
	bool render_base_passes =
		((rinfo.Current_Override_Flags() & RenderInfoClass::RINFO_OVERRIDE_ADDITIONAL_PASSES_ONLY) == 0);
	bool is_alpha =
		(Model->Get_Single_Shader().Get_Alpha_Test() == ShaderClass::ALPHATEST_ENABLE) ||
		(Model->Get_Single_Shader().Get_Src_Blend_Func() == ShaderClass::SRCBLEND_SRC_ALPHA);

	if ((rinfo.Current_Override_Flags() & RenderInfoClass::RINFO_OVERRIDE_SHADOW_RENDERING) &&
		is_alpha == true) {
		render_base_passes = true;
	}

	if (render_base_passes) {
		DX8PolygonRendererListIterator it(&(Model->PolygonRendererList));
		while (!it.Is_Done()) {
			DX8PolygonRendererClass * polygon_renderer = it.Peek_Obj();
			polygon_renderer->Get_Texture_Category()->Add_Render_Task(polygon_renderer, this);
			it.Next();
		}
		rendered_something = true;
	}

	for (int i = 0; i < reinterpret_cast<Gen_00923710 *>(&rinfo)->m(); i++) {
		MaterialPassClass * matpass = rinfo.Peek_Additional_Pass(i);
		if ((!Is_Alpha()) || matpass->Is_Enabled_On_Translucent_Meshes()) {
			if (rinfo.Current_Override_Flags() & RenderInfoClass::RINFO_OVERRIDE_ADDITIONAL_PASSES_ONLY) {
				fvf_container->Add_Delayed_Visible_Material_Pass(matpass, this);
			} else {
				fvf_container->Add_Visible_Material_Pass(matpass, this);
			}
			rendered_something = true;
		}
	}

	for (int j = 0; j < *(int *)((char *)&rinfo + 0x1b0); j++) {
		MaterialPassClass * matpass = static_cast<MaterialPassClass *>(
			reinterpret_cast<Rva00923770 *>(&rinfo)->get(j));
		if (matpass != NULL &&
			((!Is_Alpha()) || matpass->Is_Enabled_On_Translucent_Meshes())) {
			union {
				void (*raw)(void);
				void (DX8FVFCategoryContainer::*member)(MaterialPassClass *, MeshClass *);
			} add_pass;
			add_pass.raw = d_00946740;
			(fvf_container->*add_pass.member)(matpass, this);
			rendered_something = true;
		}
	}

	if (rendered_something && Model->Get_Flag(MeshGeometryClass::SKIN)) {
		static_cast<DX8SkinFVFCategoryContainer *>(fvf_container)->Add_Visible_Skin(this);
	}
}

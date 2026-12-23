// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/shims/sweep
// DX8SkinFVFCategoryContainer::Render, retail 0x0094A320, 1370 bytes.
//
// Draws the skinned meshes queued in this category. Each mesh is deformed into
// a dynamic vertex buffer, in several rounds when the vertices do not all fit;
// then the category's textures and material passes are rendered.
//
// The body is Zero Hour's (dx8renderer.cpp) with the anchor slot BFME adds: a
// mesh whose anchor already holds a drawn mesh reuses that mesh's vertices. The
// anchor loops and the order of the alpha step follow the Open BFME 2 twin
// (DX8SkinClearVisibleList.cpp). BFME 1 differs from it: the alpha test is
// "not equal to one", and a positive value from vtable slot +0x60 wins over the
// alpha override at +0x2F8.
#include <stddef.h>
#include "vector3.h"
#include "vector2.h"
#include "vector.h"
#include "multilist.h"

template <class T> struct ShareArray
{
	unsigned char pad00[0x0c];
	T *Array;							// +0x0c
	T *Get_Array() { return Array; }
};

class MeshMatDescClass
{
public:
	int PassCount;
	int VertexCount;
	int PolyCount;
	ShareArray<Vector2> *UV[8];			// +0x0c
	int UVSource[4][2];					// +0x2c
	ShareArray<unsigned> *ColorArray[2];	// +0x4c

	unsigned *Get_Color_Array(int index)
	{
		if (ColorArray[index]) return ColorArray[index]->Get_Array();
		return 0;
	}
	Vector2 *Get_UV_Array_By_Index(int index)
	{
		if (UV[index]) return UV[index]->Get_Array();
		return 0;
	}
};

class MeshModelClass
{
	unsigned char pad00[0x28];
	int VertexCount;					// +0x28
	unsigned char pad2c[0x9c - 0x2c];
	MeshMatDescClass *CurMatDesc;		// +0x9c
public:
	int Get_Vertex_Count() const { return VertexCount; }
	const unsigned *Get_Color_Array(int index) { return CurMatDesc->Get_Color_Array(index); }
	const Vector2 *Get_UV_Array_By_Index(int index) { return CurMatDesc->Get_UV_Array_By_Index(index); }
};

class MeshClass
{
public:
	virtual void vt00(); virtual void vt04(); virtual void vt08(); virtual void vt0c();
	virtual void vt10(); virtual void vt14(); virtual void vt18(); virtual void vt1c();
	virtual void vt20(); virtual void vt24();
	virtual int Get_Num_Polys() const;	// +0x28
	virtual void vt2c(); virtual void vt30(); virtual void vt34(); virtual void vt38();
	virtual void vt3c(); virtual void vt40(); virtual void vt44(); virtual void vt48();
	virtual void vt4c(); virtual void vt50(); virtual void vt54(); virtual void vt58();
	virtual void vt5c();
	virtual float vt60() const;			// +0x60, an alpha that wins when it is positive

	MeshModelClass *Peek_Model() { return Model; }
	int Get_Base_Vertex_Offset() { return BaseVertexOffset; }
	void Set_Base_Vertex_Offset(int offset) { BaseVertexOffset = offset; }
	MeshClass *Peek_Next_Visible_Skin() { return NextVisibleSkin; }
	void Set_Next_Visible_Skin(MeshClass *next) { NextVisibleSkin = next; }
	MeshClass **Get_Anchor() { return Anchor; }
	float Get_Alpha() const { return vt60() > 0.0f ? vt60() : AlphaOverride; }
	void Get_Deformed_Vertices(Vector3 *dst_vert, Vector3 *dst_norm);

private:
	unsigned char pad004[0xc8 - 4];
	MeshModelClass *Model;				// +0xc8
	unsigned char pad0cc[0x2f8 - 0xcc];
	float AlphaOverride;				// +0x2f8
	unsigned char pad2fc[0x304 - 0x2fc];
	int BaseVertexOffset;				// +0x304
	MeshClass *NextVisibleSkin;			// +0x308
	unsigned char pad30c[0x314 - 0x30c];
	MeshClass **Anchor;					// +0x314
};

struct VertexFormatXYZNDUV2
{
	float x, y, z;
	float nx, ny, nz;
	unsigned diffuse;
	float u1, v1;
	float u2, v2;
};

class FVFInfoClass;
class VertexBufferClass;
class IndexBufferClass;
class DynamicVBAccessClass;

class BoxDynamicVBAccessClass
{
	const FVFInfoClass &FVFInfo;
	unsigned Type;
	unsigned FVF;
	unsigned Start;
	unsigned short VertexCount;
	unsigned short VertexBufferOffset;
	VertexBufferClass *VertexBuffer;
public:
	BoxDynamicVBAccessClass(unsigned type, unsigned fvf, unsigned short vertex_count, unsigned buffer);
	~BoxDynamicVBAccessClass();

	class WriteLockClass
	{
		BoxDynamicVBAccessClass *DynamicVBAccess;
		VertexFormatXYZNDUV2 *Vertices;
	public:
		WriteLockClass(BoxDynamicVBAccessClass *vb_access);
		~WriteLockClass();
		VertexFormatXYZNDUV2 *Get_Formatted_Vertex_Array() { return Vertices; }
	};
};

class DX8Wrapper
{
public:
	static void Set_Vertex_Buffer(const VertexBufferClass *vb, unsigned stream);
	static void Set_Vertex_Buffer(const DynamicVBAccessClass &vba);
	static void Set_Index_Buffer(const IndexBufferClass *ib, unsigned short index_base_offset);
};

namespace Debug_Statistics { void Record_Sorting_Polys_And_Vertices(int polys, int vertices); }

class DX8TextureCategoryClass : public MultiListObjectClass
{
public:
	void Render();
};

class Rva00947D80MaterialQueue
{
public:
	bool Render_Procedural_Material_Passes_Rva00947D80();
};

class DX8FVFCategoryContainer : public MultiListObjectClass
{
protected:
	MultiListClass<DX8TextureCategoryClass> texture_category_list[4];
	MultiListClass<DX8TextureCategoryClass> visible_texture_category_list[4];	// +0x68
	void *visible_matpass_head;
	void *visible_matpass_tail;
	void *unknown_D0;
	int unknown_D4;
	IndexBufferClass *index_buffer;		// +0xd8
	unsigned used_indices;
	unsigned FVF;
	unsigned passes;					// +0xe4
	unsigned uv_coordinate_channels;
	bool sorting;						// +0xec
	bool AnythingToRender;				// +0xed
	bool AnyDelayedPassesToRender;

	void Render_Procedural_Material_Passes();
};

class DX8SkinFVFCategoryContainer : public DX8FVFCategoryContainer
{
public:
	virtual void Render();
private:
	void clearVisibleSkinList();
	unsigned VisibleVertexCount;		// +0xf0
	unsigned VisibleSkinCount;			// +0xf4
	MeshClass *VisibleSkinHead;			// +0xf8
	MeshClass *VisibleSkinTail;			// +0xfc
};

inline void DX8SkinFVFCategoryContainer::clearVisibleSkinList()
{
	while (VisibleSkinHead != NULL)
	{
		MeshClass *next = VisibleSkinHead->Peek_Next_Visible_Skin();
		VisibleSkinHead->Set_Next_Visible_Skin(NULL);
		VisibleSkinHead = next;
	}
	VisibleSkinHead = NULL;
	VisibleSkinTail = NULL;
	VisibleVertexCount = 0;
	VisibleSkinCount = 0;
}

void DX8SkinFVFCategoryContainer::Render()
{
	static DynamicVectorClass<Vector3> _TempVertexBuffer;
	static DynamicVectorClass<Vector3> _TempNormalBuffer;

	if (!AnythingToRender) {
		return;
	}
	AnythingToRender=false;

	DX8Wrapper::Set_Vertex_Buffer(NULL, 0);	// Free up the reference to the current vertex buffer
											// (in case it is the dynamic, which may have to be resized)

	//'Generals' customization to allow more than 65535 vertices
	unsigned int maxVertexCount=VisibleVertexCount;
	if (maxVertexCount > 65535)
	{	//clamp vertex count to maximum size that can be indexed by 16-bit index
		maxVertexCount = 65535;
	}

	BoxDynamicVBAccessClass vb(sorting ? 3 : 2, 5, maxVertexCount, 0);

	unsigned int renderedVertexCount=0;

	MeshClass * mesh = VisibleSkinHead;
	MeshClass * remainingMesh = VisibleSkinHead;
	while (renderedVertexCount < VisibleVertexCount)
	{	mesh = remainingMesh;
		{	BoxDynamicVBAccessClass::WriteLockClass l(&vb);
			VertexFormatXYZNDUV2 * dest_verts = l.Get_Formatted_Vertex_Array();
			unsigned vertex_offset=0;
			remainingMesh = NULL;

			while (mesh != NULL) {

				MeshModelClass * mmc = mesh->Peek_Model();
				int mesh_vertex_count=mmc->Get_Vertex_Count();
				//'Generals' mod to deal with cases where not all meshes fit in VB.
				if (vertex_offset+mesh_vertex_count > maxVertexCount || remainingMesh)
				{	//flag mesh so we know it didn't fit in the vertex buffer
					mesh->Set_Base_Vertex_Offset(65535);
					if (remainingMesh == NULL)
						remainingMesh = mesh;	//start of meshes that didn't fit in buffer
					mesh = mesh->Peek_Next_Visible_Skin();	//skip rendering this mesh
					continue;
				}

				if (mesh->Get_Anchor() && *mesh->Get_Anchor()) {
					Debug_Statistics::Record_Sorting_Polys_And_Vertices(mesh->Get_Num_Polys(),mesh_vertex_count);
					mesh->Set_Base_Vertex_Offset((*mesh->Get_Anchor())->Get_Base_Vertex_Offset());
					renderedVertexCount += mesh_vertex_count;
					mesh = mesh->Peek_Next_Visible_Skin();
					continue;
				}

				Debug_Statistics::Record_Sorting_Polys_And_Vertices(mesh->Get_Num_Polys(),mesh_vertex_count);

				if (_TempVertexBuffer.Length() < mesh_vertex_count) _TempVertexBuffer.Resize(mesh_vertex_count);
				if (_TempNormalBuffer.Length() < mesh_vertex_count) _TempNormalBuffer.Resize(mesh_vertex_count);

				Vector3* loc=&(_TempVertexBuffer[0]);
				Vector3* norm=&(_TempNormalBuffer[0]);
				const Vector2* uv0=mmc->Get_UV_Array_By_Index(0);
				const Vector2* uv1=mmc->Get_UV_Array_By_Index(1);
				const unsigned* diffuse=mmc->Get_Color_Array(0);

				VertexFormatXYZNDUV2* verts=dest_verts+vertex_offset;

				mesh->Get_Deformed_Vertices(loc,norm);

				for (int v=0;v<mesh_vertex_count;++v) {
					verts[v].x=(*loc)[0];
					verts[v].y=(*loc)[1];
					verts[v].z=(*loc)[2];
					verts[v].nx=(*norm)[0];
					verts[v].ny=(*norm)[1];
					verts[v].nz=(*norm)[2];
					if (diffuse) {
						verts[v].diffuse=*diffuse++;
					}
					else {
						verts[v].diffuse=0;
					}
					if (uv0) {
						verts[v].u1=(*uv0)[0];
						verts[v].v1=(*uv0)[1];
						uv0++;
					}
					else {
						verts[v].u1=0.0f;
						verts[v].v1=0.0f;
					}
					if (uv1) {
						verts[v].u2=(*uv1)[0];
						verts[v].v2=(*uv1)[1];
						uv1++;
					}
					else {
						verts[v].u2=0.0f;
						verts[v].v2=0.0f;
					}

					loc++;
					norm++;
				}

				float alpha = mesh->Get_Alpha();
				if (alpha != 1.0f) {
					unsigned int alpha_bits = (unsigned int)(255.0f * alpha);
					alpha_bits <<= 24;
					for (int v=0;v<mesh_vertex_count;++v) {
						verts[v].diffuse = (verts[v].diffuse & 0x00FFFFFF) | alpha_bits;
					}
				}

				mesh->Set_Base_Vertex_Offset(vertex_offset);
				if (mesh->Get_Anchor()) {
					*mesh->Get_Anchor() = mesh;
				}
				vertex_offset+=mesh_vertex_count;
				renderedVertexCount += mesh_vertex_count;

				mesh = mesh->Peek_Next_Visible_Skin();
			}	//while
		}//lock

		DX8Wrapper::Set_Vertex_Buffer(*reinterpret_cast<DynamicVBAccessClass *>(&vb));
		DX8Wrapper::Set_Index_Buffer(index_buffer,0);

		Render_Procedural_Material_Passes();

		//Flush the meshes which fit in the vertex buffer, applying all texture variations
		for (unsigned pass=0;pass<passes;++pass) {
			MultiListIterator<DX8TextureCategoryClass> it(&visible_texture_category_list[pass]);
			while (!it.Is_Done()) {
				it.Peek_Obj()->Render();
				it.Next();
			}
		}

		reinterpret_cast<Rva00947D80MaterialQueue *>(this)->Render_Procedural_Material_Passes_Rva00947D80();

		for (MeshClass *m = VisibleSkinHead; m != NULL; m = m->Peek_Next_Visible_Skin()) {
			if (m->Get_Anchor()) {
				*m->Get_Anchor() = NULL;
			}
		}
	}//while

	//remove all the rendered data from queues
	for (unsigned pass=0;pass<passes;++pass) {
		while (DX8TextureCategoryClass * tex = visible_texture_category_list[pass].Remove_Head()) {
		}
	}

	clearVisibleSkinList();
}

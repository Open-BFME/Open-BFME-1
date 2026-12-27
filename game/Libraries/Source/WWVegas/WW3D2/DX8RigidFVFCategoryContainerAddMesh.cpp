// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWDebug /Igame/Libraries/Source/WWVegas/WWMath /Iinputs/reference/shims/sweep
// DX8RigidFVFCategoryContainer::Add_Mesh, retail 0x00949F30, 1008 bytes.
//
// Zero Hour's routine (dx8renderer.cpp): copies a rigid mesh's vertices, colours
// and texture coordinates into the category's vertex buffer, then sorts its
// polygons into texture categories. BFME's buffer constructor and append lock
// take one more argument than Zero Hour's.
//
// Retail keeps the split table's mesh pointer in a register across the calls.
// The compiler does that only when every function that receives the address of
// split_table has a visible body, so this file repeats the matched bodies:
//   Vertex_Split_Table constructor                       0x00946FE0
//   Gen_00945B20::bfmeGet (texture getter)               0x00945B20
//   DX8TextureCategoryClass::Add_Mesh                    0x009471F0
//   DX8FVFCategoryContainer::Insert_To_Texture_Category  0x009485C0
//   DX8FVFCategoryContainer::Generate_Texture_Categories 0x00948820
// The copies compile to those rows' bytes. The rows stay with their own files.
// This is the grouping Open BFME 2 found for the same function
// (DX8RendererAddMesh.cpp). The array delete must be declared as nothrow, or
// Add_Mesh stores one more exception state before it frees the polygon array.
#include "../WWLib/multilist.h"
#include "vector2.h"
#include "vector3.h"
#include <string.h>

void __cdecl operator delete[](void *) throw();
typedef unsigned short TriIndex[3];

class TextureClass
{
public:
	void Add_Ref() { ++*reinterpret_cast<unsigned short *>(reinterpret_cast<char *>(this) + 4); }
	void Release_Ref();
};

class BfmeHandleCX
{
public:
	TextureClass *p;
	BfmeHandleCX() : p(0) {}
	BfmeHandleCX(const BfmeHandleCX &other) : p(other.p) { if (p) p->Add_Ref(); }
	~BfmeHandleCX() { if (p) p->Release_Ref(); }
	bool operator==(TextureClass *other) const { return p == other; }
	BfmeHandleCX &operator=(const BfmeHandleCX &other)
	{
		if (other.p) other.p->Add_Ref();
		if (p) p->Release_Ref();
		p = other.p;
		return *this;
	}
};

class Gen_0092F070
{
public:
	BfmeHandleCX bfmeGet(int index, int pass, int stage) const;
};

class BfmeThingBUZA
{
public:
	BfmeHandleCX bfmeGoBUZA(int pass, int stage) const;
};

class Gen_00945B20
{
public:
	BfmeHandleCX bfmeGet(int index, int pass, int stage) const;

private:
	class MeshModelClass *m_model;
};

class Gen_00945490
{
public:
	BfmeHandleCX bfmeGet(int index) const throw();
};

class VertexMaterialClass
{
	unsigned char padding[0x64];
	mutable unsigned long crc;
	mutable bool crc_dirty;
	unsigned long Compute_CRC() const;

public:
	unsigned long Get_CRC() const
	{
		if (crc_dirty) {
			crc = Compute_CRC();
			crc_dirty = false;
		}
		return crc;
	}
};

class ShaderClass
{
public:
	unsigned ShaderBits;
	ShaderClass() : ShaderBits(0x0010441B) {}
	ShaderClass(const ShaderClass &other) : ShaderBits(other.ShaderBits) {}
	bool operator==(const ShaderClass &other) const { return ShaderBits == other.ShaderBits; }
};

// The array header of a reference-counted WW3D2 share buffer.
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
	unsigned char pad54[0x94 - 0x54];
	ShaderClass Shader[4];					// +0x94
	VertexMaterialClass *Material[4];			// +0xa4
	void *TextureArray[8];				// +0xb4
	void *MaterialArray[4];					// +0xd4
	void *ShaderArray[4];					// +0xe4
	VertexMaterialClass *Peek_Material(int vidx, int pass) const;
	ShaderClass Get_Shader(int pidx, int pass) const;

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

// The normal getter 0x009272E0, under the name its row carries.
class BfmeC998
{
public:
	void bfmeGo998C(int alternate);
};

class MeshModelClass
{
public:
	unsigned char pad00[0x18];
	unsigned Flags;						// +0x18
	unsigned char pad1c[0x24 - 0x1c];
	unsigned PolyCount;					// +0x24
	unsigned VertexCount;				// +0x28
	ShareArray<TriIndex> *Poly;			// +0x2c
	ShareArray<Vector3> *Vertex;		// +0x30
	unsigned char pad34[0x9c - 0x34];
	MeshMatDescClass *CurMatDesc;		// +0x9c
	bool Needs_Vertex_Normals();
	int Get_Polygon_Count() const { return PolyCount; }
	const TriIndex *Get_Polygon_Array() { return Poly->Get_Array(); }
	Vector3 *Get_Vertex_Array() { return Vertex->Get_Array(); }
	unsigned *Get_Color_Array(int index) { return CurMatDesc->Get_Color_Array(index); }
	Vector2 *Get_UV_Array_By_Index(int index) { return CurMatDesc->Get_UV_Array_By_Index(index); }
	int Get_Pass_Count() const { return CurMatDesc->PassCount; }
	bool Has_Material_Array(int pass) const { MeshMatDescClass *d = CurMatDesc; return d->MaterialArray[pass] != 0; }
	VertexMaterialClass *Peek_Material(int vidx, int pass) const { return CurMatDesc->Peek_Material(vidx, pass); }
	VertexMaterialClass *Peek_Single_Material(int pass) const { return CurMatDesc->Material[pass]; }
};

extern "C" unsigned char *__identifier("?CurrentCaps@DX8Wrapper@@1PAVDX8Caps@@A");
#define BfmeCurrentCaps __identifier("?CurrentCaps@DX8Wrapper@@1PAVDX8Caps@@A")
extern unsigned NPatchesLevel;

class Vertex_Split_Table
{
	MeshModelClass *mmc;
	bool npatch_enable;
	unsigned polygon_count;
	TriIndex *polygon_array;
	bool allocated_polygon_array;
public:
	__declspec(noinline) Vertex_Split_Table(MeshModelClass *mmc_)
		: mmc(mmc_), npatch_enable(false), allocated_polygon_array(false)
	{
		if (BfmeCurrentCaps[0x13b] && mmc->Needs_Vertex_Normals()) {
			if (mmc->Flags & 0x10000) {
				npatch_enable=true;
			}
		}
		polygon_count=mmc->Get_Polygon_Count();
		allocated_polygon_array=true;
		polygon_array=new TriIndex[polygon_count];
		memcpy(polygon_array, mmc->Get_Polygon_Array(), mmc->Get_Polygon_Count()*sizeof(TriIndex));
	}
	~Vertex_Split_Table() { if (allocated_polygon_array) { delete[] polygon_array; } }
	const Vector3 *Get_Vertex_Array() const { return mmc->Get_Vertex_Array(); }
	const Vector3 *Get_Vertex_Normal_Array() const
	{
		union {
			void (BfmeC998::*void_function)(int);
			const Vector3 *(BfmeC998::*normal_function)(int);
		} function;
		function.void_function=&BfmeC998::bfmeGo998C;
		return (((BfmeC998 *)mmc)->*function.normal_function)(0);
	}
	const unsigned *Get_Color_Array(unsigned index) const { return mmc->Get_Color_Array(index); }
	const Vector2 *Get_UV_Array(unsigned index) const { return mmc->Get_UV_Array_By_Index(index); }
	unsigned Get_Vertex_Count() const { return mmc->VertexCount; }
	unsigned Get_Polygon_Count() const { return polygon_count; }
	unsigned Get_Pass_Count() const { return mmc->Get_Pass_Count(); }
	VertexMaterialClass *Peek_Material(unsigned index, unsigned pass)
	{
		if (mmc->Has_Material_Array(pass))
			return mmc->Peek_Material(mmc->Get_Polygon_Array()[index][0], pass);
		return mmc->Peek_Single_Material(pass);
	}
	ShaderClass Peek_Shader(unsigned index, unsigned pass)
	{
		if (mmc->CurMatDesc->ShaderArray[pass]) {
			ShaderClass shader;
			if (index < mmc->PolyCount) {
				ShaderClass poly_shader = mmc->CurMatDesc->Get_Shader(index, pass);
				shader = poly_shader;
			}
			if (npatch_enable) {
				shader.ShaderBits |= 0x20000;		// Set_NPatch_Enable(NPATCH_ENABLE)
			}
			return shader;
		}
		if (!npatch_enable) return mmc->CurMatDesc->Shader[pass];
		ShaderClass shader = mmc->CurMatDesc->Shader[pass];
		shader.ShaderBits |= 0x20000;			// Set_NPatch_Enable(NPATCH_ENABLE)
		return shader;
	}
	MeshModelClass *Get_Mesh_Model_Class() { return mmc; }
	unsigned short *Get_Polygon_Array(unsigned pass) { return (unsigned short *)polygon_array; }
};

class FVFInfoClass
{
	unsigned FVF;
	unsigned fvf_size;
	unsigned location_offset;
	unsigned normal_offset;
	unsigned blend_offset;
	unsigned texcoord_offset[8];
	unsigned diffuse_offset;
	unsigned specular_offset;
	unsigned bfme_fvf_info_tail;
public:
	unsigned Get_Location_Offset() const { return location_offset; }
	unsigned Get_Normal_Offset() const { return normal_offset; }
	unsigned Get_Tex_Offset(unsigned n) const { return texcoord_offset[n]; }
	unsigned Get_Diffuse_Offset() const { return diffuse_offset; }
	unsigned Get_Specular_Offset() const { return specular_offset; }
	unsigned Get_FVF_Size() const { return fvf_size; }
};

class VertexBufferClass
{
	unsigned char opaque[0x14];
	FVFInfoClass *fvf_info;				// +0x14
	unsigned char opaque18[8];
public:
	const FVFInfoClass &FVF_Info() const { return *fvf_info; }
	class AppendLockClass
	{
		VertexBufferClass *VertexBuffer;
		void *Vertices;
	public:
		AppendLockClass(VertexBufferClass *vertex_buffer, unsigned start_index, unsigned index_range, int flags);
		~AppendLockClass();
		void *Get_Vertex_Array() { return Vertices; }
	};
};
class DX8VertexBufferClass : public VertexBufferClass
{
public:
	enum UsageType { USAGE_DEFAULT = 0, USAGE_NPATCHES = 4 };
	DX8VertexBufferClass(unsigned fvf, unsigned short vertex_count, UsageType usage, unsigned unknown);
};
class SortingVertexBufferClass : public VertexBufferClass
{
public:
	SortingVertexBufferClass(unsigned short vertex_count);
};

class IndexBufferClass
{
public:
	unsigned char opaque[0x18];
	class AppendLockClass
	{
		IndexBufferClass *index_buffer;
		unsigned short *indices;
	public:
		AppendLockClass(IndexBufferClass *index_buffer, unsigned start_index, unsigned index_range);
		~AppendLockClass();
		unsigned short *Get_Index_Array() { return indices; }
	};
};
class DX8IndexBufferClass : public IndexBufferClass
{
public:
	enum UsageType { USAGE_DEFAULT = 0, USAGE_NPATCHES = 4 };
	DX8IndexBufferClass(unsigned index_count, UsageType usage);
};
class SortingIndexBufferClass : public IndexBufferClass
{
public:
	SortingIndexBufferClass(unsigned short index_count);
};

const unsigned MAX_ADDED_TYPE_COUNT = 64;

struct Textures_Material_And_Shader_Booking_Struct
{
	BfmeHandleCX added_textures[2][MAX_ADDED_TYPE_COUNT];
	VertexMaterialClass *added_materials[MAX_ADDED_TYPE_COUNT];
	ShaderClass added_shaders[MAX_ADDED_TYPE_COUNT];
	unsigned added_type_count;

	Textures_Material_And_Shader_Booking_Struct() : added_type_count(0)
	{
		for (unsigned a = 0; a < MAX_ADDED_TYPE_COUNT; ++a)
			added_materials[a] = 0;
	}
	bool Add_Textures_Material_And_Shader(BfmeHandleCX *texs, VertexMaterialClass *mat, ShaderClass shd);
};

class DX8FVFCategoryContainer;

class DX8TextureCategoryClass;

class DX8PolygonRendererClass : public MultiListObjectClass
{
public:
	DX8PolygonRendererClass(unsigned index_count, MeshModelClass *mmc, DX8TextureCategoryClass *category,
		unsigned vertex_offset, unsigned index_offset, bool strip, unsigned pass);
	MeshModelClass *mmc;
	DX8TextureCategoryClass *texture_category;
	unsigned index_offset;
	unsigned vertex_offset;
	unsigned index_count;
	unsigned min_vertex_index;
	unsigned vertex_index_range;
	unsigned first_polygon;
	unsigned polygon_range;
	bool strip;
	unsigned pass;
	void Set_Vertex_Index_Range(unsigned min_index, unsigned range) { min_vertex_index = min_index; vertex_index_range = range; }
};

class DX8TextureCategoryClass : public MultiListObjectClass
{
public:
	virtual ~DX8TextureCategoryClass();

	DX8TextureCategoryClass(
		int pass,
		TextureClass **textures,
		ShaderClass shader,
		VertexMaterialClass *material,
		DX8FVFCategoryContainer *container);

	unsigned Add_Mesh(
		Vertex_Split_Table &split_table,
		unsigned vertex_offset,
		unsigned index_offset,
		IndexBufferClass *index_buffer,
		unsigned pass);

	const VertexMaterialClass *Peek_Material() const
	{
		return material;
	}

	ShaderClass Get_Shader() const
	{
		return shader;
	}

private:
	int category_pass;
	TextureClass *textures[2];
	ShaderClass shader;
	VertexMaterialClass *material;
	MultiListClass<DX8PolygonRendererClass> polygon_renderer_list;
	DX8FVFCategoryContainer *container;
	void *render_task_head;
};

typedef MultiListClass<DX8TextureCategoryClass> TextureCategoryList;
typedef MultiListIterator<DX8TextureCategoryClass> TextureCategoryListIterator;

class DX8FVFCategoryContainer : public MultiListObjectClass
{
protected:
	TextureCategoryList texture_category_list[4];
	TextureCategoryList visible_texture_category_list[4];
	void *visible_matpass_head;
	void *visible_matpass_tail;
	void *unknown_D0;
	int unknown_D4;
	IndexBufferClass *index_buffer;		// +0xd8
	unsigned used_indices;
	unsigned FVF;						// +0xe0
	unsigned passes;
	unsigned uv_coordinate_channels;
	bool sorting;						// +0xec
	bool anything_to_render;
	bool any_delayed_passes_to_render;

	void Insert_To_Texture_Category(Vertex_Split_Table &split_table, TextureClass **textures,
		VertexMaterialClass *mat, ShaderClass shader, int pass, unsigned vertex_offset);
	void Generate_Texture_Categories(Vertex_Split_Table &split_table, unsigned vertex_offset);
};

class DX8RigidFVFCategoryContainer : public DX8FVFCategoryContainer
{
public:
	virtual void Add_Mesh(MeshModelClass *mmc);
protected:
	VertexBufferClass *vertex_buffer;	// +0xf0
	int used_vertices;					// +0xf4
};

inline bool Equal_Material_LocalView(
	const VertexMaterialClass *left,
	const VertexMaterialClass *right)
{
	unsigned long left_crc = left ? left->Get_CRC() : 0;
	unsigned long right_crc = right ? right->Get_CRC() : 0;
	return left_crc == right_crc;
}

__declspec(noinline) inline BfmeHandleCX Gen_00945B20::bfmeGet(int index, int pass, int stage) const
{
	MeshModelClass *model = m_model;
	MeshMatDescClass *desc = model->CurMatDesc;
	if (desc->TextureArray[stage + pass * 2])
		return ((Gen_0092F070 *)model)->bfmeGet(index, pass, stage);
	return ((BfmeThingBUZA *)model)->bfmeGoBUZA(pass, stage);
}

__declspec(noinline) inline unsigned DX8TextureCategoryClass::Add_Mesh(
	Vertex_Split_Table &split_table,
	unsigned vertex_offset,
	unsigned index_offset,
	IndexBufferClass *index_buffer,
	unsigned pass)
{
	int poly_count = split_table.Get_Polygon_Count();
	unsigned index_count = 0;
	unsigned polygons = 0;
	int i;

	for (i = 0; i < poly_count; ++i) {
		bool all_textures_same = true;
		for (unsigned int stage = 0; stage < 2; ++stage) {
			all_textures_same = all_textures_same &&
				(reinterpret_cast<const Gen_00945B20 *>(&split_table)->bfmeGet(i, pass, stage) == textures[stage]);
		}
		VertexMaterialClass *mat = split_table.Peek_Material(i, pass);
		ShaderClass shd = split_table.Peek_Shader(i, pass);

		if (all_textures_same && Equal_Material_LocalView(mat, material) && shd == shader) {
			++polygons;
		}
	}

	if (polygons) {
		index_count = polygons * 3;
		bool stripify = false;
		const TriIndex *polygon_indices =
			(const TriIndex *)split_table.Get_Polygon_Array(pass);
		const TriIndex *&src_indices = polygon_indices;

		DX8PolygonRendererClass *p_renderer = new DX8PolygonRendererClass(
			index_count,
			split_table.Get_Mesh_Model_Class(),
			this,
			vertex_offset,
			index_offset,
			stripify,
			pass);
		polygon_renderer_list.Add_Tail(p_renderer);

		IndexBufferClass::AppendLockClass l(index_buffer, index_offset, index_count);
		unsigned short *dst_indices = l.Get_Index_Array();
		unsigned short vmin = 0xffff;
		unsigned short vmax = 0;
		unsigned short first_polygon = 0xffff;
		unsigned short last_polygon = 0;

		for (i = 0; i < poly_count; ++i) {
			bool all_textures_same = true;
			for (unsigned int stage = 0; stage < 2; ++stage) {
				all_textures_same = all_textures_same &&
					(reinterpret_cast<const Gen_00945B20 *>(&split_table)->bfmeGet(i, pass, stage) == textures[stage]);
			}
			VertexMaterialClass *mat = split_table.Peek_Material(i, pass);
			ShaderClass shd = split_table.Peek_Shader(i, pass);

			if (all_textures_same && Equal_Material_LocalView(mat, material) && shd == shader) {
				unsigned short idx;
				if (first_polygon == 0xffff)
					first_polygon = (unsigned short)i;
				// Retail indexes the source triangles with an unsigned subscript;
				// a signed one reassociates the Peek_Material address above.
				idx = (unsigned short)(src_indices[unsigned(i)][0] + vertex_offset);
				last_polygon = (unsigned short)i;
				vmin = vmin < idx ? vmin : idx;
				vmax = vmax > idx ? vmax : idx;
				*dst_indices++ = idx;
				idx = (unsigned short)(src_indices[unsigned(i)][1] + vertex_offset);
				vmin = vmin < idx ? vmin : idx;
				vmax = vmax > idx ? vmax : idx;
				*dst_indices++ = idx;
				idx = (unsigned short)(src_indices[unsigned(i)][2] + vertex_offset);
				vmin = vmin < idx ? vmin : idx;
				vmax = vmax > idx ? vmax : idx;
				*dst_indices++ = idx;
			}
		}

		// BFME keeps the split-table polygon span in the renderer's second
		// range pair.  The fields were added to the established renderer layout
		// at +0x24/+0x28 and retail writes them after the vertex range.
		p_renderer->Set_Vertex_Index_Range(vmin, vmax - vmin + 1);
		p_renderer->first_polygon = first_polygon;
		p_renderer->polygon_range =
			last_polygon - first_polygon + 1;
	}

	return index_count;
}

__declspec(noinline) inline void DX8FVFCategoryContainer::Insert_To_Texture_Category(
	Vertex_Split_Table &split_table,
	TextureClass **texs,
	VertexMaterialClass *mat,
	ShaderClass shader,
	int pass,
	unsigned vertex_offset)
{
	bool fit_in_existing_category = false;
	TextureCategoryListIterator it(&texture_category_list[pass]);
	while (!it.Is_Done()) {
		DX8TextureCategoryClass *tex_category = it.Peek_Obj();
		bool all_textures_same = true;
		for (unsigned stage = 0; stage < 2; ++stage) {
			all_textures_same = all_textures_same &&
				(reinterpret_cast<const Gen_00945490 *>(tex_category)->bfmeGet(stage) == texs[stage]);
		}
		if (all_textures_same &&
			Equal_Material_LocalView(tex_category->Peek_Material(), mat) &&
			tex_category->Get_Shader() == shader) {
			used_indices += tex_category->Add_Mesh(
				split_table, vertex_offset, used_indices, index_buffer, pass);
			fit_in_existing_category = true;
			break;
		}
		it.Next();
	}

	if (!fit_in_existing_category) {
		// The ledger names the constructor at 0x00946460 by (pass, ..., container).
		DX8TextureCategoryClass *new_tex_category = new DX8TextureCategoryClass(
			reinterpret_cast<int>(this), texs, shader, mat,
			reinterpret_cast<DX8FVFCategoryContainer *>(pass));
		used_indices += new_tex_category->Add_Mesh(
			split_table, vertex_offset, used_indices, index_buffer, pass);

		bool found_similar_category = false;
		TextureCategoryListIterator category_it(&texture_category_list[pass]);
		while (!category_it.Is_Done()) {
			if (reinterpret_cast<const Gen_00945490 *>(category_it.Peek_Obj())->bfmeGet(0) == texs[0]) {
				texture_category_list[pass].Add_After(new_tex_category, category_it.Peek_Obj());
				found_similar_category = true;
				break;
			}
			category_it.Next();
		}

		if (!found_similar_category) {
			texture_category_list[pass].Add_Tail(new_tex_category);
		}
	}
}

__declspec(noinline) inline void DX8FVFCategoryContainer::Generate_Texture_Categories(Vertex_Split_Table &split_table, unsigned vertex_offset)
{
	int polygon_count = split_table.Get_Polygon_Count();
	int index_count = polygon_count * 3 * split_table.Get_Pass_Count();

	if (!index_buffer) {
		int ib_size = 12000;
		if (ib_size < index_count) ib_size = index_count;
		if (sorting) {
			index_buffer = new SortingIndexBufferClass(ib_size);
		} else {
			index_buffer = new DX8IndexBufferClass(ib_size,
				(BfmeCurrentCaps[0x13b] && NPatchesLevel > 1) ?
					DX8IndexBufferClass::USAGE_NPATCHES : DX8IndexBufferClass::USAGE_DEFAULT);
		}
	}

	for (unsigned pass = 0; pass < split_table.Get_Pass_Count(); ++pass) {
		Textures_Material_And_Shader_Booking_Struct textures_material_and_shader_booking;

		for (int i = 0; i < polygon_count; ++i) {
			BfmeHandleCX textures[2];
			for (int stage = 0; stage < 2; stage++) {
				textures[stage] = reinterpret_cast<const Gen_00945B20 *>(&split_table)->bfmeGet(i, pass, stage);
			}
			VertexMaterialClass *mat = split_table.Peek_Material(i, pass);
			ShaderClass tmp = split_table.Peek_Shader(i, pass);
			ShaderClass shader = tmp;
			if (!textures_material_and_shader_booking.Add_Textures_Material_And_Shader(textures, mat, shader)) continue;

			Insert_To_Texture_Category(split_table, reinterpret_cast<TextureClass **>(textures), mat, shader, pass, vertex_offset);
		}
	}
}

// ?Add_Mesh@DX8RigidFVFCategoryContainer@@UAEXPAVMeshModelClass@@@Z
void DX8RigidFVFCategoryContainer::Add_Mesh(MeshModelClass *mmc_)
{
	Vertex_Split_Table split_table(mmc_);
	int needed_vertices=split_table.Get_Vertex_Count();

	/*
	** This FVFCategoryContainer doesn't have a vertex buffer yet so allocate one big
	** enough to contain this mesh.
	*/
	if (!vertex_buffer) {
		int vb_size=4000;
		if (vb_size<needed_vertices) vb_size=needed_vertices;
		if (sorting) {
			vertex_buffer=new SortingVertexBufferClass(vb_size);
		}
		else {
			vertex_buffer=new DX8VertexBufferClass(
				FVF,
				vb_size,
				(BfmeCurrentCaps[0x13b] && NPatchesLevel>1) ? DX8VertexBufferClass::USAGE_NPATCHES : DX8VertexBufferClass::USAGE_DEFAULT,
				0);
		}
	}

	/*
	** Append this mesh's vertices to the vertex buffer.
	*/
	VertexBufferClass::AppendLockClass l(vertex_buffer,used_vertices,split_table.Get_Vertex_Count(),0);
	const FVFInfoClass fi=vertex_buffer->FVF_Info();
	unsigned char *vb=(unsigned char*) l.Get_Vertex_Array();
	unsigned int i;
	const Vector3 *locs=split_table.Get_Vertex_Array();
	const Vector3 *norms=split_table.Get_Vertex_Normal_Array();
	const unsigned *diffuse=split_table.Get_Color_Array(0);
	const unsigned *specular=split_table.Get_Color_Array(1);
	for (i=0; i<split_table.Get_Vertex_Count(); i++)
	{
		*(Vector3*)(vb+fi.Get_Location_Offset())=locs[i];

		if ((FVF&0x10)==0x10 && norms) {
			*(Vector3*)(vb+fi.Get_Normal_Offset())=norms[i];
		}

		if ((FVF&0x40)==0x40) {
			if (diffuse) {
				*(unsigned int*)(vb+fi.Get_Diffuse_Offset())=diffuse[i];
			} else {
				*(unsigned int*)(vb+fi.Get_Diffuse_Offset()) = 0xFFFFFFFF;
			}
		}

		if ((FVF&0x80)==0x80) {
			if (specular) {
				*(unsigned int*)(vb+fi.Get_Specular_Offset())=specular[i];
			} else {
				*(unsigned int*)(vb+fi.Get_Specular_Offset()) = 0xFFFFFFFF;
			}
		}

		vb+=fi.Get_FVF_Size();
	}

	/*
	** Append the UV coordinates to the vertex buffer
	*/
	int uvcount = 0;
	if ((FVF&0x100) == 0x100) {
		uvcount = 1;
	}
	if ((FVF&0x200) == 0x200) {
		uvcount = 2;
	}
	if ((FVF&0x300) == 0x300) {
		uvcount = 3;
	}
	if ((FVF&0x400) == 0x400) {
		uvcount = 4;
	}
	if ((FVF&0x500) == 0x500) {
		uvcount = 5;
	}
	if ((FVF&0x600) == 0x600) {
		uvcount = 6;
	}
	if ((FVF&0x700) == 0x700) {
		uvcount = 7;
	}
	if ((FVF&0x800) == 0x800) {
		uvcount = 8;
	}

	for (int j=0; j<uvcount; j++) {
		unsigned char *vb=(unsigned char*) l.Get_Vertex_Array();
		const Vector2 *uvs=split_table.Get_UV_Array(j);
		if (uvs) {
			for (i=0; i<split_table.Get_Vertex_Count(); i++)
			{
				*(Vector2*)(vb+fi.Get_Tex_Offset(j))=uvs[i];
				vb+=fi.Get_FVF_Size();
			}
		}
	}

	Generate_Texture_Categories(split_table,used_vertices);

	used_vertices+=needed_vertices;//vertex_count;
}

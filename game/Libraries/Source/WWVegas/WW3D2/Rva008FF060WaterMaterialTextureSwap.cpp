// ?Rva008FF060Method@@YA_NPAVRenderObjClass@@PADH@Z
// Retail 0x008FF060 (144 bytes): a private renderer helper that looks a
// water-track texture up by name and swaps it into a material slot.  Its only
// callers (0x008FF0F0, 0x008FF6A0, 0x008FFF40) hand the renderer over in ESI
// and clean both stack words, so the body keeps the address-qualified identity
// the bank records (targets/game/reverse/identity_evidence/008ff060-donor-refuted-bank.md).
//
// The 244-byte helper at 0x008FEF60 is the same-TU static body this row calls
// with the receiver in ECX, the handle address in EBX and the index on the
// stack -- a compiler-private convention (docs/shape_levers.md, "compile the
// static helper with its caller") that no external declaration can reproduce.
// The body at 0x008FEF60 is matched here as well: the handle stays in ECX over
// the reference count decrement only when the compiler sees that no called
// function keeps the handle's address.  The three functions the handle is
// passed to are therefore repeated below as inline bodies (each byte-exact):
//   0x0092C3E0 the MeshClass forwarder, 11 bytes
//   0x0094F300 MeshModelClass::Replace_Texture, 334 bytes
//   0x00947E50 DX8FVFCategoryContainer::Change_Polygon_Renderer_Texture, 963 bytes
// and the texture getter 0x007A0340, 36 bytes, which returns the handle.
//
// The texture lookup is the already matched 0x0090E910 row and the release leaf
// is the already matched 0x009EB7A0 row, so both direct calls resolve from the
// ledger without a new pin.
//
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/Wwutil /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDownload /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main
//
// Address-derived method; the retail owner class is unknown, so the owning
// class and the ebx/index arguments keep the address token.  edi (this) is
// used only through RenderObjClass's proven vtable -- slot 0x150 is
// Get_Material_Info(), matched by the RenderObjClass layout in
// Rva008FEB90MaterialUnique.cpp/Rva00739B30RenderObjectUnique.cpp -- so this
// body swaps a MaterialInfoClass's texture at a given index for a caller-
// supplied TextureClass*, skipping the swap when the material's own bound
// field (+0x30) does not clear the index and reusing the neighbouring
// Bfme5TextureArray::bfmeSetSlot shape (Bfme5ReadyQueue.cpp) for the actual
// slot store.  The TextureClass** argument arrives in ebx with no stack
// load and no save/restore in the body -- a private register convention
// (docs/shape_levers.md). The semantic correction from the older stash is
// calling self->Mesh_Self(), not a virtual on MaterialInfoClass.

#include "../WWLib/multilist.h"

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
    BfmeHandleCX &operator=(const BfmeHandleCX &other)
    {
        if (other.p) other.p->Add_Ref();
        if (p) p->Release_Ref();
        p=other.p;
        return *this;
    }
    operator TextureClass *() const { return p; }
    bool operator==(const BfmeHandleCX &other) const { return p==other.p; }
};

inline bool operator==(TextureClass *left,const BfmeHandleCX &right)
{
    return left==right.p;
}

class Gen_00945490
{
public:
    BfmeHandleCX bfmeGet(int stage) const throw();
};

class VertexMaterialClass
{
    unsigned char pad[0x64];
    unsigned long CRC;
    bool CRCDirty;
public:
    unsigned long Get_CRC() const;
};

class ShaderClass
{
public:
    unsigned ShaderBits;
    ShaderClass(const ShaderClass &other) : ShaderBits(other.ShaderBits) {}
};

class DX8PolygonRendererClass;
class DX8FVFCategoryContainer;
class DX8TextureCategoryClass : public MultiListObjectClass
{
public:
    DX8TextureCategoryClass(int,TextureClass **,ShaderClass,VertexMaterialClass *,DX8FVFCategoryContainer *);
    ShaderClass Get_Shader() const { return shader; }
    const VertexMaterialClass *Peek_Material() const { return material; }
    DX8FVFCategoryContainer *Get_Container()
    {
        return *reinterpret_cast<DX8FVFCategoryContainer **>(reinterpret_cast<char *>(this)+0x34);
    }
    void Remove_Polygon_Renderer_LocalView(DX8PolygonRendererClass *);
    void Add_Polygon_Renderer(DX8PolygonRendererClass *);
private:
    DX8FVFCategoryContainer *container;
    TextureClass *textures[2];
    ShaderClass shader;
    VertexMaterialClass *material;
    MultiListClass<DX8PolygonRendererClass> PolygonRendererList;
    unsigned pass;
    void *render_task_head;
};

class DX8PolygonRendererClass : public MultiListObjectClass
{
    void *mesh_model;
    DX8TextureCategoryClass *texture_category;
public:
    DX8TextureCategoryClass *Get_Texture_Category() { return texture_category; }
    void Set_Texture_Category(DX8TextureCategoryClass *category) { texture_category=category; }
};

typedef MultiListClass<DX8TextureCategoryClass> TextureCategoryList;
typedef MultiListIterator<DX8TextureCategoryClass> TextureCategoryListIterator;
typedef MultiListClass<DX8PolygonRendererClass> DX8PolygonRendererList;
typedef MultiListIterator<DX8PolygonRendererClass> DX8PolygonRendererListIterator;

class PolyRemover : public MultiListObjectClass
{
public:
    DX8TextureCategoryClass *src;
    DX8TextureCategoryClass *dest;
    DX8PolygonRendererClass *pr;
};
class TextureTrackerClass : public MultiListObjectClass {};
typedef MultiListClass<TextureTrackerClass> PolyRemoverList;
typedef MultiListIterator<TextureTrackerClass> PolyRemoverListIterator;

class DX8FVFCategoryContainer : public MultiListObjectClass
{
protected:
    TextureCategoryList texture_category_list[4];
    TextureCategoryList visible_texture_category_list[4];
    void *visible_matpass_head;
    void *visible_matpass_tail;
    void *index_buffer;
    int used_indices;
    void *unknown_D8;
    unsigned unknown_DC;
    unsigned FVF;
    unsigned passes;
    unsigned uv_coordinate_channels;
    bool sorting;
    bool AnythingToRender;
    bool AnyDelayedPassesToRender;
    DX8TextureCategoryClass *Find_Matching_Texture_Category(
        const BfmeHandleCX &,unsigned,unsigned,DX8TextureCategoryClass *);
public:
    void Remove_Texture_Category(DX8TextureCategoryClass *);
    void Change_Polygon_Renderer_Texture(
        DX8PolygonRendererList &,const BfmeHandleCX &,const BfmeHandleCX &,unsigned,unsigned);
};

class DX8MeshRendererClass
{
    unsigned char before_delete_list[0x1c];
public:
    MultiListClass<DX8TextureCategoryClass> texture_category_delete_list;
};

extern DX8MeshRendererClass *TheDX8MeshRenderer;

inline void DX8TextureCategoryClass::Remove_Polygon_Renderer_LocalView(
    DX8PolygonRendererClass *p_renderer)
{
    PolygonRendererList.Remove(p_renderer);
    p_renderer->Set_Texture_Category(0);
    if (PolygonRendererList.Peek_Head()==0) {
        DX8FVFCategoryContainer *owner=*reinterpret_cast<DX8FVFCategoryContainer **>(
            reinterpret_cast<char *>(this)+0x34);
        owner->Remove_Texture_Category(this);
        DX8MeshRendererClass *renderer=TheDX8MeshRenderer;
        if (renderer)
            renderer->texture_category_delete_list.Add_Tail(this);
    }
}

inline void DX8TextureCategoryClass::Add_Polygon_Renderer(
    DX8PolygonRendererClass *p_renderer)
{
    PolygonRendererList.Add(p_renderer);
    p_renderer->Set_Texture_Category(this);
}

// RVA 0x00947E50, matched in DX8FVFCategoryContainerChangePolygonRendererTextureBFME.cpp.
__declspec(noinline) inline void DX8FVFCategoryContainer::Change_Polygon_Renderer_Texture(
    DX8PolygonRendererList &polygon_renderer_list,
    const BfmeHandleCX &texture,
    const BfmeHandleCX &new_texture,
    unsigned pass,
    unsigned stage)
{
    PolyRemoverList prl;
    bool foundtexture=false;
    if (texture==new_texture) return;
    TextureCategoryListIterator src_it(&texture_category_list[pass]);
    while (!src_it.Is_Done()) {
        DX8TextureCategoryClass *src_tex_category=src_it.Peek_Obj();
        if (reinterpret_cast<const Gen_00945490 *>(src_tex_category)->bfmeGet(stage)==texture) {
            foundtexture=true;
            DX8PolygonRendererListIterator poly_it(&polygon_renderer_list);
            while (!poly_it.Is_Done()) {
                DX8PolygonRendererClass *polygon_renderer=poly_it.Peek_Obj();
                DX8TextureCategoryClass *prc=polygon_renderer->Get_Texture_Category();
                if (prc==src_tex_category) {
                    DX8TextureCategoryClass *dest_tex_category=Find_Matching_Texture_Category(new_texture,pass,stage,src_tex_category);
                    if (!dest_tex_category) {
                        BfmeHandleCX tmp_textures[2];
                        for (int s=0;s<2;++s) tmp_textures[s]=reinterpret_cast<const Gen_00945490 *>(src_tex_category)->bfmeGet(s);
                        tmp_textures[stage]=new_texture;
                        // The ledger names the constructor at 0x00946460 by (pass, ..., container).
                        DX8TextureCategoryClass *new_tex_category=new DX8TextureCategoryClass(
                            reinterpret_cast<int>(this),reinterpret_cast<TextureClass **>(tmp_textures),src_tex_category->Get_Shader(),
                            const_cast<VertexMaterialClass *>(src_tex_category->Peek_Material()),
                            reinterpret_cast<DX8FVFCategoryContainer *>(pass));
                        bool found_similar_category=false;
                        TextureCategoryListIterator tex_it(&texture_category_list[pass]);
                        while (!tex_it.Is_Done()) {
                            if (reinterpret_cast<const Gen_00945490 *>(tex_it.Peek_Obj())->bfmeGet(0)==tmp_textures[0]) {
                                texture_category_list[pass].Add_After(new_tex_category,tex_it.Peek_Obj());
                                found_similar_category=true;
                                break;
                            }
                            tex_it.Next();
                        }
                        if (!found_similar_category) texture_category_list[pass].Add_Tail(new_tex_category);
                        dest_tex_category=new_tex_category;
                    }
                    PolyRemover *rem=new PolyRemover;
                    rem->src=src_tex_category;
                    rem->dest=dest_tex_category;
                    rem->pr=polygon_renderer;
                    prl.Add(reinterpret_cast<TextureTrackerClass *>(rem));
                }
                poly_it.Next();
            }
        } else if (foundtexture) break;
        src_it.Next();
    }
    PolyRemoverListIterator prli(&prl);
    while (!prli.Is_Done()) {
        PolyRemover *rem=reinterpret_cast<PolyRemover *>(prli.Peek_Obj());
        rem->src->Remove_Polygon_Renderer_LocalView(rem->pr);
        rem->dest->Add_Polygon_Renderer(rem->pr);
        prli.Remove_Current_Object();
        delete rem;
    }
}

class MeshMatDescClass {
    int PassCount;
    unsigned char beforeMaterial[0xa4-4];
    VertexMaterialClass *Material[4];
    void *TextureArray[4][2];
    void *MaterialArray[4];
public:
    enum { MAX_TEX_STAGES=2 };
    int Get_Pass_Count() const { return PassCount; }
    bool Has_Texture_Array(int pass,int stage) const { return TextureArray[pass][stage] != 0; }
    void Set_Single_Texture(const BfmeHandleCX &,int,int);
    void Set_Texture(int,const BfmeHandleCX &,int,int);
};

class MeshModelClass {
    unsigned char beforePolyCount[0x24];
    int PolyCount;
    int VertexCount;
    unsigned char beforeCurMatDesc[0x9c-0x2c];
    MeshMatDescClass *CurMatDesc;
    unsigned char beforeRendererList[4];
    DX8PolygonRendererList PolygonRendererList;
    int Get_Pass_Count() const { return CurMatDesc->Get_Pass_Count(); }
    int Get_Polygon_Count() const { return PolyCount; }
    bool Has_Texture_Array(int pass,int stage) const { return CurMatDesc->Has_Texture_Array(pass,stage); }
    void Set_Texture(int index,const BfmeHandleCX &tex,int pass,int stage) { CurMatDesc->Set_Texture(index,tex,pass,stage); }
    void Set_Single_Texture(const BfmeHandleCX &tex,int pass,int stage) { CurMatDesc->Set_Single_Texture(tex,pass,stage); }
    DX8FVFCategoryContainer *Peek_FVF_Category_Container() {
        if (PolygonRendererList.Is_Empty()) return 0;
        DX8PolygonRendererClass *polygon_renderer=PolygonRendererList.Get_Head();
        DX8TextureCategoryClass *texture_category=polygon_renderer->Get_Texture_Category();
        return texture_category->Get_Container();
    }
public:
    BfmeHandleCX Get_Texture(int,int,int) const;
    BfmeHandleCX Get_Single_Texture(int,int) const;
    void Replace_Texture(const BfmeHandleCX &,const BfmeHandleCX &);
};
// RVA 0x0094F300, matched in MeshModelReplaceTexture.cpp.
__declspec(noinline) inline void MeshModelClass::Replace_Texture(const BfmeHandleCX &texture,const BfmeHandleCX &new_texture)
{


	for (int stage=0;stage<MeshMatDescClass::MAX_TEX_STAGES;++stage) {
		for (int pass=0;pass<Get_Pass_Count();++pass) {
			if (Has_Texture_Array(pass,stage)) {
				for (int i=0;i<Get_Polygon_Count();++i) {
					if (Get_Texture(i,pass,stage)==texture) {
						Set_Texture(i,new_texture,pass,stage);
					}
				}
			}
			else {
				if (Get_Single_Texture(pass,stage)==texture) {
					Set_Single_Texture(new_texture,pass,stage);
				}
			}
			// If this mesh model has been initialized for rendering we need to tell the rendering
			// system to change texturing as well.
			DX8FVFCategoryContainer* fvf_category=Peek_FVF_Category_Container();
			if (fvf_category) {
				fvf_category->Change_Polygon_Renderer_Texture(PolygonRendererList,texture,new_texture,pass,stage);
			}
		}
	}
}

class MeshClass;
class MaterialInfoClass;

class RefCountClass
{
public:
	virtual void Delete_This();
	int m_ref_count;
};

// Exact copy of the proven RenderObjClass layout (85 virtuals, Get_Material_Info
// at +0x150) from the already-landed Rva008FEB90MaterialUnique.cpp.
class RenderObjClass : public RefCountClass
{
public:
	virtual void _bfme_ro_v1();
	virtual void _bfme_ro_v2();
	virtual int Class_ID() const;
	virtual void _bfme_ro_v4();
	virtual MeshClass *Mesh_Self();
	virtual void _bfme_ro_v6();
	virtual void _bfme_ro_v7();
	virtual void _bfme_ro_v8();
	virtual void _bfme_ro_v9();
	virtual void _bfme_ro_v10();
	virtual void _bfme_ro_v11();
	virtual void _bfme_ro_v12();
	virtual void _bfme_ro_v13();
	virtual void _bfme_ro_v14();
	virtual void _bfme_ro_v15();
	virtual void _bfme_ro_v16();
	virtual void _bfme_ro_v17();
	virtual void _bfme_ro_v18();
	virtual void _bfme_ro_v19();
	virtual void _bfme_ro_v20();
	virtual void _bfme_ro_v21();
	virtual void _bfme_ro_v22();
	virtual void _bfme_ro_v23();
	virtual void _bfme_ro_v24();
	virtual void _bfme_ro_v25();
	virtual void _bfme_ro_v26();
	virtual int Get_Num_Sub_Objects() const;
	virtual void _bfme_ro_v28();
	virtual RenderObjClass *Get_Sub_Object(int index) const;
	virtual void _bfme_ro_v30();
	virtual void _bfme_ro_v31();
	virtual void _bfme_ro_v32();
	virtual void _bfme_ro_v33();
	virtual void _bfme_ro_v34();
	virtual void _bfme_ro_v35();
	virtual void _bfme_ro_v36();
	virtual void _bfme_ro_v37();
	virtual void _bfme_ro_v38();
	virtual void _bfme_ro_v39();
	virtual void _bfme_ro_v40();
	virtual void _bfme_ro_v41();
	virtual void _bfme_ro_v42();
	virtual void _bfme_ro_v43();
	virtual void _bfme_ro_v44();
	virtual void _bfme_ro_v45();
	virtual void _bfme_ro_v46();
	virtual void _bfme_ro_v47();
	virtual void _bfme_ro_v48();
	virtual void _bfme_ro_v49();
	virtual void _bfme_ro_v50();
	virtual void _bfme_ro_v51();
	virtual void _bfme_ro_v52();
	virtual void _bfme_ro_v53();
	virtual void _bfme_ro_v54();
	virtual void _bfme_ro_v55();
	virtual void _bfme_ro_v56();
	virtual void _bfme_ro_v57();
	virtual void _bfme_ro_v58();
	virtual void _bfme_ro_v59();
	virtual void _bfme_ro_v60();
	virtual void _bfme_ro_v61();
	virtual void _bfme_ro_v62();
	virtual void _bfme_ro_v63();
	virtual void _bfme_ro_v64();
	virtual void _bfme_ro_v65();
	virtual void _bfme_ro_v66();
	virtual void _bfme_ro_v67();
	virtual void _bfme_ro_v68();
	virtual void _bfme_ro_v69();
	virtual void _bfme_ro_v70();
	virtual void _bfme_ro_v71();
	virtual void _bfme_ro_v72();
	virtual void _bfme_ro_v73();
	virtual void _bfme_ro_v74();
	virtual void _bfme_ro_v75();
	virtual void _bfme_ro_v76();
	virtual void _bfme_ro_v77();
	virtual void _bfme_ro_v78();
	virtual void _bfme_ro_v79();
	virtual void _bfme_ro_v80();
	virtual void _bfme_ro_v81();
	virtual void _bfme_ro_v82();
	virtual void _bfme_ro_v83();
	virtual MaterialInfoClass *Get_Material_Info() const;
};

class MaterialInfoClass : public RefCountClass
{
public:
	virtual void _bfme_mi_v1();
	virtual void _bfme_mi_v2();
	virtual void _bfme_mi_v3();
	virtual void _bfme_mi_v4();
	virtual void *_bfme_mi_slot14();

	char m_pad_08[0x30 - 8];
	int m_bfme30;
};

// The texture getter at 0x007A0340, matched in Bfme5FiftyOne.cpp.
class Gen_007A0340
{
public:
	__declspec(noinline) BfmeHandleCX bfmeGet(int index) const
	{
		return m_bfmeSlots[index];
	}

private:
	int m_bfmeHead[9];					// +0x00
	BfmeHandleCX *m_bfmeSlots;				// +0x24
};

// The trampoline this body reaches through RenderObjClass::Mesh_Self() at slot 5:
// same shape as Rva0092C3E0::invoke() in IndirectMemberTailThunks.cpp, but
// THIS call site pushes two stack arguments the plain no-arg invoke() there
// does not model, so it keeps its own address-derived declaration.
class Rva0092C3E0Trampoline
{
public:
	__declspec(noinline) void invoke(BfmeHandleCX *out, TextureClass **src)
	{
		m_model->Replace_Texture(*out, *(BfmeHandleCX *)src);
	}

private:
	char m_unmodelled00[0xc8];
	MeshModelClass *m_model;					// +0xC8
};

// Reuses the already-landed Bfme5TextureArray::bfmeSetSlot body (Bfme5ReadyQueue.cpp);
// MaterialInfoClass's own Textures vector is layout-compatible at the offset that call reaches.
class Bfme5TextureArray
{
public:
	void bfmeSetSlot(int i, TextureClass **src);
};

// The TextureClass** argument arrives in ebx with no stack load and no
// save/restore -- a private register convention (docs/shape_levers.md).
// A static function with one TU-local, absent-from-retail caller lets
// MSVC 7.1 choose that convention for the extra parameter.
// ?Rva008FEF60Method@@YA_NPAVRenderObjClass@@PAPAVTextureClass@@H@Z
static __declspec(noinline) bool Rva008FEF60Method(RenderObjClass *self, TextureClass **src, int index)
{
	if (!self)
		return false;
	if (!*src)
		return false;

	MaterialInfoClass *material = self->Get_Material_Info();
	if (!material)
		return false;

	if (material->m_bfme30 <= index)
		return false;

	Rva0092C3E0Trampoline *sink = (Rva0092C3E0Trampoline *)self->Mesh_Self();

	BfmeHandleCX handle = ((Gen_007A0340 *)material)->bfmeGet(index);
	if (handle.p == *src)
	{
		if (--material->m_ref_count == 0)
			material->Delete_This();

		return false;
	}

	sink->invoke(&handle, src);

	((Bfme5TextureArray *)material)->bfmeSetSlot(index, src);

	if (--material->m_ref_count == 0)
		material->Delete_This();

	return true;
}


class BFMEWaterTrackTextureHandle
{
public:
    TextureClass *m_texture;
    ~BFMEWaterTrackTextureHandle()
    {
        if (m_texture)
            m_texture->Release_Ref();
    }
};
extern BFMEWaterTrackTextureHandle BFMEGetWaterTrackTexture(char *, int, int);

// ?Rva008FF060Method@@YA_NPAVRenderObjClass@@PADH@Z
static __declspec(noinline) bool Rva008FF060Method(RenderObjClass *self, char *name, int index)
{
    if (!self)
        return false;
    bool result = false;
    BFMEWaterTrackTextureHandle handle = BFMEGetWaterTrackTexture(name, 0, 0);
    if (handle.m_texture)
        result = Rva008FEF60Method(self, &handle.m_texture, index);
    return result;
}

extern "C" bool __cdecl Rva008FF060Caller(RenderObjClass *self, char *name, int index)
{
    return Rva008FF060Method(self, name, index);
}

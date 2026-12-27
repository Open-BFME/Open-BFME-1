// ?rva006DC970@Rva006DED60RoadBuffer@@QAEXPAX0@Z
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWDebug
// stlport
//
// Retail 0x006DC970, 5761 bytes, ret 8. Draws the buff icons above units: one
// pass over the buff types whose flag equals the argument, setting up both
// texture stages per sub mesh and drawing what rva006DC0D0 put in the dynamic
// buffers. The BFME 2 donor is W3DBuffBuffer.cpp (rva000D28FA in Open-BFME-2),
// whose original method name is also unresolved, so the address name stays. The
// owner class keeps the name its landed constructor 0x006DED60 has here.
// The second flag test in the type loop can never be true. Its write to the loop
// counter is what keeps VC7.1 from turning the index into a running pointer.
// The unused locals before the draw call give the retail register order.
#define _STLP_USE_STATIC_LIB 1
#define _STLP_NO_EXCEPTIONS 1
#include <set>
#define _OPERATOR_NEW_DEFINED_
#include "matrix4.h"
#include "wwstring.h"

class GameLogic;
extern GameLogic *TheGameLogic;
class BfmeGameLogicPause
{
public:
	bool isGamePaused();
};

struct IDirect3DDevice8;
struct Rva006DC970DeviceVtable
{
	char p0[0xb0];
	long (__stdcall *SetTransform)(IDirect3DDevice8 *, unsigned, const void *);
	char p1[0xe4 - 0xb4];
	long (__stdcall *SetRenderState)(IDirect3DDevice8 *, unsigned long, unsigned);
	char p2[0x10c - 0xe8];
	long (__stdcall *SetTextureStageState)(IDirect3DDevice8 *, unsigned, unsigned long, unsigned);
	char p3[4];
	long (__stdcall *SetSamplerState)(IDirect3DDevice8 *, unsigned, unsigned long, unsigned);
	char p4[0x164 - 0x118];
	long (__stdcall *SetVertexShader)(IDirect3DDevice8 *, unsigned);
};
struct IDirect3DDevice8
{
	Rva006DC970DeviceVtable *v;
};

class TextureBaseClass;
class VertexBufferClass;
class IndexBufferClass;
extern unsigned number_of_DX8_calls;
extern "C" unsigned __identifier("?render_state_changes@DX8Wrapper@@1IA");
#define ScreenRenderStateChanges __identifier("?render_state_changes@DX8Wrapper@@1IA")
extern "C" unsigned __identifier("?texture_stage_state_changes@DX8Wrapper@@1IA");
#define BaseHeightMapScorchStageChanges __identifier("?texture_stage_state_changes@DX8Wrapper@@1IA")
extern "C" bool __identifier("?SnapshotActivated@WW3D@@0_NA");
#define Rva0133F451Snapshot __identifier("?SnapshotActivated@WW3D@@0_NA")

class DX8Wrapper
{
	friend class Rva006DED60RoadBuffer;

protected:
	static IDirect3DDevice8 *D3DDevice;
	static unsigned TextureStageStates[8][32];
	static unsigned matrix_changes;
	static unsigned RenderStates[256];
	static int ZBias;

public:
	static void Get_DX8_Render_State_Value_Name(StringClass &, unsigned long, unsigned);
	static void Get_DX8_Texture_Stage_State_Value_Name(StringClass &, unsigned long, unsigned);
	static __forceinline void Set_DX8_Render_State(unsigned long state, unsigned value)
	{
		if (RenderStates[state] == value)
			return;
		if (Rva0133F451Snapshot) {
			StringClass name(0, true);
			Get_DX8_Render_State_Value_Name(name, state, value);
		}
		RenderStates[state] = value;
		D3DDevice->v->SetRenderState(D3DDevice, state, value);
		++number_of_DX8_calls;
		++ScreenRenderStateChanges;
	}
	static __forceinline void Set_DX8_Texture_Stage_State(unsigned stage, unsigned long state, unsigned value)
	{
		if (TextureStageStates[stage][state] == value)
			return;
		if (Rva0133F451Snapshot) {
			StringClass name(0, true);
			Get_DX8_Texture_Stage_State_Value_Name(name, state, value);
		}
		TextureStageStates[stage][state] = value;
		D3DDevice->v->SetTextureStageState(D3DDevice, stage, state, value);
		++number_of_DX8_calls;
		++BaseHeightMapScorchStageChanges;
	}
	static __forceinline void Set_DX8_Sampler_State(unsigned stage, unsigned long state, unsigned value)
	{
		D3DDevice->v->SetSamplerState(D3DDevice, stage, state, value);
		++number_of_DX8_calls;
		++BaseHeightMapScorchStageChanges;
	}
	static __forceinline void Set_Transform(unsigned which, const Matrix4 &matrix)
	{
		++matrix_changes;
		D3DDevice->v->SetTransform(D3DDevice, which, &matrix);
		++number_of_DX8_calls;
	}
	static __forceinline void Set_Vertex_Shader(unsigned shader)
	{
		D3DDevice->v->SetVertexShader(D3DDevice, shader);
		++number_of_DX8_calls;
	}
	static void Set_DX8_ZBias(float bias);
	static void Apply_Render_State_Changes();
	static void Set_Vertex_Buffer(const VertexBufferClass *, unsigned);
	static void Set_Index_Buffer(const IndexBufferClass *, unsigned short);
	static void Draw_Triangles(unsigned short, unsigned short, unsigned short, unsigned short);
};
void BoxSetTexture(unsigned, TextureBaseClass *&);

class ShaderClass
{
public:
	unsigned Get_Post_Detail_Color_Func() const { return ShaderBits & 0x1E00000; }
	static void Invalidate() { ShaderDirty = true; }
	unsigned ShaderBits;
protected:
	static bool ShaderDirty;
};

class BFMETextureRelease
{
public:
	void Release_Ref();
};
class BfmeHandleCX
{
public:
	BfmeHandleCX(const BfmeHandleCX &);
	~BfmeHandleCX() { if (m_texture) m_texture->Release_Ref(); }
	BFMETextureRelease *Peek() const { return m_texture; }
	BFMETextureRelease *m_texture;
};
class Gen_0092F0A0
{
public:
	BfmeHandleCX bfmeGet(int index) const;
};
class ShroudFilter
{
public:
	char gap00[0x0c];
	int m_uAddressMode;
};
class ShroudTexture
{
public:
	ShroudFilter *getFilter();
};

class TextureMapperClass
{
public:
	virtual void slot00(); virtual void slot01(); virtual void slot02(); virtual void slot03();
	virtual bool slot04();
	virtual void Apply(int uvArrayIndex);
};
struct Rva006DC970Material
{
	char gap00[0x20];
	TextureMapperClass *Mapper[2];
};
struct Rva006DC970RefCounted
{
	virtual void deleteThis();
	void Release_Ref()
	{
		if (--m_refs == 0)
			deleteThis();
	}
	int m_refs;
};
struct Rva006DC970MaterialInfo : public Rva006DC970RefCounted
{
	int m_unknown08;
	Rva006DC970Material **m_materials;
	char gap10[0x20];
	int m_textureCount;
	int Texture_Count() const { return m_textureCount; }
	Rva006DC970Material *Peek_Vertex_Material(int index) { return m_materials[index]; }
};
class MeshModelClass
{
public:
	ShaderClass Get_Shader(int pidx, int pass) const;
	void Release_Ref() { ((Rva006DC970RefCounted *)this)->Release_Ref(); }
};
class MeshClass
{
public:
	MeshModelClass *Get_Model();
};
struct Rva006DC970RenderObj : public Rva006DC970RefCounted
{
	virtual void slot01(); virtual void slot02();
	virtual int Class_ID() const;
	virtual void slot04();
	virtual MeshClass *Cast_To_Mesh();
	virtual void slot06(); virtual void slot07(); virtual void slot08(); virtual void slot09();
	virtual void slot10(); virtual void slot11(); virtual void slot12(); virtual void slot13();
	virtual void slot14(); virtual void slot15(); virtual void slot16(); virtual void slot17();
	virtual void slot18(); virtual void slot19(); virtual void slot20(); virtual void slot21();
	virtual void slot22(); virtual void slot23(); virtual void slot24(); virtual void slot25();
	virtual void slot26();
	virtual int Get_Num_Sub_Objects() const;
	virtual void slot28();
	virtual Rva006DC970RenderObj *Get_Sub_Object(int index) const;
#define V(n) virtual void unusedSlot##n();
#define V10(n) V(n##0) V(n##1) V(n##2) V(n##3) V(n##4) V(n##5) V(n##6) V(n##7) V(n##8) V(n##9)
	V10(3) V10(4) V10(5) V10(6) V10(7)
	V(80) V(81) V(82) V(83)
	virtual Rva006DC970MaterialInfo *Get_Material_Info();
};

struct Rva006DC0D0RenderView;
struct Rva006DC0D0Instance;
struct Rva006DC970RenderInfo
{
	Rva006DC0D0RenderView *Camera;
};
class RenderInfoClass;

struct Rva006DC970Type
{
	Rva006DC970RenderObj *render;
	int m_unknown04;
	bool flag;
};

class Rva006DED60RoadBuffer
{
public:
	typedef _STL::set<Rva006DC0D0Instance *> BuffSet;
	void rva006DC0D0(MeshClass *mesh, Rva006DC0D0RenderView *camera, int type, BuffSet::iterator *it);
	void rva006DC970(void *info, void *flagArg);
	__forceinline void drawBuffs(Rva006DC970RenderObj *sub, Rva006DC970RenderInfo &rinfo, int type, BuffSet::iterator it, int textureCount) {
		MeshClass *mesh = sub->Cast_To_Mesh();
		Rva006DC0D0RenderView *camera = rinfo.Camera;
		if (mesh) {
			if (textureCount > 1) {
				MeshModelClass *model = mesh->Get_Model();
				if (model) {
					ShaderClass shader = model->Get_Shader(0, 0);
					if (shader.Get_Post_Detail_Color_Func() == 0x1600000)
						DX8Wrapper::Set_DX8_Texture_Stage_State(1, 1, 5);
					model->Release_Ref();
				}
			}
			rva006DC0D0(mesh, camera, type, &it);
		}
	}

	VertexBufferClass *m_vertexBuffer;
	IndexBufferClass *m_indexBuffer;
	int m_curNumBuffVertices;
	int m_curNumBuffIndices;
	int m_vertexOffset;
	int m_indexOffset;
	Rva006DC970Type m_types[10];
	int m_numTypes;
	BuffSet m_buffs[10];
};

void Rva006DED60RoadBuffer::rva006DC970(void *info, void *flagArg)
{
	Rva006DC970RenderInfo &rinfo = *(Rva006DC970RenderInfo *)info;
	const bool &flag = *(const bool *)&flagArg;
	if (TheGameLogic && ((BfmeGameLogicPause *)TheGameLogic)->isGamePaused())
		return;
	if (!m_indexBuffer || !m_vertexBuffer)
		return;

	DX8Wrapper::Set_Vertex_Shader(0x142);
	DX8Wrapper::Set_DX8_Render_State(0x89, 0);
	DX8Wrapper::Set_DX8_Render_State(0x16, 1);
	DX8Wrapper::Set_DX8_Texture_Stage_State(0, 2, 2);
	DX8Wrapper::Set_DX8_Texture_Stage_State(0, 3, 0);
	DX8Wrapper::Set_DX8_Texture_Stage_State(0, 4, 1);
	DX8Wrapper::Set_DX8_Texture_Stage_State(1, 2, 2);
	DX8Wrapper::Set_DX8_Texture_Stage_State(1, 3, 1);
	DX8Wrapper::Set_DX8_Texture_Stage_State(1, 4, 1);
	DX8Wrapper::Set_DX8_Render_State(0x0e, 0);
	DX8Wrapper::Set_DX8_Render_State(7, 0);
	const int savedBias = DX8Wrapper::ZBias;
	if (flag) {
		DX8Wrapper::Set_DX8_Render_State(0x17, 4);
		DX8Wrapper::Set_DX8_Render_State(7, 1);
		DX8Wrapper::Set_DX8_ZBias(-40.0f);
	}
	DX8Wrapper::Set_DX8_Render_State(0x1b, 1);
	DX8Wrapper::Set_DX8_Render_State(0x13, 2);
	DX8Wrapper::Set_DX8_Render_State(0x14, 2);
	DX8Wrapper::Apply_Render_State_Changes();

	m_vertexOffset = 30000;
	m_indexOffset = 60000;
	m_curNumBuffVertices = 0;
	m_curNumBuffIndices = 0;
	int i;
	for (i = 0; i < m_numTypes; i++) {
		if (flag == m_types[i].flag) {
			BuffSet *buffs = &m_buffs[i];
			int numBuffs = buffs->size();
			if (numBuffs) {
				if (flag != m_types[i].flag) {
					i = m_numTypes;
					continue;
				}
				int count = m_types[i].render->Get_Num_Sub_Objects();
				for (int j = 0; j < count; j++) {
					Rva006DC970RenderObj *sub = m_types[i].render->Get_Sub_Object(j);
					if (!sub)
						continue;
					if (sub->Class_ID() == 0) {
						Rva006DC970MaterialInfo *material = sub->Get_Material_Info();
						if (material) {
							int textureCount = material->Texture_Count();
							{
								Rva006DC970Material *vertexMaterial = material->Peek_Vertex_Material(0);
								if (textureCount > 0) {
									BfmeHandleCX tex0 = ((const Gen_0092F0A0 *)material)->bfmeGet(0);
									if (tex0.Peek()) {
										BoxSetTexture(0, *(TextureBaseClass **)&tex0);
										DX8Wrapper::Set_DX8_Texture_Stage_State(0, 1, 4);
										if (((ShroudTexture *)&tex0)->getFilter()->m_uAddressMode == 0) {
											DX8Wrapper::Set_DX8_Sampler_State(0, 1, 1);
											DX8Wrapper::Set_DX8_Sampler_State(0, 2, 1);
										} else {
											DX8Wrapper::Set_DX8_Sampler_State(0, 1, 3);
											DX8Wrapper::Set_DX8_Sampler_State(0, 2, 3);
										}
										TextureMapperClass *mapper = vertexMaterial->Mapper[0];
										if (mapper && mapper->slot04()) {
											mapper->Apply(0);
										} else {
											DX8Wrapper::Set_Transform(16, Matrix4(true));
											DX8Wrapper::Set_DX8_Texture_Stage_State(0, 11, 0);
											DX8Wrapper::Set_DX8_Texture_Stage_State(0, 24, 2);
										}
									} else {
										DX8Wrapper::Set_DX8_Texture_Stage_State(0, 1, 1);
									}
								} else {
									DX8Wrapper::Set_DX8_Texture_Stage_State(0, 1, 1);
								}
								if (textureCount > 1) {
									BfmeHandleCX tex1 = ((const Gen_0092F0A0 *)material)->bfmeGet(1);
									if (tex1.Peek()) {
										BoxSetTexture(1, *(TextureBaseClass **)&tex1);
										DX8Wrapper::Set_DX8_Texture_Stage_State(1, 1, 4);
										if (((ShroudTexture *)&tex1)->getFilter()->m_uAddressMode == 0) {
											DX8Wrapper::Set_DX8_Sampler_State(1, 1, 1);
											DX8Wrapper::Set_DX8_Sampler_State(1, 2, 1);
										} else {
											DX8Wrapper::Set_DX8_Sampler_State(1, 1, 3);
											DX8Wrapper::Set_DX8_Sampler_State(1, 2, 3);
										}
										TextureMapperClass *mapper = vertexMaterial->Mapper[1];
										if (mapper && mapper->slot04()) {
											mapper->Apply(0);
										} else {
											DX8Wrapper::Set_Transform(17, Matrix4(true));
											DX8Wrapper::Set_DX8_Texture_Stage_State(1, 11, 0);
											DX8Wrapper::Set_DX8_Texture_Stage_State(1, 24, 2);
										}
									} else {
										DX8Wrapper::Set_DX8_Texture_Stage_State(1, 1, 1);
									}
								} else {
									DX8Wrapper::Set_DX8_Texture_Stage_State(1, 1, 1);
								}
							}
							drawBuffs(sub, rinfo, i, buffs->begin(), textureCount);
							if (m_curNumBuffIndices > 0 && m_curNumBuffVertices > 0) {
								DX8Wrapper::Set_Index_Buffer(m_indexBuffer, 0);
								DX8Wrapper::Set_Vertex_Buffer(m_vertexBuffer, 0);
								int indexCount = m_curNumBuffIndices;
								int vertexOffset = m_vertexOffset;
								int indexOffset = m_indexOffset;
								int typeIndex = i;
								DX8Wrapper::Draw_Triangles(m_indexOffset, m_curNumBuffIndices / 3, m_vertexOffset, m_curNumBuffVertices);
								m_vertexOffset += m_curNumBuffVertices;
								m_indexOffset += m_curNumBuffIndices;
								DX8Wrapper::Set_Index_Buffer(0, 0);
								DX8Wrapper::Set_Vertex_Buffer(0, 0);
								m_curNumBuffVertices = 0;
								m_curNumBuffIndices = 0;
							}
							material->Release_Ref();
						}
					}
					sub->Release_Ref();
				}
			}
		}
	}

	DX8Wrapper::Set_DX8_Render_State(0x89, 1);
	DX8Wrapper::Set_DX8_Render_State(7, 1);
	DX8Wrapper::Set_DX8_Render_State(0x17, 4);
	DX8Wrapper::Set_DX8_ZBias(*(float *)&savedBias);
	ShaderClass::Invalidate();
}

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:?Set_DX8_ZBias@DX8Wrapper@@SAXM@Z=?set@BFMEZBiasSetter@@SAXM@Z")

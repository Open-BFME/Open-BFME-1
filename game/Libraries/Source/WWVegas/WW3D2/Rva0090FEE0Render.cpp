// ?render@Rva0090FEE0Renderer@@QAEXI@Z
// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWSaveLoad /Igame/Libraries/Source/WWVegas/WW3D2 /Igame/Libraries/Source/WWVegas/Wwutil /Igame/Libraries/Source/WWVegas/WWDownload /Igame/Libraries/Source/Compression /Igame/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/shims/sweep
// Retail 0x0090FEE0, 3619 bytes. Submits up to 512 quads at a time from four
// shared vertex buffers (positions +0, colours +4, normals +8, texture
// coordinates +0xC) with one shader and texture; missing buffers fall back to the
// default colour, the +Z normal and an alternating unit square. Ported from the
// Open BFME 2 body of the same renderer (0x00177860); the class name is
// address-derived.
#define Matrix4x4 Matrix4
#include "sharebuf.h"
#include "vector.h"
#include "vector2.h"
#include "vector3.h"
#include "vector4.h"
#include "matrix4.h"
#include "dx8wrapper.h"
#include "ww3d.h"
#include "texture.h"
#include "vertmaterial.h"
#include "dx8indexbuffer.h"
#include "dx8vertexbuffer.h"
extern bool Rva012D6D75;
extern DX8IndexBufferClass *Rva01341214IndexBuffer;
extern SortingIndexBufferClass *Rva01341218SortingIndexBuffer;
class Rva0090FEE0Renderer {
public:
 void render(unsigned);
 ShareBufferClass<Vector3> *Positions;
 ShareBufferClass<Vector4> *Colors;
 ShareBufferClass<Vector3> *Normals;
 ShareBufferClass<Vector2> *UVs;
 int Count;
 TextureBaseClass *Texture;
 ShaderClass Shader;
 Vector4 DefaultColor;
};
class BoxDynamicVBAccessClass
{
	const FVFInfoClass & FVFInfo;
	unsigned Type;
	unsigned FVF;
	unsigned Start;
	unsigned short VertexCount;
	unsigned short VertexBufferOffset;
	class BoxVertexBufferClass * VertexBuffer;

public:
	BoxDynamicVBAccessClass(unsigned type,unsigned fvf,unsigned short vertex_count,unsigned buffer);
	~BoxDynamicVBAccessClass();

	const FVFInfoClass & FVF_Info() const { return FVFInfo; }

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

extern void BoxSetTexture(unsigned stage,TextureBaseClass *& texture);

struct Rva0093B340Center
{
 float X, Y, Z;
 Rva0093B340Center() : X(0.0f), Y(0.0f), Z(0.0f) {}
};
#include "sortingrenderer.h"
static __forceinline void InsertPointTriangles(unsigned short a, unsigned short b, unsigned short c, unsigned short d)
{
 Rva0093B340Center center;
 SortingRendererClass::Insert_Triangles(reinterpret_cast<const SphereClass&>(center),a,b,c,d);
}

// Clamp each float component with the runtime CMOV feature flag.
static __forceinline void ClampPointColor(Vector4 &color)
{
	if (!CPUDetectClass::Has_CMOV_Instruction())
	{
		color.X = color.X <= 0.0f ? 0.0f : (color.X > 1.0f ? 1.0f : color.X);
		color.Y = color.Y <= 0.0f ? 0.0f : (color.Y > 1.0f ? 1.0f : color.Y);
		color.Z = color.Z <= 0.0f ? 0.0f : (color.Z > 1.0f ? 1.0f : color.Z);
		color.W = color.W <= 0.0f ? 0.0f : (color.W > 1.0f ? 1.0f : color.W);
		return;
	}

	__asm
	{
		mov	esi,dword ptr color

		mov edx,0x3f800000

		mov edi,dword ptr[esi]
		mov ebx,edi
		sar edi,31
		not edi
		and edi,ebx
		cmp edi,edx
		cmovnb edi,edx
		mov dword ptr[esi],edi

		mov edi,dword ptr[esi+4]
		mov ebx,edi
		sar edi,31
		not edi
		and edi,ebx
		cmp edi,edx
		cmovnb edi,edx
		mov dword ptr[esi+4],edi

		mov edi,dword ptr[esi+8]
		mov ebx,edi
		sar edi,31
		not edi
		and edi,ebx
		cmp edi,edx
		cmovnb edi,edx
		mov dword ptr[esi+8],edi

		mov edi,dword ptr[esi+12]
		mov ebx,edi
		sar edi,31
		not edi
		and edi,ebx
		cmp edi,edx
		cmovnb edi,edx
		mov dword ptr[esi+12],edi
	}
}

static __forceinline unsigned ConvertPointColor(Vector4 clamped_color)
{
	ClampPointColor(clamped_color);
	return DX8Wrapper::Convert_Color(
		reinterpret_cast<const Vector3 &>(clamped_color), clamped_color[3]);
}

static __forceinline unsigned ConvertDefaultPointColor(Vector4 color)
{
	ClampPointColor(color);
	return DX8Wrapper::Convert_Color(reinterpret_cast<const Vector3 &>(color), color.W);
}

static __forceinline void CopyPointVectors(Vector3 *dst,int stride,const Vector3 *src,int count)
{
 for(;count;--count){dst->X=src->X;dst->Y=src->Y;dst->Z=src->Z;++src;dst=(Vector3*)((char*)dst+stride);}
}
static __forceinline void ConvertPointColors(unsigned *out,int stride,const Vector4 *colors,int count)
{
 for(;count;--count){const Vector4 *vector4;*out=ConvertPointColor(*(vector4=colors));++colors;out=(unsigned*)((char*)out+stride);}
}
static __forceinline void FillPointDiffuse(char *dest,int stride,int value,int count)
{
 while(count--){*(int*)dest=value;dest+=stride;}
}
static __forceinline void FillPointNormals(float *dst,int stride,float normalX,float normalY,float normalZ,int count)
{
 if(count==0)return;
 int n=count;
 do{dst[0]=normalX;dst[1]=normalY;dst[2]=normalZ;dst=(float*)((char*)dst+stride);--n;}while(n!=0);
}
static __forceinline void AlternateUVs(void *dst,int stride,const Vector2 &w,int count)
{
 Vector2 v=w;
 for(;count;--count){*(Vector2*)dst=v;if(v.X!=0.0f){v.X=0.0f;v.Y=1.0f-v.Y;}else{v.X=1.0f;}dst=(char*)dst+stride;}
}
struct PointUVPair{int a;int b;};
static __forceinline void CopyPointUVs(void *dst,int stride,const PointUVPair *src,int count)
{
 for(;count;--count){((PointUVPair*)dst)->a=src->a;((PointUVPair*)dst)->b=src->b;++src;dst=(char*)dst+stride;}
}
void Rva0090FEE0Renderer::render(unsigned)
{
 if(Count==0)return;
 Shader.Set_Primary_Gradient(static_cast<ShaderClass::PriGradientType>(6));
 Shader.Set_Cull_Mode(ShaderClass::CULL_MODE_DISABLE);
 Matrix4 world,view;
 DX8Wrapper::Get_Transform(D3DTS_WORLD,world);
 DX8Wrapper::Get_Transform(D3DTS_VIEW,view);
 Matrix4 identity(true);
 DX8Wrapper::Set_Transform(D3DTS_WORLD,identity);
 DX8Wrapper::Set_Transform(D3DTS_VIEW,identity);
 VertexMaterialClass *material=VertexMaterialClass::Get_Preset(VertexMaterialClass::PRELIT_DIFFUSE);
 DX8Wrapper::Set_Material(material);material->Release_Ref();
 DX8Wrapper::Set_Shader(Shader);
 BoxSetTexture(0,Texture);
 bool sort=(Shader.Get_Dst_Blend_Func()!=ShaderClass::DSTBLEND_ZERO)
  && Shader.Get_Alpha_Test()==ShaderClass::ALPHATEST_DISABLE
  && WW3D::Is_Sorting_Enabled() && Rva012D6D75;
 DX8Wrapper::Set_Index_Buffer(sort?static_cast<IndexBufferClass*>(Rva01341218SortingIndexBuffer):static_cast<IndexBufferClass*>(Rva01341214IndexBuffer),0);
 unsigned defaultDiffuse=ConvertDefaultPointColor(Vector4(DefaultColor.X,DefaultColor.Y,DefaultColor.Z,DefaultColor.W));
 int current=0;
 while(current<Count) {
  int delta=MIN(Count-current,512);
  BoxDynamicVBAccessClass vertices(sort?BUFFER_TYPE_DYNAMIC_SORTING:BUFFER_TYPE_DYNAMIC_DX8,5,delta*4,0);
  {
   BoxDynamicVBAccessClass::WriteLockClass lock(&vertices);
   unsigned char *vb=(unsigned char*)lock.Get_Formatted_Vertex_Array();
   unsigned stride=vertices.FVF_Info().Get_FVF_Size();
   const FVFInfoClass &fvf=vertices.FVF_Info();
   CopyPointVectors((Vector3*)(vb+fvf.Get_Location_Offset()),stride,Positions->Get_Array()+current*4,delta*4);
   if(Colors) ConvertPointColors((unsigned*)(vb+fvf.Get_Diffuse_Offset()),stride,Colors->Get_Array()+current*4,delta*4);
   else FillPointDiffuse((char*)(vb+fvf.Get_Diffuse_Offset()),stride,defaultDiffuse,delta*4);
   if(Normals) CopyPointVectors((Vector3*)(vb+fvf.Get_Normal_Offset()),stride,Normals->Get_Array()+current*4,delta*4);
   else FillPointNormals((float*)(vb+fvf.Get_Normal_Offset()),stride,0.0f,0.0f,1.0f,delta*4);
   if(UVs) CopyPointUVs(vb+fvf.Get_Tex_Offset(0),stride,(const PointUVPair*)(UVs->Get_Array()+current*4),delta*4);
   else AlternateUVs(vb+fvf.Get_Tex_Offset(0),stride,Vector2(0,0),delta*4);
  }
  DX8Wrapper::Set_Vertex_Buffer(*reinterpret_cast<DynamicVBAccessClass*>(&vertices));
  if(sort)InsertPointTriangles(0,delta*2,0,delta*6);
  else DX8Wrapper::Draw_Triangles(0,delta*2,0,delta*6);
  current+=delta;
 }
 DX8Wrapper::Set_Transform(D3DTS_VIEW,view);
 DX8Wrapper::Set_Transform(D3DTS_WORLD,world);
}



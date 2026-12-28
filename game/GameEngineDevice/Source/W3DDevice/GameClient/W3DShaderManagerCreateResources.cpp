// cl: /Igame/Libraries/Source/WWVegas/WW3D2 /DNDEBUG /DWIN32 /D_WINDOWS /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main /DNDEBUG /MD /EHsc
#include "dx8wrapper.h"

// Retail RVA 0x00716770, 399 bytes; shader dependent-resource creation.
// Matched W3DShaderManager::init at 0x00718E90 calls this via ILT 0xCF8B
// at 0x00718E9B; keep the method address-qualified pending its exact name.
// Address-qualified method: releases/recreates the same vertex buffer and COM
// resources cleared by verified releaseDependentResources at 0x00717C90.
// DX8VertexBuffer constructor 0x0091F2F0 takes FVF 0x144, 200 vertices,
// USAGE_DYNAMIC (1), and vertex_size 0; the retail allocation is 0x20 bytes.
static inline int decrement(int *p) { return --*p; }
class BfmeDX8VertexBuffer {
public:
 enum UsageType { USAGE_DYNAMIC=1 };
 virtual void Delete_This();
 int NumRefs;
 unsigned char remaining[24];
 BfmeDX8VertexBuffer(unsigned, unsigned short, UsageType, unsigned);
 void Release_Ref() { decrement(&NumRefs); if(NumRefs==0) Delete_This(); }
};
void *__cdecl operator new(unsigned);
void __cdecl operator delete(void *);
struct SurfaceDesc { unsigned format,type,usage,pool,multisample,quality,width,height; };
struct Resource { void **vt; };
class VertexBufferClass;
extern VertexBufferClass *ShaderQuadBuffer;
extern int ShaderQuadIndex;
extern "C" Resource *__identifier("?m_oldRenderSurface@W3DShaderManager@@1PAUIDirect3DSurface8@@A");
extern "C" Resource *__identifier("?m_renderTexture@W3DShaderManager@@1PAUIDirect3DTexture8@@A");
extern "C" Resource *__identifier("?m_newRenderSurface@W3DShaderManager@@1PAUIDirect3DSurface8@@A");
extern "C" Resource *__identifier("?m_oldDepthSurface@W3DShaderManager@@1PAUIDirect3DSurface8@@A");
typedef long (__stdcall *GetTarget)(Resource*,unsigned,Resource**);
typedef long (__stdcall *GetDesc)(Resource*,SurfaceDesc*);
typedef long (__stdcall *CreateTexture)(Resource*,unsigned,unsigned,unsigned,unsigned,unsigned,unsigned,Resource**,void*);
typedef long (__stdcall *GetLevel)(Resource*,unsigned,Resource**);
typedef long (__stdcall *GetDepth)(Resource*,Resource**);
typedef unsigned long (__stdcall *Release)(Resource*);
static inline void release(Resource *p) { if(p) ((Release)p->vt[2])(p); }
class BfmeShaderShutdown { public: static void rva00716770(); };
void BfmeShaderShutdown::rva00716770() {
 if(ShaderQuadBuffer) { reinterpret_cast<BfmeDX8VertexBuffer *>(ShaderQuadBuffer)->Release_Ref(); ShaderQuadBuffer=0; }
 ShaderQuadBuffer=reinterpret_cast<VertexBufferClass *>(new BfmeDX8VertexBuffer(0x144,200,BfmeDX8VertexBuffer::USAGE_DYNAMIC,0));
 ShaderQuadIndex=0;
 if(__identifier("?m_oldRenderSurface@W3DShaderManager@@1PAUIDirect3DSurface8@@A") || __identifier("?m_renderTexture@W3DShaderManager@@1PAUIDirect3DTexture8@@A") || __identifier("?m_newRenderSurface@W3DShaderManager@@1PAUIDirect3DSurface8@@A") || __identifier("?m_oldDepthSurface@W3DShaderManager@@1PAUIDirect3DSurface8@@A")) return;
 ((GetTarget)reinterpret_cast<Resource *>(DX8Wrapper::_Get_D3D_Device8())->vt[38])(reinterpret_cast<Resource *>(DX8Wrapper::_Get_D3D_Device8()),0,&__identifier("?m_oldRenderSurface@W3DShaderManager@@1PAUIDirect3DSurface8@@A"));
 SurfaceDesc desc;
 ((GetDesc)__identifier("?m_oldRenderSurface@W3DShaderManager@@1PAUIDirect3DSurface8@@A")->vt[12])(__identifier("?m_oldRenderSurface@W3DShaderManager@@1PAUIDirect3DSurface8@@A"),&desc);
 if(((CreateTexture)reinterpret_cast<Resource *>(DX8Wrapper::_Get_D3D_Device8())->vt[23])(reinterpret_cast<Resource *>(DX8Wrapper::_Get_D3D_Device8()),desc.width,desc.height,1,1,desc.format,0,&__identifier("?m_renderTexture@W3DShaderManager@@1PAUIDirect3DTexture8@@A"),0)!=0) {
  release(__identifier("?m_oldRenderSurface@W3DShaderManager@@1PAUIDirect3DSurface8@@A")); __identifier("?m_oldRenderSurface@W3DShaderManager@@1PAUIDirect3DSurface8@@A")=0; __identifier("?m_renderTexture@W3DShaderManager@@1PAUIDirect3DTexture8@@A")=0;
 } else if(((GetLevel)__identifier("?m_renderTexture@W3DShaderManager@@1PAUIDirect3DTexture8@@A")->vt[18])(__identifier("?m_renderTexture@W3DShaderManager@@1PAUIDirect3DTexture8@@A"),0,&__identifier("?m_newRenderSurface@W3DShaderManager@@1PAUIDirect3DSurface8@@A"))!=0) {
  release(__identifier("?m_renderTexture@W3DShaderManager@@1PAUIDirect3DTexture8@@A")); __identifier("?m_newRenderSurface@W3DShaderManager@@1PAUIDirect3DSurface8@@A")=0; __identifier("?m_renderTexture@W3DShaderManager@@1PAUIDirect3DTexture8@@A")=0;
 } else if(((GetDepth)reinterpret_cast<Resource *>(DX8Wrapper::_Get_D3D_Device8())->vt[40])(reinterpret_cast<Resource *>(DX8Wrapper::_Get_D3D_Device8()),&__identifier("?m_oldDepthSurface@W3DShaderManager@@1PAUIDirect3DSurface8@@A"))!=0) {
  release(__identifier("?m_newRenderSurface@W3DShaderManager@@1PAUIDirect3DSurface8@@A")); release(__identifier("?m_renderTexture@W3DShaderManager@@1PAUIDirect3DTexture8@@A"));
  __identifier("?m_oldDepthSurface@W3DShaderManager@@1PAUIDirect3DSurface8@@A")=0; __identifier("?m_newRenderSurface@W3DShaderManager@@1PAUIDirect3DSurface8@@A")=0; __identifier("?m_renderTexture@W3DShaderManager@@1PAUIDirect3DTexture8@@A")=0;
 }
}

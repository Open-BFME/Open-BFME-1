// cl: /Igame/Libraries/Source/WWVegas/WW3D2 /DNDEBUG /DWIN32 /D_WINDOWS /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main /DNDEBUG /MD /EHsc
#include "dx8wrapper.h"

// Retail 0x007DBA00: vtable0x01128C5C slot0; matched constructor Rva007DCA80.
struct Surface;
struct Texture;
struct Device;
struct TextureVtable {
 char p0[8]; unsigned long (__stdcall *Release)(Texture*);
 char p1[0x48-12]; long (__stdcall *GetSurfaceLevel)(Texture*,unsigned,Surface**);
};
struct Texture {TextureVtable *v;};
struct DeviceVtable {
 char p[0x5c]; long (__stdcall *CreateTexture)(Device*,unsigned,unsigned,unsigned,unsigned,unsigned,unsigned,Texture**,void*);
};
struct Device {DeviceVtable *v;};
struct Rect {long left,top,right,bottom;};

// 0x012F9D04 and 0x012F9D0C are W3DShaderManager's render target surfaces, tested here for non-null.
extern "C" unsigned __identifier("?m_oldRenderSurface@W3DShaderManager@@1PAUIDirect3DSurface8@@A");
extern "C" unsigned __identifier("?m_newRenderSurface@W3DShaderManager@@1PAUIDirect3DSurface8@@A");
// Retail 0x012F9CE0 (.data, zero-filled pointer). ScreenHilightFilter::init stores a sibling at 0x012F9CDC
// under the same HighlightActive name.
// W3DShaderManager.cpp owns the table at 0x012F9CCC.
extern "C" void * __identifier("?W3DFilterTable@@3PAPAVW3DFilterInterface@@A")[10];
#define Rva007DCA80Active __identifier("?W3DFilterTable@@3PAPAVW3DFilterInterface@@A")[5]
int bfmeCheck986B();
unsigned bfmeCurrentCU();
void bfmeCopyCuSnap(void*,void*);
class BfmeVertexShaderLoader {public: static long LoadAndCreateD3DShader(const char*,unsigned long*);};
class BfmeShaderLoader {public: static long LoadAndCreateD3DShader(const char*,unsigned long*);};
struct Cu {unsigned f[8];};



class BFMEWaterTrackTextureHandle{public:TextureClass*m_texture;~BFMEWaterTrackTextureHandle(){if(m_texture)((TextureBaseClass *)m_texture)->Release_Ref();}};
BFMEWaterTrackTextureHandle BFMEGetWaterTrackTexture(char*,int,int);
class ShroudFilter{public:char pad[12];int u,v;};
class ShroudTexture{public:TextureClass*p;ShroudFilter*getFilter();__forceinline void bind(const BFMEWaterTrackTextureHandle&t){if(t.m_texture)++*(unsigned short*)((char*)t.m_texture+4);if(p)((TextureBaseClass*)p)->Release_Ref();p=t.m_texture;}};
class Rva007DCA80 {
public:
 virtual int init(); virtual int shutdown();
 unsigned long pixelShader,vertexShader;
 unsigned pad0[8];unsigned size;unsigned pad1[4];Texture *texture[3];Surface *surface[3];ShroudTexture vapor[2];
};
int Rva007DCA80::init(){
 if(bfmeCheck986B()<3)return 0;
 if(!__identifier("?m_oldRenderSurface@W3DShaderManager@@1PAUIDirect3DSurface8@@A"))return 0;
 if(!__identifier("?m_newRenderSurface@W3DShaderManager@@1PAUIDirect3DSurface8@@A"))return 0;
 vapor[0].bind(BFMEGetWaterTrackTexture("ExVapor01.tga",0,0));
 vapor[1].bind(BFMEGetWaterTrackTexture("ExVapor02.tga",0,0));
 vapor[0].getFilter()->u=0;vapor[0].getFilter()->v=0;vapor[1].getFilter()->u=0;vapor[1].getFilter()->v=0;
 if(BfmeVertexShaderLoader::LoadAndCreateD3DShader("shaders\\hilightfilter.vso",&vertexShader)<0){shutdown();return 0;}
 if(BfmeShaderLoader::LoadAndCreateD3DShader("shaders\\hilightfilter.pso",&pixelShader)<0){shutdown();return 0;}
 size=((Cu*)bfmeCurrentCU())->f[3];
 if(reinterpret_cast<Device *>(DX8Wrapper::_Get_D3D_Device8())->v->CreateTexture(reinterpret_cast<Device *>(DX8Wrapper::_Get_D3D_Device8()),size,size,1,1,21,0,&texture[0],0)<0){shutdown();return 0;}
 if(texture[0]->v->GetSurfaceLevel(texture[0],0,&surface[0])!=0){
  if(texture[0])texture[0]->v->Release(texture[0]);
  texture[0]=0;surface[0]=0;
 }
 Device*dev=reinterpret_cast<Device *>(DX8Wrapper::_Get_D3D_Device8());
 if(dev->v->CreateTexture(dev,size,size,1,1,21,0,&texture[1],0)<0){shutdown();return 0;}
 if(texture[1]->v->GetSurfaceLevel(texture[1],0,&surface[1])!=0){
  if(texture[1])texture[1]->v->Release(texture[1]);texture[1]=0;surface[1]=0;
 }
 unsigned snap[6];snap[0]=2;
 snap[1]=((Cu*)bfmeCurrentCU())->f[1];
 snap[3]=((Cu*)bfmeCurrentCU())->f[5];
 snap[5]=((Cu*)bfmeCurrentCU())->f[7];
 snap[2]=((Cu*)bfmeCurrentCU())->f[4];
 snap[4]=((Cu*)bfmeCurrentCU())->f[6];
 bfmeCopyCuSnap((char*)this+0x34,snap);
 Rva007DCA80Active=this;
 return 1;
}



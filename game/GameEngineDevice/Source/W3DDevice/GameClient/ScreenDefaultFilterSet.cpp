// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WW3D2 /Igame/Libraries/Source/WWVegas/WWLib
// Retail 0x007D47A0, ScreenDefaultFilter vtable 0x01128A84 slot 5.
// Slot 3 resolves through 0x43FDC8 to matched ScreenDefaultFilter::postRender.
#include "shader.h"
class StringClass {
 char *m_Buffer;
 static char *m_EmptyString; static char m_NullChar;
 void Get_String(int,bool); void Free_String();
public:
 StringClass(int n=0,bool temp=false):m_Buffer(m_EmptyString) { Get_String(n,temp); m_Buffer[0]=m_NullChar; }
 ~StringClass(){Free_String();}
};
class VertexMaterialClass {
public:
 virtual void Delete_This(); int refs;
 enum PresetType {PRELIT_DIFFUSE};
 static VertexMaterialClass *Get_Preset(PresetType);
 void Release_Ref(){if (!--refs) Delete_This();}
};
class TextureClass { public: void Release_Ref(); };
class TextureBaseClass;
class TextureHandle { public: TextureClass *p; TextureHandle():p(0){} ~TextureHandle(){if(p)p->Release_Ref();} };
void BoxSetTexture(unsigned int,TextureBaseClass*&);
struct Device;
struct DeviceVtable {char pad[0xe4]; int (__stdcall *SetRenderState)(Device*,unsigned long,unsigned);};
struct Device{DeviceVtable *v;};
#define ScreenMaterial (*(VertexMaterialClass * *)((char *)&__identifier("?render_state@DX8Wrapper@@1URenderStateStruct@@A") + 4))
extern "C" unsigned __identifier("?render_state_changed@DX8Wrapper@@1IA");
#define TheBoxTextureDirtyMask __identifier("?render_state_changed@DX8Wrapper@@1IA")
// ShaderDirty is protected in ShaderClass; this view keeps its link name.
struct ShaderClassState : public ShaderClass { using ShaderClass::ShaderDirty; };
#define ScreenShaderDirty ShaderClassState::ShaderDirty
// Retail keeps ShaderClass::_PresetOpaqueShader (0x012D6E08) beside the screen
// filter's own shader cache word; the header declares the real identity.
extern "C" unsigned __identifier("?render_state@DX8Wrapper@@1URenderStateStruct@@A");
#define ScreenCurrentShader __identifier("?render_state@DX8Wrapper@@1URenderStateStruct@@A")
extern "C" bool __identifier("?SnapshotActivated@WW3D@@0_NA");
#define ScreenSnapshot __identifier("?SnapshotActivated@WW3D@@0_NA")
extern "C" unsigned __identifier("?RenderStates@DX8Wrapper@@1PAIA")[];
#define ScreenRenderStates __identifier("?RenderStates@DX8Wrapper@@1PAIA")
extern "C" Device *__identifier("?D3DDevice@DX8Wrapper@@1PAUIDirect3DDevice8@@A");
#define ScreenDevice __identifier("?D3DDevice@DX8Wrapper@@1PAUIDirect3DDevice8@@A")
extern unsigned number_of_DX8_calls;
extern "C" unsigned __identifier("?render_state_changes@DX8Wrapper@@1IA");
#define ScreenStateChanges __identifier("?render_state_changes@DX8Wrapper@@1IA")
class DX8Wrapper {
public:
 static void Apply_Render_State_Changes();
 static void Get_DX8_Render_State_Value_Name(StringClass&,unsigned long,unsigned int);
 static __forceinline void Set_DX8_Render_State(unsigned long state,unsigned value) {
  if(ScreenRenderStates[state]==value)return;
  if(ScreenSnapshot){StringClass s(0,true);Get_DX8_Render_State_Value_Name(s,state,value);}
  ScreenRenderStates[state]=value;
  ScreenDevice->v->SetRenderState(ScreenDevice,state,value);
  ++number_of_DX8_calls; ++ScreenStateChanges;
 }
};
#include "../../../../GameEngine/Include/Common/Enums/FilterModes.h"
class ScreenDefaultFilter { protected: virtual int set(FilterModes); };
int ScreenDefaultFilter::set(FilterModes mode) {
 VertexMaterialClass *vmat=VertexMaterialClass::Get_Preset(VertexMaterialClass::PRELIT_DIFFUSE);
 if(vmat)++vmat->refs;
 if(ScreenMaterial)ScreenMaterial->Release_Ref();
 ScreenMaterial=vmat;
 TheBoxTextureDirtyMask|=0x4000;
 if(vmat)vmat->Release_Ref();
 if(ScreenShaderDirty||ShaderClass::_PresetOpaqueShader.Get_Bits()!=ScreenCurrentShader){ScreenCurrentShader=ShaderClass::_PresetOpaqueShader.Get_Bits();TheBoxTextureDirtyMask|=0x8000;StringClass s;}
 {TextureHandle tex;BoxSetTexture(0,(TextureBaseClass*&)tex.p);}
 DX8Wrapper::Apply_Render_State_Changes();
 DX8Wrapper::Set_DX8_Render_State(23,8);
 DX8Wrapper::Set_DX8_Render_State(14,0);
 DX8Wrapper::Apply_Render_State_Changes();
 return true;
}


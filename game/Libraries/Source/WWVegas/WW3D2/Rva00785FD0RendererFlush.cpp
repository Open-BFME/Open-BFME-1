// ?rva0078BD40@Rva00785FD0Renderer@@QAEXXZ
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Igame /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWDebug
// stlport

#define Matrix4x4 Matrix4
#define __PLACEMENT_VEC_NEW_INLINE
#include "Libraries/Source/WWVegas/WW3D2/shader.h"
#include "dx8wrapper.h"
#include "Libraries/Source/WWVegas/WWMath/matrix4.h"

class BfmeHandleCX
{
public:
	operator TextureBaseClass *&(void)
	{
		return *(TextureBaseClass **)&m_texture;
	}

private:
	void *m_texture;
};

// Retail 0x00906E20 draws from the vertex offset; its row declares the offset
// as a pointer, but the call here passes it as an unsigned short.
extern void bfmeGo930G(void *, int);
extern void BoxSetTexture(unsigned, TextureBaseClass *&);

class Rva00785FD0Renderer
{
public:
	void rva0078BD40(void);

private:
	unsigned char m_modeChanged;
	unsigned char m_pendingTextureChange;
	unsigned char m_padding02[2];
	BfmeHandleCX m_texture;
	unsigned m_mode;
	unsigned m_stencilGeneration;
	Matrix4 m_world;
	Matrix4 m_view;
	Matrix4 m_projection;
	void *m_vertexBuffer;
	int m_vertexOffset;
	int m_vertexCount;
	unsigned m_reserved;
};

// Retail 0x0078BD40 (641 bytes): draws the queued triangles, then applies a
// pending mode change (shader, stencil states or the depth bias in the world
// matrix) and a pending texture change. Structure from BFME 2's
// W3DAptRenderer batch flush at 0x00110CFE.
// ?rva0078BD40@Rva00785FD0Renderer@@QAEXXZ
void Rva00785FD0Renderer::rva0078BD40(void)
{
	if (m_vertexCount > 0)
	{
		reinterpret_cast<void (*)(unsigned short, int)>(bfmeGo930G)(m_vertexOffset, m_vertexCount / 3);
		m_vertexOffset += m_vertexCount;
		m_vertexCount = 0;
	}
	if (m_modeChanged)
	{
		ShaderClass shader;
		shader.Set_Depth_Mask(ShaderClass::DEPTH_WRITE_DISABLE);
		shader.Set_Depth_Compare(ShaderClass::PASS_ALWAYS);
		if (m_mode == 2)
		{
			shader.Set_Src_Blend_Func(ShaderClass::SRCBLEND_ZERO);
			shader.Set_Dst_Blend_Func(ShaderClass::DSTBLEND_ONE);
		}
		else
		{
			shader.Set_Src_Blend_Func(ShaderClass::SRCBLEND_SRC_ALPHA);
			shader.Set_Dst_Blend_Func(ShaderClass::DSTBLEND_ONE_MINUS_SRC_ALPHA);
		}
		shader.Set_Fog_Func(ShaderClass::FOG_DISABLE);
		shader.Set_Primary_Gradient((ShaderClass::PriGradientType)6);
		if (*(void **)&m_texture)
			shader.Set_Texturing(ShaderClass::TEXTURING_ENABLE);
		else
			shader.Set_Texturing(ShaderClass::TEXTURING_DISABLE);
		shader.Set_Cull_Mode(ShaderClass::CULL_MODE_DISABLE);
		shader.Set_Alpha_Test(ShaderClass::ALPHATEST_DISABLE);
		if (DX8Wrapper::Has_Stencil())
		{
			if (m_mode == 0)
				DX8Wrapper::Set_DX8_Render_State(0x34, 0);
			else
			{
				DX8Wrapper::Set_DX8_Render_State(0x34, 1);
				DX8Wrapper::Set_DX8_Render_State(0x39, m_stencilGeneration);
				DX8Wrapper::Set_DX8_Render_State(0x3A, 0xFFFFFFFF);
				DX8Wrapper::Set_DX8_Render_State(0x3B, 0xFFFFFFFF);
				DX8Wrapper::Set_DX8_Render_State(0x36, 1);
				DX8Wrapper::Set_DX8_Render_State(0x35, 1);
				if (m_mode == 2)
				{
					DX8Wrapper::Set_DX8_Render_State(0x38, 8);
					DX8Wrapper::Set_DX8_Render_State(0x37, 3);
				}
				else if (m_mode == 1)
				{
					DX8Wrapper::Set_DX8_Render_State(0x38, 3);
					DX8Wrapper::Set_DX8_Render_State(0x37, 1);
				}
			}
		}
		else
		{
			float depth = 0.5f;
			if (m_mode == 0) {} else if (m_mode == 2)
			{
				shader.Set_Depth_Compare(ShaderClass::PASS_ALWAYS);
				shader.Set_Depth_Mask(ShaderClass::DEPTH_WRITE_ENABLE);
				depth = 0.9f;
			}
			else if (m_mode == 1)
			{
				shader.Set_Depth_Compare(ShaderClass::PASS_LEQUAL);
				shader.Set_Depth_Mask(ShaderClass::DEPTH_WRITE_DISABLE);
			}
			m_world[2][3] = depth;
			DX8Wrapper::Set_Transform(D3DTS_WORLD, m_world);
		}
		DX8Wrapper::Set_Shader(shader);
		m_modeChanged = 0;
	}
	if (m_pendingTextureChange)
	{
		BoxSetTexture(0, m_texture);
		m_pendingTextureChange = 0;
	}
}

// cl: /D_STLP_USE_STATIC_LIB /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/water /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameNetwork /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Benchmark /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWAudio /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main
// stlport
/*
**	Command & Conquer Generals Zero Hour(tm)
**	Copyright 2025 Electronic Arts Inc.
**
**	This program is free software: you can redistribute it and/or modify
**	it under the terms of the GNU General Public License as published by
**	the Free Software Foundation, either version 3 of the License, or
**	(at your option) any later version.
**
**	This program is distributed in the hope that it will be useful,
**	but WITHOUT ANY WARRANTY; without even the implied warranty of
**	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
**	GNU General Public License for more details.
**
**	You should have received a copy of the GNU General Public License
**	along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

// Zero Hour's WaterRenderObjClass::drawRiverWater, retail 0x007A8400 (the thunk
// table rules the plain name out, so it keeps the address): draws one river as
// a strip of quads whose texture coordinates wobble along its length, then
// draws it again under the shroud. Zero Hour's function of the same name gives
// the statements; Open BFME 2's (0x00100A0B) confirms the changes since.

#define Matrix4x4 Matrix4
#define __PLACEMENT_VEC_NEW_INLINE
#include "../../../../../Libraries/Source/WWVegas/WW3D2/texture.h"
#include "dx8wrapper.h"
#include "dx8caps.h"
#include "dx8indexbuffer.h"
#include "Common/GlobalData.h"
#include "W3DDevice/GameClient/W3DShaderManager.h"
#define BUMP_SIZE (50.0f)
#define HEIGHT_TO_USE (0.5f)

void __cdecl BoxSetTexture(unsigned int, TextureBaseClass *&);

// BFME's device interface differs from the reference SDK declaration.
// The decoded call sites use SetTexture at +104 and SetPixelShader at +1AC.
struct ID3DXBuffer {
    struct Table {
        void *before104[0x104/4];
        HRESULT (__stdcall *setTexture)(ID3DXBuffer *, DWORD, IDirect3DBaseTexture8 *);
        void *before1AC[(0x1ac-0x108)/4];
        HRESULT (__stdcall *setPixelShader)(ID3DXBuffer *, DWORD);
    } *table;
    HRESULT SetTexture(DWORD stage, IDirect3DBaseTexture8 *texture) {
        return table->setTexture(this,stage,texture);
    }
    HRESULT SetPixelShader(DWORD shader) { return table->setPixelShader(this,shader); }
};
static inline ID3DXBuffer *Rva007A8FF0GetDevice() {
    return reinterpret_cast<ID3DXBuffer *>(DX8Wrapper::_Get_D3D_Device8());
}

class TextureHandle {
public:
    TextureClass *value;
    TextureHandle() : value(0) {}
    TextureHandle(const TextureHandle &other) : value(other.value) { if(value) value->Add_Ref(); }
    ~TextureHandle() { if(value) value->Release_Ref(); }
    TextureHandle &operator=(const TextureHandle &other) {
        if(other.value) other.value->Add_Ref();
        if(value) value->Release_Ref();
        value=other.value;
        return *this;
    }
};
class W3DShroud { public: TextureHandle getShroudTexture(); };
class WaterShader007A6460 { public: void setup(char *settings); };
struct Rva007A8FF0Terrain {
    W3DShroud *getShroud() const { return m_shroudAt30B8; }
    char m_before30B8[0x30b8];
    W3DShroud *m_shroudAt30B8;
};
class BaseHeightMapRenderObjClass;
extern BaseHeightMapRenderObjClass *TheTerrainRenderObject;
class BfmeHandleCX;
extern BfmeHandleCX g_bfmeTableDU[8];
static inline void Rva007A8FF0SetTexture(int stage, const TextureHandle &texture) {
    reinterpret_cast<TextureHandle *>(g_bfmeTableDU)[stage]=texture;
}

struct BfmeRiverPolygonView
{
	unsigned char unknown00[8];
	Int riverStart;
	unsigned char unknown0c[0x18];
	TextureBaseClass *riverTexture;
	unsigned char unknown28[0x14];
	Bool additiveBlend;
	Real shadeR;
	Real shadeG;
	Real shadeB;
	unsigned char unknown4c[8];
	Int getNumPoints() const { return numPoints; }
	const Coord3D *getPoint(Int i) const { return &points[i]; }
	Real getOrigin() const { return riverVOrigin; }
	Coord3D *points;
	Int numPoints;
	Real riverVOrigin;
};

class WaterRenderObjClass
{
	struct Setting
	{
		TextureBaseClass *skyTexture;
		TextureBaseClass *waterTexture;
		int waterRepeatCount;
		float skyTexelsPerUnit;
		unsigned int vertex00Diffuse, vertex10Diffuse, vertex11Diffuse, vertex01Diffuse;
		unsigned int waterDiffuse, transparentWaterDiffuse;
		float uScrollPerMs, vScrollPerMs;
	};

	char m_before2B4[0x2b4];
	unsigned int m_at2B4;
	char m_before2C4[0xc];
	Bool m_drawingRiver;
	Bool m_disableRiver;
	char m_before2E0[0x1a];
	Setting m_settings[6];
	int m_tod;

protected:
	void rva007A8400DrawRiverWater(class PolygonTrigger *pTrig);
};

class FVFInfoClass;
class VertexBufferClass;
struct VertexFormatXYZNDUV2;

class BoxDynamicVBAccessClass
{
	const FVFInfoClass &m_fvfInfo;
	unsigned int m_type;
	unsigned int m_fvf;
	unsigned int m_start;
	unsigned short m_vertexCount;
	unsigned short m_vertexBufferOffset;
	VertexBufferClass *m_vertexBuffer;

public:
	BoxDynamicVBAccessClass(unsigned int type, unsigned int fvf,
		unsigned short vertexCount, unsigned int start);
	~BoxDynamicVBAccessClass();

	class WriteLockClass
	{
		BoxDynamicVBAccessClass *m_access;
		VertexFormatXYZNDUV2 *m_vertices;
	public:
		WriteLockClass(BoxDynamicVBAccessClass *access);
		~WriteLockClass();
		VertexFormatXYZNDUV2 *Get_Formatted_Vertex_Array() { return m_vertices; }
	};
};

struct Rva007A8FF0GlobalData {
    char before9BC[0x9bc];
    RGBColor m_terrainAmbient[3];
    RGBColor m_terrainDiffuse[3];
    Coord3D m_terrainLightPos[3];
    char beforeA58[0xa58-0xa28];
    int m_numGlobalLights;
};
static inline Rva007A8FF0GlobalData *Rva007A8FF0Globals() {
    return reinterpret_cast<Rva007A8FF0GlobalData *>(TheWritableGlobalData);
}
extern Bool g_Va01306D80;
#define wireframeForDebug g_Va01306D80

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
#define KEEP_USE(v) { if (v) _ReadWriteBarrier(); else _ReadWriteBarrier(); }

void WaterRenderObjClass::rva007A8400DrawRiverWater(PolygonTrigger *pTrig)
{
	BfmeRiverPolygonView *river = (BfmeRiverPolygonView *)pTrig;

	DX8Wrapper::Invalidate_Cached_Render_States();
	Int rectangleCount = river->numPoints / 2;
	rectangleCount--;
	if (m_disableRiver) return;
	m_drawingRiver = true;

	DynamicIBAccessClass ib_access(BUFFER_TYPE_DYNAMIC_DX8,
		(rectangleCount + 1) * 2 * 3);
	{
		DynamicIBAccessClass::WriteLockClass lockib(&ib_access);
		UnsignedShort *curIb = lockib.Get_Index_Array();
		for (Int i = 0; i < rectangleCount; i++)
		{
			curIb[0] = i * 2;
			curIb[1] = i * 2 + 1;
			curIb[2] = i * 2 + 3;
			curIb[3] = i * 2;
			curIb[4] = i * 2 + 3;
			curIb[5] = i * 2 + 2;
			curIb += 6;
		}
	}

	Real shadeR = river->shadeR;
	Real shadeG = river->shadeG;
	Real shadeB = river->shadeB;
	if (shadeR == 1.0f && shadeG == 1.0f && shadeB == 1.0f)
	{
		shadeR = Rva007A8FF0Globals()->m_terrainAmbient[0].red;
		shadeG = Rva007A8FF0Globals()->m_terrainAmbient[0].green;
		shadeB = Rva007A8FF0Globals()->m_terrainAmbient[0].blue;
		for (Int lightIndex = 0; lightIndex < Rva007A8FF0Globals()->m_numGlobalLights; lightIndex++)
		{
			if (-Rva007A8FF0Globals()->m_terrainLightPos[lightIndex].z > 0)
			{
				shadeR += -Rva007A8FF0Globals()->m_terrainLightPos[lightIndex].z * Rva007A8FF0Globals()->m_terrainDiffuse[lightIndex].red;
				shadeG += -Rva007A8FF0Globals()->m_terrainLightPos[lightIndex].z * Rva007A8FF0Globals()->m_terrainDiffuse[lightIndex].green;
				shadeB += -Rva007A8FF0Globals()->m_terrainLightPos[lightIndex].z * Rva007A8FF0Globals()->m_terrainDiffuse[lightIndex].blue;
			}
		}
		Real waterShadeR = (m_settings[m_tod].waterDiffuse & 0xff) / 255.0f;
		Real waterShadeG = ((m_settings[m_tod].waterDiffuse >> 8) & 0xff) / 255.0f;
		Real waterShadeB = ((m_settings[m_tod].waterDiffuse >> 16) & 0xff) / 255.0f;
		shadeR = shadeR * waterShadeR * 255.0f;
		shadeG = shadeG * waterShadeG * 255.0f;
		shadeB = shadeB * waterShadeB * 255.0f;
	}
	else
	{
		shadeR = shadeR * 255.0f;
		shadeG = shadeG * 255.0f;
		shadeB = shadeB * 255.0f;
		if (shadeR == 0 && shadeG == 0 && shadeB == 0)
		{
			shadeR = 255;
			shadeG = 255;
			shadeB = 255;
		}
	}
	Int diffuse = (Int)(shadeB) | ((Int)(shadeG) << 8) |
		((Int)(shadeR) << 16);
	diffuse |= m_settings[m_tod].waterDiffuse & 0xff000000;

	Int innerNdx = river->riverStart;
	Int outerNdx = innerNdx + 1;
	Real endLen = 0;
	Real totalLen = 0;
	Int i;
	Int n = river->numPoints;
	for (i = 0; i < river->getNumPoints() - 1; i++)
	{
		const Coord3D &a = river->points[i];
		const Coord3D &b = river->points[i + 1];
		Real dx = a.x - b.x;
		Real dy = a.y - b.y;
		Real curLen = sqrt(dx * dx + dy * dy);
		totalLen = totalLen + curLen;
		if (i == innerNdx) endLen = curLen;
	}
	Real lengthOfRiver = (totalLen / 2) - endLen;
	Real repeatCount = lengthOfRiver / endLen;
	Real vScale = (Real)repeatCount / (Real)rectangleCount;
	if (innerNdx >= n - 1) return;
	// No code: two more uses of rectangleCount, so that the compiler keeps it in
	// a register across the loop above, as retail does.
	KEEP_USE(rectangleCount > innerNdx)
	KEEP_USE(rectangleCount)

	BoxDynamicVBAccessClass vb_access(BUFFER_TYPE_DYNAMIC_DX8, 5,
		(rectangleCount + 1) * 2, 0);
	{
		BoxDynamicVBAccessClass::WriteLockClass lock(&vb_access);
		VertexFormatXYZNDUV2 *vb = lock.Get_Formatted_Vertex_Array();
		Real constA = 3 * river->riverVOrigin;
		for (i = 0; i < river->getNumPoints() / 2; i++)
		{
			const Coord3D *innerPt = river->getPoint(outerNdx);
			const Coord3D *outerPt = river->getPoint(innerNdx);
			outerNdx++;
			innerNdx--;
			if (innerNdx < 0)
				innerNdx = river->getNumPoints() - 1;
			if (outerNdx >= river->getNumPoints())
				outerNdx = 0;

			vb->x = innerPt->x;
			vb->y = innerPt->y;
			vb->z = innerPt->z;
			vb->diffuse = diffuse;
			Real wobbleConst = -river->getOrigin() + vScale * (Real)i + WWMath::Fast_Sin(2 * PI * (vScale * (Real)i) - constA) / 22.0f;
			vb->v1 = wobbleConst;
			vb->u1 = HEIGHT_TO_USE;
			vb->v2 = wobbleConst;
			vb->u2 = 1.0f;
			vb->nx = 0;
			vb->ny = 0;
			vb->nz = 1.0f;
			vb++;

			vb->x = outerPt->x;
			vb->y = outerPt->y;
			vb->z = outerPt->z;
			vb->diffuse = diffuse;
			vb->v1 = wobbleConst;
			vb->u1 = 0;
			vb->v2 = wobbleConst;
			vb->u2 = 0;
			vb->nx = 0;
			vb->ny = 0;
			vb->nz = 1.0f;
			vb++;
		}
	}

	Matrix3D tm(1);
	DX8Wrapper::Set_Transform(D3DTS_WORLD, tm);
	DX8Wrapper::Set_Index_Buffer(ib_access, 0);
	DX8Wrapper::Set_Vertex_Buffer(*reinterpret_cast<DynamicVBAccessClass *>(&vb_access));
	BoxSetTexture(0, river->riverTexture);
	reinterpret_cast<WaterShader007A6460 *>(this)->setup(reinterpret_cast<char *>(river));
	if (river->additiveBlend)
		DX8Wrapper::Set_DX8_Render_State(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
	DWORD cull;
	DX8Wrapper::_Get_D3D_Device8()->GetRenderState(D3DRS_CULLMODE, &cull);
	DX8Wrapper::_Get_D3D_Device8()->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
	if (wireframeForDebug)
		DX8Wrapper::_Get_D3D_Device8()->SetRenderState(D3DRS_FILLMODE, D3DFILL_WIREFRAME);
	DX8Wrapper::Draw_Triangles(0, rectangleCount * 2, 0, (rectangleCount + 1) * 2);
	if (wireframeForDebug)
		DX8Wrapper::_Get_D3D_Device8()->SetRenderState(D3DRS_FILLMODE, D3DFILL_SOLID);
	if (m_at2B4)
		Rva007A8FF0GetDevice()->SetPixelShader(NULL);
	if (river->additiveBlend)
		DX8Wrapper::Set_DX8_Render_State(D3DRS_SRCBLEND, D3DBLEND_ONE);
	if (reinterpret_cast<Rva007A8FF0Terrain *>(TheTerrainRenderObject)->getShroud())
	{
		DX8Wrapper::Invalidate_Cached_Render_States();
		Rva007A8FF0SetTexture(0, reinterpret_cast<Rva007A8FF0Terrain *>(TheTerrainRenderObject)->getShroud()->getShroudTexture());
		W3DShaderManager::setShader(W3DShaderManager::ST_SHROUD_TEXTURE, 0);
		DX8Wrapper::Set_Shader(ShaderClass::_PresetMultiplicativeSpriteShader);
		DX8Wrapper::Apply_Render_State_Changes();
		DX8Wrapper::_Get_D3D_Device8()->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
		DX8Wrapper::_Get_D3D_Device8()->SetRenderState(D3DRS_ZFUNC, D3DCMP_LESSEQUAL);
		DX8Wrapper::Draw_Triangles(0, rectangleCount * 2, 0, (rectangleCount + 1) * 2);
		W3DShaderManager::resetShader(W3DShaderManager::ST_SHROUD_TEXTURE);
	}
	DX8Wrapper::_Get_D3D_Device8()->SetRenderState(D3DRS_CULLMODE, cull);
}

// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/sweep /Igame/Libraries/Source/WWVegas/WW3D2 /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad
// stlport

// HeightMapRenderObjClass::rva006D3480, retail 0x006D3480 (3395 bytes, ret 4): the
// terrain draw. Zero Hour's twin is HeightMapRenderObjClass::Render. The ILT position
// contradicts that name in every decoration, so the method keeps its address.
// Retail places it in the same object as the tile walk at 0x006D2480 and the shader
// texture setter at 0x006D25E0. The setter's body is visible here because retail drops
// the release of the empty handle it is given for slot 1.
// Members without other evidence are named after their offsets.
#define Matrix4x4 Matrix4
#include "winbase_shim.h"
#include "rendobj.h"
#include "rinfo.h"
#include "matpass.h"
#include "shader.h"
#include "dx8wrapper.h"
#include "multilist.h"

extern "C" void __identifier("?Release_Ref@TextureBaseClass@@QAEXXZ")() throw(...);

// BFME releases textures out of line and counts references in 16 bits at +4.
class BFMETextureRelease
{
public:
	__forceinline void retailReleaseRef()
	{
		union { void (*symbol)(); void (BFMETextureRelease::*member)(); } call;
		call.symbol = &__identifier("?Release_Ref@TextureBaseClass@@QAEXXZ");
		(this->*call.member)();
	}

	int m_bfme00;
	unsigned short m_bfmeRefCount;
};

// The base handle, whose destructor is the matched body at 0x0005CC00. The two
// conditional handles drawRoads is given are temporaries of this type: retail's
// unwind states 14 and 15 call that destructor.
class BfmeHandleCX
{
public:
	BfmeHandleCX(int = 0) : m_p(0) {}
	BfmeHandleCX(const BfmeHandleCX &other) : m_p(other.m_p)
	{
		if (m_p)
			++m_p->m_bfmeRefCount;
	}
	BfmeHandleCX &operator=(const BfmeHandleCX &other)
	{
		if (other.m_p)
			++other.m_p->m_bfmeRefCount;
		if (m_p)
			m_p->retailReleaseRef();
		m_p = other.m_p;
		return *this;
	}
	~BfmeHandleCX()
	{
		if (m_p)
			m_p->retailReleaseRef();
	}

	BFMETextureRelease *m_p;
};

class TextureHandle : public BfmeHandleCX
{
public:
	TextureHandle(int = 0) {}
	TextureHandle(const TextureHandle &other) : BfmeHandleCX(other) {}
	operator TextureBaseClass *&() const { return *(TextureBaseClass **)&m_p; }
};

extern BfmeHandleCX g_bfmeTableDU[8];
void BoxSetTexture(unsigned stage, TextureBaseClass *&texture);

// The eight owning handles at VA 0x012F9D28 are defined in Rva00C6C520StaticInit.cpp.
inline __declspec(noinline) void __cdecl bfme5SetTextureSlot(int i, TextureClass **src)
{
	BFMETextureRelease **slot = &g_bfmeTableDU[i].m_p;
	BFMETextureRelease *t = *(BFMETextureRelease **)src;
	if (t)
		++t->m_bfmeRefCount;
	BFMETextureRelease *old = *slot;
	if (old)
		old->retailReleaseRef();
	*slot = *(BFMETextureRelease **)src;
}

__forceinline void setStageTexture(unsigned stage, const TextureHandle &texture)
{
	BoxSetTexture(stage, texture);
}

__forceinline void setShaderTexture(int slot, const TextureHandle &texture)
{
	bfme5SetTextureSlot(slot, (TextureClass **)&texture.m_p);
}

class W3DShroud
{
public:
	TextureHandle getShroudTexture();
};

class Rva006D2660Owner
{
public:
	TextureHandle rva006D2660() const;
};

class Gen_00923710
{
public:
	int m();
};

class W3DShaderManager
{
public:
	enum ShaderTypes { ST_INVALID };
	static int setShader(ShaderTypes shader, int pass);
	static void resetShader(ShaderTypes shader);
};

int Rva00716970Lookup(int shader);
int Rva00903060Get();
void Rva006FA0A0Invoke(int);

class W3DTerrainBackground
{
public:
	void rva0072DC30(RenderInfoClass &rinfo, bool disableTextures, bool wireframe);

	int m_state;
	char pad4[0x50];
	float field54;
	char pad58[0xc4 - 0x58];
};

// 0x006D2480, matched in TerrainTiles006D2730.cpp.
class Rva006D2480Owner
{
public:
	__declspec(noinline) void rva006D2480(RenderInfoClass *info, bool second, bool flag, int *minX,
		int *maxX, int *minY, int *maxY)
	{
		for (int i = 0; i < m_width; i++)
			for (int j = 0; j < m_height; j++) {
				W3DTerrainBackground *tile = m_tiles + j * m_width + i;
				if (tile->m_state == 2)
					continue;
				if (m_flag && m_count < m_limit && m_heightF < tile->field54)
					continue;
				tile->rva0072DC30(*info, second, flag);
				if (i * 16 < *minX)
					*minX = i * 16;
				if (j * 16 < *minY)
					*minY = j * 16;
				if (i * 16 + 16 > *maxX)
					*maxX = i * 16 + 16;
				if (j * 16 + 16 > *maxY)
					*maxY = j * 16 + 16;
			}
	}

private:
	char pad0[0x30d8];
	W3DTerrainBackground *m_tiles;
	int m_limit;
	int m_width;
	int m_height;
	char pad30e8[0x10];
	bool m_flag;
	char pad30f9[3];
	int m_count;
	float m_heightF;
};

class FloorBuffer006F9380
{
public:
	void draw(void *camera, bool wireframe, TextureBaseClass *&noise, TextureBaseClass *&cloud);
};

class W3DRoadBuffer
{
public:
	void drawRoads(CameraClass *camera, const TextureHandle &cloudTexture,
		const TextureHandle &noiseTexture, bool wireframe, int minX, int maxX, int minY, int maxY,
		RefMultiListIterator<RenderObjClass> *lights);
};

class Rva006DA2D0Buffer
{
public:
	void rva006DA2D0(CameraClass *camera, bool wireframe, const TextureHandle &cloud);
};

class W3DPropBuffer
{
public:
	void drawProps(RenderInfoClass &rinfo);
};

class TerrainTracksRenderObjClassSystem
{
public:
	void flush();
};

class W3DWaypointBuffer
{
public:
	void drawWaypoints(RenderInfoClass &rinfo);
};

class W3DBibBuffer
{
public:
	void renderBibs();
};

struct Rva006D3480Map
{
	char pad0[8];
	int field8;
	int fieldc;
	int field10;
};

struct Rva006D3480Trees
{
	char pad[0x2a7cb8];
	bool field_2a7cb8;
};

struct Rva006D3480Props
{
	char pad[0x1e1cd0];
	bool field_1e1cd0;
};

struct Rva006D3480List
{
	int field110;
	int field114;
	void *field118;
};

struct Rva006D3480Iterator
{
	Rva006D3480List *m_list;
	void *m_node;

	void first(Rva006D3480List *list)
	{
		m_list = list;
		m_node = list->field118;
	}
};

struct Rva006D3480Scene
{
	char pad[0x110];
	Rva006D3480List m_dynamicLights;

	Rva006D3480List *getDynamicLights() { return &m_dynamicLights; }
};

struct GlobalData
{
	char p0[0x38];
	bool field38;
	char p39;
	bool field3a;
	char p3b[9];
	bool field44;
	char p45[0x218 - 0x45];
	int m_timeOfDay;
	char p21c[0xcf5 - 0x21c];
	bool fieldcf5;
};

struct RetailGlobalWeatherSystem
{
	char pad[0xc];
	int fieldc;
};

class GameLODManager
{
public:
	char pad[0x16c4];
	int field16c4;
};

class CloudEffectSystem
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0c();
	virtual void slot10();
	virtual void slot14();
	virtual void slot18();
	virtual void slot1c();
	virtual void slot20();
	virtual void slot24();
	virtual bool slot28();
};

extern "C" struct GlobalData *__identifier("?TheWritableGlobalData@@3PAVGlobalData@@A");
#define TheWritableGlobalData __identifier("?TheWritableGlobalData@@3PAVGlobalData@@A")
extern bool g_Va012F800C;
extern bool HighlightRendering;
extern "C" bool __identifier("?g012F08A0@@3URva0038C1E0@@A");
#define Rva012F08A0 __identifier("?g012F08A0@@3URva0038C1E0@@A")
extern CloudEffectSystem *TheCloudEffectSystem;
extern RetailGlobalWeatherSystem *TheGlobalWeatherSystem;
extern GameLODManager *TheGameLODManager;
extern ShaderClass g_Va012D6E1C;
extern TerrainTracksRenderObjClassSystem *TheTerrainTracksRenderObjClassSystem;

class BaseHeightMapRenderObjClass : public RenderObjClass
{
protected:
	void renderShoreLines(CameraClass *camera);
	void drawScorches();

public:
	void rva006C90B0();
	void rva006C9270();

	W3DShroud *getShroud() { return m_shroud; }
	Rva006D2660Owner *getField30bc() { return field_30bc; }

	char gap[0x2ff4 - sizeof(RenderObjClass)];
	Rva006D3480Map *m_map;
	char gap2ff8[0x10];
	bool field_3008;
	char gap3009[0x3f];
	ShaderClass m_shaderClass;
	VertexMaterialClass *m_vertexMaterialClass;
	TextureHandle field_3050;
	TextureHandle field_3054;
	TextureHandle field_3058;
	TextureHandle field_305c;
	TextureHandle field_3060;
	TextureHandle field_3064;
	TextureHandle field_3068;
	char gap306c[0x28];
	Rva006D3480Trees *field_3094;
	Rva006D3480Props *field_3098;
	W3DPropBuffer *field_309c;
	W3DBibBuffer *m_bibBuffer;
	FloorBuffer006F9380 *field_30a4;
	W3DWaypointBuffer *m_waypointBuffer;
	W3DRoadBuffer *m_roadBuffer;
	Rva006DA2D0Buffer *field_30b0;
	void *field_30b4;
	W3DShroud *m_shroud;
	Rva006D2660Owner *field_30bc;
	char gap30c4[0x10];
	bool field_30d0;
};

class HeightMapRenderObjClass : public BaseHeightMapRenderObjClass
{
public:
	void rva006D3480(RenderInfoClass &rinfo);
};

extern "C" HeightMapRenderObjClass *__identifier("?TheTerrainRenderObject@@3PAVBaseHeightMapRenderObjClass@@A");
#define TheTerrainRenderObject __identifier("?TheTerrainRenderObject@@3PAVBaseHeightMapRenderObjClass@@A")

void HeightMapRenderObjClass::rva006D3480(RenderInfoClass &rinfo)
{
	if (field_30d0)
		return;
	if (g_Va012F800C)
		return;
	if (Is_Hidden())
		return;
	if (HighlightRendering)
		return;
	bool doCloud = TheWritableGlobalData->field38;
	Matrix3D tm(Transform);
	if (field_3094)
		field_3094->field_2a7cb8 = true;
	if (field_3098)
		field_3098->field_1e1cd0 = true;

	if (Rva012F08A0) {
		setStageTexture(0, 0);
		setStageTexture(1, 0);
		rva006C9270();
		ShaderClass::Invalidate();
		DX8Wrapper::Set_Material(0);
		if (field_309c)
			field_309c->drawProps(rinfo);
		setStageTexture(0, 0);
		setStageTexture(1, 0);
		rva006C9270();
		ShaderClass::Invalidate();
		DX8Wrapper::Set_Material(0);
		return;
	}

	if ((rinfo.Current_Override_Flags() & 4) && TheCloudEffectSystem &&
		TheCloudEffectSystem->slot28()) {
		if (TheGlobalWeatherSystem && TheGlobalWeatherSystem->fieldc == 2 && TheGameLODManager &&
			TheGameLODManager->field16c4 <= 1)
			return;
		if (((Gen_00923710 *)&rinfo)->m() != 1)
			return;
		int yMax = 0, yMin = m_map->field8, xMax = 0, xMin = m_map->fieldc;
		rinfo.Peek_Additional_Pass(0)->Install_Materials();
		((Rva006D2480Owner *)this)
			->rva006D2480(&rinfo, true, false, &xMin, &xMax, &yMin, &yMax);
		rinfo.Peek_Additional_Pass(0)->UnInstall_Materials();
		return;
	}

	DX8Wrapper::Set_Light_Environment(rinfo.light_environment);
	rva006C9270();
	setStageTexture(0, 0);
	setStageTexture(1, 0);
	ShaderClass::Invalidate();
	DX8Wrapper::Set_Transform(D3DTS_WORLD, tm);
	DX8Wrapper::Set_Material(m_vertexMaterialClass);
	DX8Wrapper::Set_Shader(m_shaderClass);

	if (TheWritableGlobalData->m_timeOfDay == 4)
		doCloud = false;
	int st = 12;
	if (TheWritableGlobalData->field44 && doCloud)
		st = 15;
	else if (TheWritableGlobalData->field44)
		st = 14;
	else if (doCloud)
		st = 13;
	int devicePasses = Rva00716970Lookup(st);
	if (!TheWritableGlobalData->fieldcf5 || (!m_shroud && st == 12))
		devicePasses = 1;

	setShaderTexture(0, field_3050);
	if (m_shroud && !field_3008)
		setShaderTexture(0, TheTerrainRenderObject->getShroud()->getShroudTexture());
	setShaderTexture(1, 0);
	setShaderTexture(2, field_3058);
	setShaderTexture(3, field_305c);
	setShaderTexture(4, field_3060);
	if (field_30bc && !field_3008)
		setShaderTexture(4, TheTerrainRenderObject->getField30bc()->rva006D2660());
	setShaderTexture(5, field_3064);
	setShaderTexture(6, field_3068);
	if (Rva00903060Get() == 21)
		DX8Wrapper::Set_DX8_Render_State(D3DRS_COLORWRITEENABLE, 7);

	Rva006D3480Map *map = m_map;
	int yMax = 0, yMin = map->field8, xMax = 0, xMin = map->fieldc;
	int pass = 0;
	for (; pass < devicePasses; pass++) {
		bool disableTextures = field_3008;
		if (field_3008) {
			DX8Wrapper::Set_Shader(g_Va012D6E1C);
			setStageTexture(0, 0);
		} else
			W3DShaderManager::setShader((W3DShaderManager::ShaderTypes)st, pass);
		if (pass > 0)
			disableTextures = true;
		((Rva006D2480Owner *)this)
			->rva006D2480(&rinfo, disableTextures, field_3008, &xMin, &xMax, &yMin, &yMax);
	}
	if (pass)
		W3DShaderManager::resetShader((W3DShaderManager::ShaderTypes)st);
	for (int slot = 0; slot < 8; slot++) {
		g_bfmeTableDU[slot] = 0;
	}

	renderShoreLines(&rinfo.Camera);
	field_30a4->draw(&rinfo.Camera, field_3008, field_305c, field_3058);
	if (TheWritableGlobalData->field3a) {
		setStageTexture(0, 0);
		setStageTexture(1, 0);
		rva006C9270();
		ShaderClass::Invalidate();
		if (!ShaderClass::Is_Backface_Culling_Inverted()) {
			DX8Wrapper::Set_Material(m_vertexMaterialClass);
			if (Scene) {
				Rva006D3480Scene *scene = (Rva006D3480Scene *)Scene;
				Rva006D3480Iterator lights;
				lights.first(scene->getDynamicLights());
				if (m_roadBuffer)
					m_roadBuffer->drawRoads(&rinfo.Camera,
						(const TextureHandle &)(doCloud ? (const BfmeHandleCX &)field_3058 : 0),
						(const TextureHandle &)(TheWritableGlobalData->field44 ?
							(const BfmeHandleCX &)field_305c : 0), field_3008,
						xMin - m_map->field10, xMax - m_map->field10, yMin - m_map->field10,
						yMax - m_map->field10, (RefMultiListIterator<RenderObjClass> *)&lights);
			}
		}
	}

	setStageTexture(0, 0);
	setStageTexture(1, 0);
	rva006C9270();
	ShaderClass::Invalidate();
	if (!ShaderClass::Is_Backface_Culling_Inverted()) {
		drawScorches();
		rva006C90B0();
		Rva006FA0A0Invoke((int)&rinfo);
	}
	setStageTexture(0, 0);
	setStageTexture(1, 0);
	rva006C9270();
	ShaderClass::Invalidate();
	DX8Wrapper::Apply_Render_State_Changes();
	field_30b0->rva006DA2D0(&rinfo.Camera, field_3008, field_3058);
	if (TheTerrainTracksRenderObjClassSystem)
		TheTerrainTracksRenderObjClassSystem->flush();
	ShaderClass::Invalidate();
	DX8Wrapper::Apply_Render_State_Changes();
	if (m_waypointBuffer) {
		m_waypointBuffer->drawWaypoints(rinfo);
		DX8Wrapper::Set_Transform(D3DTS_WORLD, tm);
		DX8Wrapper::Apply_Render_State_Changes();
	}
	m_bibBuffer->renderBibs();
	if (field_309c)
		field_309c->drawProps(rinfo);
	setStageTexture(0, 0);
	setStageTexture(1, 0);
	rva006C9270();
	ShaderClass::Invalidate();
	DX8Wrapper::Set_Material(0);
}

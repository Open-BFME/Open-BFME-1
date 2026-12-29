// cl: /DNDEBUG /MD /EHsc
// Retail 0x006DA2D0, 1191 bytes: the bridge buffer's draw pass, Zero Hour's
// W3DBridgeBuffer::drawBridges (W3DBridgeBuffer.cpp). BFME passes the cloud
// texture as a counted handle by reference, binds the bridge texture through
// BoxSetTexture and inlines renderBridge without the polygon and vertex guards.
// The thunk table contradicts the Zero Hour name with every parameter spelling
// tried, so the method keeps its address as its name.

#include "../../../../GameEngine/Include/Common/ScalarTypes.h"

class IndexBufferClass;
class VertexBufferClass;
class CameraClass;
class RenderObjClass;
template <class T> class RefMultiListIterator;

class TextureBaseClass
{
public:
	virtual const char *slot0(void);
	void Release_Ref();

	unsigned short m_word4;	// incremented on copy; Release_Ref drops it
};

class TextureHandle
{
public:
	TextureHandle() : m_p(0) {}
	~TextureHandle()
	{
		if (m_p)
			m_p->Release_Ref();
	}

	const TextureHandle &operator=(const TextureHandle &other)
	{
		if (other.m_p)
			++other.m_p->m_word4;
		if (m_p)
			m_p->Release_Ref();
		m_p = other.m_p;
		return *this;
	}

	operator TextureBaseClass *&() { return m_p; }

	TextureBaseClass *m_p;
};

// Retail 0x012F9D28: the shader texture-handle table, under its defining name.
class BfmeHandleCX;
extern BfmeHandleCX g_bfmeTableDU[8];

class W3DShaderManager
{
public:
	enum ShaderTypes
	{
		ST_SHROUD_TEXTURE = 5,
		ST_CLOUD_TEXTURE = 11
	};
	static int setShader(ShaderTypes shader, int pass);
	static void resetShader(ShaderTypes shader);
	static void setTexture(int stage, const TextureHandle &texture) { ((TextureHandle *)&g_bfmeTableDU)[stage] = texture; }
};

class StringClass
{
	char *m_Buffer;
	static char *m_EmptyString;
	static char m_NullChar;

	void Get_String(int length, bool is_temp);
	void Free_String(void);

public:
	__forceinline StringClass(int initial_len = 0, bool hint_temporary = false)
		: m_Buffer(m_EmptyString)
	{
		Get_String(initial_len, hint_temporary);
		// Loading the character first gives retail's register order.
		char null_char = m_NullChar;
		char *buffer = m_Buffer;
		*buffer = null_char;
	}

	~StringClass(void)
	{
		Free_String();
	}
};

extern "C" bool __identifier( "?ShaderDirty@ShaderClass@@1_NA" );
class ShaderClass
{
public:
	static ShaderClass _PresetOpaqueShader;
	unsigned ShaderBits;
};

class RefCountClass
{
public:
	virtual void Delete_This();
	void Add_Ref() const { NumRefs++; }
	void Release_Ref() const
	{
		NumRefs--;
		if (NumRefs == 0)
			const_cast<RefCountClass *>(this)->Delete_This();
	}

private:
	mutable int NumRefs;
};

class VertexMaterialClass : public RefCountClass
{
};

struct RenderStateStruct
{
	ShaderClass shader;
	VertexMaterialClass *material;
};

#define REF_PTR_SET(dst, src) { if (src) (src)->Add_Ref(); if (dst) (dst)->Release_Ref(); (dst) = (src); }

class DX8Wrapper
{
public:
	static void Set_Index_Buffer(const IndexBufferClass *buffer, unsigned short index_base_offset);
	static void Set_Vertex_Buffer(const VertexBufferClass *buffer, unsigned stream = 0);
	static void Draw_Triangles(unsigned short start_index, unsigned short polygon_count, unsigned short min_vertex_index, unsigned short vertex_count);
	static void Apply_Render_State_Changes();
	static void Invalidate_Cached_Render_States();

	static void Set_Material(const VertexMaterialClass *material)
	{
		REF_PTR_SET(render_state.material, const_cast<VertexMaterialClass *>(material));
		render_state_changed |= 0x4000;	// MATERIAL_CHANGED
	}

	// BFME builds with MESH_RENDER_SNAPSHOT_ENABLED: the snapshot string survives.
	static void Set_Shader(const ShaderClass &shader)
	{
		if (!__identifier( "?ShaderDirty@ShaderClass@@1_NA" ) && ((unsigned &)shader == (unsigned &)render_state.shader)) {
			return;
		}
		render_state.shader = shader;
		render_state_changed |= 0x8000;	// SHADER_CHANGED
		StringClass str;
	}

protected:
	static RenderStateStruct render_state;
	static unsigned render_state_changed;
};

void __cdecl BoxSetTexture(unsigned stage, TextureBaseClass *&texture);

// The file's detailAlphaShader static in Zero Hour; no row owns the datum.
extern ShaderClass g_Va012BA7CC;

enum BodyDamageType
{
	BODY_PRISTINE
};

class BridgeInfo
{
public:
	BridgeInfo();

	char m_pad000[0x4C];
	Int bridgeIndex;			// +0x4C
	BodyDamageType curDamageState;		// +0x50
	char m_pad054[0x6C - 0x54];
};

class Bridge
{
public:
	void getBridgeInfo(BridgeInfo *info) { *info = m_bridgeInfo; }
	Bridge *getNext() { return m_next; }

private:
	void *m_vtable;
	Bridge *m_next;				// +0x04
	Int m_unknown08;
	BridgeInfo m_bridgeInfo;		// +0x0C
};

template <Int N>
class VirtualSlots : public VirtualSlots<N - 1>
{
public:
	virtual void unused(char (*)[N]) = 0;
};

template <>
class VirtualSlots<0>
{
};

class TerrainLogic : public VirtualSlots<37>
{
public:
	virtual Bridge *getFirstBridge(void) = 0;	// vtable +0x94
};

extern TerrainLogic *TheTerrainLogic;

class W3DShroud
{
public:
	TextureHandle getShroudTexture();
};

class BaseHeightMapRenderObjClass
{
public:
	W3DShroud *getShroud() { return m_shroud; }

private:
	char m_pad0000[0x30B8];
	W3DShroud *m_shroud;			// +0x30B8
};

extern BaseHeightMapRenderObjClass *TheTerrainRenderObject;

class W3DBridge
{
public:
	Bool load(BodyDamageType curDamageState);

	void renderBridge(Bool wireframe)
	{
		if (!m_visible)
			return;
		if (!wireframe)
			BoxSetTexture(0, m_bridgeTexture);
		DX8Wrapper::Draw_Triangles(m_firstIndex, m_numPolygons, m_firstVertex, m_numVertex);
	}
	void setEnabled(Bool enable) { m_enabled = enable; }
	Bool isEnabled(void) { return m_enabled; }
	BodyDamageType getDamageState(void) { return m_curDamageState; }
	void setDamageState(BodyDamageType state) { m_curDamageState = state; }

private:
	char m_pad000[0x34];
	TextureHandle m_bridgeTexture;		// +0x34
	char m_pad038[0xF4 - 0x38];
	Int m_firstIndex;			// +0xF4
	Int m_numVertex;			// +0xF8
	Int m_firstVertex;			// +0xFC
	Int m_numPolygons;			// +0x100
	Bool m_visible;				// +0x104
	char m_pad105[0x10C - 0x105];
	BodyDamageType m_curDamageState;	// +0x10C
	Bool m_enabled;				// +0x110
	char m_pad111[0x114 - 0x111];
};

#define MAX_BRIDGES 200

class W3DBridgeBuffer
{
public:
	void rva006DA2D0(CameraClass *camera, Bool wireframe, const TextureHandle &cloudTexture);

protected:
	void loadBridgesInVertexAndIndexBuffers(RefMultiListIterator<RenderObjClass> *lights);

	VertexBufferClass *m_vertexBridge;	// +0x00
	IndexBufferClass *m_indexBridge;	// +0x04
	VertexMaterialClass *m_vertexMaterial;	// +0x08
	Bool m_initialized;			// +0x0C
	Int m_curNumBridgeVertices;		// +0x10
	Int m_curNumBridgeIndices;		// +0x14
	W3DBridge m_bridges[MAX_BRIDGES];	// +0x18
	Int m_numBridges;			// +0xD7B8
};

// Reloads bridges whose damage state changed, then draws every enabled bridge
// and, unless wireframe, draws them again under the shroud texture.
void W3DBridgeBuffer::rva006DA2D0(CameraClass *camera, Bool wireframe, const TextureHandle &cloudTexture)
{
	Int curBridge;
	if (TheTerrainLogic) {
		for (curBridge=0; curBridge<m_numBridges; curBridge++) {
			m_bridges[curBridge].setEnabled(false);
		}
		/* Check for any changed damage states. */
		Bool changed = false;
		for (Bridge *bridge = TheTerrainLogic->getFirstBridge(); bridge; bridge = bridge->getNext()) {
			BridgeInfo info;
			bridge->getBridgeInfo(&info);
			if (info.bridgeIndex<0 || info.bridgeIndex>=m_numBridges) {
				continue;
			}
			m_bridges[info.bridgeIndex].setEnabled(true);
			if (m_bridges[info.bridgeIndex].getDamageState() != info.curDamageState) {
				changed = true;
				BodyDamageType curState = m_bridges[info.bridgeIndex].getDamageState();
				m_bridges[info.bridgeIndex].setDamageState(info.curDamageState);
				if (!m_bridges[info.bridgeIndex].load(info.curDamageState)) {
					m_bridges[info.bridgeIndex].load(curState);
					m_bridges[info.bridgeIndex].setDamageState(info.curDamageState);
				}
			}
		}
		if (changed) {
			loadBridgesInVertexAndIndexBuffers(0);
		}
	} else {
		for (curBridge=0; curBridge<m_numBridges; curBridge++) {
			m_bridges[curBridge].setEnabled(true);
		}
	}

	if (m_curNumBridgeIndices == 0) {
		return;
	}

	DX8Wrapper::Set_Material(m_vertexMaterial);
	DX8Wrapper::Set_Index_Buffer(m_indexBridge,0);
	DX8Wrapper::Set_Vertex_Buffer(m_vertexBridge);
	DX8Wrapper::Set_Shader(g_Va012BA7CC);
	DX8Wrapper::Apply_Render_State_Changes();

	if (!wireframe && cloudTexture.m_p) {
		W3DShaderManager::setTexture(1,cloudTexture);
		W3DShaderManager::setShader(W3DShaderManager::ST_CLOUD_TEXTURE,1);
	}

	for (curBridge=0; curBridge<m_numBridges; curBridge++) {
		if (m_bridges[curBridge].isEnabled()) {
			m_bridges[curBridge].renderBridge(wireframe);
		}
	}

	if (!wireframe && cloudTexture.m_p) {
		W3DShaderManager::resetShader(W3DShaderManager::ST_CLOUD_TEXTURE);
	}

	if (!wireframe && TheTerrainRenderObject->getShroud()) {
		DX8Wrapper::Invalidate_Cached_Render_States();
		DX8Wrapper::Set_Shader(ShaderClass::_PresetOpaqueShader);
		DX8Wrapper::Set_Material(m_vertexMaterial);
		DX8Wrapper::Set_Index_Buffer(m_indexBridge,0);
		DX8Wrapper::Set_Vertex_Buffer(m_vertexBridge);
		DX8Wrapper::Apply_Render_State_Changes();
		W3DShaderManager::setTexture(0,TheTerrainRenderObject->getShroud()->getShroudTexture());
		W3DShaderManager::setShader(W3DShaderManager::ST_SHROUD_TEXTURE, 0);
		for (curBridge=0; curBridge<m_numBridges; curBridge++) {
			if (m_bridges[curBridge].isEnabled()) {
				m_bridges[curBridge].renderBridge(true);
			}
		}
		W3DShaderManager::resetShader(W3DShaderManager::ST_SHROUD_TEXTURE);
	}
}

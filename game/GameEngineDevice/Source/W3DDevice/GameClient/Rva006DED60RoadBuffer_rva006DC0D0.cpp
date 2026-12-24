// ?rva006DC0D0@Rva006DED60RoadBuffer@@QAEXPAVMeshClass@@PAURva006DC0D0RenderView@@HPAU?$_Rb_tree_iterator@PAURva006DC0D0Instance@@U?$_Const_traits@PAURva006DC0D0Instance@@@_STL@@@_STL@@@Z
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWLib
// stlport
//
// Retail 0x006DC0D0, 1758 bytes, ret 0x10. Fills the dynamic vertex and index
// buffers with one copy of a buff mesh for every live buff of one type.
// The BFME 2 donor is W3DBuffBuffer.cpp (rva000D2301 in Open-BFME-2), whose
// original method name is also unresolved, so the address name stays. The owner
// class keeps the name its landed constructor 0x006DED60 has here.
// The identical-arm conditionals end a basic block at each accessor, as the
// donor's do; without them VC7.1 shares the mesh model load retail repeats.
#include <set>
#define _OPERATOR_NEW_DEFINED_
#include "vector2.h"
#include "vector3.h"
#include "matrix3d.h"
#include "color.h"

class MeshClass;

class VertexMaterialClass
{
public:
	void Get_Emissive(Vector3 *set) const;
};

class MeshMatDescClass
{
public:
	Vector2 *Get_UV_Array_By_Index(int index, bool create);
	unsigned int *Get_Color_Array(int index, bool create);
};

class BuffVertexValue : public Vector3
{
public:
	BuffVertexValue(const Vector3 &v) { X = v.X; Y = v.Y; Z = v.Z; }
	BuffVertexValue(const BuffVertexValue &v) { X = v.X; Y = v.Y; Z = v.Z; }
};

struct TriIndex
{
	unsigned short I;
	unsigned short J;
	unsigned short K;
};

struct Rva006DB2F0Vec;
class Rva006DB2F0
{
public:
	void set(const Rva006DB2F0Vec *);
};

class Rva006DAC80Fade
{
public:
	void update();
};

class Bfme5ShroudedThing
{
public:
	char bfmeIsShrouded(int playerIndex);
};

struct Rva006DC0D0Instance
{
	__forceinline char isShrouded(int playerIndex) { return ((Bfme5ShroudedThing *)this)->bfmeIsShrouded(playerIndex); }
	void updateFade() { ((Rva006DAC80Fade *)this)->update(); }
	void setTransform(const Matrix3D &matrix) { ((Rva006DB2F0 *)this)->set((const Rva006DB2F0Vec *)&matrix); }

	char gap00[0x0c];
	float m_opacity;
	bool m_transformSet;
	char gap11[3];
	Matrix3D m_transform;
	bool m_visible;
	char gap45[3];
	Vector3 m_position;
	float m_scale;
};

struct Rva006DC0D0Vertex
{
	float x, y, z;
	unsigned int color;
	float u, v;
};

struct Rva006DC0D0Array
{
	char gap00[0x0c];
	void *m_data;
};

struct Rva006DC0D0Model
{
	char gap00[0x18];
	unsigned int m_flags;
	char gap1c[8];
	int m_polyCount;
	int m_vertexCount;
	Rva006DC0D0Array *m_polys;
	Rva006DC0D0Array *m_vertices;
	char gap34[0x68];
	MeshMatDescClass *m_curMatDesc;
};

struct Rva006DC0D0MatInfo
{
	virtual void deleteThis();
	void release()
	{
		if (--m_refs == 0)
			deleteThis();
	}

	int m_refs;
	int m_unknown08;
	VertexMaterialClass **m_materials;
};

struct Rva006DC0D0RenderView
{
	virtual void slot00(); virtual void slot01(); virtual void slot02(); virtual void slot03();
	virtual void slot04(); virtual void slot05(); virtual void slot06(); virtual void slot07();
	virtual void slot08(); virtual void slot09(); virtual void slot10(); virtual void slot11();
	virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
	virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19();
	virtual void validateTransform() const;
	virtual void slot21(); virtual void slot22(); virtual void slot23(); virtual void slot24();
	virtual void slot25(); virtual void slot26(); virtual void slot27(); virtual void slot28();
	virtual void slot29(); virtual void slot30(); virtual void slot31(); virtual void slot32();
	virtual void slot33(); virtual void slot34(); virtual void slot35(); virtual void slot36();
	virtual void slot37(); virtual void slot38(); virtual void slot39(); virtual void slot40();
	virtual void slot41(); virtual void slot42(); virtual void slot43(); virtual void slot44();
	virtual void slot45(); virtual void slot46(); virtual void slot47(); virtual void slot48();
	virtual void slot49(); virtual void slot50(); virtual void slot51(); virtual void slot52();
	virtual void slot53(); virtual void slot54(); virtual void slot55(); virtual void slot56();
	virtual void slot57(); virtual void slot58(); virtual void slot59(); virtual void slot60();
	virtual void slot61(); virtual void slot62(); virtual void slot63(); virtual void slot64();
	virtual void slot65(); virtual void slot66(); virtual void slot67(); virtual void slot68();
	virtual void slot69(); virtual void slot70(); virtual void slot71(); virtual void slot72();
	virtual void slot73(); virtual void slot74(); virtual void slot75(); virtual void slot76();
	virtual void slot77(); virtual void slot78(); virtual void slot79(); virtual void slot80();
	virtual void slot81(); virtual void slot82(); virtual void slot83();
	virtual Rva006DC0D0MatInfo *getMaterialInfo();
	const Matrix3D &getTransform() const
	{
		validateTransform();
		return m_transform;
	}

	char gap04[0x14];
	Matrix3D m_transform;
	char gap48[0x80];
	Rva006DC0D0Model *m_model;
};

// Direct3D buffer interface: Lock and Unlock at slots 11 and 12.
struct Rva006DC0D0Com
{
	virtual long __stdcall slot00(); virtual long __stdcall slot01(); virtual long __stdcall slot02(); virtual long __stdcall slot03();
	virtual long __stdcall slot04(); virtual long __stdcall slot05(); virtual long __stdcall slot06(); virtual long __stdcall slot07();
	virtual long __stdcall slot08(); virtual long __stdcall slot09(); virtual long __stdcall slot10();
	virtual long __stdcall lock(unsigned int offset, unsigned int size, void **data, unsigned int flags);
	virtual long __stdcall unlock();
};

struct Rva006DC0D0FVF
{
	unsigned int getSize() const { return m_size; }
	unsigned int m_fvf;
	unsigned int m_size;
};

struct Rva006DC0D0VB
{
	const Rva006DC0D0FVF &getFvf() const { return *m_fvf; }
	char gap00[0x14];
	Rva006DC0D0FVF *m_fvf;
	unsigned int m_unknown18;
	Rva006DC0D0Com *m_buffer;
};

struct Rva006DC0D0IB
{
	char gap00[0x14];
	Rva006DC0D0Com *m_buffer;
};

struct Rva006DC0D0Player
{
	char gap00[0x24];
	int m_index;
};

class PlayerList
{
public:
	char gap00[0x0c];
	Rva006DC0D0Player *m_local;
};
extern PlayerList *ThePlayerList;

class GameClient
{
public:
	virtual void slot00(); virtual void slot01(); virtual void slot02(); virtual void slot03();
	virtual void slot04(); virtual void slot05(); virtual void slot06(); virtual void slot07();
	virtual void slot08(); virtual void slot09(); virtual void slot10(); virtual void slot11();
	virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
	virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19();
	virtual void slot20(); virtual void slot21(); virtual void slot22(); virtual void slot23();
	virtual void slot24(); virtual void slot25();
	virtual unsigned int getFrame();
};
extern GameClient *TheGameClient;

typedef std::set<Rva006DC0D0Instance *> Rva006DC0D0Set;

class Rva006DED60RoadBuffer
{
public:
	void rva006DC0D0(MeshClass *mesh, Rva006DC0D0RenderView *target, int type, Rva006DC0D0Set::iterator *it);

private:
	Rva006DC0D0VB *m_vertexBuffer;
	Rva006DC0D0IB *m_indexBuffer;
	int m_usedVertices;
	int m_usedIndices;
	int m_baseVertex;
	int m_baseIndex;
	char gap18[0x7c];
	Rva006DC0D0Set m_sets[10];
	bool m_enabled;
};

void Rva006DED60RoadBuffer::rva006DC0D0(MeshClass *mesh_, Rva006DC0D0RenderView *target, int type, Rva006DC0D0Set::iterator *it)
{
	Rva006DC0D0RenderView *mesh = (Rva006DC0D0RenderView *)mesh_;
	if (!m_indexBuffer || !m_vertexBuffer || !m_enabled || !mesh || !target)
		return;
	m_usedVertices = 0;
	m_usedIndices = 0;
	Rva006DC0D0Set &buffs = m_sets[type];
	if (*it == buffs.end())
		return;

	Rva006DC0D0Model *model = (mesh ? mesh->m_model : mesh->m_model);
	int numVertices = model->m_vertexCount;
	Vector3 *vertices = (Vector3 *)model->m_vertices->m_data;
	int numPolys = model->m_polyCount;
	TriIndex *polys = (TriIndex *)mesh->m_model->m_polys->m_data;
	Vector2 *uvs = mesh->m_model->m_curMatDesc->Get_UV_Array_By_Index(0, false);
	unsigned int *colors = (mesh ? mesh->m_model : mesh->m_model)->m_curMatDesc->Get_Color_Array(0, false);
	Vector3 emissive(0.0f, 0.0f, 0.0f);
	Rva006DC0D0MatInfo *info = mesh->getMaterialInfo();
	if (info)
	{
		info->m_materials[0]->Get_Emissive(&emissive);
		info->release();
	}
	RGBColor emissiveColor;
	emissiveColor.red = emissive[0];
	emissiveColor.green = emissive[1];
	emissiveColor.blue = emissive[2];

	int numBuffVertices = buffs.size() * numVertices;
	int vertexEnd = m_baseVertex + numBuffVertices + 2;
	int vertexSize = m_vertexBuffer->getFvf().getSize();
	unsigned char *vertexData;
	if (vertexEnd >= 30000)
	{
		m_baseVertex = 0;
		m_vertexBuffer->m_buffer->lock(0, numBuffVertices * vertexSize, (void **)&vertexData, 0x2000);
	}
	else
	{
		m_vertexBuffer->m_buffer->lock(m_baseVertex * vertexSize, vertexSize * numBuffVertices, (void **)&vertexData, 0x1000);
	}

	int numBuffIndices = buffs.size() * numPolys * 3;
	int indexEnd = m_baseIndex + numBuffIndices + 6;
	int indexSize = sizeof(unsigned short);
	unsigned char *indexData;
	if (indexEnd >= 60000)
	{
		m_baseIndex = 0;
		m_indexBuffer->m_buffer->lock(0, numBuffIndices * indexSize, (void **)&indexData, 0x2000);
	}
	else
	{
		m_indexBuffer->m_buffer->lock(m_baseIndex * indexSize, numBuffIndices * indexSize, (void **)&indexData, 0x1000);
	}

	int localPlayer = ThePlayerList ? ThePlayerList->m_local->m_index : 0;
	unsigned short *ibp = (unsigned short *)indexData;
	Rva006DC0D0Vertex *vbp = (Rva006DC0D0Vertex *)vertexData;
	// Declared outside the loop, as in the donor: this order sets the stack layout.
	float scale;
	Vector3 pos;
	int startVertex;
	bool transformed;

	for (; *it != buffs.end(); ++*it)
	{
		Rva006DC0D0Instance *buff = **it;
		if (!buff)
			continue;
		if (!buff->m_visible || buff->isShrouded(localPlayer))
		{
			buff->updateFade();
		}
		else
		{
			scale = buff->m_scale;
			pos.Set((buff ? buff->m_position.X : buff->m_position.X), (buff ? buff->m_position.Y : buff->m_position.Y),
				(buff ? buff->m_position.Z : buff->m_position.Z));
			startVertex = m_usedVertices + m_baseVertex;
			Vector3 meshPos(0.0f, 0.0f, 0.0f);
			mesh->getTransform().Get_Translation(&meshPos);
			pos += meshPos;
			transformed = false;
			if (!buff->m_transformSet)
			{
				if (mesh->m_model->m_flags & 0x800)
				{
					Matrix3D mtx;
					Vector3 targetPos;
					target->getTransform().Get_Translation(&targetPos);
					mtx.Obj_Look_At(pos, targetPos, 0.0f);
					mtx[2][3] = 0.0f;
					mtx[1][3] = 0.0f;
					mtx[0][3] = 0.0f;
					buff->setTransform(mtx);
					transformed = true;
				}
				buff->m_transformSet = true;
			}
			if (mesh->m_model->m_flags & 0x800)
			{
				if (TheGameClient->getFrame() % 10 == 0)
				{
					Matrix3D mtx;
					Vector3 targetPos;
					target->getTransform().Get_Translation(&targetPos);
					mtx.Obj_Look_At(pos, targetPos, 0.0f);
					mtx[2][3] = 0.0f;
					mtx[1][3] = 0.0f;
					mtx[0][3] = 0.0f;
					buff->setTransform(mtx);
				}
				transformed = true;
			}

			for (int i = 0; i < numVertices; i++)
			{
				vbp->u = uvs[i].X;
				vbp->v = uvs[i].Y;
				BuffVertexValue vertex = vertices[i];
				BuffVertexValue world = vertex;
				world *= scale;
				if (transformed)
					Matrix3D::Transform_Vector(buff->m_transform, vertex, &world);
				world += pos;
				unsigned int *vertexColors = colors;
				*(Vector3 *)&vbp->x = world;
				RGBColor color = emissiveColor;
				if (vertexColors && vertexColors[i] != 0xFFFFFFFF)
				{
					unsigned int c = vertexColors[i];
					float channel = (float)(c & 0xFF);
					color.blue = channel * color.blue / 255.0f;
					color.green = (float)((c >> 8) & 0xFF) * color.green / 255.0f;
					color.red = (float)((c >> 16) & 0xFF) * color.red / 255.0f;
				}
				float opacity = buff->m_opacity;
				color.red *= opacity;
				color.green *= opacity;
				color.blue *= opacity;
				vbp->color = color.getAsInt();
				vbp++;
				m_usedVertices++;
			}
			for (int j = 0; j < numPolys; j++)
			{
				*ibp++ = polys[j].I + startVertex;
				*ibp++ = polys[j].J + startVertex;
				*ibp++ = polys[j].K + startVertex;
				m_usedIndices += 3;
			}
			buff->updateFade();
		}
	}
	m_vertexBuffer->m_buffer->unlock();
	m_indexBuffer->m_buffer->unlock();
}

// ?rva00763AC0@Rva00763AC0@@QAEPAVGen00375590EntryStorage@@PAVRenderObjClass@@PAM@Z
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Igame/Libraries/Source/WWVegas /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WW3D2 /Igame/Libraries/Source/WWVegas/WWMath /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /Igame/Libraries/Source/WWVegas/WWDebug

// Retail body 0x00763AC0 spans 1,500 bytes and ends at ret 8 at +0x5D9.
// The W3DModelDraw slot-32 caller at 0x00767B30 calls through ILT 0x0002E7B7.
// The caller passes a RenderObjClass pointer and a float output pointer.
// This body sets the render object's transform.
// It joins mesh edges used by one triangle into an outline.
// It writes the final transformed point's z through the output pointer.
// The caller does not prove the owner's class or this method's name.
// The source keeps both names address-derived.

#define Matrix4x4 Matrix4
#include "WW3D2/rendobj.h"

typedef unsigned short UnsignedShort;

// The helper at 0x0075C690 counts entries that contain both requested vertices.
// It has internal linkage, and VC7.1 uses a private register convention for its
// three calls below. Only this argument order reproduces those calls.
struct Rva0075C690PackedEntry
{
	UnsignedShort vertex[3];
};

static __declspec(noinline) int Rva0075C690CountSharedEdges(
	int firstVertex, int secondVertex, const Rva0075C690PackedEntry *entries,
	int entryCount, const int *vertexRemap)
{
	int sharedCount = 0;
	for (int i = 0; i < entryCount; ++i)
	{
		bool hasFirst =
			firstVertex == vertexRemap[entries[i].vertex[0]] ||
			firstVertex == vertexRemap[entries[i].vertex[1]] ||
			firstVertex == vertexRemap[entries[i].vertex[2]];
		bool hasSecond =
			secondVertex == vertexRemap[entries[i].vertex[0]] ||
			secondVertex == vertexRemap[entries[i].vertex[1]] ||
			secondVertex == vertexRemap[entries[i].vertex[2]];
		if (hasFirst && hasSecond)
			++sharedCount;
	}
	return sharedCount;
}

struct Rva00763AC0Buffer
{
	char m_pad00[0xc];
	void *m_00C;
};

struct Rva00763AC0MeshModel
{
	char m_pad00[0x24];
	int m_024;
	int m_028;
	Rva00763AC0Buffer *m_02C;
	Rva00763AC0Buffer *m_030;
};

struct Rva00763AC0MeshView
{
	char m_pad00[0xc8];
	Rva00763AC0MeshModel *m_0C8;
};

struct Rva00763AC0MeshScratch
{
	char m_008[0x30];
	const Vector3 *m_030;
};

class Drawable
{
public:
	const Matrix3D *getTransformMatrix() const;
};

struct Rva00763AC0TransformView
{
	char m_pad00[8];
	Matrix3D m_008;
};

struct Rva00763AC0Offset008View
{
	char m_pad00[0xfc];
	Rva00763AC0TransformView *m_unwitnessed_0FC;
};

struct Rva00763AC0Offset004View
{
	char m_pad00[0x69];
	bool m_unwitnessed_069;
};

struct BfmeVector3BG
{
	int m_000;
	int m_004;
	int m_008;
};

// Keep the opaque return type used by W3DScriptedModelDrawGetRamp.cpp.
class Gen00375590EntryStorage;

// ILT 0x504C calls BfmeOwnVVB(void *) at 0x190340. The 0x88 allocation
// and capacity passed in the argument slot match Gen00375590PlayerObjectCreate.cpp
// and PolygonTriggerParse00190700.cpp.
class BfmeOwnVVB
{
public:
	BfmeOwnVVB(void *arg);

private:
	char m_data[0x88];
};

class Gen_0018F210
{
public:
	void bfmeAppendVector3(const BfmeVector3BG *point);
};

class AttachmentTransform007629F0
{
public:
	void adjust(Matrix3D &transform);
};

class Rva00763AC0
{
public:
	virtual void slot00();

	Gen00375590EntryStorage *rva00763AC0(RenderObjClass *mesh, float *height);

	Rva00763AC0Offset004View *getModuleData() const { return m_field_004; }
	Rva00763AC0Offset004View *m_field_004;
	Rva00763AC0Offset008View *m_field_008;
	char m_pad00c[0x34 - 0xc];
	RenderObjClass *m_renderObject;
};

Gen00375590EntryStorage *Rva00763AC0::rva00763AC0(RenderObjClass *mesh, float *height)
{
	int edgeCount = 0;
	int edgeStart[100];
	int edgeEnd[100];
	edgeStart[0] = 0;
	edgeEnd[0] = 0;
	Rva00763AC0TransformView *obj = m_field_008->m_unwitnessed_0FC;
	if (!obj)
	{
		if (mesh)
			mesh->Release_Ref();
		return 0;
	}
	Matrix3D transform(true);
	if (getModuleData()->m_unwitnessed_069)
	{
		Vector3 position;
		position = ((Drawable *)m_field_008)->getTransformMatrix()->Get_Translation();
		transform.Set_Translation(position);
	}
	else
		transform = obj->m_008;
	reinterpret_cast<AttachmentTransform007629F0 *>(this)->adjust(transform);
	m_renderObject->Set_Transform(transform);
	if (mesh && mesh->Class_ID() == RenderObjClass::CLASSID_MESH)
	{
		Matrix3D tm;
		tm = mesh->Get_Transform();
		Rva00763AC0MeshModel *model = ((Rva00763AC0MeshView *)mesh)->m_0C8;
		int vertexCount = model->m_028;
		const Vector3 *verts = (const Vector3 *)model->m_030->m_00C;
		int polyCount = model->m_024;
		const Rva0075C690PackedEntry *polys = (const Rva0075C690PackedEntry *)model->m_02C->m_00C;
		if (vertexCount >= 100 || polyCount >= 100)
		{
			mesh->Release_Ref();
			return 0;
		}
		{
			int remap[100];
			int i;
			for (i = 0; i < vertexCount; i++)
				remap[i] = i;
			for (i = 0; i < vertexCount; i++)
				for (int j = i + 1; j < vertexCount; j++)
					if (verts[i].X == verts[j].X && verts[i].Y == verts[j].Y && verts[i].Z == verts[j].Z)
						remap[j] = remap[i];
			for (i = 0; i < polyCount; i++)
			{
				int a, b;
				a = remap[polys[i].vertex[0]];
				b = remap[polys[i].vertex[1]];
				if (Rva0075C690CountSharedEdges(a, b, polys, polyCount, remap) == 1)
				{
					edgeStart[edgeCount] = a;
					edgeEnd[edgeCount] = b;
					edgeCount++;
				}
				a = remap[polys[i].vertex[1]];
				b = remap[polys[i].vertex[2]];
				if (Rva0075C690CountSharedEdges(a, b, polys, polyCount, remap) == 1)
				{
					edgeStart[edgeCount] = a;
					edgeEnd[edgeCount] = b;
					edgeCount++;
				}
				a = remap[polys[i].vertex[2]];
				b = remap[polys[i].vertex[0]];
				if (Rva0075C690CountSharedEdges(a, b, polys, polyCount, remap) == 1)
				{
					edgeStart[edgeCount] = a;
					edgeEnd[edgeCount] = b;
					edgeCount++;
				}
			}
			if (edgeCount > 0)
			{
				remap[0] = edgeStart[0];
				remap[1] = edgeEnd[0];
				edgeStart[0] = -1;
				edgeEnd[0] = -1;
				int cur = remap[1];
				int count = 2;
				while (count < 100 && cur != remap[0])
				{
					bool found = false;
					for (i = 0; i < edgeCount; i++)
					{
						if (edgeStart[i] == cur)
						{
							cur = edgeEnd[i];
							edgeEnd[i] = -1;
							edgeStart[i] = -1;
							if (cur != remap[0])
								remap[count++] = cur;
							found = true;
						}
						else if (edgeEnd[i] == cur)
						{
							cur = edgeStart[i];
							edgeEnd[i] = -1;
							edgeStart[i] = -1;
							if (cur != remap[0])
								remap[count++] = cur;
							found = true;
						}
						if (found)
							break;
					}
					if (!found)
						break;
				}
				if (count > 2)
				{
					BfmeOwnVVB *poly = new BfmeOwnVVB(reinterpret_cast<void *>(count + 1));
					for (i = 0; i < count; i++)
					{
						Vector3 pt;
						Matrix3D::Transform_Vector(tm, verts[remap[i]], &pt);
						BfmeVector3BG ip;
						ip.m_000 = (int)pt.X;
						ip.m_004 = (int)pt.Y;
						ip.m_008 = (int)pt.Z;
						((Gen_0018F210 *)poly)->bfmeAppendVector3(&ip);
						*height = (float)ip.m_008;
					}
					mesh->Release_Ref();
					return reinterpret_cast<Gen00375590EntryStorage *>(poly);
				}
			}
		}
	}
	if (mesh)
		mesh->Release_Ref();
	return 0;
}

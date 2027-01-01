// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWDebug /Igame/Libraries/Source/WWVegas/WWSaveLoad
// ?getRampRva00766AA0@W3DScriptedModelDraw@@QAE_NPAVBridgeInfo@@VAsciiString@@PAPAVPolygonTrigger@@PAPAVRenderObjClass@@@Z
//
// Retail RVA 0x00766AA0, 3386 bytes, ret 0x10 at +0xD37.
//
// Finds the ramp mesh by bone name, places the draw's render object, and
// returns the mesh and its perimeter trigger on request. With a BridgeInfo it
// takes the two farthest vertices in the lowest and highest 1/50 of the mesh as
// the ramp ends and derives the end points, the width and the four corners.
//
// Identity: targets/game/reverse/identity_evidence/00766aa0-scripted-model-draw-get-ramp.md
// Structure from Open-BFME-2 W3DScriptedModelDrawGetRamp.cpp (retail 0x000B9EC2
// there). The small accessors (getDrawable, getW3DModelDrawModuleData,
// Get_Array) and Matrix3D::Transform_Vector decide the operand order of the four
// corner transforms and the register order of the matrix copy.

#include "ascii_string.h"
#include "matrix3d.h"
#include "../../../../../../Libraries/Source/math/MathCoord3D.h"

#define SLOT(n) virtual void slot##n();
#define REF_PTR_RELEASE(x)                                                                                   \
	{                                                                                                        \
		if (x)                                                                                               \
			x->Release_Ref();                                                                                \
		x = 0;                                                                                               \
	}

template <class T> struct ShareBufferView
{
	T *Get_Array() const { return m_array; }
	char m_pad00[0x0C];
	T *m_array;
};

class MeshModelClass
{
public:
	int Get_Polygon_Count() const { return m_polyCount; }
	int Get_Vertex_Count() const { return m_vertexCount; }
	Vector3 *Get_Vertex_Array() const { return m_vertices->Get_Array(); }
	char m_pad00[0x24];
	int m_polyCount;
	int m_vertexCount;
	void *m_polys;
	ShareBufferView<Vector3> *m_vertices;
};

class RenderObjClass
{
public:
	enum
	{
		CLASSID_MESH = 0
	};
	virtual void Delete_This();
	SLOT(01) SLOT(02) virtual int Class_ID() const;
	SLOT(04)
	virtual RenderObjClass *slot05();
	SLOT(06)
	SLOT(07) SLOT(08) SLOT(09) SLOT(10) SLOT(11) SLOT(12) SLOT(13) SLOT(14) SLOT(15) SLOT(16) SLOT(17)
	    SLOT(18) SLOT(19) virtual void Validate_Transform() const;
	virtual void Set_Transform(const Matrix3D &m);
	SLOT(22)
	SLOT(23) SLOT(24) SLOT(25) SLOT(26) SLOT(27) SLOT(28) SLOT(29)
	    SLOT(30) virtual RenderObjClass *Get_Sub_Object_By_Name(const char *name, int *index) const;
	void Add_Ref() { ++m_numRefs; }
	void Release_Ref()
	{
		if (--m_numRefs == 0)
			Delete_This();
	}
	const Matrix3D &Get_Transform() const
	{
		Validate_Transform();
		return m_transform;
	}
	MeshModelClass *Peek_Model() const { return m_model; }
	int m_numRefs;
	char m_pad08[0x18 - 0x08];
	Matrix3D m_transform;
	char m_pad48[0xC8 - 0x48];
	MeshModelClass *m_model;
};

class PolygonTrigger;
class RenderObjClass;
class Gen00375590EntryStorage;
class Rva00763AC0
{
public:
	Gen00375590EntryStorage *rva00763AC0(RenderObjClass *robj, float *height);
};

class BridgeInfo
{
public:
	Coord3D from;
	Coord3D to;
	float bridgeWidth;
	Coord3D fromLeft;
	Coord3D fromRight;
	Coord3D toLeft;
	Coord3D toRight;
};

class Object
{
public:
	const Matrix3D *getTransformMatrix() const { return &m_transform; }
	char m_pad00[0x08];
	Matrix3D m_transform;
};

class Drawable
{
public:
	Object *getObject() const { return m_object; }
	const Matrix3D *getTransformMatrix() const;
	char m_pad00[0xFC];
	Object *m_object;
};

struct W3DScriptedModelDrawModuleData
{
	char m_pad00[0x69];
	bool m_attachAtDrawablePosition;
};

// Matched body at 0x007629F0; it takes the same object.
class AttachmentTransform007629F0
{
public:
	void adjust(Matrix3D &);
};

class W3DScriptedModelDraw
{
public:
	SLOT(00)
	SLOT(01) SLOT(02) SLOT(03) SLOT(04) SLOT(05) SLOT(06) SLOT(07) SLOT(08) SLOT(09) SLOT(10) SLOT(11)
	    SLOT(12) SLOT(13) SLOT(14) SLOT(15) SLOT(16) SLOT(17) SLOT(18) SLOT(19) SLOT(20) SLOT(21) SLOT(22)
	        SLOT(23) SLOT(24) SLOT(25) SLOT(26) SLOT(27) SLOT(28) SLOT(29) SLOT(30) SLOT(31) SLOT(32) SLOT(33)
	            SLOT(34) SLOT(35) SLOT(36) SLOT(37) SLOT(38) SLOT(39) SLOT(40) SLOT(41) SLOT(42) SLOT(43)
	                SLOT(44) SLOT(45) virtual RenderObjClass *getRenderObject();
	// The ledger owns 0x00763AC0 as Rva00763AC0::rva00763AC0, with another name for
	// the polygon it returns.
	PolygonTrigger *getPolygonRva00763AC0(RenderObjClass *robj, float *height)
	{
		return (PolygonTrigger *)((Rva00763AC0 *)this)->rva00763AC0(robj, height);
	}
	bool getRampRva00766AA0(BridgeInfo *info, AsciiString boneName, PolygonTrigger **polygon, RenderObjClass **mesh);
	static void setCoord(Coord3D &coord, float x, float y, float z)
	{
		coord.x = x;
		coord.y = y;
		coord.z = z;
	}
	Drawable *getDrawable() const { return m_drawable; }
	const W3DScriptedModelDrawModuleData *getW3DModelDrawModuleData() const { return m_moduleData; }
	const W3DScriptedModelDrawModuleData *m_moduleData;
	Drawable *m_drawable;
};

bool W3DScriptedModelDraw::getRampRva00766AA0(BridgeInfo *info, AsciiString boneName, PolygonTrigger **polygon,
                                   RenderObjClass **mesh)
{
	RenderObjClass *robj = getRenderObject();
	RenderObjClass *meshObj = 0;
	if (polygon)
		*polygon = 0;
	if (mesh)
		*mesh = 0;
	if (robj)
	{
		RenderObjClass *sub = robj->Get_Sub_Object_By_Name(boneName.str(), 0);
		if (sub)
		{
			meshObj = sub->slot05();
			if (!meshObj)
				sub->Release_Ref();
		}
	}
	Object *obj = getDrawable()->getObject();
	if (!obj)
	{
		REF_PTR_RELEASE(meshObj);
		return false;
	}
	Matrix3D mtx(true);
	if (getW3DModelDrawModuleData()->m_attachAtDrawablePosition)
		mtx.Set_Translation(getDrawable()->getTransformMatrix()->Get_Translation());
	else
		mtx = *obj->getTransformMatrix();
	reinterpret_cast<AttachmentTransform007629F0 *>(this)->adjust(mtx);
	if (robj)
		robj->Set_Transform(mtx);
	if (meshObj && meshObj->Class_ID() == RenderObjClass::CLASSID_MESH)
	{
		if (mesh)
		{
			meshObj->Add_Ref();
			*mesh = meshObj;
		}
		if (polygon && meshObj->Peek_Model()->Get_Polygon_Count() > 2)
		{
			meshObj->Add_Ref();
			float height;
			*polygon = getPolygonRva00763AC0(meshObj, &height);
		}
		if (info)
		{
			Matrix3D tm;
			tm = meshObj->Get_Transform();
			int numVerts = meshObj->Peek_Model()->Get_Vertex_Count();
			Vector3 *verts = meshObj->Peek_Model()->Get_Vertex_Array();
			float maxZ = verts[0].Z;
			float minZ = maxZ;
			int i;
			for (i = 1; i < numVerts; i++)
			{
				if (minZ > verts[i].Z)
					minZ = verts[i].Z;
				if (maxZ < verts[i].Z)
					maxZ = verts[i].Z;
			}
			float tolerance = (maxZ - minZ) / 50.0f;
			Vector3 lowA(0, 0, 0);
			Vector3 lowB(0, 0, 0);
			Vector3 highA(0, 0, 0);
			Vector3 highB(0, 0, 0);
			bool foundLow = false;
			bool foundHigh = false;
			for (i = 0; i < numVerts; i++)
			{
				if (verts[i].Z < minZ + tolerance)
				{
					if (foundLow)
					{
						if ((lowA - lowB).Length2() < (lowA - verts[i]).Length2())
							lowB = verts[i];
					}
					else
					{
						lowB = verts[i];
						lowA = lowB;
						foundLow = true;
					}
				}
				else if (maxZ - tolerance < verts[i].Z)
				{
					if (foundHigh)
					{
						if ((highA - highB).Length2() < (highA - verts[i]).Length2())
							highB = verts[i];
					}
					else
					{
						highB = verts[i];
						highA = highB;
						foundHigh = true;
					}
				}
			}
			if (!foundLow || !foundHigh)
				return false;
			for (i = 0; i < numVerts; i++)
			{
				if (verts[i].Z < minZ + tolerance)
				{
					if ((lowA - lowB).Length2() < (lowB - verts[i]).Length2())
						lowA = verts[i];
				}
				else if (maxZ - tolerance < verts[i].Z)
				{
					if ((highA - highB).Length2() < (highA - verts[i]).Length2())
						highB = verts[i];
				}
			}
			Vector3 lowMid = (lowA + lowB) / 2.0f;
			Vector3 lowPt;
			Matrix3D::Transform_Vector(tm, lowMid, &lowPt);
			Vector3 highMid = (highA + highB) / 2.0f;
			Vector3 highPt;
			Matrix3D::Transform_Vector(tm, highMid, &highPt);
			float width = ((highA - highB).Length() + (lowA - lowB).Length()) / 2.0f;
			setCoord(info->from, highPt.X, highPt.Y, highPt.Z);
			setCoord(info->to, lowPt.X, lowPt.Y, lowPt.Z);
			info->bridgeWidth = width;
			if (meshObj->Peek_Model()->Get_Polygon_Count() > 2)
			{
				Matrix3D::Transform_Vector(tm, lowA, &lowPt);
				setCoord(info->toLeft, (int)lowPt.X, (int)lowPt.Y, (int)lowPt.Z);
				Matrix3D::Transform_Vector(tm, lowB, &lowPt);
				setCoord(info->toRight, (int)lowPt.X, (int)lowPt.Y, (int)lowPt.Z);
				Matrix3D::Transform_Vector(tm, highA, &lowPt);
				setCoord(info->fromLeft, (int)lowPt.X, (int)lowPt.Y, (int)lowPt.Z);
				Matrix3D::Transform_Vector(tm, highB, &lowPt);
				setCoord(info->fromRight, (int)lowPt.X, (int)lowPt.Y, (int)lowPt.Z);
			}
			else
			{
				Vector3 vec = lowPt - highPt;
				Vector3 normal(-vec.Y, vec.X, 0);
				normal.Normalize();
				info->fromLeft.x = highPt.X + normal.X * width * 0.5f;
				info->fromLeft.y = highPt.Y + normal.Y * width * 0.5f;
				info->fromLeft.z = highPt.Z + normal.Z * width * 0.5f;
				info->fromRight.x = highPt.X - normal.X * width * 0.5f;
				info->fromRight.y = highPt.Y - normal.Y * width * 0.5f;
				info->fromRight.z = highPt.Z - normal.Z * width * 0.5f;
				info->toLeft.x = lowPt.X + normal.X * width * 0.5f;
				info->toLeft.y = lowPt.Y + normal.Y * width * 0.5f;
				info->toLeft.z = lowPt.Z + normal.Z * width * 0.5f;
				info->toRight.x = lowPt.X - normal.X * width * 0.5f;
				info->toRight.y = lowPt.Y - normal.Y * width * 0.5f;
				info->toRight.z = lowPt.Z - normal.Z * width * 0.5f;
			}
		}
		REF_PTR_RELEASE(meshObj);
		return true;
	}
	REF_PTR_RELEASE(meshObj);
	return false;
}

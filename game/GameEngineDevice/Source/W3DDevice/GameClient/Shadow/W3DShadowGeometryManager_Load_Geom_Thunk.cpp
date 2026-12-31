// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// readable body of ?Load_Geom@W3DShadowGeometryManager@@QAEHPAVRenderObjClass@@PBD@Z: game/GameEngineDevice/Source/W3DDevice/GameClient/Shadow/W3DVolumetricShadow.cpp
// Open-BFME5: clean C++ reconstruction of W3DShadowGeometryManager::Load_Geom.

#include "../../../../../GameEngine/Include/Common/ScalarTypes.h"
#include "../../../../../Libraries/Source/string/StringBase.h"
#define FALSE false
#define TRUE true
#ifndef NULL
#define NULL 0
#endif

extern "C" unsigned int __cdecl strlen(const char *text);
#pragma intrinsic(strlen)

// BFME's RefCountClass keeps the count immediately after its primary vptr.
// Release_Ref is inline in the retail build, while Delete_This occupies the
// first virtual slot.
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib/refcount.h
class RefCountClass
{
public:
	RefCountClass(void) : NumRefs(1) {}
	void Add_Ref(void) { NumRefs++; }
	void Release_Ref(void)
	{
		NumRefs--;
		if (NumRefs == 0)
			Delete_This();
	}
	virtual void Delete_This(void);

protected:
	virtual ~RefCountClass(void) {}

private:
	int NumRefs;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib/hash.h
class HashableClass
{
public:
	HashableClass(void) : NextHash(0) {}
	virtual ~HashableClass(void) {}
	virtual const char *Get_Key(void) = 0;

private:
	HashableClass *NextHash;
};

// The BFME StringBase header is eight bytes (refcount, length, capacity), so
// its character data begins at m_data+8.  set() remains an out-of-line call;
// str() is the tiny accessor inlined by the retail compiler.
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AsciiString.h
struct AsciiStringData
{
	int refCount;
	unsigned short length;
	unsigned short capacity;
	char data[1];
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AsciiString.h
class AsciiString
{
public:
	AsciiString(void) : m_data(0) {}
	~AsciiString(void);
	const char *str(void) const
	{
		static const char nullCharacter = 0;
		return m_data ? (const char *)((const char *)m_data + 8) : &nullCharacter;
	}

private:
	AsciiStringData *m_data;
};

class W3DShadowGeometryMesh
{
public:
	W3DShadowGeometryMesh(void);
	~W3DShadowGeometryMesh(void);

private:
	int m_opaque[13];
};



// Only the two virtual slots reached by this body are named.  The class-id
// slot is +0x0c.  Mesh slot +0x14 is a borrowed identity view: its MeshClass
// implementation returns the receiver unchanged (mov eax,ecx; ret).
class RenderObjClass
{
public:
	virtual void slot00(void);
	virtual void slot04(void);
	virtual void slot08(void);
	virtual int Class_ID(void);
	virtual void slot10(void);
	virtual RenderObjClass *Mesh_View_14(void);
};

class W3DShadowGeometry : public RefCountClass, public HashableClass
{
public:
	W3DShadowGeometry(void);
	~W3DShadowGeometry(void);

	virtual const char *Get_Key(void) { return m_namebuf.str(); }

	int initFromHLOD(RenderObjClass *robj);
	int initFromMesh(RenderObjClass *robj, int mesh_index,
		W3DShadowGeometry *parent_geometry);

	const char *Get_Name(void) const { return m_namebuf.str(); }
	void Set_Name(const char *name)
	{
		AsciiString *namebuf = &m_namebuf;
		int length = name ? (int)strlen(name) : 0;
		((StringBase<char> *)namebuf)->set(name, length);
	}

private:
	AsciiString m_namebuf;
	W3DShadowGeometryMesh m_meshList[160];
	int m_meshCount;
	int m_numTotalsVerts;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib/hash.h
class HashTableClass
{
public:
	HashableClass *Find(const char *key);
	void Add(HashableClass *entry);
};

class W3DShadowGeometryManager
{
public:
	// W3DVolumetricShadow.cpp owns retail's Peek_Geom and Add_Geom; only Load_Geom
	// below is this unit's row. The two helpers are inlined here, so they get
	// TU-unique spellings and this unit stops defining a second COMDAT for each.
	int Load_Geom(RenderObjClass *robj, const char *name);

	W3DShadowGeometry *Peek_GeomLocal(const char *name)
	{
		return (W3DShadowGeometry *)GeomPtrTable->Find(name);
	}

	Bool Add_GeomLocal(W3DShadowGeometry *new_geom)
	{
		new_geom->Add_Ref();
		GeomPtrTable->Add(new_geom);
		return TRUE;
	}

private:
	HashTableClass *GeomPtrTable;
};

// ?Load_Geom@W3DShadowGeometryManager@@QAEHPAVRenderObjClass@@PBD@Z
int W3DShadowGeometryManager::Load_Geom(RenderObjClass *robj, const char *name)
{
	Bool res = FALSE;
	W3DShadowGeometry *newgeom = new W3DShadowGeometry;

	if (newgeom == NULL)
	{
		goto Error;
	}

	newgeom->Set_Name(name);

	switch (robj->Class_ID())
	{
		case 25:
			res = newgeom->initFromHLOD(robj);
			break;
		case 0:
			res = newgeom->initFromMesh(robj->Mesh_View_14(), -1, newgeom);
			break;
		default:
			break;
	}

	if (res != TRUE)
	{
		newgeom->Release_Ref();
		goto Error;
	}
	else if (Peek_GeomLocal(newgeom->Get_Name()) != NULL)
	{
		newgeom->Release_Ref();
		goto Error;
	}
	else
	{
		Add_GeomLocal(newgeom);
		newgeom->Release_Ref();
	}

	return 0;

Error:
	return 1;
}

// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// Open-BFME5: lift MASM dump to standalone C++ thunk.

#define MAX_SHADOW_CASTER_MESHES 160

#include "../../../../../GameEngine/Include/Common/ScalarTypes.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib/refcount.h
class RefCountClass
{
public:
	RefCountClass(void) : NumRefs(1) {}
	void Add_Ref(void) { NumRefs++; }
	int Num_Refs(void) { return NumRefs; }
	virtual void Delete_This(void);

protected:
	virtual ~RefCountClass(void) {}

private:
	int NumRefs;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib/hash.h
#include "../../../../../Libraries/Source/WWVegas/WWLib/hash.h"



// BFME drift: the geometry name is a StringBase-derived string object at +0x10,
// not Zero Hour's inline char[2*W3D_NAME_LEN].
#include "ascii_string.h"

class W3DShadowGeometryMesh
{
public:
	W3DShadowGeometryMesh(void);
	~W3DShadowGeometryMesh(void);

private:
	int m_opaque[13];
};

extern "C" void __identifier("?str@Rva007BBDB0Str@@QAEPBDXZ")() throw(...);
class W3DShadowGeometry : public RefCountClass, public HashableClass
{
public:
	W3DShadowGeometry(void);
	~W3DShadowGeometry(void) {}

	virtual const char *Get_Key(void)
	{
		struct __single_inheritance Body {};
		union { void (*symbol)(); const char *(Body::*member)(); } call;
		call.symbol = &__identifier("?str@Rva007BBDB0Str@@QAEPBDXZ");
		return (reinterpret_cast<Body *>(static_cast<HashableClass *>(this))->*call.member)();
	}

private:
	AsciiString m_namebuf;
	W3DShadowGeometryMesh m_meshList[MAX_SHADOW_CASTER_MESHES];
	Int m_meshCount;
	Int m_numTotalsVerts;
};

// ??0W3DShadowGeometry@@QAE@XZ
W3DShadowGeometry::W3DShadowGeometry(void)
{
	m_numTotalsVerts = 0;
	m_meshCount = 0;
}

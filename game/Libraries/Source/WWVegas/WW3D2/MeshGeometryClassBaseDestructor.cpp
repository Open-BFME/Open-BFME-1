// cl: /DNDEBUG /MD /EHsc
// Open-BFME: MeshGeometryClass's base (in-place) destructor at retail 0x00927880.
// Retail body: Reset_Geometry(0,0), then the implicit base-destructor chain in
// reverse declaration order -- MultiListObjectClass (out-of-line call, "this"
// adjusted to the +8 subobject), then RefCountClass (trivial, inlined, which
// is why its own vtable identity re-stamp appears without a separate call).
// W3DMPO is empty and contributes nothing.

#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Compute_Bounds@MeshGeometryClass@@MAEXPAVVector3@@@Z")() throw(...);
extern "C" void __identifier("?Compute_Plane_Equations@MeshGeometryClass@@MAEXPAVVector4@@@Z")() throw(...);
extern "C" void __identifier("?Compute_Vertex_Normals@MeshGeometryClass@@MAEXPAVVector3@@_N@Z")() throw(...);
extern "C" void __identifier("?Load_W3D@MeshGeometryClass@@UAE_NAAVChunkLoadClass@@@Z")() throw(...);

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib/refcount.h
class RefCountClass
{
public:
	virtual void Delete_This(void) { delete this; }
protected:
	virtual ~RefCountClass(void) {}
private:
	int NumRefs;
public:
	BFME_TABLE_BASE
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib/multilist.h
class MultiListObjectClass
{
public:
	virtual ~MultiListObjectClass();
private:
	void *ListNode;
};

#include "../WWLib/always.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2/meshgeometry.h
class MeshGeometryClass : public W3DMPO, public RefCountClass, public MultiListObjectClass
{
public:
	virtual ~MeshGeometryClass();

	void Reset_Geometry(int polycount, int vertcount, bool keepAlloc = true);
	BFME_TABLE_SLOT( tableSlot02, RefCountClass, "?Load_W3D@MeshGeometryClass@@UAE_NAAVChunkLoadClass@@@Z" )
	BFME_TABLE_SLOT( tableSlot03, RefCountClass, "?Compute_Plane_Equations@MeshGeometryClass@@MAEXPAVVector4@@@Z" )
	BFME_TABLE_SLOT( tableSlot04, RefCountClass, "?Compute_Vertex_Normals@MeshGeometryClass@@MAEXPAVVector3@@_N@Z" )
	BFME_TABLE_SLOT( tableSlot05, RefCountClass, "?Compute_Bounds@MeshGeometryClass@@MAEXPAVVector3@@@Z" )
};

// ??1MeshGeometryClass@@UAE@XZ
MeshGeometryClass::~MeshGeometryClass()
{
	Reset_Geometry(0, 0, true);
}

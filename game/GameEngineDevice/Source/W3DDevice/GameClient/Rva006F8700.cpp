// cl: /EHs-c-

// Retail 0x006F8700. Four-argument thiscall: if the last pointer is null,
// return 0; otherwise tail-jump to the 618-byte helper at 0x006F83F0.
// Same unused-this / pMesh-null prologue as Rva006F8720MeshBuffer::getModelIndices.

struct VertexFormatXYZNDUV1;
class Matrix3D;
class MeshClass;

// 0x006F83F0 is W3DFloor::getModelVertices (matched in W3DFloorGetModelVertices.cpp).
// Deriving lets this TU call the protected thiscall by its real ledger name.
class W3DFloor
{
protected:
	int getModelVertices(VertexFormatXYZNDUV1 *, int, const Matrix3D &, MeshClass *);
};

class Rva006F8700Owner : public W3DFloor
{
public:
	int rva006F8700(void *a, int b, void *c, void *p);
};

int Rva006F8700Owner::rva006F8700(void *a, int b, void *c, void *p)
{
	if (p == 0)
		return (0);
	return getModelVertices(reinterpret_cast<VertexFormatXYZNDUV1 *>(a), b,
		*reinterpret_cast<const Matrix3D *>(c), reinterpret_cast<MeshClass *>(p));
}

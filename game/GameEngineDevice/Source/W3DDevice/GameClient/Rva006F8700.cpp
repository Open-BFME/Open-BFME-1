// cl: /EHs-c-

// Retail 0x006F8700. Four-argument thiscall: if the last pointer is null,
// return 0; otherwise tail-jump to the 618-byte helper at 0x006F83F0.
// Same unused-this / pMesh-null prologue as Rva006F8720MeshBuffer::getModelIndices.

class Rva006F8700Owner
{
public:
	int rva006F8700(void *a, int b, void *c, void *p);
	int rva006F83F0(void *a, int b, void *c, void *p);
};

int Rva006F8700Owner::rva006F8700(void *a, int b, void *c, void *p)
{
	if (p == 0)
		return (0);
	return this->rva006F83F0(a, b, c, p);
}

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:?rva006F83F0@Rva006F8700Owner@@QAEHPAXH00@Z=?getModelVertices@W3DFloor@@IAEHPAUVertexFormatXYZNDUV1@@HABVMatrix3D@@PAVMeshClass@@@Z")

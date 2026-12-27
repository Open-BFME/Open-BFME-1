// cl: /O1 /MD /EHs-c-
// Scalar deleting destructor of ccodec.obj's D3DXTex::CCodec_UYVY (section 549
// of the Summer 2003 archive). CCodec_UYVY adds no destructor of its own, so
// the helper calls D3DXTex::CCodecYUV::~CCodecYUV (0x00A3A72F) directly. The
// derived class is named by address; the base is the archive's own class.
// Exception handling stays off: with it on, MSVC gives the derived class an
// out-of-line destructor and the helper calls that instead.

struct D3DX_BLT;

namespace D3DXTex
{
	class CCodecYUV
	{
	public:
		CCodecYUV(D3DX_BLT *blt);
		virtual ~CCodecYUV();
	};

	class Rva00A3BA78CodecUyvy : public CCodecYUV
	{
	public:
		Rva00A3BA78CodecUyvy(D3DX_BLT *blt) : CCodecYUV(blt) {}
	};
}

// Constructing one makes the compiler emit the vtable and the helper it names.
void forceRva00A3BA78CodecUyvy(D3DX_BLT *blt)
{
	new D3DXTex::Rva00A3BA78CodecUyvy(blt);
}

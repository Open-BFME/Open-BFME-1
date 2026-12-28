// cl: /O2 /MD /Oa
// jcmarker.c emit_byte, the libjpeg marker writer's file-local byte output
// inside the Summer 2003 D3DX (jcmarker.obj section 2; see
// identity_evidence/d3dx9-unclaimed-comdats.md). The library builds libjpeg
// with __stdcall callbacks.
//
// The function has to stay static: MSVC then keeps cinfo in ESI across the
// file's callers instead of passing it on the stack. /Oa is what drops the
// reload of the output pointer after the byte store.

namespace D3DX
{
	struct jpeg_compress_struct;

	struct jpeg_error_mgr
	{
		void (__stdcall *error_exit)(jpeg_compress_struct *cinfo);		// +0x00
		void *m_unk04[4];
		int msg_code;													// +0x14
	};

	struct jpeg_destination_mgr
	{
		unsigned char *next_output_byte;								// +0x00
		unsigned int free_in_buffer;									// +0x04
		void (__stdcall *init_destination)(jpeg_compress_struct *cinfo);	// +0x08
		int (__stdcall *empty_output_buffer)(jpeg_compress_struct *cinfo);	// +0x0C
	};

	struct jpeg_compress_struct
	{
		jpeg_error_mgr *err;											// +0x00
		void *m_unk04[5];
		jpeg_destination_mgr *dest;										// +0x18
	};
}

enum { JERR_CANT_SUSPEND = 0x18 };

static void __stdcall Rva00AAAB40EmitByte(D3DX::jpeg_compress_struct *cinfo, int val)
{
	D3DX::jpeg_destination_mgr *dest = cinfo->dest;

	*(dest->next_output_byte)++ = static_cast<unsigned char>(val);
	if (--dest->free_in_buffer == 0)
	{
		if (!(*dest->empty_output_buffer)(cinfo))
		{
			cinfo->err->msg_code = JERR_CANT_SUSPEND;
			(*cinfo->err->error_exit)(cinfo);
		}
	}
}

// Calls it often enough that the compiler keeps it out of line.
void __stdcall forceRva00AAAB40EmitByte(D3DX::jpeg_compress_struct *cinfo, int count)
{
	Rva00AAAB40EmitByte(cinfo, count >> 8);
	Rva00AAAB40EmitByte(cinfo, count);
	for (int i = 0; i < count; i++)
		Rva00AAAB40EmitByte(cinfo, i);
}

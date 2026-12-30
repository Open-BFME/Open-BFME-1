// cl: /O2 /MD
// D3DX9, DirectX 9.0 SDK Update (Summer 2003), obj\i386\jcinit.obj.
namespace D3DX {

struct jpeg_compress_struct;
struct jpeg_common_struct;

void __stdcall jinit_c_master_control(jpeg_compress_struct*, int);
void __stdcall jinit_color_converter(jpeg_compress_struct*);
void __stdcall jinit_downsampler(jpeg_compress_struct*);
void __stdcall jinit_c_prep_controller(jpeg_compress_struct*, int);
void __stdcall jinit_forward_dct(jpeg_compress_struct*);
void __stdcall jinit_phuff_encoder(jpeg_compress_struct*);
void __stdcall jinit_huff_encoder(jpeg_compress_struct*);
void __stdcall jinit_c_coef_controller(jpeg_compress_struct*, int);
void __stdcall jinit_c_main_controller(jpeg_compress_struct*, int);
void __stdcall jinit_marker_writer(jpeg_compress_struct*);

namespace {
struct ErrorManager {
    void (__stdcall *error_exit)(jpeg_common_struct*);
    unsigned char pad04[0x10];
    int msg_code;
};
struct MemoryManager {
    unsigned char pad00[0x18];
    void (__stdcall *realize_virt_arrays)(jpeg_common_struct*);
};
struct MarkerWriter {
    void (__stdcall *write_file_header)(jpeg_compress_struct*);
};
struct CompressPrefix {
    ErrorManager* err;
    MemoryManager* mem;
    unsigned char pad08[0xa0];
    int num_scans;
    unsigned char padac[4];
    int raw_data_in;
    int arith_code;
    int optimize_coding;
    unsigned char padbc[0x30];
    int progressive_mode;
    unsigned char padf0[0x74];
    MarkerWriter* marker;
};
}

void __stdcall jinit_compress_master(jpeg_compress_struct* cinfo)
{
    CompressPrefix* state = reinterpret_cast<CompressPrefix*>(cinfo);
    jpeg_common_struct* common = reinterpret_cast<jpeg_common_struct*>(cinfo);
    jinit_c_master_control(cinfo, 0);
    if (!state->raw_data_in) {
        jinit_color_converter(cinfo);
        jinit_downsampler(cinfo);
        jinit_c_prep_controller(cinfo, 0);
    }

    jinit_forward_dct(cinfo);
    if (state->arith_code) {
        // This build of the JPEG codec has no arithmetic encoder.
        ErrorManager* err = state->err;
        err->msg_code = 1;
        err->error_exit(common);
    } else if (state->progressive_mode) {
        jinit_phuff_encoder(cinfo);
    } else {
        jinit_huff_encoder(cinfo);
    }
    jinit_c_coef_controller(cinfo, state->num_scans > 1 || state->optimize_coding);
    jinit_c_main_controller(cinfo, 0);
    jinit_marker_writer(cinfo);
    state->mem->realize_virt_arrays(common);
    state->marker->write_file_header(cinfo);
}

} // namespace D3DX

// cl: /O2 /MD
// Reconstructed D3DX9 vendored libjpeg leaf functions (Batch 3).

namespace D3DX {

struct jpeg_common_struct;
struct jpeg_compress_struct;
struct jpeg_decompress_struct;

typedef unsigned char JSAMPLE;
typedef JSAMPLE* JSAMPROW;
typedef JSAMPROW* JSAMPARRAY;
typedef JSAMPARRAY* JSAMPIMAGE;
typedef unsigned int JDIMENSION;

struct jpeg_error_mgr {
    void (__stdcall *error_exit)(jpeg_common_struct* cinfo);       // +0x00
    void (__stdcall *emit_message)(jpeg_common_struct* cinfo, int); // +0x04
    void (__stdcall *output_message)(jpeg_common_struct* cinfo);    // +0x08
    void (__stdcall *format_message)(jpeg_common_struct* cinfo, char* buffer); // +0x0C
    void (__stdcall *reset_error_mgr)(jpeg_common_struct* cinfo);   // +0x10
    int msg_code;                                                   // +0x14
    union {
        int i[8];
        char s[80];
    } msg_parm;                                                     // +0x18
    int trace_level;                                                // +0x68
    long num_warnings;                                              // +0x6C
};

struct jpeg_memory_mgr {
    void* (__stdcall *alloc_small)(jpeg_common_struct* cinfo, int pool_id, unsigned int sizeofobject); // +0x00
    unsigned char pad04[0x2C - 0x04];
    long max_memory_to_use;                                         // +0x2C
};

struct jpeg_component_info {
    unsigned char pad00[0x1C];
    JDIMENSION width_in_blocks;                                     // +0x1C
};

struct jpeg_common_struct {
    jpeg_error_mgr* err;                                            // +0x00
    jpeg_memory_mgr* mem;                                           // +0x04
};

struct jpeg_marker_writer {
    void (__stdcall *write_file_header)(jpeg_compress_struct* cinfo);  // +0x00
    void (__stdcall *write_frame_header)(jpeg_compress_struct* cinfo); // +0x04
    void (__stdcall *write_scan_header)(jpeg_compress_struct* cinfo);  // +0x08
    void (__stdcall *write_file_trailer)(jpeg_compress_struct* cinfo); // +0x0C
    void (__stdcall *write_tables_only)(jpeg_compress_struct* cinfo);  // +0x10
    void (__stdcall *write_marker_header)(jpeg_compress_struct* cinfo, int marker, unsigned int datalen); // +0x14
    void (__stdcall *write_marker_byte)(jpeg_compress_struct* cinfo, int val); // +0x18
    unsigned int last_restart_interval;                                // +0x1C
};

struct jpeg_compress_struct {
    jpeg_error_mgr* err;                                            // +0x00
    jpeg_memory_mgr* mem;                                           // +0x04
    unsigned char pad08[0x1C - 0x08];
    JDIMENSION image_width;                                         // +0x1C
    unsigned char pad20[0xF4 - 0x20];
    int max_v_samp_factor;                                          // +0xF4
    unsigned char padF8[0x164 - 0xF8];
    jpeg_marker_writer* marker;                                     // +0x164
};

struct jpeg_input_controller {
    int (__stdcall *consume_input)(jpeg_decompress_struct* cinfo);  // +0x00
    void (__stdcall *reset_input_controller)(jpeg_decompress_struct* cinfo); // +0x04
    void (__stdcall *start_input_pass)(jpeg_decompress_struct* cinfo);       // +0x08
    void (__stdcall *finish_input_pass)(jpeg_decompress_struct* cinfo);      // +0x0C
    int has_multiple_scans;                                         // +0x10
    int eoi_reached;                                                // +0x14
    int inheaders;                                                  // +0x18
};

struct jpeg_marker_reader {
    void (__stdcall *reset_marker_reader)(jpeg_decompress_struct* cinfo); // +0x00
};

struct jpeg_upsampler {
    unsigned char pad00[0x5C];
    int next_row_out;                                               // +0x5C
    JDIMENSION rows_to_go;                                          // +0x60
};

struct jpeg_decompress_struct {
    jpeg_error_mgr* err;                                            // +0x00
    jpeg_memory_mgr* mem;                                           // +0x04
    unsigned char pad08[0x74 - 0x08];
    JDIMENSION output_height;                                       // +0x74
    unsigned char pad78[0xA4 - 0x78];
    unsigned int total_iMCU_rows;                                   // +0xA4
    unsigned char padA8[0x13C - 0xA8];
    int max_v_samp_factor;                                          // +0x13C
    unsigned char pad140[0x1B8 - 0x140];
    jpeg_input_controller* inputctl;                                // +0x1B8
    jpeg_marker_reader* marker;                                     // +0x1BC
    unsigned char pad1C0[0x1C8 - 0x1C0];
    jpeg_upsampler* upsample;                                       // +0x1C8
};

int __stdcall consume_markers(jpeg_decompress_struct* cinfo);
void __stdcall start_input_pass(jpeg_decompress_struct* cinfo);
void __stdcall write_file_header(jpeg_compress_struct* cinfo);
void __stdcall write_frame_header(jpeg_compress_struct* cinfo);
void __stdcall write_scan_header(jpeg_compress_struct* cinfo);
void __stdcall write_file_trailer(jpeg_compress_struct* cinfo);
void __stdcall write_tables_only(jpeg_compress_struct* cinfo);
void __stdcall write_marker_header(jpeg_compress_struct* cinfo, int marker, unsigned int datalen);
void __stdcall write_marker_byte(jpeg_compress_struct* cinfo, int val);
void __stdcall jcopy_sample_rows(JSAMPARRAY input_array, int source_row, JSAMPARRAY output_array, int dest_row, int num_rows, JDIMENSION num_cols);
void __stdcall expand_right_edge(JSAMPARRAY image_data, int num_rows, JDIMENSION input_cols, JDIMENSION output_cols);

void __stdcall noop_upsample(jpeg_decompress_struct* cinfo, jpeg_component_info* compptr, JSAMPARRAY input_data, JSAMPARRAY* output_data_ptr) {
    *output_data_ptr = 0;
}

void __stdcall reset_error_mgr(jpeg_common_struct* cinfo) {
    jpeg_error_mgr* err = cinfo->err;
    err->num_warnings = 0;
    err->msg_code = 0;
}

void __stdcall jpeg_write_m_byte(jpeg_compress_struct* cinfo, int val) {
    (*cinfo->marker->write_marker_byte)(cinfo, val);
}

long __stdcall jpeg_mem_available(jpeg_common_struct* cinfo, long min_bytes_needed, long max_bytes_needed, long already_allocated) {
    return cinfo->mem->max_memory_to_use - already_allocated;
}

void __stdcall finish_input_pass(jpeg_decompress_struct* cinfo) {
    cinfo->inputctl->consume_input = consume_markers;
}

void __stdcall reset_input_controller(jpeg_decompress_struct* cinfo) {
    jpeg_input_controller* inputctl = cinfo->inputctl;
    inputctl->consume_input = consume_markers;
    inputctl->has_multiple_scans = 0;
    inputctl->eoi_reached = 0;
    inputctl->inheaders = 1;
    (*cinfo->err->reset_error_mgr)((jpeg_common_struct*)cinfo);
    (*cinfo->marker->reset_marker_reader)(cinfo);
    cinfo->total_iMCU_rows = 0;
}

void __stdcall fullsize_downsample(jpeg_compress_struct* cinfo, jpeg_component_info* compptr, JSAMPARRAY input_data, JSAMPARRAY output_data) {
    jcopy_sample_rows(input_data, 0, output_data, 0, cinfo->max_v_samp_factor, cinfo->image_width);
    expand_right_edge(output_data, cinfo->max_v_samp_factor, cinfo->image_width, compptr->width_in_blocks * 8);
}

void __stdcall jinit_marker_writer(jpeg_compress_struct* cinfo) {
    jpeg_marker_writer* marker;
    marker = (jpeg_marker_writer*)(*cinfo->mem->alloc_small)((jpeg_common_struct*)cinfo, 1, sizeof(jpeg_marker_writer));
    cinfo->marker = marker;
    marker->write_file_header = write_file_header;
    marker->write_frame_header = write_frame_header;
    marker->write_scan_header = write_scan_header;
    marker->write_file_trailer = write_file_trailer;
    marker->write_tables_only = write_tables_only;
    marker->write_marker_header = write_marker_header;
    marker->write_marker_byte = write_marker_byte;
    marker->last_restart_interval = 0;
}

} // namespace D3DX

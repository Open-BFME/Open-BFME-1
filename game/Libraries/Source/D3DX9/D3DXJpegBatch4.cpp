// cl: /O2 /MD /Oa
// Reconstructed D3DX9 vendored libjpeg leaf functions (Batch 4).

namespace D3DX {

struct jpeg_common_struct;
struct jpeg_compress_struct;
struct jpeg_decompress_struct;

typedef unsigned char JSAMPLE;
typedef JSAMPLE* JSAMPROW;
typedef JSAMPROW* JSAMPARRAY;
typedef JSAMPARRAY* JSAMPIMAGE;
typedef unsigned int JDIMENSION;
typedef int (__stdcall *jpeg_marker_parser_method)(jpeg_decompress_struct* cinfo);

enum J_BUF_MODE {
    JBUF_PASS_THRU = 0,
    JBUF_SAVE_SOURCE = 1,
    JBUF_CRANK_DEST = 2,
    JBUF_SAVE_AND_PASS = 3
};

struct jpeg_error_mgr {
    void (__stdcall *error_exit)(jpeg_common_struct* cinfo);       // +0x00
    unsigned char pad04[0x0C];
    void (__stdcall *reset_error_mgr)(jpeg_common_struct* cinfo);   // +0x10
    int msg_code;                                                   // +0x14
    union {
        int i[8];
        char s[80];
    } msg_parm;                                                     // +0x18
};

struct jpeg_memory_mgr {
    void* (__stdcall *alloc_small)(jpeg_common_struct* cinfo, int pool_id, unsigned int sizeofobject); // +0x00
};

struct jpeg_destination_mgr {
    unsigned char* next_output_byte;                                // +0x00
    unsigned int free_in_buffer;                                    // +0x04
    void (__stdcall *init_destination)(jpeg_compress_struct* cinfo);// +0x08
    int (__stdcall *empty_output_buffer)(jpeg_compress_struct* cinfo); // +0x0C
    void (__stdcall *term_destination)(jpeg_compress_struct* cinfo);// +0x10
};

struct jpeg_comp_master {
    unsigned char pad00[0x0C];
    int call_pass_startup;                                          // +0x0C
};

struct jpeg_c_prep_controller {
    unsigned char pad00[0x30];
    JDIMENSION rows_to_go;                                          // +0x30
    int next_buf_row;                                               // +0x34
    int this_row_group;                                             // +0x38
    int next_buf_stop;                                              // +0x3C
};

struct jpeg_marker_writer {
    void (__stdcall *write_file_header)(jpeg_compress_struct* cinfo);  // +0x00
    void (__stdcall *write_frame_header)(jpeg_compress_struct* cinfo); // +0x04
    void (__stdcall *write_scan_header)(jpeg_compress_struct* cinfo);  // +0x08
    void (__stdcall *write_file_trailer)(jpeg_compress_struct* cinfo); // +0x0C
    void (__stdcall *write_tables_only)(jpeg_compress_struct* cinfo);  // +0x10
};

struct jpeg_compress_struct {
    jpeg_error_mgr* err;                                            // +0x00
    jpeg_memory_mgr* mem;                                           // +0x04
    unsigned char pad08[0x14 - 0x08];
    int global_state;                                               // +0x14
    jpeg_destination_mgr* dest;                                     // +0x18
    unsigned char pad1C[0x20 - 0x1C];
    JDIMENSION image_height;                                        // +0x20
    unsigned char pad24[0xF4 - 0x24];
    int max_v_samp_factor;                                          // +0xF4
    unsigned char padF8[0x154 - 0xF8];
    jpeg_comp_master* master;                                       // +0x154
    unsigned char pad158[0x15C - 0x158];
    jpeg_c_prep_controller* prep;                                   // +0x15C
    unsigned char pad160[0x164 - 0x160];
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

struct jpeg_upsampler {
    unsigned char pad00[0x5C];
    int next_row_out;                                               // +0x5C
    JDIMENSION rows_to_go;                                          // +0x60
};

struct jpeg_decompress_struct {
    jpeg_error_mgr* err;                                            // +0x00
    jpeg_memory_mgr* mem;                                           // +0x04
    unsigned char pad08[0x14 - 0x08];
    int global_state;                                               // +0x14
    unsigned char pad18[0x70 - 0x18];
    JDIMENSION output_width;                                        // +0x70
    JDIMENSION output_height;                                       // +0x74
    unsigned char pad78[0x13C - 0x78];
    int max_v_samp_factor;                                          // +0x13C
    unsigned char pad140[0x1B8 - 0x140];
    jpeg_input_controller* inputctl;                                // +0x1B8
    unsigned char pad1BC[0x1C8 - 0x1BC];
    jpeg_upsampler* upsample;                                       // +0x1C8
};

void __stdcall jinit_marker_writer(jpeg_compress_struct* cinfo);

void __stdcall pass_startup(jpeg_compress_struct* cinfo) {
    cinfo->master->call_pass_startup = 0;
    (*cinfo->marker->write_frame_header)(cinfo);
    (*cinfo->marker->write_scan_header)(cinfo);
}

void __stdcall write_marker_byte(jpeg_compress_struct* cinfo, int val) {
    jpeg_destination_mgr* dest = cinfo->dest;
    *dest->next_output_byte++ = (unsigned char)val;
    if (--dest->free_in_buffer == 0) {
        if (!(*dest->empty_output_buffer)(cinfo)) {
            cinfo->err->msg_code = 0x18;
            (*cinfo->err->error_exit)((jpeg_common_struct*)cinfo);
        }
    }
}

void __stdcall start_pass_upsample(jpeg_decompress_struct* cinfo) {
    jpeg_upsampler* upsample = cinfo->upsample;
    upsample->next_row_out = cinfo->max_v_samp_factor;
    upsample->rows_to_go = cinfo->output_height;
}

void __stdcall jpeg_write_tables(jpeg_compress_struct* cinfo) {
    if (cinfo->global_state != 100) {
        cinfo->err->msg_code = 0x14;
        cinfo->err->msg_parm.i[0] = cinfo->global_state;
        (*cinfo->err->error_exit)((jpeg_common_struct*)cinfo);
    }
    (*cinfo->err->reset_error_mgr)((jpeg_common_struct*)cinfo);
    (*cinfo->dest->init_destination)(cinfo);
    jinit_marker_writer(cinfo);
    (*cinfo->marker->write_tables_only)(cinfo);
    (*cinfo->dest->term_destination)(cinfo);
}

void __stdcall start_pass_prep(jpeg_compress_struct* cinfo, J_BUF_MODE pass_mode) {
    jpeg_c_prep_controller* prep = cinfo->prep;
    if (pass_mode != JBUF_PASS_THRU) {
        cinfo->err->msg_code = 4;
        (*cinfo->err->error_exit)((jpeg_common_struct*)cinfo);
    }
    prep->rows_to_go = cinfo->image_height;
    prep->next_buf_row = 0;
    prep->this_row_group = 0;
    prep->next_buf_stop = 2 * cinfo->max_v_samp_factor;
}

int __stdcall jpeg_input_complete(jpeg_decompress_struct* cinfo) {
    if (cinfo->global_state < 200 || cinfo->global_state > 210) {
        cinfo->err->msg_code = 0x14;
        cinfo->err->msg_parm.i[0] = cinfo->global_state;
        (*cinfo->err->error_exit)((jpeg_common_struct*)cinfo);
    }
    return cinfo->inputctl->eoi_reached;
}

int __stdcall jpeg_has_multiple_scans(jpeg_decompress_struct* cinfo) {
    if (cinfo->global_state < 202 || cinfo->global_state > 210) {
        cinfo->err->msg_code = 0x14;
        cinfo->err->msg_parm.i[0] = cinfo->global_state;
        (*cinfo->err->error_exit)((jpeg_common_struct*)cinfo);
    }
    return cinfo->inputctl->has_multiple_scans;
}

void __stdcall gray_rgb_convert(jpeg_decompress_struct* cinfo, JSAMPIMAGE input_buf, JDIMENSION input_row, JSAMPARRAY output_buf, int num_rows) {
    JDIMENSION num_cols = cinfo->output_width;
    while (--num_rows >= 0) {
        JSAMPROW inptr = input_buf[0][input_row++];
        JSAMPROW outptr = *output_buf++;
        for (JDIMENSION col = 0; col < num_cols; col++) {
            JSAMPLE g = inptr[col];
            outptr[0] = outptr[1] = outptr[2] = g;
            outptr += 3;
        }
    }
}

} // namespace D3DX

// cl: /O2 /MD
// Reconstructed D3DX9 vendored libjpeg leaf functions (Batch 2).

namespace D3DX {

struct jpeg_common_struct;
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
    unsigned char pad10[0x68 - 0x10];
    int trace_level;                                                // +0x68
    long num_warnings;                                              // +0x6C
};

struct jpeg_common_struct {
    jpeg_error_mgr* err;                                            // +0x00
};

struct jpeg_decomp_master {
    void (__stdcall *prepare_for_output_pass)(jpeg_decompress_struct* cinfo); // +0x00
    void (__stdcall *finish_output_pass)(jpeg_decompress_struct* cinfo);      // +0x04
    int is_dummy_pass;                                                        // +0x08
    int pass_number;                                                          // +0x0C
    unsigned char pad10[0x1C - 0x10];
};

struct jpeg_marker_reader {
    unsigned char pad00[0x0C];
    int saw_SOI;                                                    // +0x0C
    int saw_SOF;                                                    // +0x10
    unsigned char pad14[0x18 - 0x14];
    int next_restart_num;                                           // +0x18
    unsigned char pad1C[0xA4 - 0x1C];
    unsigned int discarded_bytes;                                   // +0xA4
};

struct jpeg_upsampler {
    unsigned char pad00[0x24];
    int spare_full;                                                 // +0x24
    unsigned char pad28[0x2C - 0x28];
    JDIMENSION out_row_width;                                       // +0x2C
};

struct jpeg_color_quantizer {
    unsigned char pad00[0x08];
    void (__stdcall *finish_pass)(jpeg_decompress_struct* cinfo);   // +0x08
};

struct jpeg_decompress_struct {
    jpeg_error_mgr* err;                                            // +0x00
    unsigned char pad04[0x54 - 0x04];
    int quantize_colors;                                            // +0x54
    unsigned char pad58[0x70 - 0x58];
    JDIMENSION output_width;                                        // +0x70
    JDIMENSION output_height;                                       // +0x74
    unsigned char pad78[0x94 - 0x78];
    int restart_interval;                                           // +0x94
    unsigned char pad98[0xDC - 0x98];
    int unread_marker;                                              // +0xDC
    unsigned char padE0[0x1A4 - 0xE0];
    int total_iMCU_rows;                                            // +0x1A4
    jpeg_decomp_master* master;                                     // +0x1A8
    unsigned char pad1AC[0x1BC - 0x1AC];
    jpeg_marker_reader* marker;                                     // +0x1BC
    unsigned char pad1C0[0x1C8 - 0x1C0];
    jpeg_upsampler* upsample;                                       // +0x1C8
    unsigned char pad1CC[0x1D0 - 0x1CC];
    jpeg_color_quantizer* cquantize;                                // +0x1D0
};

void __stdcall jcopy_sample_rows(JSAMPARRAY input_array, int source_row, JSAMPARRAY output_array, int dest_row, int num_rows, JDIMENSION num_cols);

void __stdcall start_pass_merged_upsample(jpeg_decompress_struct* cinfo) {
    jpeg_upsampler* upsample = cinfo->upsample;
    JDIMENSION width = cinfo->output_height;
    upsample->spare_full = 0;
    upsample->out_row_width = width;
}

void __stdcall finish_output_pass(jpeg_decompress_struct* cinfo) {
    jpeg_decomp_master* master = cinfo->master;
    if (cinfo->quantize_colors) {
        (*cinfo->cquantize->finish_pass)(cinfo);
    }
    master->pass_number++;
}

void __stdcall grayscale_convert(jpeg_decompress_struct* cinfo, JSAMPIMAGE input_buf, JDIMENSION input_row, JSAMPARRAY output_buf, int num_rows) {
    jcopy_sample_rows(input_buf[0], (int)input_row, output_buf, 0, num_rows, cinfo->output_width);
}

void __stdcall reset_marker_reader(jpeg_decompress_struct* cinfo) {
    jpeg_marker_reader* marker = cinfo->marker;
    cinfo->unread_marker = 0;
    cinfo->restart_interval = 0;
    cinfo->total_iMCU_rows = 0;
    marker->saw_SOI = 0;
    marker->saw_SOF = 0;
    marker->next_restart_num = 0;
    marker->discarded_bytes = 0;
}

void __stdcall emit_message(jpeg_common_struct* cinfo, int msg_level) {
    jpeg_error_mgr* err = cinfo->err;
    if (msg_level < 0) {
        if (err->num_warnings == 0 || err->trace_level >= 3) {
            (*err->output_message)(cinfo);
        }
        err->num_warnings++;
    } else {
        if (err->trace_level >= msg_level) {
            (*err->output_message)(cinfo);
        }
    }
}

int __stdcall jpeg_quality_scaling(int quality) {
    if (quality <= 0) {
        quality = 1;
    }
    if (quality > 100) {
        quality = 100;
    }
    if (quality < 50) {
        quality = 5000 / quality;
    } else {
        quality = 200 - quality * 2;
    }
    return quality;
}

} // namespace D3DX

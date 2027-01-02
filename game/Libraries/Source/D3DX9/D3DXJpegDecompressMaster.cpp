// cl: /O2 /MD /Ow
// D3DX9, DirectX 9.0 SDK Update (Summer 2003), obj\i386\jdmaster.obj.

#include <string.h>
#pragma intrinsic(memset, memcpy)

namespace D3DX {

struct jpeg_common_struct;
struct jpeg_decompress_struct;
struct jpeg_marker_struct;
struct jpeg_source_mgr;
struct jpeg_entropy_decoder;
struct jpeg_marker_reader;
struct JQUANT_TBL;
struct JHUFF_TBL;

typedef unsigned char JSAMPLE;
typedef JSAMPLE* JSAMPROW;
typedef JSAMPROW* JSAMPARRAY;
typedef unsigned int JDIMENSION;

enum J_BUF_MODE {
    JBUF_PASS_THRU = 0,
    JBUF_SAVE_SOURCE = 1,
    JBUF_CRANK_DEST = 2,
    JBUF_SAVE_AND_PASS = 3
};

enum {
    DCTSIZE = 8,
    MAXJSAMPLE = 255,
    CENTERJSAMPLE = 128,
    JPOOL_IMAGE = 1
};

enum {
    DSTATE_READY = 202,
    DSTATE_BUFIMAGE = 207
};

enum {
    JCS_UNKNOWN = 0,
    JCS_GRAYSCALE = 1,
    JCS_RGB = 2,
    JCS_YCbCr = 3,
    JCS_CMYK = 4,
    JCS_YCCK = 5
};

enum {
    JERR_ARITH_NOTIMPL = 1,
    JERR_BAD_STATE = 20,
    JERR_MODE_CHANGE = 46,
    JERR_NOTIMPL = 47,
    JERR_NOT_COMPILED = 48
};

struct jpeg_error_mgr {
    void (__stdcall *error_exit)(jpeg_common_struct* cinfo);         // +0x00
    void (__stdcall *emit_message)(jpeg_common_struct* cinfo, int msg_level); // +0x04
    unsigned char pad08[0x0C];
    int msg_code;                                                     // +0x14
    union {
        int i[8];
        char s[80];
    } msg_parm;                                                       // +0x18
};

struct jpeg_memory_mgr {
    void* (__stdcall *alloc_small)(jpeg_common_struct* cinfo, int pool_id, unsigned int sizeofobject); // +0x00
    unsigned char pad04[0x14];
    void (__stdcall *realize_virt_arrays)(jpeg_common_struct* cinfo); // +0x18
};

struct jpeg_progress_mgr {
    void (__stdcall *progress_monitor)(jpeg_common_struct* cinfo);    // +0x00
    long pass_counter;                                                // +0x04
    long pass_limit;                                                  // +0x08
    int completed_passes;                                             // +0x0C
    int total_passes;                                                 // +0x10
};

struct jpeg_component_info {
    int component_id;                                                 // +0x00
    int component_index;                                              // +0x04
    int h_samp_factor;                                                // +0x08
    int v_samp_factor;                                                // +0x0C
    int quant_tbl_no;                                                 // +0x10
    int dc_tbl_no;                                                    // +0x14
    int ac_tbl_no;                                                    // +0x18
    JDIMENSION width_in_blocks;                                       // +0x1C
    JDIMENSION height_in_blocks;                                      // +0x20
    int DCT_scaled_size;                                              // +0x24
    JDIMENSION downsampled_width;                                     // +0x28
    JDIMENSION downsampled_height;                                    // +0x2C
    unsigned char pad30[0x24];                                        // total 0x54
};

struct jpeg_decomp_master {
    void (__stdcall *prepare_for_output_pass)(jpeg_decompress_struct* cinfo); // +0x00
    void (__stdcall *finish_output_pass)(jpeg_decompress_struct* cinfo);      // +0x04
    int is_dummy_pass;                                                        // +0x08
};

struct jpeg_d_main_controller {
    void (__stdcall *start_pass)(jpeg_decompress_struct* cinfo, J_BUF_MODE pass_mode); // +0x00
};

struct jpeg_d_coef_controller {
    void (__stdcall *start_input_pass)(jpeg_decompress_struct* cinfo);  // +0x00
    int (__stdcall *consume_data)(jpeg_decompress_struct* cinfo);       // +0x04
    void (__stdcall *start_output_pass)(jpeg_decompress_struct* cinfo); // +0x08
};

struct jpeg_d_post_controller {
    void (__stdcall *start_pass)(jpeg_decompress_struct* cinfo, J_BUF_MODE pass_mode); // +0x00
};

struct jpeg_input_controller {
    int (__stdcall *consume_input)(jpeg_decompress_struct* cinfo);            // +0x00
    void (__stdcall *reset_input_controller)(jpeg_decompress_struct* cinfo);  // +0x04
    void (__stdcall *start_input_pass)(jpeg_decompress_struct* cinfo);        // +0x08
    void (__stdcall *finish_input_pass)(jpeg_decompress_struct* cinfo);       // +0x0C
    int has_multiple_scans;                                                   // +0x10
    int eoi_reached;                                                          // +0x14
};

struct jpeg_inverse_dct {
    void (__stdcall *start_pass)(jpeg_decompress_struct* cinfo);              // +0x00
};

struct jpeg_upsampler {
    void (__stdcall *start_pass)(jpeg_decompress_struct* cinfo);              // +0x00
};

struct jpeg_color_deconverter {
    void (__stdcall *start_pass)(jpeg_decompress_struct* cinfo);              // +0x00
};

struct jpeg_color_quantizer {
    void (__stdcall *start_pass)(jpeg_decompress_struct* cinfo, int is_pre_scan); // +0x00
    void (__stdcall *color_quantize)(jpeg_decompress_struct* cinfo, JSAMPARRAY input_buf, JSAMPARRAY output_buf, int num_rows); // +0x04
    void (__stdcall *finish_pass)(jpeg_decompress_struct* cinfo);                 // +0x08
    void (__stdcall *new_color_map)(jpeg_decompress_struct* cinfo);               // +0x0C
};

struct my_decomp_master {
    jpeg_decomp_master pub;                                           // +0x00
    int pass_number;                                                  // +0x0C
    int using_merged_upsample;                                        // +0x10
    jpeg_color_quantizer* quantizer_1pass;                            // +0x14
    jpeg_color_quantizer* quantizer_2pass;                            // +0x18
};

struct jpeg_decompress_struct {
    jpeg_error_mgr* err;                                              // +0x00
    jpeg_memory_mgr* mem;                                             // +0x04
    jpeg_progress_mgr* progress;                                      // +0x08
    void* client_data;                                                // +0x0C
    int is_decompressor;                                              // +0x10
    int global_state;                                                 // +0x14
    jpeg_source_mgr* src;                                             // +0x18
    JDIMENSION image_width;                                           // +0x1C
    JDIMENSION image_height;                                          // +0x20
    int num_components;                                               // +0x24
    int jpeg_color_space;                                             // +0x28
    int out_color_space;                                              // +0x2C
    unsigned int scale_num;                                           // +0x30
    unsigned int scale_denom;                                         // +0x34
    double output_gamma;                                              // +0x38
    int buffered_image;                                               // +0x40
    int raw_data_out;                                                 // +0x44
    int dct_method;                                                   // +0x48
    int do_fancy_upsampling;                                          // +0x4C
    int do_block_smoothing;                                           // +0x50
    int quantize_colors;                                              // +0x54
    int dither_mode;                                                  // +0x58
    int two_pass_quantize;                                            // +0x5C
    int desired_number_of_colors;                                     // +0x60
    int enable_1pass_quant;                                           // +0x64
    int enable_external_quant;                                        // +0x68
    int enable_2pass_quant;                                           // +0x6C
    JDIMENSION output_width;                                          // +0x70
    JDIMENSION output_height;                                         // +0x74
    int out_color_components;                                         // +0x78
    int output_components;                                            // +0x7C
    int rec_outbuf_height;                                            // +0x80
    int actual_number_of_colors;                                      // +0x84
    JSAMPARRAY colormap;                                              // +0x88
    JDIMENSION output_scanline;                                       // +0x8C
    unsigned char pad90[0x4C];
    jpeg_component_info* comp_info;                                   // +0xDC
    int progressive_mode;                                             // +0xE0
    int arith_code;                                                   // +0xE4
    unsigned char padE8[0x48];
    int CCIR601_sampling;                                             // +0x130
    jpeg_marker_struct* marker_list;                                  // +0x134
    int max_h_samp_factor;                                            // +0x138
    int max_v_samp_factor;                                            // +0x13C
    int min_DCT_scaled_size;                                          // +0x140
    JDIMENSION total_iMCU_rows;                                       // +0x144
    JSAMPLE* sample_range_limit;                                      // +0x148
    unsigned char pad14C[0x5C];
    jpeg_decomp_master* master;                                       // +0x1A8
    jpeg_d_main_controller* main;                                     // +0x1AC
    jpeg_d_coef_controller* coef;                                     // +0x1B0
    jpeg_d_post_controller* post;                                     // +0x1B4
    jpeg_input_controller* inputctl;                                  // +0x1B8
    jpeg_marker_reader* marker;                                       // +0x1BC
    jpeg_entropy_decoder* entropy;                                    // +0x1C0
    jpeg_inverse_dct* idct;                                           // +0x1C4
    jpeg_upsampler* upsample;                                         // +0x1C8
    jpeg_color_deconverter* cconvert;                                 // +0x1CC
    jpeg_color_quantizer* cquantize;                                  // +0x1D0
    unsigned char pad1D4[0x04];
};

long __stdcall jdiv_round_up(long a, long b);
void __stdcall finish_output_pass(jpeg_decompress_struct* cinfo);
void __stdcall jinit_d_main_controller(jpeg_decompress_struct* cinfo, int need_full_buffer);
void __stdcall jinit_d_coef_controller(jpeg_decompress_struct* cinfo, int need_full_buffer);
void __stdcall jinit_huff_decoder(jpeg_decompress_struct* cinfo);
void __stdcall jinit_phuff_decoder(jpeg_decompress_struct* cinfo);
void __stdcall jinit_inverse_dct(jpeg_decompress_struct* cinfo);
void __stdcall jinit_d_post_controller(jpeg_decompress_struct* cinfo, int need_full_buffer);
void __stdcall jinit_upsampler(jpeg_decompress_struct* cinfo);
void __stdcall jinit_color_deconverter(jpeg_decompress_struct* cinfo);
void __stdcall jinit_merged_upsampler(jpeg_decompress_struct* cinfo);

static int __stdcall use_merged_upsample(jpeg_decompress_struct* cinfo)
{
    if (cinfo->do_fancy_upsampling || cinfo->CCIR601_sampling ||
        cinfo->jpeg_color_space != JCS_YCbCr || cinfo->num_components != 3 ||
        cinfo->out_color_space != JCS_RGB || cinfo->out_color_components != 3 ||
        cinfo->comp_info[0].h_samp_factor != 2 ||
        cinfo->comp_info[1].h_samp_factor != 1 ||
        cinfo->comp_info[2].h_samp_factor != 1 ||
        cinfo->comp_info[0].v_samp_factor > 2 ||
        cinfo->comp_info[1].v_samp_factor != 1 ||
        cinfo->comp_info[2].v_samp_factor != 1 ||
        cinfo->comp_info[0].DCT_scaled_size != cinfo->min_DCT_scaled_size ||
        cinfo->comp_info[1].DCT_scaled_size != cinfo->min_DCT_scaled_size ||
        cinfo->comp_info[2].DCT_scaled_size != cinfo->min_DCT_scaled_size)
        return 0;
    return 1;
}

void __stdcall jpeg_calc_output_dimensions(jpeg_decompress_struct* cinfo)
{
    int ci;
    jpeg_component_info* compptr;

    if (cinfo->global_state != DSTATE_READY) {
        cinfo->err->msg_code = JERR_BAD_STATE;
        cinfo->err->msg_parm.i[0] = cinfo->global_state;
        (*cinfo->err->error_exit)((jpeg_common_struct*) cinfo);
    }

    if (cinfo->scale_num * 8 <= cinfo->scale_denom) {
        cinfo->output_width = (JDIMENSION) jdiv_round_up((long) cinfo->image_width, 8L);
        cinfo->output_height = (JDIMENSION) jdiv_round_up((long) cinfo->image_height, 8L);
        cinfo->min_DCT_scaled_size = 1;
    } else if (cinfo->scale_num * 4 <= cinfo->scale_denom) {
        cinfo->output_width = (JDIMENSION) jdiv_round_up((long) cinfo->image_width, 4L);
        cinfo->output_height = (JDIMENSION) jdiv_round_up((long) cinfo->image_height, 4L);
        cinfo->min_DCT_scaled_size = 2;
    } else if (cinfo->scale_num * 2 <= cinfo->scale_denom) {
        cinfo->output_width = (JDIMENSION) jdiv_round_up((long) cinfo->image_width, 2L);
        cinfo->output_height = (JDIMENSION) jdiv_round_up((long) cinfo->image_height, 2L);
        cinfo->min_DCT_scaled_size = 4;
    } else {
        cinfo->output_width = cinfo->image_width;
        cinfo->output_height = cinfo->image_height;
        cinfo->min_DCT_scaled_size = DCTSIZE;
    }

    for (ci = 0, compptr = cinfo->comp_info; ci < cinfo->num_components;
         ci++, compptr++) {
        int ssize = cinfo->min_DCT_scaled_size;
        while (ssize < DCTSIZE &&
               (compptr->h_samp_factor * ssize * 2 <=
                cinfo->max_h_samp_factor * cinfo->min_DCT_scaled_size) &&
               (compptr->v_samp_factor * ssize * 2 <=
                cinfo->max_v_samp_factor * cinfo->min_DCT_scaled_size)) {
            ssize = ssize * 2;
        }
        compptr->DCT_scaled_size = ssize;
    }

    for (ci = 0, compptr = cinfo->comp_info; ci < cinfo->num_components;
         ci++, compptr++) {
        compptr->downsampled_width = (JDIMENSION)
            jdiv_round_up((long) cinfo->image_width *
                          (long) (compptr->h_samp_factor * compptr->DCT_scaled_size),
                          (long) (cinfo->max_h_samp_factor * DCTSIZE));
        compptr->downsampled_height = (JDIMENSION)
            jdiv_round_up((long) cinfo->image_height *
                          (long) (compptr->v_samp_factor * compptr->DCT_scaled_size),
                          (long) (cinfo->max_v_samp_factor * DCTSIZE));
    }

    switch (cinfo->out_color_space) {
    case JCS_GRAYSCALE:
        cinfo->out_color_components = 1;
        break;
    case JCS_RGB:
    case JCS_YCbCr:
        cinfo->out_color_components = 3;
        break;
    case JCS_CMYK:
    case JCS_YCCK:
        cinfo->out_color_components = 4;
        break;
    default:
        cinfo->out_color_components = cinfo->num_components;
        break;
    }
    cinfo->output_components = (cinfo->quantize_colors ? 1 : cinfo->out_color_components);

    if (use_merged_upsample(cinfo))
        cinfo->rec_outbuf_height = cinfo->max_v_samp_factor;
    else
        cinfo->rec_outbuf_height = 1;
}

static void __stdcall prepare_range_limit_table(jpeg_decompress_struct* cinfo)
{
    JSAMPLE* table;
    int i;

    table = (JSAMPLE*) (*cinfo->mem->alloc_small)
        ((jpeg_common_struct*) cinfo, JPOOL_IMAGE,
         (5 * (MAXJSAMPLE + 1) + CENTERJSAMPLE) * sizeof(JSAMPLE));
    table += (MAXJSAMPLE + 1);
    cinfo->sample_range_limit = table;
    memset(table - (MAXJSAMPLE + 1), 0, (MAXJSAMPLE + 1) * sizeof(JSAMPLE));
    for (i = 0; i <= MAXJSAMPLE; i++)
        table[i] = (JSAMPLE) i;
    table += CENTERJSAMPLE;
    for (i = CENTERJSAMPLE; i < 2 * (MAXJSAMPLE + 1); i++)
        table[i] = MAXJSAMPLE;
    memset(table + (2 * (MAXJSAMPLE + 1)), 0,
           (2 * (MAXJSAMPLE + 1) - CENTERJSAMPLE) * sizeof(JSAMPLE));
    memcpy(table + (4 * (MAXJSAMPLE + 1) - CENTERJSAMPLE),
           cinfo->sample_range_limit, CENTERJSAMPLE * sizeof(JSAMPLE));
}

static void __stdcall master_selection(jpeg_decompress_struct* cinfo)
{
    my_decomp_master* master = (my_decomp_master*) cinfo->master;
    int use_c_buffer;

    jpeg_calc_output_dimensions(cinfo);
    prepare_range_limit_table(cinfo);

    master->pass_number = 0;
    master->using_merged_upsample = use_merged_upsample(cinfo);

    master->quantizer_1pass = 0;
    master->quantizer_2pass = 0;
    if (!cinfo->quantize_colors || !cinfo->buffered_image) {
        cinfo->enable_1pass_quant = 0;
        cinfo->enable_external_quant = 0;
        cinfo->enable_2pass_quant = 0;
    }

    if (cinfo->quantize_colors) {
        if (cinfo->raw_data_out) {
            cinfo->err->msg_code = JERR_NOTIMPL;
            (*cinfo->err->error_exit)((jpeg_common_struct*) cinfo);
        }
        if (cinfo->out_color_components != 3) {
            cinfo->enable_1pass_quant = 1;
            cinfo->enable_external_quant = 0;
            cinfo->enable_2pass_quant = 0;
            cinfo->colormap = 0;
        } else if (cinfo->colormap != 0) {
            cinfo->enable_external_quant = 1;
        } else if (cinfo->two_pass_quantize) {
            cinfo->enable_2pass_quant = 1;
        } else {
            cinfo->enable_1pass_quant = 1;
        }

        if (cinfo->enable_1pass_quant) {
            cinfo->err->msg_code = JERR_NOT_COMPILED;
            (*cinfo->err->error_exit)((jpeg_common_struct*) cinfo);
        }

        if (cinfo->enable_2pass_quant || cinfo->enable_external_quant) {
            cinfo->err->msg_code = JERR_NOT_COMPILED;
            (*cinfo->err->error_exit)((jpeg_common_struct*) cinfo);
        }
    }

    if (!cinfo->raw_data_out) {
        if (master->using_merged_upsample) {
            jinit_merged_upsampler(cinfo);
        } else {
            jinit_color_deconverter(cinfo);
            jinit_upsampler(cinfo);
        }
        jinit_d_post_controller(cinfo, cinfo->enable_2pass_quant);
    }
    jinit_inverse_dct(cinfo);
    if (cinfo->arith_code) {
        cinfo->err->msg_code = JERR_ARITH_NOTIMPL;
        (*cinfo->err->error_exit)((jpeg_common_struct*) cinfo);
    } else {
        if (cinfo->progressive_mode) {
            jinit_phuff_decoder(cinfo);
        } else {
            jinit_huff_decoder(cinfo);
        }
    }

    use_c_buffer = cinfo->inputctl->has_multiple_scans || cinfo->buffered_image;
    jinit_d_coef_controller(cinfo, use_c_buffer);

    if (!cinfo->raw_data_out)
        jinit_d_main_controller(cinfo, 0);

    (*cinfo->mem->realize_virt_arrays)((jpeg_common_struct*) cinfo);
    (*cinfo->inputctl->start_input_pass)(cinfo);

    if (cinfo->progress != 0 && !cinfo->buffered_image &&
        cinfo->inputctl->has_multiple_scans) {
        int nscans;
        if (cinfo->progressive_mode) {
            nscans = 2 + 3 * cinfo->num_components;
        } else {
            nscans = cinfo->num_components;
        }
        cinfo->progress->pass_counter = 0L;
        cinfo->progress->pass_limit = (long) cinfo->total_iMCU_rows * nscans;
        cinfo->progress->completed_passes = 0;
        cinfo->progress->total_passes = (cinfo->enable_2pass_quant ? 3 : 2);
        master->pass_number++;
    }
}

static void __stdcall prepare_for_output_pass(jpeg_decompress_struct* cinfo)
{
    my_decomp_master* master = (my_decomp_master*) cinfo->master;

    if (master->pub.is_dummy_pass) {
        cinfo->err->msg_code = JERR_NOT_COMPILED;
        (*cinfo->err->error_exit)((jpeg_common_struct*) cinfo);
    } else {
        if (cinfo->quantize_colors && cinfo->colormap == 0) {
            if (cinfo->two_pass_quantize && cinfo->enable_2pass_quant) {
                cinfo->cquantize = master->quantizer_2pass;
                master->pub.is_dummy_pass = 1;
            } else if (cinfo->enable_1pass_quant) {
                cinfo->cquantize = master->quantizer_1pass;
            } else {
                cinfo->err->msg_code = JERR_MODE_CHANGE;
                (*cinfo->err->error_exit)((jpeg_common_struct*) cinfo);
            }
        }
        (*cinfo->idct->start_pass)(cinfo);
        (*cinfo->coef->start_output_pass)(cinfo);
        if (!cinfo->raw_data_out) {
            if (!master->using_merged_upsample)
                (*cinfo->cconvert->start_pass)(cinfo);
            (*cinfo->upsample->start_pass)(cinfo);
            if (cinfo->quantize_colors)
                (*cinfo->cquantize->start_pass)(cinfo, master->pub.is_dummy_pass);
            (*cinfo->post->start_pass)(cinfo,
                (master->pub.is_dummy_pass ? JBUF_SAVE_AND_PASS : JBUF_PASS_THRU));
            (*cinfo->main->start_pass)(cinfo, JBUF_PASS_THRU);
        }
    }

    if (cinfo->progress != 0) {
        cinfo->progress->completed_passes = master->pass_number;
        cinfo->progress->total_passes = master->pass_number +
            (master->pub.is_dummy_pass ? 2 : 1);
        if (cinfo->buffered_image && !cinfo->inputctl->eoi_reached) {
            cinfo->progress->total_passes += (cinfo->enable_2pass_quant ? 2 : 1);
        }
    }
}

void __stdcall jpeg_new_colormap(jpeg_decompress_struct* cinfo)
{
    my_decomp_master* master = (my_decomp_master*) cinfo->master;

    if (cinfo->global_state != DSTATE_BUFIMAGE) {
        cinfo->err->msg_code = JERR_BAD_STATE;
        cinfo->err->msg_parm.i[0] = cinfo->global_state;
        (*cinfo->err->error_exit)((jpeg_common_struct*) cinfo);
    }

    if (cinfo->quantize_colors && cinfo->enable_external_quant &&
        cinfo->colormap != 0) {
        cinfo->cquantize = master->quantizer_2pass;
        (*cinfo->cquantize->new_color_map)(cinfo);
        master->pub.is_dummy_pass = 0;
    } else {
        cinfo->err->msg_code = JERR_MODE_CHANGE;
        (*cinfo->err->error_exit)((jpeg_common_struct*) cinfo);
    }
}

void __stdcall jinit_master_decompress(jpeg_decompress_struct* cinfo)
{
    my_decomp_master* master;

    master = (my_decomp_master*)
        (*cinfo->mem->alloc_small)((jpeg_common_struct*) cinfo, JPOOL_IMAGE,
                                   sizeof(my_decomp_master));
    cinfo->master = (jpeg_decomp_master*) master;
    master->pub.prepare_for_output_pass = prepare_for_output_pass;
    master->pub.finish_output_pass = finish_output_pass;
    master->pub.is_dummy_pass = 0;

    master_selection(cinfo);
}

} // namespace D3DX

// cl: /O2 /MD /Oa
// D3DX9, DirectX 9.0 SDK Update (Summer 2003), obj\i386\jdapimin.obj.

#include <string.h>
#pragma intrinsic(memset)

namespace D3DX {

struct jpeg_common_struct;
struct jpeg_decompress_struct;
struct jpeg_memory_mgr;
struct jpeg_progress_mgr;
struct jpeg_source_mgr;
struct JQUANT_TBL;
struct JHUFF_TBL;
struct jpeg_component_info;
struct jpeg_marker_struct;
struct jpeg_decomp_master;
struct jpeg_input_controller;

void __stdcall jinit_memory_mgr(jpeg_common_struct* cinfo);
void __stdcall jinit_marker_reader(jpeg_decompress_struct* cinfo);
void __stdcall jinit_input_controller(jpeg_decompress_struct* cinfo);
void __stdcall jpeg_abort(jpeg_common_struct* cinfo);

enum {
    JPEG_LIB_VERSION = 62,
    NUM_QUANT_TBLS = 4,
    NUM_HUFF_TBLS = 4
};

enum {
    DSTATE_START = 200,
    DSTATE_INHEADER = 201,
    DSTATE_READY = 202,
    DSTATE_PRELOAD = 203,
    DSTATE_PRESCAN = 204,
    DSTATE_SCANNING = 205,
    DSTATE_RAW_OK = 206,
    DSTATE_BUFIMAGE = 207,
    DSTATE_BUFPOST = 208,
    DSTATE_RDCOEFS = 209,
    DSTATE_STOPPING = 210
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
    JPEG_SUSPENDED = 0,
    JPEG_REACHED_SOS = 1,
    JPEG_REACHED_EOI = 2,
    JPEG_HEADER_OK = 1,
    JPEG_HEADER_TABLES_ONLY = 2
};

enum {
    JERR_BAD_LIB_VERSION = 12,
    JERR_BAD_STATE = 20,
    JERR_BAD_STRUCT_SIZE = 21,
    JERR_NO_IMAGE = 51,
    JERR_TOO_LITTLE_DATA = 67,
    JTRC_UNKNOWN_IDS = 111,
    JWRN_ADOBE_XFORM = 114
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

struct jpeg_component_info {
    int component_id;                                                 // +0x00
    unsigned char pad04[0x50];
};

struct jpeg_source_mgr {
    unsigned char pad00[0x08];
    void (__stdcall *init_source)(jpeg_decompress_struct* cinfo);     // +0x08
    unsigned char pad0C[0x0C];
    void (__stdcall *term_source)(jpeg_decompress_struct* cinfo);     // +0x18
};

struct jpeg_decomp_master {
    void (__stdcall *prepare_for_output_pass)(jpeg_decompress_struct* cinfo); // +0x00
    void (__stdcall *finish_output_pass)(jpeg_decompress_struct* cinfo);      // +0x04
};

struct jpeg_input_controller {
    int (__stdcall *consume_input)(jpeg_decompress_struct* cinfo);    // +0x00
    void (__stdcall *reset_input_controller)(jpeg_decompress_struct* cinfo); // +0x04
    void (__stdcall *start_input_pass)(jpeg_decompress_struct* cinfo);// +0x08
    void (__stdcall *finish_input_pass)(jpeg_decompress_struct* cinfo); // +0x0C
    int has_multiple_scans;                                           // +0x10
    int eoi_reached;                                                  // +0x14
};

struct jpeg_decompress_struct {
    jpeg_error_mgr* err;                                              // +0x00
    jpeg_memory_mgr* mem;                                             // +0x04
    jpeg_progress_mgr* progress;                                      // +0x08
    void* client_data;                                                // +0x0C
    int is_decompressor;                                              // +0x10
    int global_state;                                                 // +0x14
    jpeg_source_mgr* src;                                             // +0x18
    unsigned int image_width;                                         // +0x1C
    unsigned int image_height;                                        // +0x20
    int num_components;                                               // +0x24
    int jpeg_color_space;                                             // +0x28
    int out_color_space;                                              // +0x2C
    unsigned int scale_num;                                           // +0x30
    unsigned int scale_denom;                                         // +0x34
    // IEEE-754 double (64 bits); VC7.0 lowers 1.0 to two 32-bit integer stores.
    unsigned __int64 output_gamma_bits;                               // +0x38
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
    unsigned int output_width;                                        // +0x70
    unsigned int output_height;                                       // +0x74
    unsigned char pad78[0x10];
    unsigned char** colormap;                                         // +0x88
    unsigned int output_scanline;                                     // +0x8C
    unsigned char pad90[0x18];
    JQUANT_TBL* quant_tbl_ptrs[NUM_QUANT_TBLS];                       // +0xA8
    JHUFF_TBL* dc_huff_tbl_ptrs[NUM_HUFF_TBLS];                       // +0xB8
    JHUFF_TBL* ac_huff_tbl_ptrs[NUM_HUFF_TBLS];                       // +0xC8
    unsigned char padD8[0x04];
    jpeg_component_info* comp_info;                                   // +0xDC
    unsigned char padE0[0x3C];
    int saw_JFIF_marker;                                              // +0x11C
    unsigned char pad120[0x08];
    int saw_Adobe_marker;                                             // +0x128
    unsigned char Adobe_transform;                                    // +0x12C
    unsigned char pad12D[0x07];
    jpeg_marker_struct* marker_list;                                  // +0x134
    unsigned char pad138[0x70];
    jpeg_decomp_master* master;                                       // +0x1A8
    unsigned char pad1AC[0x0C];
    jpeg_input_controller* inputctl;                                  // +0x1B8
    unsigned char pad1BC[0x1C];                                       // total 0x1D8
};

void __stdcall jpeg_CreateDecompress(jpeg_decompress_struct* cinfo, int version, unsigned int structsize)
{
    int i;

    cinfo->mem = 0;
    if (version != JPEG_LIB_VERSION) {
        cinfo->err->msg_code = JERR_BAD_LIB_VERSION;
        cinfo->err->msg_parm.i[0] = JPEG_LIB_VERSION;
        cinfo->err->msg_parm.i[1] = version;
        (*cinfo->err->error_exit)((jpeg_common_struct*)cinfo);
    }
    if (structsize != sizeof(jpeg_decompress_struct)) {
        cinfo->err->msg_code = JERR_BAD_STRUCT_SIZE;
        cinfo->err->msg_parm.i[0] = (int)sizeof(jpeg_decompress_struct);
        cinfo->err->msg_parm.i[1] = (int)structsize;
        (*cinfo->err->error_exit)((jpeg_common_struct*)cinfo);
    }

    {
        jpeg_error_mgr* err = cinfo->err;
        void* client_data = cinfo->client_data;
        memset(cinfo, 0, sizeof(jpeg_decompress_struct));
        cinfo->err = err;
        cinfo->client_data = client_data;
    }
    cinfo->is_decompressor = 1;

    jinit_memory_mgr((jpeg_common_struct*)cinfo);

    cinfo->progress = 0;
    cinfo->src = 0;

    for (i = 0; i < NUM_QUANT_TBLS; i++)
        memset(&cinfo->quant_tbl_ptrs[i], 0, sizeof(JQUANT_TBL*));

    {
        JHUFF_TBL** ac = cinfo->ac_huff_tbl_ptrs;
        int n = NUM_HUFF_TBLS;
        do {
            ac[-NUM_HUFF_TBLS] = 0;
            *ac++ = 0;
        } while (--n);
    }

    cinfo->marker_list = 0;

    jinit_marker_reader(cinfo);
    jinit_input_controller(cinfo);

    cinfo->global_state = DSTATE_START;
}

static void __stdcall default_decompress_parms(jpeg_decompress_struct* cinfo)
{
    switch (cinfo->num_components) {
    case 1:
        cinfo->jpeg_color_space = JCS_GRAYSCALE;
        cinfo->out_color_space = JCS_GRAYSCALE;
        break;

    case 3:
        if (cinfo->saw_JFIF_marker) {
            cinfo->jpeg_color_space = JCS_YCbCr;
        } else if (cinfo->saw_Adobe_marker) {
            switch (cinfo->Adobe_transform) {
            case 0:
                cinfo->jpeg_color_space = JCS_RGB;
                break;
            case 1:
                cinfo->jpeg_color_space = JCS_YCbCr;
                break;
            default:
                cinfo->err->msg_code = JWRN_ADOBE_XFORM;
                cinfo->err->msg_parm.i[0] = cinfo->Adobe_transform;
                (*cinfo->err->emit_message)((jpeg_common_struct*)cinfo, -1);
                cinfo->jpeg_color_space = JCS_YCbCr;
                break;
            }
        } else {
            int cid0 = cinfo->comp_info[0].component_id;
            int cid1 = cinfo->comp_info[1].component_id;
            int cid2 = cinfo->comp_info[2].component_id;

            if (cid0 == 1 && cid1 == 2 && cid2 == 3) {
                cinfo->jpeg_color_space = JCS_YCbCr;
            } else if (cid0 == 82 && cid1 == 71 && cid2 == 66) {
                cinfo->jpeg_color_space = JCS_RGB;
            } else {
                cinfo->err->msg_parm.i[0] = cid0;
                cinfo->err->msg_parm.i[1] = cid1;
                cinfo->err->msg_parm.i[2] = cid2;
                cinfo->err->msg_code = JTRC_UNKNOWN_IDS;
                (*cinfo->err->emit_message)((jpeg_common_struct*)cinfo, 1);
                cinfo->jpeg_color_space = JCS_YCbCr;
            }
        }
        cinfo->out_color_space = JCS_RGB;
        break;

    case 4:
        if (cinfo->saw_Adobe_marker) {
            switch (cinfo->Adobe_transform) {
            case 0:
                cinfo->jpeg_color_space = JCS_CMYK;
                break;
            case 2:
                cinfo->jpeg_color_space = JCS_YCCK;
                break;
            default:
                cinfo->err->msg_code = JWRN_ADOBE_XFORM;
                cinfo->err->msg_parm.i[0] = cinfo->Adobe_transform;
                (*cinfo->err->emit_message)((jpeg_common_struct*)cinfo, -1);
                cinfo->jpeg_color_space = JCS_YCCK;
                break;
            }
        } else {
            cinfo->jpeg_color_space = JCS_CMYK;
        }
        cinfo->out_color_space = JCS_CMYK;
        break;

    default:
        cinfo->jpeg_color_space = JCS_UNKNOWN;
        cinfo->out_color_space = JCS_UNKNOWN;
        break;
    }

    cinfo->scale_num = 1;
    cinfo->scale_denom = 1;
    cinfo->output_gamma_bits = 0x3ff0000000000000ui64; // 1.0
    cinfo->buffered_image = 0;
    cinfo->raw_data_out = 0;
    cinfo->dct_method = 0;
    cinfo->do_fancy_upsampling = 1;
    cinfo->do_block_smoothing = 1;
    cinfo->quantize_colors = 0;
    cinfo->dither_mode = 2;
    cinfo->two_pass_quantize = 0;
    cinfo->desired_number_of_colors = 256;
    cinfo->colormap = 0;
    cinfo->enable_1pass_quant = 0;
    cinfo->enable_external_quant = 0;
    cinfo->enable_2pass_quant = 0;
}

int __stdcall jpeg_consume_input(jpeg_decompress_struct* cinfo)
{
    int retcode = JPEG_SUSPENDED;

    switch (cinfo->global_state) {
    case DSTATE_START:
        (*cinfo->inputctl->reset_input_controller)(cinfo);
        (*cinfo->src->init_source)(cinfo);
        cinfo->global_state = DSTATE_INHEADER;
    case DSTATE_INHEADER:
        retcode = (*cinfo->inputctl->consume_input)(cinfo);
        if (retcode == JPEG_REACHED_SOS) {
            default_decompress_parms(cinfo);
            cinfo->global_state = DSTATE_READY;
        }
        break;
    case DSTATE_READY:
        retcode = JPEG_REACHED_SOS;
        break;
    case DSTATE_PRELOAD:
    case DSTATE_PRESCAN:
    case DSTATE_SCANNING:
    case DSTATE_RAW_OK:
    case DSTATE_BUFIMAGE:
    case DSTATE_BUFPOST:
    case DSTATE_STOPPING:
        retcode = (*cinfo->inputctl->consume_input)(cinfo);
        break;
    default:
        cinfo->err->msg_code = JERR_BAD_STATE;
        cinfo->err->msg_parm.i[0] = cinfo->global_state;
        (*cinfo->err->error_exit)((jpeg_common_struct*)cinfo);
    }
    return retcode;
}

int __stdcall jpeg_finish_decompress(jpeg_decompress_struct* cinfo)
{
    if ((cinfo->global_state == DSTATE_SCANNING ||
         cinfo->global_state == DSTATE_RAW_OK) && !cinfo->buffered_image) {
        if (cinfo->output_scanline < cinfo->output_height) {
            cinfo->err->msg_code = JERR_TOO_LITTLE_DATA;
            (*cinfo->err->error_exit)((jpeg_common_struct*)cinfo);
        }
        (*cinfo->master->finish_output_pass)(cinfo);
        cinfo->global_state = DSTATE_STOPPING;
    } else if (cinfo->global_state == DSTATE_BUFIMAGE) {
        cinfo->global_state = DSTATE_STOPPING;
    } else if (cinfo->global_state != DSTATE_STOPPING) {
        cinfo->err->msg_code = JERR_BAD_STATE;
        cinfo->err->msg_parm.i[0] = cinfo->global_state;
        (*cinfo->err->error_exit)((jpeg_common_struct*)cinfo);
    }

    while (!cinfo->inputctl->eoi_reached) {
        if ((*cinfo->inputctl->consume_input)(cinfo) == JPEG_SUSPENDED)
            return 0;
    }

    (*cinfo->src->term_source)(cinfo);
    jpeg_abort((jpeg_common_struct*)cinfo);
    return 1;
}

int __stdcall jpeg_read_header(jpeg_decompress_struct* cinfo, int require_image)
{
    int retcode;

    if (cinfo->global_state != DSTATE_START &&
        cinfo->global_state != DSTATE_INHEADER) {
        cinfo->err->msg_code = JERR_BAD_STATE;
        cinfo->err->msg_parm.i[0] = cinfo->global_state;
        (*cinfo->err->error_exit)((jpeg_common_struct*)cinfo);
    }

    retcode = jpeg_consume_input(cinfo);

    switch (retcode) {
    case JPEG_REACHED_SOS:
        retcode = JPEG_HEADER_OK;
        break;
    case JPEG_REACHED_EOI:
        if (require_image) {
            cinfo->err->msg_code = JERR_NO_IMAGE;
            (*cinfo->err->error_exit)((jpeg_common_struct*)cinfo);
        }
        jpeg_abort((jpeg_common_struct*)cinfo);
        retcode = JPEG_HEADER_TABLES_ONLY;
        break;
    case JPEG_SUSPENDED:
        break;
    }

    return retcode;
}

} // namespace D3DX

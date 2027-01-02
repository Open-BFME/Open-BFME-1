// cl: /O2 /MD /Ow
// D3DX9, DirectX 9.0 SDK Update (Summer 2003), obj\i386\jdinput.obj.

#include <string.h>
#pragma intrinsic(memcpy)

namespace D3DX {

struct jpeg_common_struct;
struct jpeg_decompress_struct;

typedef unsigned char JSAMPLE;
typedef unsigned short UINT16;
typedef unsigned int JDIMENSION;

enum {
    DCTSIZE = 8,
    DCTSIZE2 = 64,
    NUM_QUANT_TBLS = 4,
    MAX_COMPONENTS = 10,
    MAX_COMPS_IN_SCAN = 4,
    MAX_SAMP_FACTOR = 4,
    D_MAX_BLOCKS_IN_MCU = 10,
    BITS_IN_JSAMPLE = 8,
    JPEG_MAX_DIMENSION = 65500,
    JPOOL_PERMANENT = 0,
    JPOOL_IMAGE = 1
};

enum {
    JPEG_SUSPENDED = 0,
    JPEG_REACHED_SOS = 1,
    JPEG_REACHED_EOI = 2
};

enum {
    JERR_BAD_MCU_SIZE = 13,
    JERR_BAD_PRECISION = 15,
    JERR_BAD_SAMPLING = 18,
    JERR_COMPONENT_COUNT = 26,
    JERR_EOI_EXPECTED = 35,
    JERR_IMAGE_TOO_BIG = 41,
    JERR_NO_QUANT_TABLE = 52,
    JERR_SOF_NO_SOS = 59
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
};

struct JQUANT_TBL {
    UINT16 quantval[DCTSIZE2];                                        // +0x00
    int sent_table;                                                   // +0x80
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
    int component_needed;                                             // +0x30
    int MCU_width;                                                    // +0x34
    int MCU_height;                                                   // +0x38
    int MCU_blocks;                                                   // +0x3C
    int MCU_sample_width;                                             // +0x40
    int last_col_width;                                               // +0x44
    int last_row_height;                                              // +0x48
    JQUANT_TBL* quant_table;                                          // +0x4C
    void* dct_table;                                                  // +0x50
};

struct jpeg_d_coef_controller {
    void (__stdcall *start_input_pass)(jpeg_decompress_struct* cinfo);  // +0x00
    int (__stdcall *consume_data)(jpeg_decompress_struct* cinfo);       // +0x04
};

struct jpeg_input_controller {
    int (__stdcall *consume_input)(jpeg_decompress_struct* cinfo);           // +0x00
    void (__stdcall *reset_input_controller)(jpeg_decompress_struct* cinfo); // +0x04
    void (__stdcall *start_input_pass)(jpeg_decompress_struct* cinfo);       // +0x08
    void (__stdcall *finish_input_pass)(jpeg_decompress_struct* cinfo);      // +0x0C
    int has_multiple_scans;                                                  // +0x10
    int eoi_reached;                                                         // +0x14
};

struct my_input_controller {
    jpeg_input_controller pub;                                        // +0x00
    int inheaders;                                                    // +0x18
};

struct jpeg_marker_reader {
    void (__stdcall *reset_marker_reader)(jpeg_decompress_struct* cinfo); // +0x00
    int (__stdcall *read_markers)(jpeg_decompress_struct* cinfo);         // +0x04
    void* read_restart_marker;                                            // +0x08
    int saw_SOI;                                                          // +0x0C
    int saw_SOF;                                                          // +0x10
};

struct jpeg_entropy_decoder {
    void (__stdcall *start_pass)(jpeg_decompress_struct* cinfo);      // +0x00
};

struct jpeg_decompress_struct {
    jpeg_error_mgr* err;                                              // +0x00
    jpeg_memory_mgr* mem;                                             // +0x04
    unsigned char pad08[0x14];
    JDIMENSION image_width;                                           // +0x1C
    JDIMENSION image_height;                                          // +0x20
    int num_components;                                               // +0x24
    unsigned char pad28[0x6C];
    int input_scan_number;                                            // +0x94
    unsigned char pad98[0x04];
    int output_scan_number;                                           // +0x9C
    unsigned char padA0[0x08];
    JQUANT_TBL* quant_tbl_ptrs[NUM_QUANT_TBLS];                       // +0xA8
    unsigned char padB8[0x20];
    int data_precision;                                               // +0xD8
    jpeg_component_info* comp_info;                                   // +0xDC
    int progressive_mode;                                             // +0xE0
    unsigned char padE4[0x54];
    int max_h_samp_factor;                                            // +0x138
    int max_v_samp_factor;                                            // +0x13C
    int min_DCT_scaled_size;                                          // +0x140
    JDIMENSION total_iMCU_rows;                                       // +0x144
    unsigned char pad148[0x04];
    int comps_in_scan;                                                // +0x14C
    jpeg_component_info* cur_comp_info[MAX_COMPS_IN_SCAN];            // +0x150
    JDIMENSION MCUs_per_row;                                          // +0x160
    JDIMENSION MCU_rows_in_scan;                                      // +0x164
    int blocks_in_MCU;                                                // +0x168
    int MCU_membership[D_MAX_BLOCKS_IN_MCU];                          // +0x16C
    unsigned char pad194[0x1C];
    jpeg_d_coef_controller* coef;                                     // +0x1B0
    unsigned char pad1B4[0x04];
    jpeg_input_controller* inputctl;                                  // +0x1B8
    jpeg_marker_reader* marker;                                       // +0x1BC
    jpeg_entropy_decoder* entropy;                                    // +0x1C0
};

long __stdcall jdiv_round_up(long a, long b);
void __stdcall reset_input_controller(jpeg_decompress_struct* cinfo);
void __stdcall finish_input_pass(jpeg_decompress_struct* cinfo);

static void __stdcall per_scan_setup(jpeg_decompress_struct* cinfo)
{
    int ci, mcublks, tmp;
    jpeg_component_info* compptr;

    if (cinfo->comps_in_scan == 1) {
        compptr = cinfo->cur_comp_info[0];
        cinfo->MCUs_per_row = compptr->width_in_blocks;
        cinfo->MCU_rows_in_scan = compptr->height_in_blocks;

        compptr->MCU_width = 1;
        compptr->MCU_height = 1;
        compptr->MCU_blocks = 1;
        compptr->MCU_sample_width = compptr->DCT_scaled_size;
        compptr->last_col_width = 1;
        tmp = (int) (compptr->height_in_blocks % compptr->v_samp_factor);
        if (tmp == 0) tmp = compptr->v_samp_factor;
        compptr->last_row_height = tmp;

        cinfo->blocks_in_MCU = 1;
        cinfo->MCU_membership[0] = 0;
    } else {
        if (cinfo->comps_in_scan <= 0 || cinfo->comps_in_scan > MAX_COMPS_IN_SCAN) {
            cinfo->err->msg_code = JERR_COMPONENT_COUNT;
            cinfo->err->msg_parm.i[0] = cinfo->comps_in_scan;
            cinfo->err->msg_parm.i[1] = MAX_COMPS_IN_SCAN;
            (*cinfo->err->error_exit)((jpeg_common_struct*) cinfo);
        }

        cinfo->MCUs_per_row = (JDIMENSION)
            jdiv_round_up((long) cinfo->image_width,
                          (long) (cinfo->max_h_samp_factor * DCTSIZE));
        cinfo->MCU_rows_in_scan = (JDIMENSION)
            jdiv_round_up((long) cinfo->image_height,
                          (long) (cinfo->max_v_samp_factor * DCTSIZE));

        cinfo->blocks_in_MCU = 0;

        for (ci = 0; ci < cinfo->comps_in_scan; ci++) {
            compptr = cinfo->cur_comp_info[ci];
            compptr->MCU_width = compptr->h_samp_factor;
            compptr->MCU_height = compptr->v_samp_factor;
            compptr->MCU_blocks = compptr->MCU_width * compptr->MCU_height;
            compptr->MCU_sample_width = compptr->MCU_width * compptr->DCT_scaled_size;
            tmp = (int) (compptr->width_in_blocks % compptr->MCU_width);
            if (tmp == 0) tmp = compptr->MCU_width;
            compptr->last_col_width = tmp;
            tmp = (int) (compptr->height_in_blocks % compptr->MCU_height);
            if (tmp == 0) tmp = compptr->MCU_height;
            compptr->last_row_height = tmp;

            mcublks = compptr->MCU_blocks;
            if (cinfo->blocks_in_MCU + mcublks > D_MAX_BLOCKS_IN_MCU) {
                cinfo->err->msg_code = JERR_BAD_MCU_SIZE;
                (*cinfo->err->error_exit)((jpeg_common_struct*) cinfo);
            }
            while (mcublks-- > 0) {
                cinfo->MCU_membership[cinfo->blocks_in_MCU++] = ci;
            }
        }
    }
}

static void __stdcall latch_quant_tables(jpeg_decompress_struct* cinfo)
{
    int ci, qtblno;
    jpeg_component_info* compptr;
    JQUANT_TBL* qtbl;

    for (ci = 0; ci < cinfo->comps_in_scan; ci++) {
        compptr = cinfo->cur_comp_info[ci];
        if (compptr->quant_table != 0)
            continue;
        qtblno = compptr->quant_tbl_no;
        if (qtblno < 0 || qtblno >= NUM_QUANT_TBLS ||
            cinfo->quant_tbl_ptrs[qtblno] == 0) {
            cinfo->err->msg_code = JERR_NO_QUANT_TABLE;
            cinfo->err->msg_parm.i[0] = qtblno;
            (*cinfo->err->error_exit)((jpeg_common_struct*) cinfo);
        }
        qtbl = (JQUANT_TBL*)
            (*cinfo->mem->alloc_small)((jpeg_common_struct*) cinfo, JPOOL_IMAGE,
                                       sizeof(JQUANT_TBL));
        memcpy(qtbl, cinfo->quant_tbl_ptrs[qtblno], sizeof(JQUANT_TBL));
        compptr->quant_table = qtbl;
    }
}

void __stdcall start_input_pass(jpeg_decompress_struct* cinfo)
{
    per_scan_setup(cinfo);
    latch_quant_tables(cinfo);
    (*cinfo->entropy->start_pass)(cinfo);
    (*cinfo->coef->start_input_pass)(cinfo);
    cinfo->inputctl->consume_input = cinfo->coef->consume_data;
}

} // namespace D3DX

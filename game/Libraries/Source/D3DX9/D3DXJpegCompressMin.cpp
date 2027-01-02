// cl: /O2 /MD /Oa
// D3DX9, DirectX 9.0 SDK Update (Summer 2003), obj\i386\jcapimin.obj.

#include <string.h>
#pragma intrinsic(memset)

namespace D3DX {

struct jpeg_common_struct;
struct jpeg_compress_struct;
struct jpeg_memory_mgr;
struct jpeg_progress_mgr;
struct jpeg_destination_mgr;
struct JQUANT_TBL;
struct JHUFF_TBL;
struct jpeg_component_info;
struct jpeg_scan_info;
struct jpeg_comp_master;
struct jpeg_c_main_controller;
struct jpeg_c_prep_controller;
struct jpeg_c_coef_controller;
struct jpeg_marker_writer;

void __stdcall jinit_memory_mgr(jpeg_common_struct* cinfo);
void __stdcall jpeg_abort(jpeg_common_struct* cinfo);

enum {
    JPEG_LIB_VERSION = 62,
    NUM_QUANT_TBLS = 4,
    NUM_HUFF_TBLS = 4
};

enum {
    CSTATE_START = 100,
    CSTATE_SCANNING = 101,
    CSTATE_RAW_OK = 102,
    CSTATE_WRCOEFS = 103
};

enum {
    JERR_BAD_LIB_VERSION = 12,
    JERR_BAD_STATE = 20,
    JERR_BAD_STRUCT_SIZE = 21,
    JERR_CANT_SUSPEND = 24,
    JERR_TOO_LITTLE_DATA = 67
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

struct jpeg_progress_mgr {
    void (__stdcall *progress_monitor)(jpeg_common_struct* cinfo);    // +0x00
    long pass_counter;                                                // +0x04
    long pass_limit;                                                  // +0x08
};

struct jpeg_destination_mgr {
    unsigned char pad00[0x10];
    void (__stdcall *term_destination)(jpeg_compress_struct* cinfo);  // +0x10
};

struct JQUANT_TBL {
    unsigned short quantval[64];                                      // +0x00
    int sent_table;                                                   // +0x80
};

struct JHUFF_TBL {
    unsigned char bits[17];                                           // +0x00
    unsigned char huffval[256];                                       // +0x11
    int sent_table;                                                   // +0x114
};

struct jpeg_comp_master {
    void (__stdcall *prepare_for_pass)(jpeg_compress_struct* cinfo);  // +0x00
    void (__stdcall *pass_startup)(jpeg_compress_struct* cinfo);      // +0x04
    void (__stdcall *finish_pass)(jpeg_compress_struct* cinfo);       // +0x08
    int call_pass_startup;                                            // +0x0C
    int is_last_pass;                                                 // +0x10
};

struct jpeg_c_coef_controller {
    unsigned char pad00[0x04];
    int (__stdcall *compress_data)(jpeg_compress_struct* cinfo, unsigned char*** input_buf); // +0x04
};

struct jpeg_marker_writer {
    unsigned char pad00[0x0C];
    void (__stdcall *write_file_trailer)(jpeg_compress_struct* cinfo); // +0x0C
    unsigned char pad10[0x04];
    void (__stdcall *write_marker_header)(jpeg_compress_struct* cinfo, int marker, unsigned int datalen); // +0x14
    void (__stdcall *write_marker_byte)(jpeg_compress_struct* cinfo, int val); // +0x18
};

struct jpeg_compress_struct {
    jpeg_error_mgr* err;                                              // +0x00
    jpeg_memory_mgr* mem;                                             // +0x04
    jpeg_progress_mgr* progress;                                      // +0x08
    void* client_data;                                                // +0x0C
    int is_decompressor;                                              // +0x10
    int global_state;                                                 // +0x14
    jpeg_destination_mgr* dest;                                       // +0x18
    unsigned int image_width;                                         // +0x1C
    unsigned int image_height;                                        // +0x20
    int input_components;                                             // +0x24
    int in_color_space;                                               // +0x28
    // IEEE-754 double (64 bits); VC7.0 lowers 1.0 to two 32-bit integer stores.
    unsigned __int64 input_gamma_bits;                                // +0x30
    int data_precision;                                               // +0x38
    int num_components;                                               // +0x3C
    int jpeg_color_space;                                             // +0x40
    jpeg_component_info* comp_info;                                   // +0x44
    JQUANT_TBL* quant_tbl_ptrs[NUM_QUANT_TBLS];                       // +0x48
    JHUFF_TBL* dc_huff_tbl_ptrs[NUM_HUFF_TBLS];                       // +0x58
    JHUFF_TBL* ac_huff_tbl_ptrs[NUM_HUFF_TBLS];                       // +0x68
    unsigned char pad78[0x70];
    unsigned int next_scanline;                                       // +0xE8
    unsigned char padEC[0x0C];
    unsigned int total_iMCU_rows;                                     // +0xF8
    unsigned char padFC[0x58];
    jpeg_comp_master* master;                                         // +0x154
    jpeg_c_main_controller* main;                                     // +0x158
    jpeg_c_prep_controller* prep;                                     // +0x15C
    jpeg_c_coef_controller* coef;                                     // +0x160
    jpeg_marker_writer* marker;                                       // +0x164
    unsigned char pad168[0x10];
    jpeg_scan_info* script_space;                                     // +0x178
    int script_space_size;                                            // +0x17C (total 0x180)
};

void __stdcall jpeg_CreateCompress(jpeg_compress_struct* cinfo, int version, unsigned int structsize)
{
    int i;

    cinfo->mem = 0;
    if (version != JPEG_LIB_VERSION) {
        cinfo->err->msg_code = JERR_BAD_LIB_VERSION;
        cinfo->err->msg_parm.i[0] = JPEG_LIB_VERSION;
        cinfo->err->msg_parm.i[1] = version;
        (*cinfo->err->error_exit)((jpeg_common_struct*)cinfo);
    }
    if (structsize != sizeof(jpeg_compress_struct)) {
        cinfo->err->msg_code = JERR_BAD_STRUCT_SIZE;
        cinfo->err->msg_parm.i[0] = (int)sizeof(jpeg_compress_struct);
        cinfo->err->msg_parm.i[1] = (int)structsize;
        (*cinfo->err->error_exit)((jpeg_common_struct*)cinfo);
    }

    {
        jpeg_error_mgr* err = cinfo->err;
        void* client_data = cinfo->client_data;
        memset(cinfo, 0, sizeof(jpeg_compress_struct));
        cinfo->err = err;
        cinfo->client_data = client_data;
    }
    cinfo->is_decompressor = 0;

    jinit_memory_mgr((jpeg_common_struct*)cinfo);

    cinfo->progress = 0;
    cinfo->dest = 0;
    cinfo->comp_info = 0;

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

    cinfo->script_space = 0;
    cinfo->input_gamma_bits = 0x3ff0000000000000ui64; // 1.0
    cinfo->global_state = CSTATE_START;
}

void __stdcall jpeg_suppress_tables(jpeg_compress_struct* cinfo, int suppress)
{
    int i;
    JQUANT_TBL* qtbl;
    JHUFF_TBL* htbl;

    for (i = 0; i < NUM_QUANT_TBLS; i++) {
        if ((qtbl = cinfo->quant_tbl_ptrs[i]) != 0)
            qtbl->sent_table = suppress;
    }

    for (i = 0; i < NUM_HUFF_TBLS; i++) {
        if ((htbl = cinfo->dc_huff_tbl_ptrs[i]) != 0)
            htbl->sent_table = suppress;
        if ((htbl = cinfo->ac_huff_tbl_ptrs[i]) != 0)
            htbl->sent_table = suppress;
    }
}

void __stdcall jpeg_finish_compress(jpeg_compress_struct* cinfo)
{
    unsigned int iMCU_row;

    if (cinfo->global_state == CSTATE_SCANNING ||
        cinfo->global_state == CSTATE_RAW_OK) {
        if (cinfo->next_scanline < cinfo->image_height) {
            cinfo->err->msg_code = JERR_TOO_LITTLE_DATA;
            (*cinfo->err->error_exit)((jpeg_common_struct*)cinfo);
        }
        (*cinfo->master->finish_pass)(cinfo);
    } else if (cinfo->global_state != CSTATE_WRCOEFS) {
        cinfo->err->msg_code = JERR_BAD_STATE;
        cinfo->err->msg_parm.i[0] = cinfo->global_state;
        (*cinfo->err->error_exit)((jpeg_common_struct*)cinfo);
    }

    while (!cinfo->master->is_last_pass) {
        (*cinfo->master->prepare_for_pass)(cinfo);
        for (iMCU_row = 0; iMCU_row < cinfo->total_iMCU_rows; iMCU_row++) {
            if (cinfo->progress != 0) {
                cinfo->progress->pass_counter = (long)iMCU_row;
                cinfo->progress->pass_limit = (long)cinfo->total_iMCU_rows;
                (*cinfo->progress->progress_monitor)((jpeg_common_struct*)cinfo);
            }
            if (!(*cinfo->coef->compress_data)(cinfo, (unsigned char***)0)) {
                cinfo->err->msg_code = JERR_CANT_SUSPEND;
                (*cinfo->err->error_exit)((jpeg_common_struct*)cinfo);
            }
        }
        (*cinfo->master->finish_pass)(cinfo);
    }

    (*cinfo->marker->write_file_trailer)(cinfo);
    (*cinfo->dest->term_destination)(cinfo);
    jpeg_abort((jpeg_common_struct*)cinfo);
}

void __stdcall jpeg_write_marker(jpeg_compress_struct* cinfo, int marker,
                                 const unsigned char* dataptr, unsigned int datalen)
{
    void (__stdcall *write_marker_byte)(jpeg_compress_struct* cinfo, int val);

    if (cinfo->next_scanline != 0 ||
        (cinfo->global_state != CSTATE_SCANNING &&
         cinfo->global_state != CSTATE_RAW_OK &&
         cinfo->global_state != CSTATE_WRCOEFS)) {
        cinfo->err->msg_code = JERR_BAD_STATE;
        cinfo->err->msg_parm.i[0] = cinfo->global_state;
        (*cinfo->err->error_exit)((jpeg_common_struct*)cinfo);
    }

    (*cinfo->marker->write_marker_header)(cinfo, marker, datalen);
    write_marker_byte = cinfo->marker->write_marker_byte;
    while (datalen--) {
        (*write_marker_byte)(cinfo, *dataptr);
        dataptr++;
    }
}

void __stdcall jpeg_write_m_header(jpeg_compress_struct* cinfo, int marker, unsigned int datalen)
{
    if (cinfo->next_scanline != 0 ||
        (cinfo->global_state != CSTATE_SCANNING &&
         cinfo->global_state != CSTATE_RAW_OK &&
         cinfo->global_state != CSTATE_WRCOEFS)) {
        cinfo->err->msg_code = JERR_BAD_STATE;
        cinfo->err->msg_parm.i[0] = cinfo->global_state;
        (*cinfo->err->error_exit)((jpeg_common_struct*)cinfo);
    }

    (*cinfo->marker->write_marker_header)(cinfo, marker, datalen);
}

} // namespace D3DX

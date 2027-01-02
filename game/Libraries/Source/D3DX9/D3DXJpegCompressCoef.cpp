// cl: /O2 /MD /Ow
// D3DX9, DirectX 9.0 SDK Update (Summer 2003), obj\i386\jccoefct.obj.

namespace D3DX {

struct jpeg_common_struct;
struct jpeg_compress_struct;
struct jvirt_barray_control;

typedef unsigned char JSAMPLE;
typedef JSAMPLE* JSAMPROW;
typedef JSAMPROW* JSAMPARRAY;
typedef JSAMPARRAY* JSAMPIMAGE;
typedef short JCOEF;
typedef JCOEF JBLOCK[64];
typedef JBLOCK* JBLOCKROW;
typedef JBLOCKROW* JBLOCKARRAY;
typedef unsigned int JDIMENSION;
typedef jvirt_barray_control* jvirt_barray_ptr;

enum J_BUF_MODE {
    JBUF_PASS_THRU = 0,
    JBUF_SAVE_SOURCE = 1,
    JBUF_CRANK_DEST = 2,
    JBUF_SAVE_AND_PASS = 3
};

enum {
    DCTSIZE = 8,
    MAX_COMPONENTS = 10,
    MAX_COMPS_IN_SCAN = 4,
    C_MAX_BLOCKS_IN_MCU = 10,
    JPOOL_IMAGE = 1,
    JERR_BAD_BUFFER_MODE = 4
};

struct jpeg_error_mgr {
    void (__stdcall *error_exit)(jpeg_common_struct* cinfo);         // +0x00
    unsigned char pad04[0x10];
    int msg_code;                                                     // +0x14
};

struct jpeg_memory_mgr {
    void* (__stdcall *alloc_small)(jpeg_common_struct* cinfo, int pool_id, unsigned int sizeofobject); // +0x00
    void* (__stdcall *alloc_large)(jpeg_common_struct* cinfo, int pool_id, unsigned int sizeofobject); // +0x04
    unsigned char pad08[0x0C];
    jvirt_barray_ptr (__stdcall *request_virt_barray)(jpeg_common_struct* cinfo, int pool_id, int pre_zero,
                                                      JDIMENSION blocksperrow, JDIMENSION numrows,
                                                      JDIMENSION maxaccess); // +0x14
    unsigned char pad18[0x08];
    JBLOCKARRAY (__stdcall *access_virt_barray)(jpeg_common_struct* cinfo, jvirt_barray_ptr ptr,
                                                JDIMENSION start_row, JDIMENSION num_rows,
                                                int writable); // +0x20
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
    void* quant_table;                                                // +0x4C
    void* dct_table;                                                  // +0x50
};

struct jpeg_c_coef_controller {
    void (__stdcall *start_pass)(jpeg_compress_struct* cinfo, J_BUF_MODE pass_mode); // +0x00
    int (__stdcall *compress_data)(jpeg_compress_struct* cinfo, JSAMPIMAGE input_buf); // +0x04
};

struct my_coef_controller {
    jpeg_c_coef_controller pub;                                       // +0x00
    JDIMENSION iMCU_row_num;                                          // +0x08
    JDIMENSION mcu_ctr;                                               // +0x0C
    int MCU_vert_offset;                                              // +0x10
    int MCU_rows_per_iMCU_row;                                        // +0x14
    JBLOCKROW MCU_buffer[C_MAX_BLOCKS_IN_MCU];                        // +0x18
    jvirt_barray_ptr whole_image[MAX_COMPONENTS];                     // +0x40
};

struct jpeg_forward_dct {
    void (__stdcall *start_pass)(jpeg_compress_struct* cinfo);        // +0x00
    void (__stdcall *forward_DCT)(jpeg_compress_struct* cinfo, jpeg_component_info* compptr,
                                  JSAMPARRAY sample_data, JBLOCKROW coef_blocks,
                                  JDIMENSION start_row, JDIMENSION start_col,
                                  JDIMENSION num_blocks);             // +0x04
};

struct jpeg_entropy_encoder {
    void (__stdcall *start_pass)(jpeg_compress_struct* cinfo, int gather_statistics); // +0x00
    int (__stdcall *encode_mcu)(jpeg_compress_struct* cinfo, JBLOCKROW* MCU_data); // +0x04
};

struct jpeg_compress_struct {
    jpeg_error_mgr* err;                                              // +0x00
    jpeg_memory_mgr* mem;                                             // +0x04
    unsigned char pad08[0x34];
    int num_components;                                               // +0x3C
    int jpeg_color_space;                                             // +0x40
    jpeg_component_info* comp_info;                                   // +0x44
    unsigned char pad48[0xB0];
    JDIMENSION total_iMCU_rows;                                       // +0xF8
    int comps_in_scan;                                                // +0xFC
    jpeg_component_info* cur_comp_info[MAX_COMPS_IN_SCAN];            // +0x100
    JDIMENSION MCUs_per_row;                                          // +0x110
    unsigned char pad114[0x4C];
    jpeg_c_coef_controller* coef;                                     // +0x160
    unsigned char pad164[0x0C];
    jpeg_forward_dct* fdct;                                           // +0x170
    jpeg_entropy_encoder* entropy;                                    // +0x174
};

long __stdcall jround_up(long a, long b);
void __stdcall jzero_far(void* target, unsigned int bytestozero);

static void __stdcall start_iMCU_row(jpeg_compress_struct* cinfo)
{
    my_coef_controller* coef = (my_coef_controller*) cinfo->coef;

    if (cinfo->comps_in_scan > 1) {
        coef->MCU_rows_per_iMCU_row = 1;
    } else {
        if (coef->iMCU_row_num < (cinfo->total_iMCU_rows - 1))
            coef->MCU_rows_per_iMCU_row = cinfo->cur_comp_info[0]->v_samp_factor;
        else
            coef->MCU_rows_per_iMCU_row = cinfo->cur_comp_info[0]->last_row_height;
    }

    coef->mcu_ctr = 0;
    coef->MCU_vert_offset = 0;
}

static int __stdcall compress_data(jpeg_compress_struct* cinfo, JSAMPIMAGE input_buf)
{
    my_coef_controller* coef = (my_coef_controller*) cinfo->coef;
    JDIMENSION MCU_col_num;
    JDIMENSION last_MCU_col = cinfo->MCUs_per_row - 1;
    JDIMENSION last_iMCU_row = cinfo->total_iMCU_rows - 1;
    int blkn, bi, ci, yindex, yoffset, blockcnt;
    JDIMENSION ypos, xpos;
    jpeg_component_info* compptr;

    for (yoffset = coef->MCU_vert_offset; yoffset < coef->MCU_rows_per_iMCU_row;
         yoffset++) {
        for (MCU_col_num = coef->mcu_ctr; MCU_col_num <= last_MCU_col;
             MCU_col_num++) {
            blkn = 0;
            for (ci = 0; ci < cinfo->comps_in_scan; ci++) {
                compptr = cinfo->cur_comp_info[ci];
                blockcnt = (MCU_col_num < last_MCU_col) ? compptr->MCU_width
                                                        : compptr->last_col_width;
                xpos = MCU_col_num * compptr->MCU_sample_width;
                ypos = yoffset * DCTSIZE;
                for (yindex = 0; yindex < compptr->MCU_height; yindex++) {
                    if (coef->iMCU_row_num < last_iMCU_row ||
                        yoffset + yindex < compptr->last_row_height) {
                        (*cinfo->fdct->forward_DCT)(cinfo, compptr,
                            input_buf[compptr->component_index],
                            coef->MCU_buffer[blkn],
                            ypos, xpos, (JDIMENSION) blockcnt);
                        if (blockcnt < compptr->MCU_width) {
                            jzero_far((void*) coef->MCU_buffer[blkn + blockcnt],
                                      (compptr->MCU_width - blockcnt) * sizeof(JBLOCK));
                            for (bi = blockcnt; bi < compptr->MCU_width; bi++) {
                                coef->MCU_buffer[blkn + bi][0][0] =
                                    coef->MCU_buffer[blkn + bi - 1][0][0];
                            }
                        }
                    } else {
                        jzero_far((void*) coef->MCU_buffer[blkn],
                                  compptr->MCU_width * sizeof(JBLOCK));
                        for (bi = 0; bi < compptr->MCU_width; bi++) {
                            coef->MCU_buffer[blkn + bi][0][0] =
                                coef->MCU_buffer[blkn - 1][0][0];
                        }
                    }
                    blkn += compptr->MCU_width;
                    ypos += DCTSIZE;
                }
            }
            if (! (*cinfo->entropy->encode_mcu)(cinfo, coef->MCU_buffer)) {
                coef->MCU_vert_offset = yoffset;
                coef->mcu_ctr = MCU_col_num;
                return 0;
            }
        }
        coef->mcu_ctr = 0;
    }
    coef->iMCU_row_num++;
    start_iMCU_row(cinfo);
    return 1;
}

static int __stdcall compress_output(jpeg_compress_struct* cinfo, JSAMPIMAGE input_buf)
{
    my_coef_controller* coef = (my_coef_controller*) cinfo->coef;
    JDIMENSION MCU_col_num;
    int blkn, ci, yindex, yoffset;
    JDIMENSION start_col;
    JBLOCKARRAY buffer[MAX_COMPS_IN_SCAN];
    JBLOCKROW buffer_ptr;
    jpeg_component_info* compptr;

    for (ci = 0; ci < cinfo->comps_in_scan; ci++) {
        compptr = cinfo->cur_comp_info[ci];
        buffer[ci] = (*cinfo->mem->access_virt_barray)
            ((jpeg_common_struct*) cinfo, coef->whole_image[compptr->component_index],
             coef->iMCU_row_num * compptr->v_samp_factor,
             (JDIMENSION) compptr->v_samp_factor, 0);
    }

    for (yoffset = coef->MCU_vert_offset; yoffset < coef->MCU_rows_per_iMCU_row;
         yoffset++) {
        for (MCU_col_num = coef->mcu_ctr; MCU_col_num < cinfo->MCUs_per_row;
             MCU_col_num++) {
            blkn = 0;
            for (ci = 0; ci < cinfo->comps_in_scan; ci++) {
                compptr = cinfo->cur_comp_info[ci];
                start_col = MCU_col_num * compptr->MCU_width;
                for (yindex = 0; yindex < compptr->MCU_height; yindex++) {
                    buffer_ptr = buffer[ci][yindex + yoffset] + start_col;
                    if (compptr->MCU_width > 0) {
                        JBLOCKROW* dst = &coef->MCU_buffer[blkn];
                        int n = compptr->MCU_width;
                        blkn += n;
                        do {
                            *dst++ = buffer_ptr++;
                        } while (--n != 0);
                    }
                }
            }
            if (! (*cinfo->entropy->encode_mcu)(cinfo, coef->MCU_buffer)) {
                coef->MCU_vert_offset = yoffset;
                coef->mcu_ctr = MCU_col_num;
                return 0;
            }
        }
        coef->mcu_ctr = 0;
    }
    coef->iMCU_row_num++;
    start_iMCU_row(cinfo);
    return 1;
}

static int __stdcall compress_first_pass(jpeg_compress_struct* cinfo, JSAMPIMAGE input_buf)
{
    my_coef_controller* coef = (my_coef_controller*) cinfo->coef;
    JDIMENSION last_iMCU_row = cinfo->total_iMCU_rows - 1;
    JDIMENSION blocks_across, MCUs_across, MCUindex;
    int bi, ci, h_samp_factor, block_row, block_rows, ndummy;
    JCOEF lastDC;
    jpeg_component_info* compptr;
    JBLOCKARRAY buffer;
    JBLOCKROW thisblockrow, lastblockrow;

    for (ci = 0, compptr = cinfo->comp_info; ci < cinfo->num_components;
         ci++, compptr++) {
        buffer = (*cinfo->mem->access_virt_barray)
            ((jpeg_common_struct*) cinfo, coef->whole_image[ci],
             coef->iMCU_row_num * compptr->v_samp_factor,
             (JDIMENSION) compptr->v_samp_factor, 1);
        if (coef->iMCU_row_num < last_iMCU_row) {
            block_rows = compptr->v_samp_factor;
        } else {
            block_rows = (int) (compptr->height_in_blocks % compptr->v_samp_factor);
            if (block_rows == 0) block_rows = compptr->v_samp_factor;
        }
        blocks_across = compptr->width_in_blocks;
        h_samp_factor = compptr->h_samp_factor;
        ndummy = (int) (blocks_across % h_samp_factor);
        if (ndummy > 0)
            ndummy = h_samp_factor - ndummy;

        for (block_row = 0; block_row < block_rows; block_row++) {
            thisblockrow = buffer[block_row];
            (*cinfo->fdct->forward_DCT)(cinfo, compptr,
                input_buf[ci], thisblockrow,
                (JDIMENSION) (block_row * DCTSIZE),
                (JDIMENSION) 0, blocks_across);
            if (ndummy > 0) {
                thisblockrow += blocks_across;
                jzero_far((void*) thisblockrow, ndummy * sizeof(JBLOCK));
                lastDC = thisblockrow[-1][0];
                for (bi = 0; bi < ndummy; bi++) {
                    thisblockrow[bi][0] = lastDC;
                }
            }
        }
        if (coef->iMCU_row_num == last_iMCU_row) {
            blocks_across += ndummy;
            MCUs_across = blocks_across / h_samp_factor;
            for (block_row = block_rows; block_row < compptr->v_samp_factor;
                 block_row++) {
                thisblockrow = buffer[block_row];
                lastblockrow = buffer[block_row - 1];
                jzero_far((void*) thisblockrow,
                          (unsigned int) blocks_across * sizeof(JBLOCK));
                for (MCUindex = 0; MCUindex < MCUs_across; MCUindex++) {
                    lastDC = lastblockrow[h_samp_factor - 1][0];
                    for (bi = 0; bi < h_samp_factor; bi++) {
                        thisblockrow[bi][0] = lastDC;
                    }
                    thisblockrow += h_samp_factor;
                    lastblockrow += h_samp_factor;
                }
            }
        }
    }
    return compress_output(cinfo, input_buf);
}

static void __stdcall start_pass_coef(jpeg_compress_struct* cinfo, J_BUF_MODE pass_mode)
{
    my_coef_controller* coef = (my_coef_controller*) cinfo->coef;

    coef->iMCU_row_num = 0;
    start_iMCU_row(cinfo);

    switch (pass_mode) {
    case JBUF_PASS_THRU:
        if (coef->whole_image[0] != 0) {
            cinfo->err->msg_code = JERR_BAD_BUFFER_MODE;
            (*cinfo->err->error_exit)((jpeg_common_struct*) cinfo);
        }
        coef->pub.compress_data = compress_data;
        break;
    case JBUF_SAVE_AND_PASS:
        if (coef->whole_image[0] == 0) {
            cinfo->err->msg_code = JERR_BAD_BUFFER_MODE;
            (*cinfo->err->error_exit)((jpeg_common_struct*) cinfo);
        }
        coef->pub.compress_data = compress_first_pass;
        break;
    case JBUF_CRANK_DEST:
        if (coef->whole_image[0] == 0) {
            cinfo->err->msg_code = JERR_BAD_BUFFER_MODE;
            (*cinfo->err->error_exit)((jpeg_common_struct*) cinfo);
        }
        coef->pub.compress_data = compress_output;
        break;
    default:
        cinfo->err->msg_code = JERR_BAD_BUFFER_MODE;
        (*cinfo->err->error_exit)((jpeg_common_struct*) cinfo);
        break;
    }
}

void __stdcall jinit_c_coef_controller(jpeg_compress_struct* cinfo, int need_full_buffer)
{
    my_coef_controller* coef;

    coef = (my_coef_controller*)
        (*cinfo->mem->alloc_small)((jpeg_common_struct*) cinfo, JPOOL_IMAGE,
                                   sizeof(my_coef_controller));
    cinfo->coef = (jpeg_c_coef_controller*) coef;
    coef->pub.start_pass = start_pass_coef;

    if (need_full_buffer) {
        int ci;
        jpeg_component_info* compptr;

        for (ci = 0, compptr = cinfo->comp_info; ci < cinfo->num_components;
             ci++, compptr++) {
            coef->whole_image[ci] = (*cinfo->mem->request_virt_barray)
                ((jpeg_common_struct*) cinfo, JPOOL_IMAGE, 0,
                 (JDIMENSION) jround_up((long) compptr->width_in_blocks,
                                        (long) compptr->h_samp_factor),
                 (JDIMENSION) jround_up((long) compptr->height_in_blocks,
                                        (long) compptr->v_samp_factor),
                 (JDIMENSION) compptr->v_samp_factor);
        }
    } else {
        JBLOCKROW buffer;
        int i;

        buffer = (JBLOCKROW)
            (*cinfo->mem->alloc_large)((jpeg_common_struct*) cinfo, JPOOL_IMAGE,
                                       C_MAX_BLOCKS_IN_MCU * sizeof(JBLOCK));
        for (i = 0; i < C_MAX_BLOCKS_IN_MCU; i++) {
            coef->MCU_buffer[i] = buffer + i;
        }
        coef->whole_image[0] = 0;
    }
}

} // namespace D3DX

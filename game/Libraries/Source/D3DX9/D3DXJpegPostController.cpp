// cl: /O2 /MD /Ow
// D3DX9, DirectX 9.0 SDK Update (Summer 2003), obj\i386\jdpostct.obj.
namespace D3DX {

struct jpeg_decompress_struct;
struct jpeg_common_struct;
enum J_BUF_MODE { JBUF_PASS_THRU, JBUF_SAVE_SOURCE, JBUF_CRANK_DEST, JBUF_SAVE_AND_PASS };

namespace {
enum { JPOOL_IMAGE = 1, JERR_BAD_BUFFER_MODE = 4 };

typedef void (__stdcall *PostProcess)(jpeg_decompress_struct*, unsigned char***,
    unsigned*, unsigned, unsigned char**, unsigned*, unsigned);

struct PostErrorManager {
    void (__stdcall *error_exit)(jpeg_common_struct*);
    unsigned char pad04[16];
    int msg_code;
};
struct PostMemoryManager {
    void* (__stdcall *alloc_small)(jpeg_common_struct*, int, unsigned);
    unsigned char pad04[4];
    unsigned char** (__stdcall *alloc_sarray)(jpeg_common_struct*, int, unsigned, unsigned);
    unsigned char pad0c[16];
    unsigned char** (__stdcall *access_virt_sarray)(jpeg_common_struct*, void*, unsigned,
                                                   unsigned, int);
};
struct PostController {
    void (__stdcall *start_pass)(jpeg_decompress_struct*, J_BUF_MODE);
    PostProcess post_process_data;
    void* whole_image;
    unsigned char** buffer;
    unsigned strip_height;
    unsigned starting_row;
    unsigned next_row;
};
struct PostUpsampler {
    unsigned char pad00[4];
    PostProcess upsample;
};
struct PostQuantizer {
    unsigned char pad00[4];
    void (__stdcall *color_quantize)(jpeg_decompress_struct*, unsigned char**,
                                      unsigned char**, int);
};
struct PostDecodeState {
    PostErrorManager* err;
    PostMemoryManager* mem;
    unsigned char pad08[0x4c];
    int quantize_colors;
    unsigned char pad58[0x18];
    unsigned output_width;
    unsigned output_height;
    int out_color_components;
    unsigned char pad7c[0xc0];
    int max_v_samp_factor;
    unsigned char pad140[0x74];
    PostController* post;
    unsigned char pad1b8[0x10];
    PostUpsampler* upsample;
    unsigned char pad1cc[4];
    PostQuantizer* cquantize;
};
}

static void __stdcall post_process_1pass(jpeg_decompress_struct* cinfo,
    unsigned char*** input_buf, unsigned* in_row_group_ctr, unsigned in_row_groups_avail,
    unsigned char** output_buf, unsigned* out_row_ctr, unsigned out_rows_avail)
{
    PostDecodeState* state = reinterpret_cast<PostDecodeState*>(cinfo);
    PostController* post = state->post;
    unsigned max_rows = out_rows_avail - *out_row_ctr;
    if (max_rows > post->strip_height)
        max_rows = post->strip_height;
    unsigned rows = 0;
    state->upsample->upsample(cinfo, input_buf, in_row_group_ctr, in_row_groups_avail,
                              post->buffer, &rows, max_rows);
    state->cquantize->color_quantize(cinfo, post->buffer, output_buf + *out_row_ctr, rows);
    *out_row_ctr += rows;
}

static void __stdcall start_pass_dpost(jpeg_decompress_struct* cinfo, J_BUF_MODE pass_mode)
{
    PostDecodeState* state = reinterpret_cast<PostDecodeState*>(cinfo);
    jpeg_common_struct* common = reinterpret_cast<jpeg_common_struct*>(cinfo);
    PostController* post = state->post;
    switch (pass_mode) {
    case JBUF_PASS_THRU:
        if (state->quantize_colors) {
            post->post_process_data = post_process_1pass;
            if (!post->buffer)
                post->buffer = state->mem->access_virt_sarray(common, post->whole_image,
                                                              0, post->strip_height, 1);
        } else {
            post->post_process_data = state->upsample->upsample;
        }
        break;
    default:
        state->err->msg_code = JERR_BAD_BUFFER_MODE;
        state->err->error_exit(common);
        break;
    }
    post->starting_row = post->next_row = 0;
}

void __stdcall jinit_d_post_controller(jpeg_decompress_struct* cinfo, int need_full_buffer)
{
    PostDecodeState* state = reinterpret_cast<PostDecodeState*>(cinfo);
    jpeg_common_struct* common = reinterpret_cast<jpeg_common_struct*>(cinfo);
    PostController* post = static_cast<PostController*>(
        state->mem->alloc_small(common, JPOOL_IMAGE, sizeof(PostController)));
    state->post = post;
    post->start_pass = start_pass_dpost;
    post->whole_image = 0;
    post->buffer = 0;
    if (state->quantize_colors) {
        post->strip_height = state->max_v_samp_factor;
        if (need_full_buffer) {
            state->err->msg_code = JERR_BAD_BUFFER_MODE;
            state->err->error_exit(common);
        } else {
            post->buffer = state->mem->alloc_sarray(common, JPOOL_IMAGE,
                state->output_width * state->out_color_components, post->strip_height);
        }
    }
}

} // namespace D3DX

// ?jpeg_idct_float@D3DX@@YGXPAUjpeg_decompress_struct@1@PAUjpeg_component_info@1@PAFPAPAEI@Z
// partial score=0.9895 date=2026-12-30
// cl: /O2 /MD
// D3DX9, DirectX 9.0 SDK Update (Summer 2003), obj\i386\jidctflt.obj.
namespace D3DX {

struct jpeg_decompress_struct {
    unsigned char pad00[0x148];
    unsigned char* sample_range_limit;
};
struct jpeg_component_info {
    unsigned char pad00[0x50];
    void* dct_table;
};

void __stdcall jpeg_idct_float(jpeg_decompress_struct* cinfo, jpeg_component_info* component,
    short* coefficients, unsigned char** output, unsigned int col)
{
    float v0, v1, v2, v3, v4, v5, v6, v7;
    float even0, even1, even2, even3;
    float rot5, rot10, rot11, rot12, rot13;
    short* in;
    float* q;
    float* w;
    unsigned char* out;
    unsigned char* range = cinfo->sample_range_limit + 128;
    int count;
    float work[64];

    in = coefficients;
    q = static_cast<float*>(component->dct_table);
    w = work;
    for (count = 8; count > 0; --count) {
        if (!in[8] && !in[16] && !in[24] && !in[32] &&
            !in[40] && !in[48] && !in[56]) {
            float dc = in[0] * q[0];
            w[0] = dc;
            w[8] = dc;
            w[16] = dc;
            w[24] = dc;
            w[32] = dc;
            w[40] = dc;
            w[48] = dc;
            w[56] = dc;
            ++in;
            ++q;
            ++w;
            continue;
        }
        v0 = in[0] * q[0];
        v1 = in[16] * q[16];
        v2 = in[32] * q[32];
        v3 = in[48] * q[48];
        even0 = v0 + v2;
        even1 = v0 - v2;
        even3 = v1 + v3;
        even2 = (v1 - v3) * 1.414213562f - even3;
        v0 = even0 + even3;
        v3 = even0 - even3;
        v1 = even1 + even2;
        v2 = even1 - even2;
        v4 = double(in[8]) * q[8];
        v5 = in[24] * q[24];
        v6 = in[40] * q[40];
        v7 = in[56] * q[56];
        rot13 = v6 + v5;
        rot10 = v6 - v5;
        rot11 = v4 + v7;
        rot12 = v4 - v7;
        v7 = rot11 + rot13;
        even1 = (rot11 - rot13) * 1.414213562f;
        rot5 = (rot10 + rot12) * 1.847759065f;
        even0 = rot12 * 1.082392200f - rot5;
        even2 = rot5 - rot10 * 2.613125930f;
        v6 = even2 - v7;
        v5 = even1 - v6;
        v4 = even0 + v5;
        w[0] = v0 + v7;
        w[56] = v0 - v7;
        w[8] = v1 + v6;
        w[48] = v1 - v6;
        w[16] = v2 + v5;
        w[40] = v2 - v5;
        w[32] = v3 + v4;
        w[24] = v3 - v4;
        ++in;
        ++q;
        ++w;
    }

    // The reference is fully unrolled across the eight output rows.
    w = work;
#define INVERSE_ROW(row) \
    { \
        out = output[row] + col; \
        even0 = w[0] + w[4]; \
        even1 = w[0] - w[4]; \
        even3 = w[2] + w[6]; \
        even2 = (w[2] - w[6]) * 1.414213562f - even3; \
        v0 = even0 + even3; \
        v3 = even0 - even3; \
        v1 = even1 + even2; \
        v2 = even1 - even2; \
        rot13 = w[5] + w[3]; \
        rot10 = w[5] - w[3]; \
        rot11 = w[1] + w[7]; \
        rot12 = w[1] - w[7]; \
        v7 = rot11 + rot13; \
        even1 = (rot11 - rot13) * 1.414213562f; \
        rot5 = (rot10 + rot12) * 1.847759065f; \
        even0 = rot12 * 1.082392200f - rot5; \
        even2 = rot5 - rot10 * 2.613125930f; \
        v6 = even2 - v7; \
        v5 = even1 - v6; \
        v4 = even0 + v5; \
        out[0] = range[((int(v0 + v7) + 4) >> 3) & 1023]; \
        out[7] = range[((int(v0 - v7) + 4) >> 3) & 1023]; \
        out[1] = range[((int(v1 + v6) + 4) >> 3) & 1023]; \
        out[6] = range[((int(v1 - v6) + 4) >> 3) & 1023]; \
        out[2] = range[((int(v2 + v5) + 4) >> 3) & 1023]; \
        out[5] = range[((int(v2 - v5) + 4) >> 3) & 1023]; \
        out[4] = range[((int(v3 + v4) + 4) >> 3) & 1023]; \
        out[3] = range[((int(v3 - v4) + 4) >> 3) & 1023]; \
        w += 8; \
    }
    INVERSE_ROW(0)
    INVERSE_ROW(1)
    INVERSE_ROW(2)
    INVERSE_ROW(3)
    INVERSE_ROW(4)
    INVERSE_ROW(5)
    INVERSE_ROW(6)
    INVERSE_ROW(7)
#undef INVERSE_ROW
}
} // namespace D3DX

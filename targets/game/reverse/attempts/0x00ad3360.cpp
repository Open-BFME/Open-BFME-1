// ?jpeg_idct_4x4@D3DX@@YGXPAUjpeg_decompress_struct@1@PAUjpeg_component_info@1@PAFPAPAEI@Z
// partial score=0.8163 date=2026-12-30
// cl: /O2 /MD /Oa
// D3DX9, DirectX 9.0 SDK Update (Summer 2003), obj\i386\jidctred.obj.
namespace D3DX {
struct jpeg_decompress_struct;
struct jpeg_component_info;
namespace {
struct ComponentPrefix {
    unsigned char pad00[0x50];
    short* dctTable;
};
struct DecompressPrefix {
    unsigned char pad00[0x148];
    unsigned char* rangeLimit;
};
}

void __stdcall jpeg_idct_1x1(jpeg_decompress_struct* cinfo, jpeg_component_info* component,
                              short* coef, unsigned char** output, unsigned int column)
{
    short* quant = reinterpret_cast<ComponentPrefix*>(component)->dctTable;
    int dc = (coef[0] * quant[0] + 4) >> 3;
    unsigned char* range = reinterpret_cast<DecompressPrefix*>(cinfo)->rangeLimit + 128;
    output[0][column] = range[dc & 1023];
}

void __stdcall jpeg_idct_2x2(jpeg_decompress_struct* cinfo, jpeg_component_info* component,
                              short* coef, unsigned char** output, unsigned int column)
{
    int even, odd;
    short* in;
    short* quant;
    int* w;
    unsigned char* dst;
    unsigned char* range = reinterpret_cast<DecompressPrefix*>(cinfo)->rangeLimit + 128;
    int count;
    int scratch[16];

    in = coef;
    quant = reinterpret_cast<ComponentPrefix*>(component)->dctTable;
    w = scratch;
    count = 8;
    do {
        if (count == 6 || count == 4 || count == 2)
            goto advance;
        if (!in[8] && !in[24] && !in[40] && !in[56]) {
            int dc = in[0] * quant[0] * 4;
            w[0] = dc;
            w[8] = dc;
            goto advance;
        }
        even = in[0] * quant[0] * 32768;
        // Keep the low 32 bits of the fixed-point sum before descaling.
        odd = in[40] * quant[40] * 6967
            + in[56] * quant[56] * -5906
            + in[24] * quant[24] * -10426
            + unsigned(in[8] * quant[8]) * 29692;
        w[0] = (even + odd + 4096) >> 13;
        w[8] = (even - odd + 4096) >> 13;
    advance:
        ++in;
        ++quant;
        ++w;
    } while (--count > 0);

    w = scratch;
    count = 0;
    do {
        dst = output[count] + column;
        if (!w[1] && !w[3] && !w[5] && !w[7]) {
            unsigned char dc = range[((w[0] + 16) >> 5) & 1023];
            dst[0] = dc;
            dst[1] = dc;
            w += 8;
            continue;
        }
        even = w[0] * 32768;
        odd = w[7] * -5906 + w[5] * 6967 - w[3] * 10426 + w[1] * 29692;
        dst[0] = range[((even + odd + 524288) >> 20) & 1023];
        dst[1] = range[((even - odd + 524288) >> 20) & 1023];
        w += 8;
    } while (++count < 2);
}

void __stdcall jpeg_idct_4x4(jpeg_decompress_struct* cinfo, jpeg_component_info* component,
                              short* coef, unsigned char** output, unsigned int column)
{
    int tmp0, tmp2, tmp10, tmp12;
    int z1, z2, z3, z4;
    short* in;
    short* quant;
    int* w;
    unsigned char* dst;
    unsigned char* range = reinterpret_cast<DecompressPrefix*>(cinfo)->rangeLimit + 128;
    int count;
    int scratch[32];

    in = coef;
    quant = reinterpret_cast<ComponentPrefix*>(component)->dctTable;
    w = scratch;
    for (count = 8; count > 0; ++in, ++quant, ++w, --count) {
        if (count == 4)
            continue;
        if (!in[8] && !in[16] && !in[24] && !in[40] && !in[48] && !in[56]) {
            int dc = in[0] * quant[0] * 4;
            w[0] = dc;
            w[8] = dc;
            w[16] = dc;
            w[24] = dc;
            continue;
        }

        tmp0 = in[0] * quant[0] * 16384;
        z2 = in[16] * quant[16];
        z3 = in[48] * quant[48];
        tmp2 = z2 * 15137 + z3 * -6270;
        tmp10 = tmp0 + tmp2;
        tmp12 = tmp0 - tmp2;

        z1 = in[56] * quant[56];
        z2 = in[40] * quant[40];
        z3 = in[24] * quant[24];
        z4 = in[8] * quant[8];
        tmp0 = z1 * -1730 + z2 * 11893 + z3 * -17799 + z4 * 8697;
        tmp2 = z1 * -4176 + z2 * -4926 + z3 * 7373 + z4 * 20995;

        w[0] = (tmp10 + tmp2 + 2048) >> 12;
        w[24] = (tmp10 - tmp2 + 2048) >> 12;
        w[8] = (tmp12 + tmp0 + 2048) >> 12;
        w[16] = (tmp12 - tmp0 + 2048) >> 12;
    }

    w = scratch;
    {
        dst = output[0] + column;
        if (!w[1] && !w[2] && !w[3] && !w[5] && !w[6] && !w[7]) {
            unsigned char dc = range[((w[0] + 16) >> 5) & 1023];
            dst[0] = dc;
            dst[1] = dc;
            dst[2] = dc;
            dst[3] = dc;
        } else {

        tmp0 = w[0] * 16384;
        z2 = w[2];
        z3 = w[6];
        tmp2 = z2 * 15137 + z3 * -6270;
        tmp10 = tmp0 + tmp2;
        tmp12 = tmp0 - tmp2;

        z1 = w[7];
        z2 = w[5];
        z3 = w[3];
        z4 = w[1];
        tmp0 = unsigned(z1) * -1730 + z2 * 11893 + z3 * -17799 + z4 * 8697;
        tmp2 = unsigned(z1) * -4176 + z2 * -4926 + z3 * 7373 + z4 * 20995;

        dst[0] = range[((tmp10 + tmp2 + 262144) >> 19) & 1023];
        dst[3] = range[((tmp10 - tmp2 + 262144) >> 19) & 1023];
        dst[1] = range[((tmp12 + tmp0 + 262144) >> 19) & 1023];
        dst[2] = range[((tmp12 - tmp0 + 262144) >> 19) & 1023];
        }
        w += 8;
    }
    {
        dst = output[1] + column;
        int v6 = w[6];
        int v7 = w[7];
        if (!w[1] && !w[2] && !w[3] && !w[5] && !v6 && !v7) {
            unsigned char dc = range[((w[0] + 16) >> 5) & 1023];
            dst[0] = dc;
            dst[1] = dc;
            dst[2] = dc;
            dst[3] = dc;
        } else {

        tmp0 = w[0] * 16384;
        z2 = w[2];
        z3 = v6;
        tmp2 = z2 * 15137 + z3 * -6270;
        tmp10 = tmp0 + tmp2;
        tmp12 = tmp0 - tmp2;

        z1 = v7;
        z2 = w[5];
        z3 = w[3];
        z4 = w[1];
        tmp0 = unsigned(z1) * -1730 + z2 * 11893 + z3 * -17799 + z4 * 8697;
        tmp2 = unsigned(z1) * -4176 + z2 * -4926 + z3 * 7373 + z4 * 20995;

        dst[0] = range[((tmp10 + tmp2 + 262144) >> 19) & 1023];
        dst[3] = range[((tmp10 - tmp2 + 262144) >> 19) & 1023];
        dst[1] = range[((tmp12 + tmp0 + 262144) >> 19) & 1023];
        dst[2] = range[((tmp12 - tmp0 + 262144) >> 19) & 1023];
        }
        w += 8;
    }
    {
        dst = output[2] + column;
        int v3 = w[3];
        if (!w[1] && !w[2] && !v3 && !w[5] && !w[6] && !w[7]) {
            unsigned char dc = range[((w[0] + 16) >> 5) & 1023];
            dst[0] = dc;
            dst[1] = dc;
            dst[2] = dc;
            dst[3] = dc;
        } else {

        tmp0 = w[0] * 16384;
        z2 = w[2];
        z3 = w[6];
        tmp2 = z2 * 15137 + z3 * -6270;
        tmp10 = tmp0 + tmp2;
        tmp12 = tmp0 - tmp2;

        z1 = w[7];
        z2 = w[5];
        z3 = v3;
        z4 = w[1];
        tmp0 = unsigned(z1) * -1730 + z2 * 11893 + z3 * -17799 + z4 * 8697;
        tmp2 = unsigned(z1) * -4176 + z2 * -4926 + z3 * 7373 + z4 * 20995;

        dst[0] = range[((tmp10 + tmp2 + 262144) >> 19) & 1023];
        dst[3] = range[((tmp10 - tmp2 + 262144) >> 19) & 1023];
        dst[1] = range[((tmp12 + tmp0 + 262144) >> 19) & 1023];
        dst[2] = range[((tmp12 - tmp0 + 262144) >> 19) & 1023];
        }
        w += 8;
    }
    {
        dst = output[3] + column;
        int v3 = w[3];
        if (!w[1] && !w[2] && !v3 && !w[5] && !w[6] && !w[7]) {
            unsigned char dc = range[((w[0] + 16) >> 5) & 1023];
            dst[0] = dc;
            dst[1] = dc;
            dst[2] = dc;
            dst[3] = dc;
        } else {

        tmp0 = w[0] * 16384;
        z2 = w[2];
        z3 = w[6];
        tmp2 = z2 * 15137 + z3 * -6270;
        tmp10 = tmp0 + tmp2;
        tmp12 = tmp0 - tmp2;

        z1 = w[7];
        z2 = w[5];
        z3 = v3;
        z4 = w[1];
        tmp0 = unsigned(z1) * -1730 + z2 * 11893 + z3 * -17799 + z4 * 8697;
        tmp2 = unsigned(z1) * -4176 + z2 * -4926 + z3 * 7373 + z4 * 20995;

        dst[0] = range[((tmp10 + tmp2 + 262144) >> 19) & 1023];
        dst[3] = range[((tmp10 - tmp2 + 262144) >> 19) & 1023];
        dst[1] = range[((tmp12 + tmp0 + 262144) >> 19) & 1023];
        dst[2] = range[((tmp12 - tmp0 + 262144) >> 19) & 1023];
        }
        w += 8;
    }
}

} // namespace D3DX

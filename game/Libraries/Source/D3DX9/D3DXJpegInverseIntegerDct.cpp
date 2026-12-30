// cl: /O2 /MD /Oa
// D3DX9, DirectX 9.0 SDK Update (Summer 2003), obj\i386\jidctint.obj.
extern "C" void* __cdecl memcpy(void*, const void*, unsigned int);
#pragma intrinsic(memcpy)

namespace D3DX {
struct jpeg_decompress_struct;
struct jpeg_component_info;

// Dequantize and inverse transform one 8x8 JPEG block using 13-bit fixed-point
// constants. Preserve two extra bits between the column and row passes.
// The output rows are separate from the coefficients and decoder tables.
void __stdcall jpeg_idct_islow(jpeg_decompress_struct* cinfo,
    jpeg_component_info* component, short* coefficients,
    unsigned char** rows, unsigned int column)
{
    int a, b, c, d, even0, even1, even2, even3;
    int z1, z2, z3, z4, z5;
    short* input;
    short* multiplier;
    int* work;
    unsigned char* output;
    // The decoder owns the precomputed clamping table. Its midpoint
    // applies the 128 level shift to the signed result.
    unsigned char* limit;
    memcpy(&limit, reinterpret_cast<const unsigned char*>(cinfo) + 0x148, sizeof(limit));
    limit += 128;
    int count;
    int workspace[64];

    // Each quantization factor corresponds to one signed coefficient.
    input = coefficients;
    memcpy(&multiplier, reinterpret_cast<const unsigned char*>(component) + 0x50, sizeof(multiplier));
    work = workspace;
    // Columns with only a DC term need no butterfly.
    for (count = 8; count > 0; --count) {
        if (input[8] == 0 && input[16] == 0 && input[24] == 0 &&
            input[32] == 0 && input[40] == 0 && input[48] == 0 && input[56] == 0) {
            int dc = (input[0] * multiplier[0]) * 4;
            work[0] = dc;
            work[8] = dc;
            work[16] = dc;
            work[24] = dc;
            work[32] = dc;
            work[40] = dc;
            work[48] = dc;
            work[56] = dc;
            ++input;
            ++multiplier;
            ++work;
            continue;
        }

        z2 = input[16] * multiplier[16];
        z3 = input[48] * multiplier[48];
        z1 = (z2 + z3) * 4433;
        c = z1 - z3 * 15137;
        d = z1 + z2 * 6270;

        z2 = input[0] * multiplier[0];
        z3 = input[32] * multiplier[32];
        a = (z2 + z3) * 8192;
        b = (z2 - z3) * 8192;
        even0 = a + d;
        even3 = a - d;
        even1 = b + c;
        even2 = b - c;

        a = input[56] * multiplier[56];
        b = input[40] * multiplier[40];
        c = input[24] * multiplier[24];
        d = input[8] * multiplier[8];
        z1 = a + d;
        z2 = b + c;
        z3 = a + c;
        z4 = b + d;
        z5 = (z3 + z4) * 9633;

        a *= 2446;
        b *= 16819;
        c *= 25172;
        d *= 12299;
        z1 *= -7373;
        z2 *= -20995;
        z3 *= -16069;
        z4 *= -3196;
        z3 += z5;
        z4 += z5;
        a += z1 + z3;
        b += z2 + z4;
        c += z2 + z3;
        d += z1 + z4;

        work[0] = (even0 + d + 1024) >> 11;
        work[56] = (even0 - d + 1024) >> 11;
        work[8] = (even1 + c + 1024) >> 11;
        work[48] = (even1 - c + 1024) >> 11;
        work[16] = (even2 + b + 1024) >> 11;
        work[40] = (even2 - b + 1024) >> 11;
        work[24] = (even3 + a + 1024) >> 11;
        work[32] = (even3 - a + 1024) >> 11;
        ++input;
        ++multiplier;
        ++work;
    }

// Expand four rows per iteration, sharing the butterfly temporaries.
#define D3DX_IDCT_ROW(rowIndex) \
    output = rows[rowIndex] + column; \
    if (work[1] == 0 && work[2] == 0 && work[3] == 0 && \
        work[4] == 0 && work[5] == 0 && work[6] == 0 && work[7] == 0) { \
        unsigned char dc = limit[((work[0] + 16) >> 5) & 1023]; \
        output[0] = dc; \
        output[1] = dc; \
        output[2] = dc; \
        output[3] = dc; \
        output[4] = dc; \
        output[5] = dc; \
        output[6] = dc; \
        output[7] = dc; \
    } else { \
        z2 = work[2]; \
        z3 = work[6]; \
        z1 = (z2 + z3) * 4433; \
        c = z1 - z3 * 15137; \
        d = z1 + z2 * 6270; \
        z3 = work[0]; \
        z2 = work[4]; \
        a = (z3 + z2) * 8192; \
        b = (z3 - z2) * 8192; \
        even0 = a + d; \
        even3 = a - d; \
        even1 = b + c; \
        even2 = b - c; \
        a = work[7]; \
        b = work[5]; \
        c = work[3]; \
        d = work[1]; \
        z1 = a + d; \
        z2 = b + c; \
        z3 = a + c; \
        z4 = b + d; \
        z5 = (z3 + z4) * 9633; \
        a *= 2446; \
        b *= 16819; \
        c *= 25172; \
        d *= 12299; \
        z1 *= -7373; \
        z2 *= -20995; \
        z3 *= -16069; \
        z4 *= -3196; \
        z3 += z5; \
        z4 += z5; \
        a += z1 + z3; \
        b += z2 + z4; \
        c += z2 + z3; \
        d += z1 + z4; \
        output[0] = limit[((even0 + d + 131072) >> 18) & 1023]; \
        output[7] = limit[((even0 - d + 131072) >> 18) & 1023]; \
        output[1] = limit[((even1 + c + 131072) >> 18) & 1023]; \
        output[6] = limit[((even1 - c + 131072) >> 18) & 1023]; \
        output[2] = limit[((even2 + b + 131072) >> 18) & 1023]; \
        output[5] = limit[((even2 - b + 131072) >> 18) & 1023]; \
        output[3] = limit[((even3 + a + 131072) >> 18) & 1023]; \
        output[4] = limit[((even3 - a + 131072) >> 18) & 1023]; \
    } \
    work += 8;

    work = workspace;
    for (count = 0; count < 8; count += 4) {
        D3DX_IDCT_ROW(count + 0)
        D3DX_IDCT_ROW(count + 1)
        D3DX_IDCT_ROW(count + 2)
        D3DX_IDCT_ROW(count + 3)
    }
#undef D3DX_IDCT_ROW
}

} // namespace D3DX

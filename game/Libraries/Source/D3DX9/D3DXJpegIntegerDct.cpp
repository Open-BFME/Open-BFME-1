// cl: /O2 /MD
// D3DX9, DirectX 9.0 SDK Update (Summer 2003), obj\i386\jfdctint.obj.
namespace D3DX {

// Eight-point fixed-point DCT. The first pass retains two extra bits
// of precision. The second pass removes them with rounding.
void __stdcall jpeg_fdct_islow(short* data)
{
    int s0, s1, s2, s3;
    int d4, d5, d6, d7;
    int even0, even1, even2, even3;
    int odd1, odd2, odd3, odd4;
    int diagonal, common;
    int q4, q5, q6, q7;
    int r1, r2, r3, r4;
    short* p = data;
    int count;

    // Rows
    for (count = 7; count >= 0; --count) {
        s0 = p[0] + p[7];
        d7 = p[0] - p[7];
        s1 = p[1] + p[6];
        d6 = p[1] - p[6];
        s2 = p[2] + p[5];
        d5 = p[2] - p[5];
        s3 = p[3] + p[4];
        d4 = p[3] - p[4];

        even0 = s0 + s3;
        even3 = s0 - s3;
        even1 = s1 + s2;
        even2 = s1 - s2;
        p[0] = (even0 + even1) * 4;
        p[4] = (even0 - even1) * 4;
        const int shift = 11;
        const int bias = 1 << (shift - 1);
        diagonal = (even2 + even3) * 4433;
        p[2] = (diagonal + even3 * 6270 + bias) >> shift;
        p[6] = (diagonal - even2 * 15137 + bias) >> shift;

        odd1 = d4 + d7;
        odd2 = d5 + d6;
        odd3 = d4 + d6;
        odd4 = d5 + d7;
        common = (odd3 + odd4) * 9633;
        q4 = d4 * 2446;
        q5 = d5 * 16819;
        q6 = d6 * 25172;
        q7 = d7 * 12299;
        r1 = odd1 * -7373;
        r2 = odd2 * -20995;
        r3 = odd3 * -16069 + common;
        r4 = odd4 * -3196 + common;
        p[7] = (q4 + r1 + r3 + bias) >> shift;
        p[5] = (q5 + r2 + r4 + bias) >> shift;
        p[3] = (q6 + r2 + r3 + bias) >> shift;
        p[1] = (q7 + r1 + r4 + bias) >> shift;
        p += 8;
    }

    // Columns
    p = data;
    for (count = 7; count >= 0; --count) {
        s0 = p[0] + p[56];
        d7 = p[0] - p[56];
        s1 = p[8] + p[48];
        d6 = p[8] - p[48];
        s2 = p[16] + p[40];
        d5 = p[16] - p[40];
        s3 = p[24] + p[32];
        d4 = p[24] - p[32];

        even0 = s0 + s3;
        even3 = s0 - s3;
        even1 = s1 + s2;
        even2 = s1 - s2;
        p[0] = (even0 + even1 + 2) >> 2;
        p[32] = (even0 - even1 + 2) >> 2;
        const int shift = 15;
        const int bias = 1 << (shift - 1);
        diagonal = (even2 + even3) * 4433;
        p[16] = (diagonal + even3 * 6270 + bias) >> shift;
        p[48] = (diagonal - even2 * 15137 + bias) >> shift;

        odd1 = d4 + d7;
        odd2 = d5 + d6;
        odd3 = d4 + d6;
        odd4 = d5 + d7;
        common = (odd3 + odd4) * 9633;
        q4 = d4 * 2446;
        q5 = d5 * 16819;
        q6 = d6 * 25172;
        q7 = d7 * 12299;
        r1 = odd1 * -7373;
        r2 = odd2 * -20995;
        r3 = odd3 * -16069 + common;
        r4 = odd4 * -3196 + common;
        p[56] = (q4 + r1 + r3 + bias) >> shift;
        p[40] = (q5 + r2 + r4 + bias) >> shift;
        p[24] = (q6 + r2 + r3 + bias) >> shift;
        p[8] = (q7 + r1 + r4 + bias) >> shift;
        p += 1;
    }
}

} // namespace D3DX

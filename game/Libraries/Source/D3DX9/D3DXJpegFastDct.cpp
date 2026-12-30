// cl: /O2 /MD
// D3DX9, DirectX 9.0 SDK Update (Summer 2003), obj\i386\jfdctfst.obj.
namespace D3DX {

// Eight-point scaled DCT. Products are truncated after eight fractional
// bits and each butterfly narrows to 16 bits before the next stage.
void __stdcall jpeg_fdct_ifast(short* data)
{
    short s0, s1, s2, s3;
    short d4, d5, d6, d7;
    short even0, even1, even2, even3;
    short odd0, odd1, odd2;
    short diagonal, common, lo, middle, hi, plus, minus;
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
        p[0] = even0 + even1;
        p[4] = even0 - even1;
        diagonal = ((even2 + even3) * 181) >> 8;
        p[2] = even3 + diagonal;
        p[6] = even3 - diagonal;

        odd0 = d4 + d5;
        odd1 = d5 + d6;
        odd2 = d6 + d7;
        common = ((odd0 - odd2) * 98) >> 8;
        lo = ((odd0 * 139) >> 8) + common;
        hi = ((odd2 * 334) >> 8) + common;
        middle = (odd1 * 181) >> 8;
        plus = d7 + middle;
        minus = d7 - middle;
        p[5] = minus + lo;
        p[3] = minus - lo;
        p[1] = plus + hi;
        p[7] = plus - hi;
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
        p[0] = even0 + even1;
        p[32] = even0 - even1;
        diagonal = ((even2 + even3) * 181) >> 8;
        p[16] = even3 + diagonal;
        p[48] = even3 - diagonal;

        odd0 = d4 + d5;
        odd1 = d5 + d6;
        odd2 = d6 + d7;
        common = ((odd0 - odd2) * 98) >> 8;
        lo = ((odd0 * 139) >> 8) + common;
        hi = ((odd2 * 334) >> 8) + common;
        middle = (odd1 * 181) >> 8;
        plus = d7 + middle;
        minus = d7 - middle;
        p[40] = minus + lo;
        p[24] = minus - lo;
        p[8] = plus + hi;
        p[56] = plus - hi;
        p += 1;
    }
}

} // namespace D3DX

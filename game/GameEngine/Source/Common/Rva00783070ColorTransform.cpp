struct BfmeColorAdjust_00783070 {
    int reserved;
    float mult[4];
    float add[4];
};

// The table this row reads, defined here. Retail .data holds it at VA 0x01306978
// (36 B: reserved, then the four multipliers the body loads at +4..+0x10, then
// the four addends it loads at +0x14..+0x20); every constant below is the exact
// float32 bit pattern from the image, and the reserved dword is retail's own
// 0x3b423b30 - the row never reads it, but the datum stays byte-true. Nothing
// defined this global, so the unit failed the link census with `unresolved 1`.
// A data row for it is still blocked: data_rows.csv already places
// ?g_rva01306978Object@@3VRvaList@@A (12 B) at 0x01306978, which overlaps this
// 36-byte struct, and that conflict needs the owner ruling before a row lands.
BfmeColorAdjust_00783070 g_bfmeColorAdjust_00783070 =
{
	0x3b423b30,
	{
		0.011000636033713818f,	// 0x0130697C
		0.012404505163431168f,	// 0x01306980
		0.013808324933052063f,	// 0x01306984
		0.0179731547832489f,		// 0x01306988
	},
	{
		0.02126915194094181f,	// 0x0130698C
		0.0227340254932642f,		// 0x01306990
		0.02651824802160263f,	// 0x01306994
		0.050595421344041824f,	// 0x01306998
	},
};
extern const float g_0107C64C;




static int bfmeColorComponent_00783070(unsigned int value, int index) {
    unsigned int channel = value;
    float result = (float)channel;
    result = result * g_0107C64C;
    result = result * g_bfmeColorAdjust_00783070.mult[index];
    result = result + g_bfmeColorAdjust_00783070.add[index];
    result = result * 255.0f;
    return (int)result;
}

int __cdecl bfmeHelpWI(int color) {
    unsigned int value = (unsigned int)color;
    unsigned int first = (value >> 16) & 0xff;
    unsigned int second = (value >> 24) & 0xff;
    unsigned int third = (value >> 8) & 0xff;
    unsigned int fourth = value & 0xff;
    int result = bfmeColorComponent_00783070(first, 1);
    result = result | (bfmeColorComponent_00783070(second, 0) << 8);
    result = result << 8;
    result = result | bfmeColorComponent_00783070(third, 2);
    result = result << 8;
    result = result | bfmeColorComponent_00783070(fourth, 3);
    return result;
}

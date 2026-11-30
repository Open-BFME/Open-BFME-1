struct BfmeColorAdjust_00783070 {
    int reserved;
    float mult[4];
    float add[4];
};

// The region this body reads, defined here. 0x00783070 loads eight float32s at
// 0x0130697C..0x01306998 (four multipliers at +4..+0x10, four addends at
// +0x14..+0x20), so the datum it reads spans 0x0130697C..0x0130699B.
//
// RETAIL HOLDS ZERO THERE, and an earlier pass recorded nine "image constants"
// for it that retail does not have. .data's raw extent ends at VA 0x00EEE000
// (virtual size 0x00F58000), so every address above it is loader-zero-filled;
// a reader that maps an RVA straight onto a file offset instead picks up the
// raw bytes of the NEXT section, which is where 0x3b423b30 and the 0.011..
// 0.0506 .. values came from (each one is the dword one slot earlier under that
// wrong mapping - VA 0x01306980's "0x3c4b3c44" is the file dword at RVA
// 0x00F0697C). reloc_ledger.Image zero-pads the virtual tail and returns 36
// zero bytes, which is what the loader maps. So the initialiser is empty.
//
// The address itself is owned: data_rows.csv places the 12-byte _STL::list<int>
// object ?g_rva01306978Object@@3VRvaList@@A at 0x01306978, built by the static
// initialiser 0x00C6C570 through ILT 0x00003427 ->
// ??0?$list@HV?$allocator@H@_STL@@@_STL@@QAE@ABV?$allocator@H@1@@Z (0x007864A0)
// and then used by 0x007874F0 (push_back/remove/empty on [0x01306978]). This
// struct therefore cannot have a row of its own - it overlaps that owner - and
// the body above simply reads the list object's tail and the zero dwords after
// it. Left as an unrecorded global on purpose; a row would assert an identity
// the bytes do not support.
BfmeColorAdjust_00783070 g_bfmeColorAdjust_00783070;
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

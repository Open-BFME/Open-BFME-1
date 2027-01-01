// cl: -Igame/GameEngine/Source/Common/System -Iworldbuilder/Libraries/Source/string
// The editor's Xfer::operator==(AsciiString &) (0x007BA130). Same source as the
// game's XferAsciiStringTransfer.cpp; it needs the editor's StringBase layout.
// getLength(), str() and clear() are expanded in place in retail and are written out,
// because this file may only emit the one body it claims.
#include "ascii_string.h"
#include "../../../../../game/Libraries/Source/xfer/xfer.h"

extern "C" const char __identifier("?TheNullChr@?1??str@?$StringBase@D@@QBEPBDXZ@4DB");
#define EMPTY_TEXT __identifier("?TheNullChr@?1??str@?$StringBase@D@@QBEPBDXZ@4DB")

Xfer &Xfer::operator==(AsciiString &as)
{
    const char *const tag = (const char *)0x61737472;
    if (IsStoring()) {
        int length = as.m_data ? as.m_data->length : 0;
        if (length >= 255) {
            unsigned char marker = 255;
            xferSlot37(tag, &marker, 1);
            xferSlot37(0, &length, 4);
        } else {
            xferSlot37(tag, &length, 1);
        }
        xferSlot37(0, (void *)(as.m_data ? as.peek() : &EMPTY_TEXT), length);
    } else {
        int length = 0;
        xferSlot37(tag, &length, 1);
        if (length == 255) {
            xferSlot37(0, &length, 4);
        }
        if (length != 0) {
            xferSlot37(0, as.getBufferForRead(length), length);
            as.getBufferForRead(length)[length] = 0;
        } else {
            as.releaseBuffer();
        }
    }
    return *this;
}

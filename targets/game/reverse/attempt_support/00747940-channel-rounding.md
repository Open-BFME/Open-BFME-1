# Terrain pixel blending at 0x00747940

The 91-byte caller at 0x0074A240 passes a source, scratch destination,
address of the first alpha byte (channel +3), and width squared. BFME 1
v1.03 ends the 180-byte cdecl body with RET at +0xB3. No calls or fixups.
See the pinned bfmeBlendTileEmit and BFMERetailWorldHeightMapBlendTileData.cpp.

## Rounding and stride

The bank at attempts/0x00747940.cpp shifts a sum. BFME 1 truncates each
product first. With source 2, destination 1 and alpha 127, the bank
produces 1 and retail produces 0. Destination byte 3 survives and all
three streams advance by four bytes. The counter is signed.

The scalar reference below compiled to 140 bytes in VC 7.1 with the
owning unit's default /O2. The caller still measured 91 bytes. It passed
a local x86 emulation comparison against the original over 51 disjoint
buffer cases (7,928 pixels, all 256 alpha values, zero and negative
counts and a 64 x 64 tile), checking both inputs, the destination,
trailing canaries, the four callee-saved registers and stack cleanup.
This is a behavior reference only. Keep the existing compiler bank.

```cpp
void bfmeBlendTileEmit(char *buffer, char *scratch, int offset, int count)
{
    if (count <= 0)
        return;

    const unsigned char *alpha = reinterpret_cast<const unsigned char *>(offset);
    do {
        const unsigned char *source = reinterpret_cast<const unsigned char *>(buffer);
        unsigned char *dest = reinterpret_cast<unsigned char *>(scratch);
        const unsigned a = *alpha;
        const unsigned inverse = 255 - a;
        for (int channel = 0; channel < 3; ++channel) {
            // Each product is truncated independently. Byte 3 stays intact.
            dest[channel] = static_cast<unsigned char>(
                ((source[channel] * a) >> 8) + ((dest[channel] * inverse) >> 8));
        }
        buffer += 4;
        scratch += 4;
        alpha += 4;
    } while (--count);
}
```

## Compiler evidence

The original loads bytes with XOR and MOV, shifts each product with
SAR, and rotates both packed operands by 8, 8 and 16. The scalar unit
uses MOVZX and byte stores. Isolating the register-dependent operations
in diagnostic assembly leaves a C++ do/while (--remaining) at 182 bytes
with /O2 /Oy-. SUB EAX,1 replaces DEC EAX and moves the entry JLE.
With /O2 /Os /Oy-, DEC returns but LEAVE replaces MOV ESP,EBP and POP
EBP (178 bytes). Moving the source increment to C++ in the latter case
still gives 178 bytes. /G5, /G6, /G7 and /GB did not close this gap.
An assembly-only transcription does not convert this body to C++.

Open-BFME-2 e2e99959 Code/GameEngineDevice/Source/W3DDevice/GameClient/
WorldHeightMap.cpp uses a 103-byte MMX routine at 0x000AC63F with
two-byte alpha stride and one final shift. BFME2-Rebuild d4b755ce
src/Code at the corresponding path declares blendPixels and calls it
from blendTile. Neither reproduces BFME 1 arithmetic. GeneralsMD's
WorldHeightMap.cpp has no equivalent loop. No donor layout was copied.

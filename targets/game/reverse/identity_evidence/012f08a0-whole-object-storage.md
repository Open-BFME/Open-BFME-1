# Three objects whose data rows owned only the first field

A row that owns less than the object leaves the rest to whatever the linker
places next, so a write to the object would corrupt a neighbour.

| VA | bytes | proof of the extent | rows replaced |
| --- | --- | --- | --- |
| 0x012F08A0 | 0x98 | dynamic initializer 0x00C6B240 passes this VA in ECX to 0x00385FB0, which stores at +0x00..+0x94; 0x0038C1E0 (`unitTimings`) takes it as `this` | `?g_aiTargetDispatchSuppressed@@3_NA` (1), `?g_012F08A4@@3V?$StringBase@D@@A` (4), `?g_012F08A8@@3V?$StringBase@D@@A` (4) |
| 0x0130B19C | 0x0C | startup body 0x00C6D830 constructs a vector here; `addVideo` calls `push_back` and `removeVideo` calls `erase` on it (begin, end, end of storage) | `?g_bfmeVideoTableBegin@@3PAUVideo@@A` (4), `?g_bfmeVideoTableEnd@@3PAUVideo@@A` (4) |
| 0x01338748 | 0x58 | startup body 0x00C6DCC0 constructs it through 0x008C5FD0, which zeroes 22 dwords | `?g_bfmeCount1233@@3HA` (4) |

The first row agrees with `0038c1e0-wave20-state-layout.md`, which found the same
layout; its flag name stays as the local name of byte +0x00 and as the pin.
Retail holds zeros over all three ranges. The two strings at 0x012F08A4 and
0x012F08A8 are members +0x04 and +0x08 of the first object, which `unitTimings`
reads as its single-unit and side names; the command-line callbacks
0x00062330 and 0x000623F0 set them. The class names are not EA's: retail does
not give them.

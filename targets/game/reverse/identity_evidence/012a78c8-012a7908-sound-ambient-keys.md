# Ambient sound map-object keys at VA 0x012A78C8 to 0x012A7908

Nine consecutive 8-byte `const StaticNameKey` objects in `.data`, laid out as Zero Hour's `NameKeyGenerator.h` gives (a `NameKeyType` cache, then `const char *m_name`).

| VA | Datum | Retail initial bytes | Name pointer |
|---|---|---|---|
| 0x012A78C8 | `TheKey_objectSoundAmbient` | `00000000 c8d00701` | 0x0107D0C8 -> "objectSoundAmbient" |
| 0x012A78D0 | `TheKey_objectSoundAmbientCustomized` | `00000000 e0d00701` | 0x0107D0E0 -> "objectSoundAmbientCustomized" |
| 0x012A78D8 | `TheKey_objectSoundAmbientEnabled` | `00000000 04d10701` | 0x0107D104 -> "objectSoundAmbientEnabled" |
| 0x012A78E0 | `TheKey_objectSoundAmbientLooping` | `00000000 24d10701` | 0x0107D124 -> "objectSoundAmbientLooping" |
| 0x012A78E8 | `TheKey_objectSoundAmbientMinVolume` | `00000000 44d10701` | 0x0107D144 -> "objectSoundAmbientMinVolume" |
| 0x012A78F0 | `TheKey_objectSoundAmbientVolume` | `00000000 68d10701` | 0x0107D168 -> "objectSoundAmbientVolume" |
| 0x012A78F8 | `TheKey_objectSoundAmbientMinRange` | `00000000 88d10701` | 0x0107D188 -> "objectSoundAmbientMinRange" |
| 0x012A7900 | `TheKey_objectSoundAmbientMaxRange` | `00000000 a8d10701` | 0x0107D1A8 -> "objectSoundAmbientMaxRange" |
| 0x012A7908 | `TheKey_objectSoundAmbientPriority` | `00000000 c8d10701` | 0x0107D1C8 -> "objectSoundAmbientPriority" |

Names and order are those of `DEFINE_KEY` in Zero Hour's `WellKnownKeys.h`, except that BFME has no `objectSoundAmbientLoopCount` between the looping and minimum volume keys. `WorldHeightMap.cpp` instantiates the list.

User: 0x000B6030 (byte-exact) passes each address in ECX to the key thunk before the matching `Dict` read, then applies the value through the override method of the same meaning.

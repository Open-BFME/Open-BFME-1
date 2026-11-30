# BFME map-object keys at VA 0x012A7800 and 0x012A7910

Both are 8-byte `const StaticNameKey` objects in `.data`, laid out as Zero Hour's `NameKeyGenerator.h` gives (a `NameKeyType` cache, then `const char *m_name`).

| VA | Datum | Retail initial bytes | Name pointer |
|---|---|---|---|
| 0x012A7910 | `TheKey_alignToTerrain` | `00000000 e8d10701` | 0x0107D1E8 -> "alignToTerrain" |
| 0x012A7800 | `TheKey_objectPrototypeScale` | `00000000 c0ce0701` | 0x0107CEC0 -> "objectPrototypeScale" |

Users: GameLogic 0x0038F7B0 (loadAllObjects, byte-exact) passes each address in ECX at +0x454/+0x63E and +0x620 to the key thunk, as the matched readers of the other map-object keys do (see `012a77a8-012ac510-data-identities.md`).

Neither name is in Zero Hour's `WellKnownKeys.h`. They are BFME additions named in the `TheKey_<string>` convention that `DEFINE_KEY` uses, and they are defined beside the other BFME-only key, `TheKey_playerAIType`, in `WorldHeightMap.cpp`.

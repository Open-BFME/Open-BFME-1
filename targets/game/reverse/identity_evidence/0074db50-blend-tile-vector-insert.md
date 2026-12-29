# Correct identity at RVA 0x0074DB50

The 271-byte body at `0x0074DB50` is the reallocating insert of the 16-byte-element
vector that `WorldHeightMap::parseBlendTileData` (`0x0074F1F0`) resizes. The old row
called it `vector<BitFlags<117> >::_M_insert_overflow`.

- Its only retail reference is the ILT slot `0x000192F4`. That slot has one caller:
  the call at `0x0074E434` inside `_M_fill_insert` at `0x0074E320`.
- `0x0074E320` is matched as `vector<Gen_t_0074e320_p16pod>::_M_fill_insert`, 288 bytes.
  All seven of its relocations land where retail's do, the one to `0x0074DB50` included.
- `parseBlendTileData` resizes the vector at `m_blendedTiles`. Its element is the tile
  index, six flag bytes and an edge class (16 bytes), not a bit set.
- A 117-bit `BitFlags` is also four dwords, so the bytes alone cannot tell the two
  apart. The caller chain does.

The element keeps the address-derived name the matched fill insert already uses. The
source calls the two uninitialized helpers by their STLport names, so its two
`/alternatename` lines are gone.

# `0x000C7E10` and other bodies that callers knew by a second name

Each body was matched, but a caller referenced it under a name that no unit
defines. `tools/ilt_oracle.py` confirms the retail name of the first four.

| Address | Retail name | Former row |
|---|---|---|
| `0x000C7E10` | `Energy::hasSufficientPower` | `Rva000C7E10Object::isLimitAtLeastCount` |
| `0x006EF850` | `W3DDisplay::W3DDisplay` | `Gen006EF850` |
| `0x004C8760` | `DestroyGameInfoWindow` | `bfmeGo1014E` |
| `0x006FB520` | `W3DGameClient::createGameDisplay` | `make006FB520` |

- `Energy`: `evaluatePlayerHasPower` calls the body on the sub-object at
  `Player+0xA4`. It compares production at `+4` with consumption at `+8`.
- `W3DDisplay`: the constructor stores the table `0x0111EDD0`, which the
  matched destructor `0x006EFC20` also stores.
- `DestroyGameInfoWindow` clears the pointer at VA `0x012F3A90`, the layout
  that the matched `CreateLANGameInfoWindow` at `0x004C8830` fills.
- `createGameDisplay` was filed at `0x006BA9A0`, where the oracle contradicts
  it. That body allocates `0xD8` bytes and calls the matched
  `W3DParticleSystemManager` constructor `0x006FA630`. The body at `0x006FB520`
  allocates `0x2A8` bytes and calls the `W3DDisplay` constructor. Retail does
  not name the method at `0x006BA9A0`, so that row is `make006BA9A0`.

Two rows were aliases of an unrelated symbol with the same bytes. They now
have an own definition; both names are address-derived. `0x00891890` returns
false and pops three arguments, and sits in the table at VA `0x01136AF8`.
`0x0093D500` stores its second argument and is called from `0x0093E140`.

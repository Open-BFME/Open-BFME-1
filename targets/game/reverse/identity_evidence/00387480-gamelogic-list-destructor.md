# 0x00387480: destructor of the list at GameLogic +0x4C

Established from BFME 1's image and the matched rows:

- GameLogic's destructor (0x0038F080, 821 bytes) destroys the member at +0x4C through ILT 0x0000CD1F,
  which leads to 0x00387480.
- The body is STLport's _List_base destructor for a four-byte element: 0x0C-byte nodes, then the sentinel.
- 0x0020ACD0 has the same 66 bytes. The ledger names it _List_base<int>, owned by HordeContain's list at
  +0x138. Retail was linked without folding, so the two addresses are two instantiations.

The old row carried a neutral name with the object symbol of _List_base<int>, and a linker alias led
GameLogic's call to that name, which is 0x0020ACD0. The element's real type is not proven. Rva00387480Value
keeps the address in its place and gives the instantiation a name of its own, so the alias is not needed.

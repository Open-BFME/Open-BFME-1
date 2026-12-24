# 0x007C7FD0, 0x007C7DC0, 0x007C7ED0: W3DFlatTerrainShaderPixelShader

The three bodies are the set, init and reset slots of one shader object, the BFME
counterpart of Zero Hour's `FlatTerrainShaderPixelShader`. The init and reset rows carry
the Zero Hour class name, which retail's incremental-link thunk table contradicts for every one
of them (`tools/ilt_oracle.py`). With the class named `W3DFlatTerrainShaderPixelShader`
all three decorated names fall inside the windows of their own thunks:

| body | VA | thunk | name | oracle | chance for a wrong name |
| --- | --- | --- | --- | --- | --- |
| 0x007C7FD0 | 0x00BC7FD0 | 0x00023B37 | `?set@W3DFlatTerrainShaderPixelShader@@UAEHH@Z` | CONFIRMED | 5.9e-4 |
| 0x007C7DC0 | 0x00BC7DC0 | 0x0001B81A | `?init@W3DFlatTerrainShaderPixelShader@@UAEHXZ` | CONFIRMED | 3.3e-4 |
| 0x007C7ED0 | 0x00BC7ED0 | 0x0003D11D | `?reset@W3DFlatTerrainShaderPixelShader@@UAEXXZ` | CONFIRMED | 3.3e-4 |

3,840 class spellings were tried with three access codes each, so fewer than 1e-6 false
triple fits are expected; exactly one spelling fitted, and it fitted all three.

`tools/ilt_oracle.py check NAME 0x007C7DC0` takes the argument for an image address,
because 0x003C7DC0 is a thunk target too. Pass the VA, 0x00BC7DC0, to test the body here.

`set` is virtual (retail reaches it only through the object's table at slot 0), takes the
pass number and returns an int. Its body follows Zero Hour's `set`: the clamp and
texture coordinate setup, the shroud projection, the two noise stages counted up in
`curStage`, and the choice between the four pixel shaders by that count. BFME adds the
taint layer and a second blending pass.

Only `set` is landed under the BFME name here. The init and reset rows, and the recorded
global `flatTerrainShaderPixelShader` whose decorated name spells the class, keep the Zero
Hour name until all of them can be renamed together.

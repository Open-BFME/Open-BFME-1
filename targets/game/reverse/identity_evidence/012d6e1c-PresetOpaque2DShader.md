# PresetOpaque2DShader at VA 0x012D6E1C

The preset shaders in `shader.cpp` lie in retail `.data` in source order, four bytes each. The recorded neighbours are Opaque `0x012D6E08`, Additive `0x012D6E0C`, Alpha `0x012D6E14` and Multiplicative `0x012D6E18`. The next preset in the source is `_PresetOpaque2DShader`, so it is the word at `0x012D6E1C`.

`BaseHeightMapRenderObjClass::renderShoreLines` (RVA `0x006CCE70`) loads this word at body offset `0xE4` into its local `unlitShader`. The Zero Hour body initialises that same local from `ShaderClass::_PresetOpaque2DShader`.

The four retail bytes equal the initializer that `shader.cpp` compiles, checked by `tools/add_data_match.py`.

A different preset order, or a use of this word as a pointer, would refute the name.

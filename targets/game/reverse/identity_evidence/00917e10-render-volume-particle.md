# RVA 0x00917E10: PointGroupClass::RenderVolumeParticle

`?RenderVolumeParticle@PointGroupClass@@QAEXAAVRenderInfoClass@@IH@Z`, 952 bytes, thiscall, `ret 12`. Replaces the MASM dump `?Rva00917E10@@YAXXZ`, whose name was a placeholder.

## Source witness

The dump's note (`00917e10-masm-x87-term-order.md`) says that no source names the member. Zero Hour does: `GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2/pointgr.h` declares `void RenderVolumeParticle(RenderInfoClass &rinfo, unsigned int depth)`, and `pointgr.cpp` defines it. The retail body follows that definition step for step:

- falls back to `Render` when `depth <= 1` or either of the transform and billboard flags is clear;
- clamps the depth to 16 and returns when `PointCount` is 0;
- prepares the shader, compresses the arrays and gets the view transform;
- per layer, moves each point towards the camera by `size * layer * 0.1 / depth`, transforms it and submits the group.

## BFME 1 evidence

- Receiver: the class is proven to be `PointGroupClass` by the `this` it forwards to the matched `prepare_shader`, `Render`, `rva00917920`, `rva00912880`, `rva00916CD0` and `rva00913AF0`.
- Third argument: `ret 12` and the forwarding of argument 3 to `Render(RenderInfoClass &, int)`, whose second parameter is also a BFME addition.
- The thunk-table check does not apply, because the body has no ILT slot.

## The x87 term order

The dump existed because the transformed Y and Z rows kept another term order through 51 measured spellings. Reading the source point through a named reference (`const Vector3 &source = original_loc[i];`), with the distance also in a named variable, gives retail's order, and all 952 bytes match. The MASM blocker no longer stands.

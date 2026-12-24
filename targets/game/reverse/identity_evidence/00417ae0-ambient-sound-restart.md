# 0x00417AE0: restart of a drawable's ambient sounds

- `Object`'s damage state code at 0x001CD6B0 calls it on the drawable with the new
  `BodyDamageType`; that file already spells it `Drawable::rva00417AE0`.
- It calls both ambient sound getters (0x00417430 and 0x004175F0) with that state,
  compares the results with the sound slots at +0x144 and +0x148, and calls
  `Drawable::startAmbientSound(newState, false)` when one differs.
- Its own name is not recovered, so it stays address-derived.

## Nine false pairs in name_corrections.json

When the commits of this set are compared as one range, git pairs two deleted
files with new sources that have nothing to do with them:

- `DrawableRva004175F0AmbientInfo.cpp` with `Rva008BC3E0SlotResolve.cpp` (Apt).
  The getter moved to `Rva0041ABE0ReplaceResource.cpp`; `AudioEventInfo` is spelled
  `RefCountedThing` there, as that file already did, and `AudioEventInfoRef` and
  `TheAudioClientUpdate` keep their names. `case` is a keyword and `slot98` an
  unnamed table slot.
- the attempt `0x00417ae0.cpp` with `Rva0061B500StartSkirmish.cpp`. The body is in
  `Rva0041ABE0ReplaceResource.cpp`; `run`, `select` and `resolve` were placeholder
  names of the attempt.

The name check then reads nine identifiers as renamed. None was.

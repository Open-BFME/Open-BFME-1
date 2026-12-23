# ControlBar::evaluateContextUI: beacon template comparison

Target: `?evaluateContextUI@ControlBar@@IAEXXZ`, RVA `004A2500`, 1571 bytes.
`tools/ilt_oracle.py check` returns CONFIRMED (exact) for the name.

The first comparison keeps the player template in EDI (`004A25ED mov edi,[eax+4]`)
across the `getTemplate` call and adds +E4 only for the call (`004A25FB`). The
source therefore needs a local that points to the player template. The earlier
local was an `AsciiString` reference to the beacon name inside it, which adds
+E4 before the call.

No name is lost: both string members keep their type and name, and
`AsciiString` is still the type of `beaconTemplate` and of the compared name.

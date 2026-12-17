# Issue #210: retire three ILT-contradicted pins

Retired a `symbols.csv` row after checking it against the current retail image
with `tools/ilt_oracle.py check`:

- `?moveAlongWaypointPath@W3DView@@AAEXH_N@Z` at `0x00741360`: CONTRADICTED;
  `?moveCameraOrLocatorAlongSplinePath@W3DView@@AAEXH_N@Z` at the same body is
  CONFIRMED. The one-argument `moveAlongWaypointPath` at `0x0073CB10` remains.

Repository tools offer pin renaming but no retirement command for this
contradicted row, which is referenced elsewhere; it was removed individually
under the maintainer's explicit decision for issue #210. Once the body landed,
the confirmed ILT pin was routed to it. Oracle output on
2026-12-17: `moveAlongWaypointPath` CONTRADICTED (`p_false=1.70e-03`) and
`moveCameraOrLocatorAlongSplinePath` CONFIRMED (`p_false=1.70e-03`).

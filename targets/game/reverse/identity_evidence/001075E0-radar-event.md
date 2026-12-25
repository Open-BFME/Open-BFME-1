# Radar::RadarEvent: constructor 0x001075E0 and destructor 0x001075F0

Radar holds 64 0x50-byte records at +0x28. The tree named the record's
constructor `??0Rva001075E0@@QAE@XZ` and its destructor `??1RadarEvent@@QAE@XZ`.

BFME 1 retail facts:

- `??0Radar` 0x00107FE0 passes thunks 0x004376D7 -> 0x001075E0 and
  0x00425D15 -> 0x001075F0 with element size 0x50 and count 0x40 to the vector
  constructor iterator, so both bodies belong to one element class.
- 0x001075E0 (10 B) clears the pointer at +0x4C and returns this. 0x001075F0
  (27 B) releases the reference held there.
- `python3 tools/ilt_oracle.py check` CONFIRMS both nested names exactly:
  `??0RadarEvent@Radar@@QAE@XZ` at 0x001075E0 and `??1RadarEvent@Radar@@QAE@XZ`
  at 0x001075F0 (p_false 5.22e-04 each). It CONTRADICTS the file-scope
  spellings `??0RadarEvent@@QAE@XZ` and `??1RadarEvent@@QAE@XZ` at the same bodies.

Name lead: Zero Hour GeneralsMD/Code/GameEngine/Include/Common/Radar.h:268
declares `struct RadarEvent` inside `class Radar`, with the array
`m_event[MAX_RADAR_EVENTS]` of 64. The field names past the ones listed there
are not claimed.

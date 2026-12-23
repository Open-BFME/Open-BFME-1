# 0x00370DE0: an object enters the castle's trigger

Row: `?rva00370DE0@CastleBehavior@@QAEXPAVObject@@@Z`, 541 bytes, in place of
the byte dump.

- The first trace string reads "CastleBehavior::onTriggerEntered called with
  animal %s". `tools/ilt_oracle.py check` contradicts
  `?onTriggerEntered@CastleBehavior@@QAEXPAVObject@@@Z` all the same, so the
  member keeps its address.
- The byte tested before each trace line is at 0x012F0238 and had no recorded
  name; it is `g_Va012F0238` here.
- The logger behind the thunk 0x0003A17A is 0x00065C80, whose row is
  `_bfmeRetailCritterDesyncLog`; its first argument is TheCRCParameterCheck.

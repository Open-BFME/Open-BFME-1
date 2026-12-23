# 0x0035EE70: the XML reader's token step has no recorded member name

Two pins and the bank draft called this body `finish@XmlNameSlotList`. The pin
is now `?rva0035EE70@XmlNameSlotList@@QAEHXZ`.

- `python3 tools/ilt_oracle.py check '?finish@XmlNameSlotList@@QAEHXZ' 0x0035EE70`
  answers CONTRADICTED (p_false 1.96e-04): retail's incremental link table order
  refutes the name. It also describes the body badly. The function is called at
  the start of every token, not at the end: it answers 0 at the end of the text,
  2 for the end of an empty tag, the tag scanner's status for a tag, 3 for text
  and -1 after an error.
- No export, string or matched caller names the member. Open-BFME-2 keeps the
  same invented `finish` for its counterpart at 0x00542890.
- The class name is unchanged. It is the receiver the matched callers in the Lua
  script engine and `applyNameFlags` already use.
- The return type is int: the callers compare the result with 1, 2 and 3. The
  void pin only served `applyNameFlags`, which ignores the result.

pin-identity-override: ?rva0035EE70@XmlNameSlotList@@QAEHXZ 0x00049AE4 caller=0x002E9590 the matched hand-written rva002E9590ParseScriptedEvent calls ILT 0x00049AE4 at +0xAF under the address name; the old finish pins are retired as ILT-contradicted

# 0x006B4D30: the draft's local labels and padding names

- The parked draft `attempts/0x006b4d30.cpp` spelled the per-stream call as
  `invoke` on an address-named class. The called body is 0x006AEF20. Its name is
  not known in Open BFME 2 either (0x0005B256 there), so it keeps its address.
- `second`, `value` and `wide` were draft labels: the first two were members of
  private pair and pointer structs, the last a local reference to the string
  vector at +0x978. The new source uses the structs of the matched siblings
  (`MilesAudioManagerRva006A9CE0.cpp`) and reads the vector as a member.
- The thunk table contradicts `PlayingAudioRef` as the element name of the list
  (clear at 0x0069E7A0) and of the deque (append at 0x006A7DF0). The deque uses
  `ThingRef`, the name its append has in the ledger, and the list keeps an address.
- `pad..`, `m_aec` and `m_b50` were unknown bytes. The new source numbers its
  members from the complete object, eight bytes before the draft's interface
  pointer, so the unknown ranges start at other offsets.
- The method name is `DoXfer`: `ea_evidence.csv` has it as direct, strong evidence, and `tools/ilt_oracle.py` confirms the protected form.

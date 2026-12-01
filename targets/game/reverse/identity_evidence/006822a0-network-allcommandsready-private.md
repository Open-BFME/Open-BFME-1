# Network::AllCommandsReady is private

Retail was linked `/INCREMENTAL`, so an external function's 5-byte thunk slot
fixes the hash bucket of its decorated name (`window/B ~ 2.5e-4`, measured
6.2e-4; `tools/ilt_oracle.py check NAME RVA` at 0x006822A0):

  ?AllCommandsReady@Network@@AAE_NI@Z  CONFIRMED p=1.76e-03
  ?AllCommandsReady@Network@@QAE_NI@Z  CONTRADICTED (slot 20212:13712-13738)
  ?AllCommandsReady@Network@@IAE_NI@Z  CONTRADICTED (same slot)

Both neighbours are refuted, so the digit is a real access move, not a
window-edge artefact. Two class views spell the member and both move it:

- `Network_AllCommandsReady.cpp` emits the 0x006822A0 row; its view declared the
  member `public:`, which is what the row said.
- `Network.cpp`'s larger view declared it `protected:` under the same
  "GetCommandsFromCommandList / SendCommandsToConnectionManager" block, so the
  old row's public digit contradicted its own neighbour view. It now declares
  the member `private:` with a `protected:` label restored for the members that
  follow.

Nothing else calls it (DisconnectManager.cpp:599 only names
`DISCONNECTSTATETYPE_SCREENON` in a comment), so no caller needs a pin.

The row is renamed in place with `ilt_repair.rewrite_ledger` and tombstoned;
`./build.sh` reports `Functions: OK 18/18` across the two files, and
`pin_consistency --check` is OK.

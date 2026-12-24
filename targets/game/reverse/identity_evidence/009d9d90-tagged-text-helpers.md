# 0x009D9110 and 0x009D9160: file-static helpers of the save stream text dump

The dump at 0x009D9D90 reads a tagged save stream and writes it as text. It calls two small
file-static functions, both with the output `File *` in ESI, retail's private convention for statics:

- 0x009D9110 formats into a 1,024-byte buffer with `_vsnprintf` and writes it with `File::write` (slot +0x10).
- 0x009D9160 writes one tab per nesting level; the level count arrives in EAX.

`game/Libraries/Source/xfer/XferDumpStream.cpp` defines both bodies as statics on `File *` and calls them,
and the 5,472-byte caller matches retail byte for byte. The older rows `rva009D9110` and `rva009D9160`
spell the same bodies with address-derived parameter types. Thunk evidence cannot test statics.
The donor (Open-BFME-2 `XferSaveAsText.cpp`) uses the same two names.

pin-identity-override: ?taggedPrint@@YAXPAVFile@@PBDZZ 0x009D9110 caller=0x009D9D90 file-static formatted write called by the dump with the output File
pin-identity-override: ?taggedIndent@@YAXPAVFile@@H@Z 0x009D9160 caller=0x009D9D90 file-static tab indent called by the dump with the output File

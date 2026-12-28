# 0x005CB9F0 is a string-stream getter, 0x00479B80 is GameWindow::winGetText

Three 30- to 39-byte getters carried each other's names.

| RVA | was | now | ilt_oracle.py |
|---|---|---|---|
| 0x00479B80 | `BfmeThingDPG::bfmeGoDPG` | `GameWindow::winGetText` | CONFIRMED exact, p_false 2.61e-04 |
| 0x005CB9F0 | `GameWindow::winGetText` | `Rva005CB9F0StreamText::getText` | old name CONTRADICTED, 1.70e-03 |
| 0x005CAB10 | `BfmeW1176::bfmeGetText1176` | `basic_stringbuf<char>::str() const` | CONFIRMED exact, p_false 2.61e-04 |

- 0x00479B80 adds 0x30 to the receiver and calls WinInstanceData::getText
  (0x00479B00, CONFIRMED exact, 9.78e-04) through ILT 0x000424D3.
- 0x005CAB10 calls basic_stringbuf::_M_append_buffer (0x0053BCF0) and copies the
  string at +0x58. stlport_narrow_stringbuf.cpp emits it from STLport 4.5.3.
- 0x005CB9F0 adds 4 and calls 0x005CAB10 through ILT 0x0003E112. Its callers are
  the particle-system INI writers, which pass a basic_ostringstream
  (constructor 0x005CC3F0). The oracle contradicts basic_ostringstream::str,
  basic_istringstream::str and basic_stringstream::str there, so the class keeps
  the address-derived name its callers already used.

The pin of WinInstanceData::getText at ILT 0x0003E112 pointed at 0x005CAB10. It
moves to 0x000424D3.

Nine writers reached the body through a local `StreamTextAccessor::getText`
helper, which the compiler emitted as a function retail does not have. They now
call `Rva005CB9F0StreamText::getText` directly, so the helper and its pin at ILT
0x0001CA26 are gone.

pin-identity-override: ?getText@Rva005CB9F0StreamText@@QAE?AV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@XZ 0x005CB9F0 caller=0x0001CA26 the matched ILT entry in Rva005CB9F0StreamText.cpp jumps to the body by this name; the other pinned name was a local forwarding helper that is gone

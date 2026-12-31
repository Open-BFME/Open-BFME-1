// cl: /DNDEBUG /MD /O2
// Each address below starts immediately after retail INT3 padding and ends
// at RET followed by INT3. Address-derived identities do not assert a class.
// Evidence: build/astra_seat/disassembly.txt (retail-1.03-unpacked).
void Rva008C57C0() {}
void Rva008C57D0() {}
void Rva008C57E0() {}
void Rva008C57F0() {}
void Rva008C5800() {}
void Rva008C5810() {}
void Rva008C5820(void *, unsigned char *value) { value[0x14] = 1; }
void Rva008C5830() {}

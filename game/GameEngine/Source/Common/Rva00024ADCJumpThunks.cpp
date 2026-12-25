// cl: /O2 /MD
// Eighteen entries of the incremental-link jump table at 0x00024ADC. They were once
// ledgered as one 90-byte body named after the first entry (insert_unique, whose
// callers reach it through that entry). Each entry is its own `jmp rel32`; the
// ?b_<target>@@YAXXZ pin proves where it goes.

void b_000ca940();
void b_000ceb40();
void b_000dfa70();
void b_001333b0();
void b_001dd590();
void b_00220380();
void b_0028c410();
void b_0029c1c0();
void b_0029c520();
void b_00337700();
void b_004092a0();
void b_0040b0e0();
void b_00585060();
void b_0060def0();
void b_006813f0();
void b_006bf600();
void b_00744520();
void b_00768710();

void j_00024adc() { b_00768710(); }
void j_00024ae1() { b_00585060(); }
void j_00024ae6() { b_0029c520(); }
void j_00024aeb() { b_006813f0(); }
void j_00024af0() { b_004092a0(); }
void j_00024af5() { b_00220380(); }
void j_00024afa() { b_006bf600(); }
void j_00024aff() { b_00337700(); }
void j_00024b04() { b_000ceb40(); }
void j_00024b09() { b_001333b0(); }
void j_00024b0e() { b_0028c410(); }
void j_00024b13() { b_0060def0(); }
void j_00024b18() { b_001dd590(); }
void j_00024b1d() { b_000dfa70(); }
void j_00024b22() { b_00744520(); }
void j_00024b27() { b_0040b0e0(); }
void j_00024b2c() { b_0029c1c0(); }
void j_00024b31() { b_000ca940(); }

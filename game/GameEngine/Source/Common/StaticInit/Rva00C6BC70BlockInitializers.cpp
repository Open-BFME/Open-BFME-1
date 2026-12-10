// cl: /O2 /MD
// Seven retail dynamic initializers no row claimed, each
// `mov ecx, block; jmp 0x00034E00` (the ILT of the matched 28-byte
// OverallStats constructor 0x00651840, which zeroes four wins and four
// losses): construction of the 32-byte blocks 0x012F48CC/EC, 0x012F490C
// (defined here, .bss; calcPercent 0x0050B200 reads them as the Generals
// s_statsUSA/China/GLA) and 0x012F4A10/30/50/70 (defined by
// Rva00545D00CopyBlocks.cpp). Retail had no identical-code folding, so one
// constructor means one class; the storage and every initializer keep their
// address-derived names. Evidence:
// targets/game/reverse/identity_evidence/00651840-overallstats-ctor.md.

struct OverallStats
{
	OverallStats();
};

inline void *operator new( unsigned int, void *where ) { return where; }

unsigned int g_Va012F48CC[8];
unsigned int g_Va012F48EC[8];
unsigned int g_Va012F490C[8];
extern unsigned int g_Va012F4A10[8];
extern unsigned int g_Va012F4A30[8];
extern unsigned int g_Va012F4A50[8];
extern unsigned int g_Va012F4A70[8];

void Rva00C6BBA0Initialize() { new( g_Va012F48CC ) OverallStats; }
void Rva00C6BBB0Initialize() { new( g_Va012F48EC ) OverallStats; }
void Rva00C6BBC0Initialize() { new( g_Va012F490C ) OverallStats; }
void Rva00C6BC70Initialize() { new( g_Va012F4A10 ) OverallStats; }
void Rva00C6BC80Initialize() { new( g_Va012F4A30 ) OverallStats; }
void Rva00C6BC90Initialize() { new( g_Va012F4A50 ) OverallStats; }
void Rva00C6BCA0Initialize() { new( g_Va012F4A70 ) OverallStats; }

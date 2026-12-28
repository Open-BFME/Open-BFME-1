// ?Rva009A4D00Init@@YAXXZ
// Address-derived: two opaque setup helpers seed a global, a 64-entry signed
// 16-bit table is halved (rounding toward zero) and offset by 2 into an int
// array, then an opaque helper and bfmeRun_009A75E0 run in tail position.

int Get_RDTSC_CPU_Speed();	// matched body; formerly reached as d_009a8430
void __cdecl Rva009A5AA0InstallFilter(void *, void *, void *, int);
void bfmeRun_009A75E0(void);

extern void __cdecl bfmeQueryCpuTierFlags(int *pTierA, int *pTierB, int *pTierC);
extern void __cdecl initBlocksRva009B3EC0(void *self);
extern void __cdecl initBlocksRva009B3E40(void *self);

typedef int (__cdecl *Fn009A8430)();

extern int g_bfmeSharedJX;
int g_Va0134C6D8[64] = { 0 };
extern const unsigned short g_bfmeApplyTableC[64];

static int *const g_013571E0 = &g_bfmeSharedJX;
static const short *const g_01141D08 = reinterpret_cast<const short *>(g_bfmeApplyTableC);
static const short *const g_01141D88 = reinterpret_cast<const short *>(g_bfmeApplyTableC) + 64;

typedef void (__cdecl *Rva009A8550Fn)(void *);
extern "C" Rva009A8550Fn volatile __identifier("?g_bfmeHook1040@@3P6AXPAUBfmeS1040@@@ZA");

extern int g_rva01142408[];
extern int g_rva01142308[];
struct Rva009A6600Context { unsigned char prefix[0x13c]; int *table; unsigned char cells[64]; };
void Rva009A6600InitBlocks(void *self)
{
 Rva009A6600Context *ctx=(Rva009A6600Context *)self;
 ctx->table=g_rva01142408;
 for(int i=0;i<64;++i) ctx->cells[g_rva01142308[i]]=(unsigned char)i;
}


// Retail [0x009A8550, 0x009A859F): choose the codec block initializer for
// the detected CPU tier.  The generic body is the direct retail target at
// RVA 0x009A6600; its complete 37-byte body is verified above.
void Rva009A8550Init(void)
{
	int tierC;
	int tierA;
	int tierB;

	bfmeQueryCpuTierFlags(&tierA, &tierB, &tierC);

	if (tierC != 0)
	{
		__identifier("?g_bfmeHook1040@@3P6AXPAUBfmeS1040@@@ZA") = (Rva009A8550Fn)&initBlocksRva009B3EC0;
		return;
	}

	if (tierA != 0)
	{
		__identifier("?g_bfmeHook1040@@3P6AXPAUBfmeS1040@@@ZA") = (Rva009A8550Fn)&initBlocksRva009B3E40;
	}
	else
	{
		__identifier("?g_bfmeHook1040@@3P6AXPAUBfmeS1040@@@ZA") = (Rva009A8550Fn)&initBlocksRva009B3E40;
		__identifier("?g_bfmeHook1040@@3P6AXPAUBfmeS1040@@@ZA") = &Rva009A6600InitBlocks;
	}
}

void Rva009A4D00Init(void)
{
	*g_013571E0 = reinterpret_cast<Fn009A8430>(Get_RDTSC_CPU_Speed)();
	Rva009A8550Init();

	int *dst = g_Va0134C6D8;
	for (const short *src = g_01141D08; (int)src < (int)g_01141D88; ++src, ++dst)
		*dst = *src / 2 + 2;

	Rva009A5AA0InstallFilter(g_Va0134C6D8, g_Va0134C6D8, g_Va0134C6D8, 7);
	bfmeRun_009A75E0();
}

#include <string.h>
struct Rva009A6780State;
struct BfmeS1040;
// Retail 9A6B8B passes two cdecl words; 9A6780 reads only the first.
// The second word is retained for the physical caller-compatible code view;
// this does not establish the original native formal parameter count.
void Rva009A6780BuildQuantizers(Rva009A6780State*, int);
void bfmeApply1040(BfmeS1040*, int);
static __forceinline unsigned rva009A6B40Word(const char *p)
{
    unsigned value;
    memcpy(&value, p, 4);
    return value;
}
// Retail [009A6B40,009A6B9D): compare offset words, reset the verified
// 64-entry inverse map, then invoke the two existing codec bodies.
// Receiver ownership is unknown: memcpy reads its object representation
// without inventing a class layout or an aliasing promise.
void Rva009A6B40(void *self, int at0008)
{
    char *bytes = static_cast<char *>(self);
    unsigned int index;
    int selected, current;
    index = rva009A6B40Word(bytes);
    selected = rva009A6B40Word(bytes + 0x3c + index * 4);
    current = rva009A6B40Word(bytes + 0x38);
    if (selected == current) return;
    memcpy(bytes + 0x38, bytes + 4, 4);
    Rva009A6600InitBlocks(self);
    Rva009A6780BuildQuantizers(static_cast<Rva009A6780State *>(self), at0008);
    bfmeApply1040(static_cast<BfmeS1040 *>(self), at0008);
}

// retail 0x01142408
extern int g_rva01142408[128];
extern "C" const int __identifier("?g_rva01142408@@3PAHA")[128] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 0, 1, 5, 6, 14, 15, 27, 28, 2, 4, 7, 13, 16, 26, 29, 42, 3, 8, 12, 17, 25, 30, 41, 43, 9, 11, 18, 24, 31, 40, 44, 53, 10, 19, 23, 32, 39, 45, 52, 54, 20, 22, 33, 38, 46, 51, 55, 60, 21, 34, 37, 47, 50, 56, 59, 61, 35, 36, 48, 49, 57, 58, 62, 63 };

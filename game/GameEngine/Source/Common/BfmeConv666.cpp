extern "C" unsigned char __identifier("?g_rva012EF430@@3PAVAsciiString@@A")[];
#define bfmeObjDAA __identifier("?g_rva012EF430@@3PAVAsciiString@@A")
extern "C" void bfmeDtorDAA(void *what);

void __stdcall bfmeRegisterDAA(void *obj, unsigned int size, unsigned int count, void (*dtor)(void *));

void bfmeGoDAA()
{
	bfmeRegisterDAA(bfmeObjDAA, 4, 0x20, bfmeDtorDAA);
}

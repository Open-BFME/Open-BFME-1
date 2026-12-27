// cl: /DNDEBUG /MD /EHsc

// Retail 0x006FB780. Factory of the same NEW-with-EH shape as the neighbouring
// W3DGameClient create* methods, but the product constructor takes three
// function pointers (ILT 0x0002FB3F, 0x0003BE9E, 0x0003DFB4) and the block is
// 0x18 bytes.

// The three constructor arguments are retail incremental-link thunks, spelled
// as the names the ledger gives those bodies.

// ??0Rva006FB780Product@@QAE@P6AXXZ00@Z is pinned at ILT 0x0003574C, the 5-byte row ?j_0003574c@@YAXXZ whose target is an
// already-matched body; nothing defines the name, so bind it to the stub row
// the retail call uses rather than adding a second voice of that body.
#pragma comment(linker, "/alternatename:??0Rva006FB780Product@@QAE@P6AXXZ00@Z=?bfmeGo1050F@BfmeF1050@@QAEPAV1@HHH@Z")
extern "C" void __identifier("?bfmeHeaderTemplateRegistryLanguage@@YA?AVHeaderTemplateString@@XZ")() throw(...);
extern "C" void __identifier("?lookup@Rva00434A90@@SA_NPBDPAVUnicodeString@@@Z")() throw(...);
extern "C" void __identifier("?rva004349D0CreateSubtitleEntry@@YAPAVSubtitleEntry@@PAVAsciiString@@HABVUnicodeString@@IHHHHH@Z")() throw(...);

class Rva006FB780Product
{
public:
	Rva006FB780Product(void (*a)(void), void (*b)(void), void (*c)(void));

private:
	unsigned char m_data[0x18];
};

class Rva006FB780Host
{
public:
	Rva006FB780Product *create(void);
};

// ?create@Rva006FB780Host@@QAEPAVRva006FB780Product@@XZ
Rva006FB780Product *Rva006FB780Host::create(void)
{
	return new Rva006FB780Product(__identifier("?bfmeHeaderTemplateRegistryLanguage@@YA?AVHeaderTemplateString@@XZ"), __identifier("?lookup@Rva00434A90@@SA_NPBDPAVUnicodeString@@@Z"), __identifier("?rva004349D0CreateSubtitleEntry@@YAPAVSubtitleEntry@@PAVAsciiString@@HABVUnicodeString@@IHHHHH@Z"));
}
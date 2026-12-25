// ?bfmeProcess1279@BfmeWrapper1279@@QAEXPAX@Z
//
// Processing for the node returned by the BfmeQuery1279 forwarding path.

// The lookup and erase bodies are currently owned by the MASM ledger names.
extern void d_0089cef0();
extern void d_0089cc80();

class BfmeQuery1279
{
public:
	void bfmeQuery1279(void *value, int zero, void **other, void **result);
};

struct BfmeInput1279
{
	void *m_value;
};

class BfmeWrapper1279
{
public:
	void bfmeProcess1279(void *value);
	void bfmeForwardValue1279(void *value);
	void bfmeForward1279(BfmeInput1279 *input);

private:
	BfmeQuery1279 *m_query;
};

struct BfmeKey1279
{
	void *m_vtable;
};

class BfmeLookup1279;

class BfmeProvider1279
{
public:
	virtual void reserved0() = 0;
	virtual void reserved1() = 0;
	virtual void reserved2() = 0;
	virtual void reserved3() = 0;
	virtual void reserved4() = 0;
	virtual void reserved5() = 0;
	virtual BfmeLookup1279 *bfmeGetLookup1279() = 0;
};

class BfmeObj4310
{
public:
	void bfmeDrop();
	void *m_vtable;
	unsigned int m_flags;
	int m_bfme08;
	BfmeKey1279 m_key;
	char m_padding10[0x4c - 0x10];
	BfmeProvider1279 *m_provider;
};

class BfmeLookup1279
{
};

// The shared empty string block at 0x012D5298, defined once in
// game/GameEngine/Source/Common/Data/Rva012D5298.cpp.  Only its address is
// compared against here.
class EAStringC
{
public:
	class StringDataC;
};

extern EAStringC::StringDataC g_rva012D5298Empty;

void BfmeWrapper1279::bfmeProcess1279(void *value)
{
	BfmeObj4310 *node = (BfmeObj4310 *)value;
	if (node) {
		if (!((unsigned char)(~(node->m_flags >> 15)) & 1)) {
			BfmeProvider1279 *provider = node->m_provider;
			if (provider) {
				BfmeLookup1279 *lookup = provider->bfmeGetLookup1279();
				BfmeKey1279 &key = node->m_key;
				if (key.m_vtable != (void *)&g_rva012D5298Empty && lookup) {
					typedef BfmeObj4310 *(BfmeLookup1279::*Find)(BfmeKey1279 &);
					union { void (*function)(); Find member; } find;
					find.function = d_0089cef0;
					if ((lookup->*find.member)(key) == node) {
						typedef void (BfmeLookup1279::*Erase)(BfmeKey1279 &);
						union { void (*function)(); Erase member; } erase;
						erase.function = d_0089cc80;
						(lookup->*erase.member)(key);
					}
				}
			}
			node->bfmeDrop();
		}
	}
}

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:?d_0089cc80@@YAXXZ=?bfmeErase1279@BfmeLookup1279@@QAEXAAUBfmeKey1279@@@Z")
#pragma comment(linker, "/alternatename:?d_0089cef0@@YAXXZ=?bfmeFind1024@BfmeTab1024@@QAEHH@Z")

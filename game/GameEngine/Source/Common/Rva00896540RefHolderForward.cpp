// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc 
// Retail 0x00896540, 111 bytes: a by-value ref-counted handle forwarder. It
// hands its handle to the 0x00896470 submitter and lets the implicit parameter
// destructor release the caller's copy. Identity stays address-derived: the
// only name the 0x0089 forwarder family gives it comes from the landed
// ?bfmeRva00896470@@YAXVBfmeRefHolder@@@Z body it calls.

extern void (__cdecl *TheBfmeFree)(void *p, unsigned int bytes);	// data_rows 0x01337830

class BfmeDropObjectA
{
public:
	~BfmeDropObjectA(void);

	void operator delete(void *p, unsigned int bytes) { TheBfmeFree(p, bytes); }

private:
	char m_bfmePad[0x18];
};

class BfmeRefHolder
{
public:
	BfmeRefHolder(BfmeDropObjectA *obj) : m_obj(obj)
	{
		if (obj)
			++*(int *)obj;
	}

	BfmeRefHolder(const BfmeRefHolder &other) : m_obj(other.m_obj)
	{
		if (m_obj) ++*(int *)m_obj;
	}

	// Same destructor as Rva00896470RefHolderSubmit.cpp's view: the release
	// reads the new count through the helper (dec/cmp on memory), so both
	// units emit one ??1BfmeRefHolder@@QAE@XZ.
	~BfmeRefHolder()
	{
		if (m_obj && decrement((unsigned *)m_obj) == 0)
			delete m_obj;
	}

private:
	static unsigned decrement(unsigned *count) { return --*count; }

public:
	BfmeDropObjectA *m_obj;
};

extern void __cdecl bfmeRva00896470(BfmeRefHolder obj);

// ?bfmeRva00896540@@YGXVBfmeRefHolder@@@Z
void __stdcall bfmeRva00896540(BfmeRefHolder obj)
{
	bfmeRva00896470(obj);
}

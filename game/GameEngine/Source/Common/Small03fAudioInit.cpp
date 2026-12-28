// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
//
// Retail 0x009A1C70 zeroes the two head words at this+0/+4, then forwards
// (key, 0) into the AudioEventInfo hashtable member at this+8 through the
// address-taken 0x009A1990 body. The `lea ecx,[esi+8]` receiver is the
// tell: a plain member-pointer call on `this` emits two stores then a call
// with no lea, so the callee must be invoked on the subobject at +8.
// IDENTITY IS NOT RECOVERED: the owner and key keep their address tokens.

// 0x009A1990 (Rva009A1990HeadInit.cpp) stores its second argument and returns `this`. Other copies of these
// bytes are the constructors of STLport alloc proxies.
class Rva009A1990Head
{
public:
	Rva009A1990Head *init(void *key, int value);

private:
	int m_value;
};

class Rva009A1C70Owner
{
public:
	Rva009A1C70Owner *initAudio(void *key);
	void *m_head[2];
	char m_sub[8];
};

Rva009A1C70Owner *Rva009A1C70Owner::initAudio(void *key)
{
	m_head[0] = 0;
	m_head[1] = 0;
	reinterpret_cast<Rva009A1990Head *>(m_sub)->init(key, 0);
	return this;
}

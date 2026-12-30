// cl: /O2 /DNDEBUG /MD /EHsc
// Address-derived owners for small bodies formerly in gen_asm d_0087dd30.asm.
// No caller, vtable or string names them; members describe only the bytes.

// 0x0087DD30: byte +1 greater than the argument
class Rva0087DD30Body
{
public:
	bool body(int value) const;

private:
	unsigned char m_byte0;
	unsigned char m_byte1;
};

// ?body@Rva0087DD30Body@@QBE_NH@Z
bool Rva0087DD30Body::body(int value) const
{
	return m_byte1 > value;
}

// 0x008811E0: two dwords and a byte flag, returns this
class Rva008811E0Pair
{
public:
	Rva008811E0Pair(int a, int b, bool flag);

	int m_a;
	int m_b;
	bool m_flag;
};

// ??0Rva008811E0Pair@@QAE@HH_N@Z
Rva008811E0Pair::Rva008811E0Pair(int a, int b, bool flag) : m_a(a), m_b(b), m_flag(flag)
{
}

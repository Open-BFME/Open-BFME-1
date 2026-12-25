class BfmeStrERE
{
public:
	~BfmeStrERE() { releaseBuffer(); }

	void *m_bfmeDataERE;

private:
	void releaseBuffer();
};

class BfmeSubERE
{
public:
	~BfmeSubERE();

	unsigned char m_bfmeBodyERE[12];
};

struct BfmeItemERE
{
	BfmeStrERE m_bfmeNameERE;
	BfmeSubERE m_bfmeSubERE;
};

class BfmeVecERE
{
public:
	void bfmeResizeERE(unsigned int count, BfmeItemERE value);
	void bfmeEraseERE(BfmeItemERE *first, BfmeItemERE *last);
	void bfmeInsertERE(BfmeItemERE *where, unsigned int count, BfmeItemERE *value);

	BfmeItemERE *m_bfmeFirstERE;
	BfmeItemERE *m_bfmeLastERE;
};

void BfmeVecERE::bfmeResizeERE(unsigned int count, BfmeItemERE value)
{
	if (count < (unsigned int)(m_bfmeLastERE - m_bfmeFirstERE))
		bfmeEraseERE(m_bfmeFirstERE + count, m_bfmeLastERE);
	else
	{
		unsigned int extra =
			count - (unsigned int)(m_bfmeLastERE - m_bfmeFirstERE);

		bfmeInsertERE(m_bfmeLastERE, extra, &value);
	}
}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:?releaseBuffer@BfmeStrERE@@AAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
#pragma comment(linker, "/alternatename:??1BfmeSubERE@@QAE@XZ=??1?$vector@VAsciiString@@V?$allocator@VAsciiString@@@_STL@@@_STL@@QAE@XZ")
#pragma comment(linker, "/alternatename:?bfmeInsertERE@BfmeVecERE@@QAEXPAUBfmeItemERE@@I0@Z=?_M_fill_insert@?$vector@UEvaSideSounds@@V?$allocator@UEvaSideSounds@@@_STL@@@_STL@@QAEXPAUEvaSideSounds@@IABU3@@Z")
#pragma comment(linker, "/alternatename:?bfmeEraseERE@BfmeVecERE@@QAEXPAUBfmeItemERE@@0@Z=?erase@?$vector@UGen_t_000de910_p16cd@@V?$allocator@UGen_t_000de910_p16cd@@@_STL@@@_STL@@QAEPAUGen_t_000de910_p16cd@@PAU3@0@Z")

// cl: /DNDEBUG /MD /EHsc

// W3DBuffDrawModuleData's constructor, retail 0x00750410. No base constructor
// call: this class's own vftable pointer at +0x00, the base's word at +0x04 left
// alone, and two fields of its own zeroed off one cleared register.

extern "C" const int __identifier("??_7BfmeBaseVUQ@@6B@")[];
extern "C" const int __identifier("??_7W3DBuffDrawModuleData@@6B@")[];

// Retail base vftable 0x01073744 is ??_7BfmeBaseVUQ@@6B@ (dtor-only); the
// derived vftable 0x01121DF8 holds just the scalar deleting destructor.
class BfmeBaseVUQ
{
public:
	void *m_vptr;
	inline BfmeBaseVUQ() {}
	inline ~BfmeBaseVUQ() { m_vptr = const_cast<int *>(__identifier("??_7BfmeBaseVUQ@@6B@")); }

private:
	unsigned char m_unmodelled_04[4];
};

class W3DBuffDrawModuleData : public BfmeBaseVUQ
{
public:
	W3DBuffDrawModuleData();
	~W3DBuffDrawModuleData();

private:
	int m_unmodelled_08;					// +0x08
	bool m_unmodelled_0C;					// +0x0C
};

W3DBuffDrawModuleData::W3DBuffDrawModuleData()
{
	m_vptr = const_cast<int *>(__identifier("??_7W3DBuffDrawModuleData@@6B@"));
	m_unmodelled_08 = 0;
	m_unmodelled_0C = false;
}

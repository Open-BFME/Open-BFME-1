// cl: /DNDEBUG /MD /EHsc /O2
//
// Open-BFME: W3DRenderObjectSnapshot scalar-deleting destructor at retail RVA
// 0x006BCE10 (30 bytes).  The exact constructor at 0x006BCD80 installs
// vtable 0x0111D024, and the matched complete destructor at 0x006BCE40
// owns the +0x4 reference-counted member before chaining through the
// BfmeBaseVUQ base.

class W3DRenderObjectSnapshot
{
private:
	virtual ~W3DRenderObjectSnapshot();
private:
	// Retail's destructor is private: ILT 0x00045966 CONFIRMS the @@EAE spelling
	// and contradicts @@UAE. Only a friend can instantiate the class to make MSVC
	// emit the scalar-deleting destructor; a friend declaration changes no code.
	friend void forceRva006BCE40DeletingDestructor();
public:
	// The constructor and complete destructor define these snapshot slots.
	virtual void tableSlot01();
	virtual void tableSlot02();
	virtual void tableSlot03();
};

void forceRva006BCE40DeletingDestructor()
{
	W3DRenderObjectSnapshot value;
}

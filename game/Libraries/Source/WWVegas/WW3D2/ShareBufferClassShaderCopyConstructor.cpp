// cl: /DNDEBUG /MD /EHsc
// Open-BFME: retail ShareBufferClass<ShaderClass> copy constructor.

void *operator new[](unsigned int size);
void operator delete[](void *ptr);

class ShaderClass
{
public:
	ShaderClass() : ShaderBits(0x0010441B) {}
	ShaderClass &operator=(const ShaderClass &that)
	{
		ShaderBits = that.ShaderBits;
		return *this;
	}

private:
	unsigned int ShaderBits;
};

extern "C" const int __identifier("??_7RefCountClass@@6B@")[];
extern "C" const int __identifier("??_7?$ShareBufferClass@VShaderClass@@@@6B@")[];

class RefCountClass
{
public:
	RefCountClass() : NumRefs(1) {}
	RefCountClass(void *vptr) { NumRefs = 1; m_vptr = vptr; }
	RefCountClass(const RefCountClass &) : NumRefs(1) {}
	inline ~RefCountClass()
	{
		m_vptr = const_cast<int *>(__identifier("??_7RefCountClass@@6B@"));
	}

	void *m_vptr;

private:
	int NumRefs;
};

template <class Type>
class ShareBufferClass : public RefCountClass
{
public:
	ShareBufferClass(const ShareBufferClass &that);
	~ShareBufferClass(void);	// defined with meshmatdesc.cpp (retail 0x0092B920)

protected:
	Type *RawBuffer;
	Type *Array;
	int Count;
	int Alignment;
};

template <class Type>
ShareBufferClass<Type>::ShareBufferClass(const ShareBufferClass<Type> &that)
{
	const ShareBufferClass<Type> &src = that;
	*(volatile void **)&m_vptr = const_cast<int *>(__identifier("??_7?$ShareBufferClass@VShaderClass@@@@6B@"));
	Count = src.Count;
	Alignment = src.Alignment;
	if (Alignment == 0) {
		RawBuffer = new Type[Count];
		Array = RawBuffer;
	} else {
		RawBuffer = (Type *)new char[Count * sizeof(Type) + Alignment];
		Array = (Type *)(((unsigned int)RawBuffer + Alignment - 1) &
			~(unsigned int)(Alignment - 1));
	}
	for (int index = 0; index < Count; ++index) {
		Array[index] = that.Array[index];
	}
}

template ShareBufferClass<ShaderClass>::ShareBufferClass(
	const ShareBufferClass<ShaderClass> &);

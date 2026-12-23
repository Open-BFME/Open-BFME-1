// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: retail ShareBufferClass<Vector2> copy constructor, the same
// template ShareBufferClassVector4CopyConstructor.cpp already landed for
// Vector4; Vector2 drops the Z/W members but keeps the identical body shape.

void *operator new[](unsigned int size);
void operator delete[](void *ptr);
inline void *operator new( unsigned int, void *place ) { return place; }

class Vector2
{
public:
	Vector2();
	Vector2 &operator=( const Vector2 &that )
	{
		X = that.X;
		Y = that.Y;
		return *this;
	}

private:
	float X;
	float Y;
};

extern "C" const int __identifier("??_7RefCountClass@@6B@")[];
extern "C" const int __identifier("??_7?$ShareBufferClass@VVector2@@@@6B@")[];

class RefCountClass
{
public:
	RefCountClass() : NumRefs( 1 ) {}
	RefCountClass( const RefCountClass & ) : NumRefs( 1 ) {}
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
	ShareBufferClass( const ShareBufferClass &that );

protected:
	Type *RawBuffer;
	Type *Array;
	int Count;
	int Alignment;
};

template <class Type>
ShareBufferClass<Type>::ShareBufferClass( const ShareBufferClass<Type> &that )
{
	const ShareBufferClass<Type> &src = that;
	*(volatile void **)&m_vptr = const_cast<int *>(__identifier("??_7?$ShareBufferClass@VVector2@@@@6B@"));
	Count = src.Count;
	Alignment = src.Alignment;
	if( Alignment == 0 )
	{
		RawBuffer = new Type[ Count ];
		Array = RawBuffer;
	}
	else
	{
		RawBuffer = (Type *)new char[ Count * sizeof( Type ) + Alignment ];
		Array = (Type *)(((unsigned int)RawBuffer + Alignment - 1) &
			~(unsigned int)(Alignment - 1));
	}
	for( int index = 0; index < Count; ++index )
	{
		Array[ index ] = that.Array[ index ];
	}
}

template ShareBufferClass<Vector2>::ShareBufferClass(
	const ShareBufferClass<Vector2> &);

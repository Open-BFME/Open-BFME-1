// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/shims/sweep

class VertexMaterialClass;

extern void __cdecl operator delete[](void *) throw();

#include "refcount.h"

// Same view as in MatBufferDestructor0092A220.cpp.
template <class T> class ShareBufferClass : public RefCountClass
{
public:
	virtual ~ShareBufferClass();
	T *Array;
	int m_unused0c;
	int Count;
};

template <class T> __declspec(noinline) ShareBufferClass<T>::~ShareBufferClass()
{
	delete[] Array;
}

template class ShareBufferClass<VertexMaterialClass *>;

void Force_ShareBufferVertexMaterial_Deleting_Destructor(ShareBufferClass<VertexMaterialClass *> *buffer)
{
	delete buffer;
}

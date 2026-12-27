// cl: /O2 /MD
class VertexMaterialClass;

template <class T>
class SimpleDynVecClass
{
public:
	SimpleDynVecClass(int size = 0);
	virtual ~SimpleDynVecClass();

private:
	void *m_storage[3];
};

extern "C" { SimpleDynVecClass<VertexMaterialClass *> __identifier("?TheBfmeObject_00C712D0@@3VGen_00C712D0Target@@A"); }
#define Rva00C6DF70Global __identifier("?TheBfmeObject_00C712D0@@3VGen_00C712D0Target@@A")

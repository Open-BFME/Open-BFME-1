// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB

// Retail 0x009A1990 stores its second argument and returns `this`. Other copies of these
// bytes are the constructors of STLport alloc proxies. The caller at 0x009A1C70
// keeps `this` in esi, so retail compiled this body in another unit.
class Rva009A1990Head
{
public:
	Rva009A1990Head *init(void *key, int value);

private:
	int m_value;
};

Rva009A1990Head *Rva009A1990Head::init(void *key, int value)
{
	m_value = value;
	return this;
}

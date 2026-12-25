// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc

// Carved ret+int3 body: mov eax,ecx / ret. Returns this; identity unknown.
class Rva000C8DD0Self
{
public:
	Rva000C8DD0Self *self();
};

Rva000C8DD0Self *Rva000C8DD0Self::self()
{
	return this;
}

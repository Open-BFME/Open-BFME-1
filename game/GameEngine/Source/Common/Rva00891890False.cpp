// cl: /DNDEBUG /MD /EHsc
// Table slot at RVA 0x00891890: pops three arguments and returns false.
// Class and method names are address-derived.

class Rva00891890Object
{
public:
	bool returnFalse(int, int, int);
};

bool Rva00891890Object::returnFalse(int, int, int)
{
	return false;
}
